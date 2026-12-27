/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Only with -DSTOPWATCH_EYES_PROFILE=ON: presses the keys by itself and prints the times of every change, and then of
// the power of the eye and of a fight. The long tests in soak.h measure in the same way.
#ifdef STOPWATCH_EYES_PROFILE
#include "view/eye_screen.h"
#include "view/part_times.h"
#include <esp_timer.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <iterator>
#include <string_view>

namespace eyes {

/**
 * @brief Measures one picture after the other.
 */
class Meter {
public:
    static constexpr int Strips = 30;

    // The panel: microseconds for a refresh and for a line, and when it read line 0 before the last signal.
    float period = 16821.65f, line = 34.9f;

    void frame(uint32_t zero)  // The panel read line 0 at this time.
    {
        _zero  = zero;
        _frame = {};
        _begin = uint32_t(esp_timer_get_time());
        _low = 1e9f, _high = -1e9f;
    }
    void prepared()
    {
        _frame.prepare = uint32_t(esp_timer_get_time()) - _begin;
    }
    void drawn(uint32_t us)
    {
        _frame.draw += us;
        if (us > _frame.worst) _frame.worst = us;
    }
    // A strip was ready this long before the reading line had passed it.
    void waited(uint32_t us)
    {
        _frame.line += us;
    }
    // A strip that changes the picture was sent between these times.
    void sent(int top, int rows, uint32_t from, uint32_t to)
    {
        // The refresh that first shows what was written.
        const float a = (float(int32_t(from - _zero)) - top * line) / period;
        const float b = (float(int32_t(to - _zero)) - (top + rows - 1) * line) / period;
        _low          = std::fmin(_low, std::fmin(a, b));
        _high         = std::fmax(_high, std::fmax(a, b));
    }
    // What only the app knows about a frame. Times are in microseconds.
    struct Shown {
        PartTimes parts;       // Of both cores together.
        float speed      = 0;
        int copies       = 0;  // Outlines for each shape, 0 with the table of the fast spin.
        int steps        = 0;  // Refreshes that the movement went on,
        int rhythm       = 0;  // and those that a picture has now.
        uint32_t here    = 0;  // Work of the core of the app in the halves that both cores share,
        uint32_t there   = 0;  // and of the other core.
        uint32_t partner = 0;  // Then the app waited this long for the other core,
        uint32_t dma     = 0;  // this long until a strip was sent,
        int strips       = 0;  // of so many that were sent: the others are night, and the panel shows it already.
        uint32_t slot    = 0;  // And it waited this long before the frame, for its refresh,
        uint32_t start   = 0;  // which began at this time.
        int32_t left     = 0;  // The first strip was ready so long before the end of its refresh,
        int32_t behind   = 0;  // and so far the strips fell behind the reading line after it.
    };

    struct Frame {
        uint32_t prepare = 0, draw = 0, worst = 0, total = 0, line = 0;
        // From the refresh of the last picture to its own, which tells a late picture: a picture ends with the last
        // strip that it sends, early or late in its refresh. And the time between the two pictures without the wait
        // for the refresh: the keys, the finger and whatever else the watch does.
        uint32_t gap = 0, between = 0;
        Shown shown;
        float low = 0, high = 0, speed = 0;
        int copies = 0;
        bool torn  = false;
    };

protected:
    uint32_t _before = 0;  // When the refresh of the last picture began, 0 if the time since then does not count.

