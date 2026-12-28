/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../kinds/change.h"
#include "../model/eye_design.h"
#include "../model/feel.h"
#include "../model/pose.h"
#include "../model/sized.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <type_traits>

namespace eyes {

/**
 * @brief The colours of the eye for every distance from its middle, ready for the panel.
 *
 * All that is round is in here: the shine of the iris, its rings, the pupil and the dark rim. A pixel then costs one
 * look into a table. The steps of the panel's few colours are hidden with four thresholds, in a pattern of 2 by 2.
 *
 * The tables go on beyond the rim, as far as the corner of the screen. There is the black night, until the eye is seen
 * as a whole: then the white of the eye lies there, painted like a cel: one even tone from a sharp edge at the iris to
 * the lids, without a pattern of thresholds. The soft dark rim of the iris is then one clean black line. An eye
 * without a white has no line either: its rings go on to the corners. The colour of the white and the width of the line
 * are those of the style that the iris wears.
 *
 * An eye that glows has its halo here too: the light of the iris around it, strongest at the rim and gone within
 * the HaloReach of its style. A white takes the colour of the iris from it, and rings are lighter in it, as the iris
 * is.
 *
 * The colours themselves are kept for every quarter of a pixel of the distance. A frame mixes and lights them there,
 * and writes each result to all the places of the tables that lie at that distance.
 *
 * New colours spread softly from the middle, or as ripples: a black front runs out from the pupil with dark waves
 * behind it, and presses the old colours against the rim. The new rings stay where the front has passed. Backward
 * the front runs in, and the new colours come in from the rim behind it.
 */
class Iris {
    EYES_WEARS_A_STYLE

public:
    // The squared distance is the index: finer near the middle, where rings are small.
    static constexpr int NearRadius = 64;
    static constexpr int NearShift  = 2;
    static constexpr int FarShift   = 6;
    static constexpr int NearCount  = (NearRadius * NearRadius) >> NearShift;
    static constexpr int FarOffset  = NearCount - ((NearRadius * NearRadius) >> FarShift);
    static constexpr int MostSquare = 2 * 233 * 234;  // The squared distance of the corner of the screen.
    static constexpr int Count      = FarOffset + (MostSquare >> FarShift) + 2;
    static constexpr int CoreShift  = 3;
    static constexpr int CoreCount  = (NearRadius * NearRadius) >> CoreShift;
    static constexpr int Halves     = 2;  // Of the work of a frame: one for each core.
    // Each half of it is two jobs, so that a core which is free can take what is left: first the Halves first
    // jobs, then the second ones.
    static constexpr int Jobs       = 2 * Halves;

    Iris();

