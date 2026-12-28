/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../../choice.h"
#include "../model/life.h"
#include "../model/night.h"
#include "../model/rhythm.h"
#include "../model/turntable.h"
#include "eye_figure.h"
#include "eye_raster.h"
#include "fast_memory.h"
#include "halo.h"
#include "inversion.h"
#include "iris.h"
#include "lids.h"
#include "paint.h"
#include "signs.h"
#include "skin.h"
#include "tears.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace eyes {

namespace styles {
// Whether any eye of the build has an even 30 pictures a second in all that it does (Style::even_30).
inline constexpr bool Evened =
    Live || std::any_of(All.begin(), All.end(), [](const Style& style) { return style.even_30; });
}  // namespace styles

/**
 * @brief The whole screen: which eye it shows, how it moves and lights up, and what it does by itself.
 */
class EyeScreen {
public:
    static constexpr int Halves        = EyeRaster::Halves;  // Of the work of a frame: one for each core.
    static constexpr float LongestStep = 0.051f;  // Seconds: a longer stop holds the movement up.

    // The seed gives the life of the eye its times and points.
    explicit EyeScreen(int first, uint32_t seed = feel::LifeSeed);

    // Go this many eyes on at once, also in the middle of a change.
    void step(int eyes);
    // The finger, before update(): every report of the panel, and once for a frame without one. A slide turns the eye,
    // or does what its character says, and a tap asks it for its power.
    void touch(bool down, int x, int y, uint32_t now);
    // The finger that is on the screen now does nothing until it lifts.
    void ignoreTouch()
    {
        _wheel.ignore();
    }
    // The eye is asked for its power, as by a tap, but for one effect of it alone: Life::cast(). For the films.
    bool cast(int8_t effect)
    {
        return _life.cast(effect);
    }
    // How hard the watch is shaken now, 0..1: the eye fights, if nobody uses it.
    void shake(float how_hard)
    {
        _shaken = how_hard;
    }
    void leave();

    // All that makes a picture of a pose of the life: how the ball stands, the lids before it, the light around the
    // iris, the halo of an eye that glows, the blood below the lids, and what is turned into its negative. Without the
    // lids only the flat round pattern is drawn.
    static void put(const Life::Pose& pose, bool lidded, Lids& lids, EyeRaster& raster, Iris& iris, Halo& halo,
                    Tears& tears, Inversion& inversion)
    {
        light(pose, lidded, iris);
        place(pose, lidded, lids, raster, iris, halo, tears, inversion);
    }
    // Its two parts. What the pose means for the colours comes first: it needs none of the rest, and the rest needs
    // the colour of the halo from it.
    static void light(const Life::Pose& pose, bool lidded, Iris& iris);
    static void place(const Life::Pose& pose, bool lidded, Lids& lids, EyeRaster& raster, const Iris& iris, Halo& halo,
                      Tears& tears, Inversion& inversion);
    // An iris that lights up in the glare is so many times as light. An eye that glows is lighter already: the two do
    // not add up.
    static float glareLight(const Life::Pose& pose)
    {
        return 1.0f + pose.bright * (1.0f - pose.glow);
    }

    // One frame: first this, with the time since the last picture was shown. Then prepare() for both halves, which
    // may run at the same time, and finish().
    void update(float seconds)
    {
        move(seconds);
        pose();
    }
    void prepare(int half)
    {
        tint(half), tint(half + Halves);
        outline(half);
    }
    void finish();
    // The same frame in the pieces that two cores share best, which is how the watch does it. In move() the eye
    // lives and turns, and the colours learn what they will be. From then on the tables of the colours can be made:
    // tint() for each of the TintJobs, in any order and at the same time, also while pose() works out the lids, the
    // ball and the halo, which one core does alone. When all of that is done, outline() for both halves, which may
    // run at the same time, and finish().
    static constexpr int TintJobs = Iris::Jobs;
    void move(float seconds);
    void pose();
    void tint(int job);
    void outline(int half)
    {
        _raster.build(half, *_figure, *_iris);
    }
    // Then every strip from the top: both halves of it, which may be drawn at the same time. The pixels are those of
    // the whole strip from the column border() on; as many columns are left out at the right.
    static int border(int strip)
    {
        return EyeRaster::border(strip);
    }
    void draw(int strip, int half, uint16_t* pixels);
    // Whether a strip of this picture is the same in every picture that says the same of it: the black night, the
    // grey that a negative makes of it, or the night with blood that runs through it. draw() would write nothing
    // else into it.
    Ground ground(int strip) const
    {
        const Ground night = ground(strip, _lidded, *_lids, _raster, *_halo, *_tears, _inversion);
        // What is painted on the skin goes with the lids, and stays where it is while they do.
        if constexpr (styles::Painted)
            if (_paint->in(strip * EyeRaster::StripRows, EyeRaster::StripRows))
                return _paint->ground(night, *_skin.get());
        if constexpr (styles::Skinned) return _skin->ground(night, strip * EyeRaster::StripRows, EyeRaster::StripRows);
        return night;
    }
    // The same for parts that put() has posed.
    static Ground ground(int strip, bool lidded, const Lids& lids, const EyeRaster& raster, const Halo& halo,
                         const Tears& tears, const Inversion& inversion);