    Frame close(const Shown& shown)
    {
        const uint32_t now  = uint32_t(esp_timer_get_time());
        const uint32_t idle = _begin - _ended;
        _frame.total        = now - _begin;
        _frame.gap          = _before ? shown.start - _before : 0;
        _frame.between      = _before && idle > shown.slot ? idle - shown.slot : 0;
        // A picture without a strip that changes it leaves the panel as it is.
        const bool changed  = _low <= _high;
        _frame.low          = changed ? _low : 0.0f;
        _frame.high         = changed ? _high : 0.0f;
        _frame.torn         = changed && std::ceil(_low) != std::ceil(_high);
        _frame.speed        = shown.speed;
        _frame.copies       = shown.copies;
        _frame.shown        = shown;
        _before             = shown.start;
        _ended              = now;
        return _frame;
    }

private:
    uint32_t _zero = 0, _begin = 0;
    uint32_t _ended = 0;  // The last picture.
    float _low = 0, _high = 0;
    Frame _frame;
};

class Profile : public Meter {
public:
    // A finger that turns the eye fast and lets it run out: before the keys, and after them as fast as it goes, again
    // and again, with a key each time.
    bool finger(uint32_t now, int& x, int& y)
    {
        if (_first == 0) _first = _last = now;
        if (_flick == 0 && now - _first > 1500) _flick = 1, _flick_time = now;
        if (_flick == 2 && _presses >= allPresses() && now - _last > 1500) {
            _flick      = 3;
            _flick_time = 0;
            return false;
        }
        if (_flick == 3 && _flick_time == 0) _flick_time = now;
        if (!flicking()) return false;
        const uint32_t since = now - _flick_time;
        if (since > 7600) {
            run();
            ++_flick;
            _last = now;
            return false;
        }
        const float angle = since * (_flick == 3 ? 0.060f : 0.028f);
        x                 = 233 + int(200.0f * std::cos(angle));
        y                 = 233 + int(200.0f * std::sin(angle));
        return (_flick == 3 ? since % FlickTime : since) < 130;
    }

    // Presses the keys: through all eyes and back again, with time for each change, and then quickly.
    int step(uint32_t now)
    {
        if (_flick == 3 && _flick_time != 0 && now - _flick_time >= _flick_presses * FlickTime + 200u) {
            ++_flick_presses;
            return 1;
        }
        if (_flick != 2) return 0;
        const int eyes   = eyeCount();
        const bool quick = _presses >= 2 * eyes;
        // Printing takes long: it has to be while the eye rests.
        if (!_reported && now - _last > 850u) {
            report();
            _reported = true;
            return 0;
        }
        if (now - _last < (quick && _presses > 2 * eyes ? 130u : 1250u) || _presses >= allPresses()) return 0;
        _last     = now;
        _reported = false;
        ++_presses;
        return _presses > eyes && _presses <= 2 * eyes ? -1 : 1;
    }
    // After the last run: the power. Scene by scene the keys go to an eye, it rests, and then it is asked for one
    // effect alone, or the watch seems to be shaken: a fight, and the glare after it. Before the picture is made.
    void power(uint32_t now, EyeScreen& screen)
    {
        if (_flick != 4) return;
        if (!feel::Alive || _scene == int(std::size(Scenes))) {
            ++_flick;
            _last = now;
            return;
        }
        const Scene& scene = Scenes[_scene];
        // An effect that the list of this build does not have (EYES_EFFECTS) has no scene in it.
        if (scene.effect != nullptr && screen.life().effects().named(scene.effect) == Effects::None) {
            ++_scene;
            return;
        }
        const int eyes     = int(designs().size());
        const int ahead    = ((eye_named(scene.eye) - screen.current()) % eyes + eyes) % eyes;
        const Life& life   = screen.life();
        _shown             = life.casting() || life.pose().glow > 0.0f;
        if (_running) {
            const uint32_t since = now - _scene_time;
            if (scene.effect == nullptr && since < FightTime) screen.shake(FightShake);
            if (since < (scene.effect != nullptr ? CastTime : FightTime + GlareTime)) return;
            tell(scene);
            _running = false;
            _last    = now;
            ++_scene;
        } else if (ahead != 0) {
            // The short way round, a key at a time.
            if (now - _last < KeyTime) return;
            screen.step(ahead <= eyes / 2 ? 1 : -1);
            _last = now;
        } else if (now - _last >= RestTime && screen.still()) {
            // The eye does not take every wish: it may be busy with itself. Then it is asked again.
            const int8_t effect = scene.effect != nullptr ? life.effects().named(scene.effect) : Effects::None;
            if (scene.effect != nullptr && !screen.cast(effect)) return;
            // The picture before this one was one of the rest: so the first one of the scene counts too, the one in
            // which the lids may come for the first time.
            _running    = true;
            _scene_time = now;
            _scenes     = {};
            _sums       = {};
            _heaviest   = {};
        }
    }
    void done(uint32_t now, uint32_t stack)
    {
        if (_flick != 5 || _ended || now - _last < 100) return;
        std::printf("STACK of the other core: %lu bytes left\n", stack);
        total();
        _ended = true;
    }