    // The new colours come in the way that is given. What is on the screen now is where they start from.
    void show(const EyeDesign& design, Colours colours = Colours::Spread, bool inward = false);
    // Once for a frame: light is 0..1; the phase of the slow wave of light is 0..1 too. Then update() for both halves,
    // which may run at the same time. In a hurry each half makes only its inner or its outer part new, in turns: for
    // frames of a fast spin, where nobody sees that a part of the colours is one frame old. Not with a wide pupil: see
    // WideSwell.
    void set(float progress, float light, float phase, bool hurry = false);
    // Before that: black up to this many pixels from the middle, 0..1 of it. This is on top of all colours.
    void swell(float radius, float part)
    {
        _swell      = int(radius * StepsEach);
        _swell_part = int(256.0f * part);
    }
    // Before that, too: how much of the eye beyond the rim is lit, 0..1.
    void whole(float part);
    // Before show(): the new colours are those of an eye without an iris. Up to the rim and over it all is as white as
    // the eye beyond it, and does not breathe. Only in a build with signs.
    void bare(bool now)
    {
        if (_bare.on != now) _written = {Beyond{-1.0f}, Beyond{-1.0f}}, _made = {};
        _bare.set(now);
    }
    // The colour of the eye beyond the iris.
    Rgb outside() const
    {
        return _outside;
    }
    // And how much the eye glows, 0..1. The iris is lighter, and whiter where it is brightest, as if it were hot, and
    // its halo lies around it.
    void glow(float part)
    {
        part   = std::clamp(part, 0.0f, 1.0f);
        _heat  = int(256.0f * styles::number_of<&Style::glow_heat>(*_style) * part);
        _shine = 1.0f + styles::number_of<&Style::glow_light>(*_style) * part;
        _halo  = int(256.0f * styles::number_of<&Style::halo_light>(*_style) * part);
    }
    // And how much of its light the iris has lost, 0..1: that of all of it, and that of the part over which the dark
    // has run from the pupil, 1 up to the rim. Only in a build with an effect that does it: Effects::Dims.
    void darken(float dim, float dark)
    {
        // Rings that go on beyond the iris have no rim at which the dark could stop.
        if (_ringed) dim = std::max(dim, std::min(dark, DimMost)), dark = 0.0f;
        const int night = dark > 0.0f ? int(dark * (Steps + DuskSteps)) : 0;
        if (night != _night) _made = {};
        _night = night;
        _shade = 1.0f - dim;
    }
    void update(int half)
    {
        make(half), make(half + Halves);
    }
    // The same in smaller pieces: update(half) is make(half) and make(half + Halves), in any order. The first job
    // of a half writes the inner part of its tables and the second one the outer part. In a hurry the first writes
    // the one part that is due, and the second has nothing to do. All the jobs may run at the same time: no two of
    // them write the same place.
    void make(int job);
    // With a white: beyond the rim all is of one tone from some distance on, and needs no look into a table.
    bool even() const
    {
        return _whole > 0 && !_ringed;
    }
    // That distance, squared, in pixels of the screen: where the black line around the iris and the edge of the white
    // end, or the halo of an eye that glows.
    static constexpr auto rim_end = [](float size) { return (Radius * size + 3.0f) * (Radius * size + 3.0f); };
    float evenFrom() const
    {
        const float HaloEnd = Radius * pattern_size() * (1.0f + styles::number_of<&Style::halo_reach>(*_style)) + 1.0f;
        EYES_FROM_SIZE float RimEnd  = rim_end(pattern_size());
        return _halo > 0 ? HaloEnd * HaloEnd : RimEnd;
    }
    // The colour of the halo: that of the iris where it is brightest, as hot as it glows. It is known once whole()
    // has lit the eye beyond the rim.
    Rgb glowing() const
    {
        return _glowing;
    }
    // The colour where the tables end, for the pixels of one row as base() has them: it goes on from there.
    uint16_t beyond(int row, int column) const
    {
        return _base[(row & 1) * 2 + (column & 1)][Count - 1];
    }

