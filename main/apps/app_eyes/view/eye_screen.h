/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/life.h"
#include "../model/night.h"
#include "../model/turntable.h"
#include "eye_figure.h"
#include "eye_raster.h"
#include "fast_memory.h"
#include "halo.h"
#include "inversion.h"
#include "iris.h"
#include "lids.h"
#include "tears.h"
#include <cstdint>
#include <string>

namespace eyes {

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
    // and a tap asks it for its power.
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
    // iris, the halo around the lids of an eye that glows, the blood below them, and what is turned into its
    // negative. Without the lids only the flat round pattern is drawn.
    static void put(const Life::Pose& pose, bool lidded, Lids& lids, EyeRaster& raster, Iris& iris, Halo& halo,
                    Tears& tears, Inversion& inversion);
    // The glare makes the iris so many times as light. An eye that glows is lighter already: the two do not add up.
    static float glareLight(const Life::Pose& pose)
    {
        return 1.0f + feel::GlareLight * pose.glare * (1.0f - pose.glow);
    }

    // One frame: first this, with the time since the last picture was shown. Then prepare() for both halves, which
    // may run at the same time, and finish().
    void update(float seconds);
    void prepare(int half);
    void finish();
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
        return ground(strip, _lidded, *_lids, _raster, *_halo, *_tears, _inversion);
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
    int current() const
    {
        return _index;
    }
    // The next frame belongs to the fast part of a change, which is the most work. An eye that only turns is less.
    bool fastPart() const
    {
        return _fast && _figure->changing();
    }
    // The parts that did not get into the fast memory, by their names: nothing if all of them are in it. The other
    // memory is much slower, and a picture with a part in it may not be ready in time.
    std::string outside() const
    {
        std::string list;
        parts([&](const char* name, const void* part) { note_outside(list, name, part); });
        return list;
    }
    // All that should lie in the fast memory, each with its name.
    template <typename Each>
    void parts(Each&& each) const
    {
        each("screen", this);
        each("iris", _iris.get());
        _raster.parts(each);
        each("figure", _figure.get());
        each("lids", _lids.get());
        each("halo", _halo.get());
        each("tears", _tears.get());
    }
    // For the measurement: where the time went since the last call. Not while a half is at work.
    PartTimes takeTimes()
    {
        PartTimes times = _raster.takeTimes();
        times += _times[0];
        times += _times[1];
        _times = {};
        return times;
    }
    const EyeFigure& figure() const  // For the tests.
    {
        return *_figure;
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

private:
    int _index;
    // The most used first, in case the fast memory runs out.
    const Fast<Iris> _iris = make_fast<Iris>();
    EyeRaster _raster;
    const Fast<EyeFigure> _figure = make_fast<EyeFigure>();
    Turntable _wheel;
    bool _started = false;
    bool _leaving = false;
    bool _fast    = false;
    float _light  = 0.0f;
    float _pull   = 0.0f;  // Of a fast change: the part by which the shapes draw together,
    float _flare  = 0.0f;  // and by which the iris lights up.
    float _breath = 0.0f;  // 0..1, once around for each breath.
    float _shaken = 0.0f;
    Life _life;
    bool _lidded = false;  // The lids stand before the iris.
    const Fast<Lids> _lids = make_fast<Lids>();
    const Fast<Halo> _halo = make_fast<Halo>();
    const Fast<Tears> _tears = make_fast<Tears>();
    Inversion _inversion;

    std::array<PartTimes, Halves> _times{};

    void show(int direction);
};

// The screen is the largest piece that the app asks of the fast memory, and that memory has no large gaps: so every
// big table is a part of its own (make_fast), and the screen itself must stay small. 16384 bytes is where it went
// wrong once: from that size on, the watch gives the other memory first to whoever does not ask for the fast one.
static_assert(sizeof(EyeScreen) < 16384, "make a table of the screen a part of its own");

}  // namespace eyes