    void finish(const Shown& shown)
    {
        const Frame frame = close(shown);
        if (flicking()) {
            add(frame);
        } else if (_flick == 4) {
            if (!_running) return;
            count(_scenes[0], frame);
            _sums[0].add(frame);
            if (frame.prepare + frame.draw > _heaviest.prepare + _heaviest.draw) _heaviest = frame;
            if (_shown) {
                count(_scenes[1], frame, false);
                _sums[1].add(frame);
            }
        } else if (_count < int(_frames.size())) {
            _frames[_count++] = frame;
        }
    }

private:
    // As many as the table holds: nobody counts them by hand.
    static int eyeCount()
    {
        return int(designs().size());
    }
    // Through all eyes and back, and sixteen quick presses after that.
    static int allPresses()
    {
        return 2 * eyeCount() + 16;
    }
    static constexpr uint32_t FlickTime = 1300;  // Milliseconds from one flick of the finger to the next.

    std::array<Frame, 64> _frames;
    int _count      = 0;
    int _presses    = 0;
    uint32_t _first = 0, _last = 0;
    bool _ended    = false;
    bool _reported = false;

    // A free run, by its speed.
    struct Band {
        int frames = 0, late = 0, torn = 0, slow = 0;
        uint32_t work = 0, most = 0;
    };
    int _flick           = 0;  // 1 and 3 while the eye runs, 4 for the power.
    uint32_t _flick_time = 0;
    int _flick_presses   = 0;
    std::array<Band, 8> _bands{};
    std::array<Frame, 24> _odd{};  // The first unusual pictures.
    int _odds = 0;

    bool flicking() const
    {
        return _flick == 1 || _flick == 3;
    }
    void add(const Frame& frame)
    {
        const int at = int(std::fabs(frame.speed) / 4.0f);
        count(_bands[at < 7 ? at : 7], frame);
    }
    // An unusual picture is kept to be printed, unless it has been counted before.
    void count(Band& band, const Frame& frame, bool keep = true)
    {
        const uint32_t work = frame.prepare + frame.draw;
        const bool late     = frame.gap > period * (frame.shown.rhythm + 0.3f);
        ++band.frames;
        band.late += late;
        band.torn += frame.torn;
        band.slow += frame.shown.rhythm > 1;
        band.work += work;
        if (work > band.most) band.most = work;
        if (keep && (late || frame.torn) && _odds < int(_odd.size())) _odd[_odds++] = frame;
    }
    void run()
    {
        for (int i = 0; i < int(_bands.size()); ++i) {
            const Band& b = _bands[i];
            if (b.frames == 0) continue;
            std::printf("RUN %d speed %d.. frames=%d late=%d torn=%d slow=%d work avg=%.1f max=%.1f ms\n", _flick, i * 4,
                        b.frames, b.late, b.torn, b.slow, b.work / 1000.0 / b.frames, b.most / 1000.0);
        }
        for (int i = 0; i < _odds; ++i) print("ODD", i, _odd[i]);
        _bands  = {};
        _odds   = 0;
        _before = 0;
    }