    // For the pixels of one row, first the even ones and then the odd ones. In the byte order of the panel.
    const uint16_t* base(int row, int column) const
    {
        return _base[(row & 1) * 2 + (column & 1)].data();
    }
    // The part of a black shape near the middle that stays red. The index is the squared distance >> CoreShift.
    const uint16_t* core(int row, int column) const
    {
        return _core[(row & 1) * 2 + (column & 1)].data();
    }
    // Pixels from the middle within which there is such a part: 0 without one, and never more than NearRadius.
    int coreRadius() const
    {
        return std::max(_core_reach[0], _core_reach[1]);
    }
    // For the tests: pieces of the light that the two halves made new in their last update(), and all there are. At
    // rest most of them are left as they are.
    int written() const
    {
        int all = 0;
        for (const uint16_t wrote : _wrote) all += wrote;
        return all;
    }
    static constexpr int allPieces()
    {
        return Halves * (Pieces + BeyondPieces);
    }
    // And for them: nothing stands in the tables any more. The next update() writes every piece that it comes to.
    void forget()
    {
        _made = {};
    }

private:
    static constexpr int StepsEach = 4;  // In a pixel of the distance.
    static constexpr int Steps     = StepsEach * 234;
    // With those beyond the rim, up to the corner of the screen. An eye that fills the screen has none to light.
    static constexpr auto all_steps = [](float size) {
        return feel::Alive ? int(330.0f * StepsEach / size) + 1 : Steps;
    };
    static constexpr int AllSteps  = all_steps(SmallestSize);  // So many have room.
    static constexpr int LiftStep  = Steps * 11 / 20;  // From here to the rim an eye without a white gets darker.
    static constexpr int CoreSteps = StepsEach * NearRadius;
    static constexpr int LightEach = 4 * StepsEach;  // The light changes so slowly from the middle to the rim.
    // The steps are those of an eye that fills the screen. On the screen each is pattern_size() as wide. So many of
    // them lie within NearRadius there, in whole pieces of the light.
    static constexpr auto near_steps = [](float size) {
        return std::min((int(CoreSteps / size) + LightEach) / LightEach * LightEach, Steps);
    };
    // From the square of a step to 16 times that of the distance on the screen, in parts of 1 << Finer.
    static constexpr int Finer          = 10;
    static constexpr auto square_factor = [](float size) { return int(size * size * (1 << Finer) + 0.5f); };
    static constexpr auto has_room      = [](float size) {
        return int64_t(all_steps(size) + 1) * (all_steps(size) + 1) * square_factor(size) < INT32_MAX;
    };
    static_assert(has_room(SmallestSize) && has_room(LargestSize));
    // From the rim to where the halo ends.
    static constexpr int halo_steps(const Style& style)
    {
        return int(styles::number_of<&Style::halo_reach>(style) * Steps);
    }
    // So large may an iris be: styles::PackSizeMost of the screen, which is said beside the table of fields
    // (engine/kinds/style.h) and may not promise more than there is room for.
    static constexpr int MostHalo =
        int(styles::HaloMost / styles::PackSizeMost * Steps) - Steps;  // Of the largest iris.
    static_assert(Steps + MostHalo < int(330.0f * StepsEach / styles::PackSizeMost) + 1,
                  "styles::PackSizeMost is a larger iris than the light around it has room for.");
    static_assert(int64_t(2 * Steps) * (2 * Steps) * 256 < INT32_MAX,
                  "the greatest HaloReach, 2, is not too large to count");

    struct Tints {
        std::array<Rgb, Steps> base;
        std::array<Rgb, CoreSteps> core;
    };

    std::array<std::array<uint16_t, Count>, 4> _base;
    std::array<std::array<uint16_t, CoreCount>, 4> _core;
    Tints _from{}, _to{};
    std::array<Rgb, Steps> _soft{};  // The colours that the ripples press together, without their fine rings.
    int _softness = 0;               // How much of that is shown, 0..256.
    float _progress = 1.0f;
    float _light    = 0.0f;
    float _phase    = 0.0f;
    Colours _colours = Colours::Spread;
    bool _inward     = false;
    int _swell       = 0;  // Steps from the middle up to which it is darker,
    int _swell_part  = 0;  // and how much, 0..256.
    bool _wide       = false;  // A pupil wider than WideSwell is in the colours that the new ones come over.
    // The edge of a pupil that opens wider than this goes on by many pixels in a frame, and so do new colours that come
    // over its black after a key in the middle of that. With half of the tables a frame old, every second row would
    // show the edge where it was: then there is no hurry. In the changes of the watch the pupil stays smaller.
    static constexpr int WideSwell = StepsEach * NearRadius;
    int _front       = 0;  // Of the ripples, in steps from the middle.
    int _squeeze     = 0;  // Turns steps beyond the front into steps of the colours that are pressed together there.
    int _depth       = 0;  // Of the front and its waves, 0..256: they die away at the rim.
    // How dark it is near the front, 0..256: first the steps just before it, then the front and the waves behind it.
    static constexpr int EdgeSteps = 6;
    static constexpr int WaveSteps = int(feel::WaveReach) * StepsEach;
    std::array<uint16_t, EdgeSteps + WaveSteps> _dark;
    bool _hurry     = false;
    std::array<bool, Halves> _inner{true, false};  // The part that each half makes new next, in a hurry.
    std::array<int, Halves> _core_reach{};