    // Nothing changes, and no hand turns the eye or has set it running. A finger that may still be only a tap is no
    // hand yet, and the eye may turn its pattern by itself.
    bool still() const
    {
        return !_figure->changing() && _wheel.quiet();
    }
    // Then the eye has its own life, once it is open.
    bool idle() const
    {
        return still() && !_leaving && _light >= 1.0f;
    }
    const Life& life() const
    {
        return _life;
    }
    // How far its breath of light has come, 0 to 1.
    float breath() const
    {
        return _breath;
    }
    int current() const
    {
        return _index;
    }
    // The next frame belongs to the fast part of a change, which is the most work. An eye that only turns is less.
    bool fastPart() const
    {
        return _fast && _figure->changing();
    }
    // The next frame has two refreshes of the panel, because the pack asks for it, EYES_AT_30, or the style of the eye,
    // Even30. An eye of such a style always has this pace. A change to it has the pace from its beginning on, and one
    // from it up to its end: so the pace changes once, and never in the middle.
    bool at30() const
    {
#ifdef EYES_CHARACTERS_LIVE
        const At30 which = play::own_effects().at_30;  // The word of the file.
        if (which == At30::Always) return true;
#else
        constexpr At30 Which = At30::EYES_AT_30;
        if constexpr (Which == At30::Always) return true;
#endif
        if constexpr (styles::Evened) {
            if (even(_index) || (_from_even && _figure->changing())) return true;
        }
#ifdef EYES_CHARACTERS_LIVE
        return which == At30::Heavy && _life.heavy();
#else
        if constexpr (Which == At30::Heavy) return _life.heavy();
        return false;
#endif
    }
    // All that should lie in the fast memory, each with its name. The other memories are much slower, and a picture
    // with a part in one of them may not be ready in time.
    template <typename Each>
    void parts(Each&& each) const
    {
        each("iris", _iris.get());
        _raster.parts(each);
        if (_figure_in_fast) each("figure", _figure.get());
        each("lids", _lids.get());
        each("halo", _halo.get());
        if constexpr (styles::Skinned) each("skin", _skin.get());
    }
    // For the measurement: where the time went since the last call. Not while a half is at work.
    PartTimes takeTimes()
    {
        PartTimes times = _raster.takeTimes();
        times += _times[0];
        times += _times[1];
        for (const uint32_t tinted : _tinted) times.iris += tinted;
        _times  = {};
        _tinted = {};
        return times;
    }
    const EyeFigure& figure() const  // For the tests.
    {
        return *_figure;
    }
    const auto& paint() const  // For the count of the tests: it lies in the other memory, so parts() has it not.
    {
        return _paint;
    }
    float speed() const
    {
        return _figure->speed();
    }
    int copies() const
    {
        return _raster.copies();
    }
    int links() const
    {
        return _raster.links();
    }
    bool closed() const
    {
        return _leaving && _light <= 0.0f;
    }