    // The power. An eye that is heavy to draw, and one of the last eyes: each with what it can show, and with a fight.
    struct Scene {
        const char* eye;     // Its name in the designs.
        const char* effect;  // The name of the effect, or nullptr for a fight.
    };
    static constexpr Scene Scenes[] = {
            {"佐助 · 永恒", "turn"},  {"佐助 · 永恒", "afterimage"}, {"佐助 · 永恒", "glow"},   {"佐助 · 永恒", "negative"},
            {"佐助 · 永恒", "blood"}, {"佐助 · 永恒", "heartbeat"},  {"佐助 · 永恒", "clench"}, {"佐助 · 永恒", nullptr},
            {"长门 · 斑", "ring_push"}, {"长门 · 斑", "glow"},       {"长门 · 斑", "negative"}, {"长门 · 斑", "heartbeat"},
            {"长门 · 斑", nullptr},
    };
    static constexpr uint32_t KeyTime   = 130;    // Milliseconds from one key to the next on the way to an eye,
    static constexpr uint32_t RestTime  = 1500;   // and of rest before the eye is asked.
    static constexpr uint32_t CastTime  = 9000;   // A scene with an effect lasts so long: the stare and all of the effect.
    static constexpr uint32_t FightTime = 4000;   // The watch is shaken for so long,
    static constexpr uint32_t GlareTime = 6000;   // and the eye is watched for so long after it.
    static constexpr float FightShake   = 0.8f;   // How hard, 0..1.

    int _scene           = 0;
    bool _running        = false;  // The scene is measured.
    bool _shown          = false;  // The eye uses its power now, or glows.
    uint32_t _scene_time = 0;
    std::array<Band, 2> _scenes{};  // All pictures of the scene, and those with the power or a glow in them.
    // Where their time went, in microseconds: before the first strip, in the strips, in sending them, in waiting for
    // the reading line of the panel, between this picture and the one before it, and in waiting for the other core.
    // And how many of their strips were sent.
    struct Sums {
        uint32_t frames = 0, prepare = 0, draw = 0, send = 0, line = 0, between = 0, partner = 0, strips = 0;
        PartTimes parts;
        void add(const Frame& frame)
        {
            ++frames;
            strips += uint32_t(frame.shown.strips);
            prepare += frame.prepare, draw += frame.draw, send += frame.shown.dma, line += frame.line;
            between += frame.between;
            partner += frame.shown.partner;
            parts += frame.shown.parts;
        }
    };
    std::array<Sums, 2> _sums{};
    Frame _heaviest{};  // The picture of the scene with the most work: what is added to a picture must fit beside it.

    static int eye_named(std::string_view name)
    {
        const auto all = designs();
        for (int i = 0; i < int(all.size()); ++i)
            if (name == all[i].name) return i;
        return 0;
    }
    void tell(const Scene& scene)
    {
        const Band &all = _scenes[0], &lit = _scenes[1];
        std::printf("POWER %s %s: frames=%d late=%d torn=%d slow=%d work avg=%.1f max=%.1f ms; "
                    "with the power or a glow: frames=%d work avg=%.1f max=%.1f ms\n",
                    scene.eye, scene.effect != nullptr ? scene.effect : "fight", all.frames, all.late, all.torn, all.slow,
                    all.work / 1000.0 / std::max(all.frames, 1), all.most / 1000.0, lit.frames,
                    lit.work / 1000.0 / std::max(lit.frames, 1), lit.most / 1000.0);
        const char* const which[2] = {"of all pictures", "with the power or a glow"};
        for (int i = 0; i < 2; ++i) {
            const Sums& s = _sums[i];
            if (s.frames == 0) continue;
            const double each = 0.001 / s.frames;  // To milliseconds for a picture.
            const PartTimes& p = s.parts;
            std::printf("PARTS %s, ms for one: strips=%.1f prep=%.2f draw=%.2f send=%.2f line=%.2f between=%.2f partner=%.2f; "
                        "of both cores: figure=%.2f pose=%.2f iris=%.2f outlines=%.2f sort=%.2f fill=%.2f edges=%.2f lay=%.2f "
                        "lids=%.2f halo=%.2f blood=%.2f negative=%.2f table=%.2f blur=%.2f lookup=%.2f dim=%.2f\n",
                        which[i], double(s.strips) / s.frames, s.prepare * each, s.draw * each, s.send * each, s.line * each, s.between * each,
                        s.partner * each, p.figure * each, p.pose * each, p.iris * each, p.outlines * each, p.sort * each, p.fill * each,
                        p.edges * each, p.lay * each, p.lids * each, p.halo * each, p.blood * each, p.negative * each,
                        p.table * each, p.blur * each, p.lookup * each, p.dim * each);
        }
        print("MOST", 0, _heaviest);
        for (int i = 0; i < _odds; ++i) print("ODD", i, _odd[i]);
        _odds   = 0;
        _before = 0;
    }