    // The colours are written one piece of the light after the other, and a piece that would come out as it stands in
    // the tables is left alone. An eye at rest changes its light only with its breath, by a step of the light in a
    // piece now and then: most of the pieces stay.
    // All that the colours of a piece come from but its light.
    struct Source {
        uint32_t shown = 0;       // Counts the new colours.
        float progress = -1.0f;   // Nothing is written yet.
        int swell = 0, swell_part = 0, whole = 0, heat = 0;
        bool operator==(const Source&) const = default;
    };
    static constexpr int Pieces       = (Steps + LightEach - 1) / LightEach;
    static constexpr int BeyondPieces = (AllSteps - Steps + LightEach - 1) / LightEach;
    static constexpr int CorePieces   = CoreSteps / LightEach;
    uint32_t _shown = 0;
    // What each half has written: its inner and its outer part with these sources, and every piece with this light:
    // first those of the iris, then those of the rings beyond the rim.
    std::array<std::array<Source, 2>, Halves> _made{};
    std::array<std::array<uint16_t, Pieces + BeyondPieces>, Halves> _lit{};
    std::array<std::array<uint8_t, CorePieces>, Halves> _reached{};  // Up to where a piece has its red part, 0 without.
    std::array<uint16_t, Jobs> _wrote{};  // Each job counts for itself.
    std::array<bool, Halves> _taken{};  // The outer part was written alone, over places of the inner one.

    // The eye beyond the rim. It belongs to the eye that was shown when its light came up.
    const EyeDesign* _design = nullptr;
    const EyeDesign* _beyond_of = nullptr;
    std::array<uint8_t, AllSteps - Steps + 1> _beyond{};  // How much of the light is there at each step, 0..255.
    std::array<Rgb, Steps - LiftStep> _lifted{};         // Such an eye without its darker rim.
    Rgb _outside{};           // The colour there,
    Rgb _glowing{};           // that of the halo,
    Rgb _aglow{};             // and a white with all the light of the halo on it.
    bool _ringed = false;     // Rings go on there: no white.
    int _whole   = 0;         // 0..256.
    // The glow: so much whiter where the iris is brightest, 0..256; so many times the light in the iris; and at the
    // rim a white is so much of the way to the colour of the halo, 0..256.
    int _heat    = 0;
    float _shine = 1.0f;
    int _halo    = 0;
    // What each half has written beyond the rim: so much light, of this eye, with so much of a halo on its white.
    struct Beyond {
        float amount = 0.0f;
        const EyeDesign* of = nullptr;
        int halo = 0;
        bool operator==(const Beyond&) const = default;
    };
    std::array<Beyond, Halves> _written{Beyond{-1.0f}, Beyond{-1.0f}};  // Nothing yet.

    void lookBeyond();

    struct Covered {
        static constexpr bool on = false;
        static void set(bool)
        {
        }
    };
    struct Bare {
        bool on = false;
        void set(bool now)
        {
            on = now;
        }
    };
    [[no_unique_address]] std::conditional_t<characters::Signs, Bare, Covered> _bare;

    // The iris gets darker from here to the rim.
    static constexpr float RimFrom = 212.0f;
    static constexpr int RimStep   = int(RimFrom) * StepsEach;
    static constexpr float RimEdge = float(Steps) / StepsEach;  // Where the steps of the iris end, and those of the white begin.
    std::array<uint16_t, Steps - RimStep> _rim;   // How much light is left, 0..256.
    std::array<uint16_t, Steps - RimStep> _line;  // The same with a white around the iris: all of it, up to a black line.

    static float distance(int step)
    {
        return (step + 0.5f) * (1.0f / StepsEach);
    }
    // How much of the new colours is there at a step, 0..1.
    float arrived(int step) const;
    // The colours of a step as they are now, without the light.
    Rgb base(int step) const;
    // The dark that runs over the iris: up to this step, and softly so over the last of them.
    static constexpr int DuskSteps = 64;

public:
    // The same in radii of the iris.
    static constexpr float Dusk = float(DuskSteps) / float(Steps);

private:
    static_assert(256 % DuskSteps == 0);
    int _night   = 0;
    float _shade = 1.0f;  // Of the light of the iris this part is left.
    Rgb darkened(int step, const Rgb& colour) const;
    Rgb swollen(int step, const Rgb& colour) const;  // With the black of a pupil that swells.
    Rgb core(int step) const;
};

}  // namespace eyes