    // The tables in the fast memory for a pattern of a size, in the order of parts(): 0 for one that is not there.
    enum Table {
        IrisTable,
        OutlinesTable,
        PlacesTable,
        ShadesTable,
        FigureTable,
        LidsTable,
        HaloTable,
        SkinTable,
        Tables
    };
    // The figure is read once for each outline of a picture, and never for a pixel or an edge. So it is the first to go
    // when the tables would take more than this: a pack with a skin then has 8 KB left on the watch while it is
    // measured.
    static constexpr std::size_t MostTaken                      = 144 * 1024;
    static constexpr auto tables_at                             = [](float size) {
        const auto of_the_raster = EyeRaster::tables_at(size);
        std::array<std::size_t, Tables> sizes{
            sizeof(Iris),      of_the_raster[0], of_the_raster[1], of_the_raster[2],
            sizeof(EyeFigure), sizeof(Lids),     sizeof(Halo),     styles::Skinned ? sizeof(Skin) : 0};
        std::size_t taken = 0;
        for (const std::size_t bytes : sizes) taken += bytes > 0 ? fast_taken(bytes) : 0;
        if (taken > MostTaken) sizes[FigureTable] = 0;
        return sizes;
    };
    // Those of the pack of this build.
    static constexpr std::array<std::size_t, Tables> TableSizes = tables_at(feel::Size);
    static constexpr bool FigureInFast                          = TableSizes[FigureTable] > 0;

private:
    // Where the size is only known at the start (EYES_STYLES_LIVE), so is this.
#ifdef EYES_STYLES_LIVE
    const bool _figure_in_fast = tables_at(pattern_size())[FigureTable] > 0;
#else
    static constexpr bool _figure_in_fast = FigureInFast;
#endif
    struct Nothing {
        constexpr Nothing& operator=(bool)
        {
            return *this;
        }
        constexpr operator bool() const
        {
            return false;
        }
    };
    static bool even(int index)
    {
        return styles::of(designs()[index]).even_30;
    }

    int _index;
    // The most used first, in case the fast memory runs out.
    const Fast<Iris> _iris = make_fast<Iris>();
    EyeRaster _raster;
    const Fast<EyeFigure> _figure = _figure_in_fast ? make_fast<EyeFigure>() : make_slow<EyeFigure>();
    Turntable _wheel;
    bool _started = false;
    bool _leaving = false;
    bool _fast    = false;
    // The change that is going on began at an eye with an even 30, or took over from one that did. A build without such
    // an eye has nothing of it.
    [[no_unique_address]] std::conditional_t<styles::Evened, bool, Nothing> _from_even{};
    float _light  = 0.0f;
    float _pull   = 0.0f;  // Of a fast change: the part by which the shapes draw together,
    float _flare  = 0.0f;  // and by which the iris lights up.
    float _dark   = 0.0f;  // The part by which a change has darkened it.
    float _breath = 0.0f;  // 0..1, once around for each breath.
    float _shaken = 0.0f;
    Life _life;
    Life::Pose _pose;      // Of this picture, held within what can be drawn, from move() for pose(),
    float _arc   = 0.0f;   // and how far the blur lies behind the movement.
    bool _lidded = false;  // The lids stand before the iris.
    const Fast<Lids> _lids = make_fast<Lids>();
    const Fast<Halo> _halo = make_fast<Halo>();
    // The blood is seldom there, and from the other memory its picture was in time as well (0.55 ms of a picture,
    // measured): so it leaves the fast one to the parts that are always at work.
    const Fast<Tears> _tears = make_slow<Tears>();
    Inversion _inversion;
    [[no_unique_address]] decltype(skin_of_the_build()) _skin = skin_of_the_build();
    [[no_unique_address]] decltype(paint_of_the_build()) _paint = paint_of_the_build();

    std::array<PartTimes, Halves> _times{};
    std::array<uint32_t, TintJobs> _tinted{};  // Each job for itself: two cores may be at two jobs of one half.

    // What stands in the place of the pattern now, and the angle at which the pattern comes back. A build whose eyes
    // show no sign has nothing of it.
    struct Plain {};
    struct Shown {
        Sign sign  = Sign::None;
        float hand = 0.0f;
        signs::Signed eye;
    };
    static bool covered(const Plain&)
    {
        return false;
    }
    static bool covered(const Shown& shown)
    {
        return shown.sign != Sign::None;
    }
    [[no_unique_address]] std::conditional_t<characters::Signs, Shown, Plain> _shown;

    void show(int direction);
    void uncover(Plain&)
    {
    }
    template <typename Its>
    void uncover(Its& shown);
    void sign(Plain&, bool)
    {
    }
    template <typename Its>  // Shown. As a template it is not in a build that has no use for it.
    void sign(Its& shown, bool rest);
};

}  // namespace eyes