    int _all = 0, _all_torn = 0, _all_late = 0;
    uint64_t _sum_work = 0, _sum_gap = 0;
    uint32_t _max_work = 0, _max_gap = 0;

    static void print(const char* what, int i, const Frame& f)
    {
        const Shown& s = f.shown;
        std::printf("%s %2d prep=%lu draw=%lu strip=%lu total=%lu gap=%lu lag=%.2f..%.2f %s v=%.1f n=%d "
                    "step=%d/%d here=%lu there=%lu partner=%lu dma=%lu sent=%d line=%lu slot=%lu between=%lu",
                    what, i, f.prepare, f.draw, f.worst, f.total, f.gap, f.low, f.high, f.torn ? "TORN" : "", f.speed,
                    f.copies, s.steps, s.rhythm, s.here, s.there, s.partner, s.dma, s.strips, f.line, s.slot, f.between);
        const PartTimes& p = s.parts;
        std::printf(" figure=%lu pose=%lu iris=%lu table=%lu blur=%lu outlines=%lu sort=%lu fill=%lu lookup=%lu dim=%lu "
                    "edges=%lu lay=%lu lids=%lu halo=%lu blood=%lu negative=%lu\n",
                    p.figure, p.pose, p.iris, p.table, p.blur, p.outlines, p.sort, p.fill, p.lookup, p.dim, p.edges, p.lay,
                    p.lids, p.halo, p.blood, p.negative);
    }

    void report()
    {
        int torn = 0, late = 0;
        uint32_t most = 0;
        for (int i = 1; i < _count; ++i) {
            const Frame& f      = _frames[i];
            const uint32_t work = f.prepare + f.draw;
            torn += f.torn;
            late += f.gap > period * 1.3f;
            most = work > most ? work : most;
            _sum_work += work, _sum_gap += f.gap;
            _max_work = work > _max_work ? work : _max_work;
            _max_gap  = f.gap > _max_gap ? f.gap : _max_gap;
        }
        std::printf("PRESS %d frames=%d torn=%d late=%d work max=%.1f ms\n", _presses, _count, torn, late,
                    most / 1000.0);
        // Every late or torn picture, with those around it.
        for (int i = 1, next = 0; i < _count; ++i) {
            if (!_frames[i].torn && _frames[i].gap <= period * 1.3f) continue;
            for (next = std::max(next, i - 3); next < std::min(i + 4, _count); ++next) print("F", next, _frames[next]);
        }
        _all += _count - 1, _all_torn += torn, _all_late += late;
        _count  = 0;
        _before = 0;
    }
    void total()
    {
        std::printf("ALL frames=%d torn=%d late=%d work avg=%.1f max=%.1f ms, gap avg=%.1f max=%.1f ms\n", _all,
                    _all_torn, _all_late, _sum_work / 1000.0 / _all, _max_work / 1000.0, _sum_gap / 1000.0 / _all,
                    _max_gap / 1000.0);
    }
};

}  // namespace eyes
#endif
