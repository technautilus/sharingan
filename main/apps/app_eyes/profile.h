/*
 * SPDX-FileCopyrightText: 2026 Tech Nautilus
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Only with -DSTOPWATCH_EYES_PROFILE=ON: presses the keys by itself and prints the times of every change. The long tests
// in soak.h measure in the same way.
#ifdef STOPWATCH_EYES_PROFILE
#include "view/part_times.h"
#include <esp_timer.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>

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
    // A strip was sent between these times.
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
        uint32_t slot    = 0;  // and this long before the frame, for its refresh.
        int32_t left     = 0;  // The first strip was ready so long before the end of its refresh,
        int32_t behind   = 0;  // and so far the strips fell behind the reading line after it.
    };

    struct Frame {
        uint32_t prepare = 0, draw = 0, worst = 0, total = 0, gap = 0, line = 0;
        Shown shown;
        float low = 0, high = 0, speed = 0;
        int copies = 0;
        bool torn  = false;
    };

protected:
    uint32_t _before = 0;  // When the last picture was sent, 0 if the time since then does not count.

    Frame close(const Shown& shown)
    {
        const uint32_t now = uint32_t(esp_timer_get_time());
        _frame.total       = now - _begin;
        _frame.gap         = _before ? now - _before : 0;
        _frame.low         = _low;
        _frame.high        = _high;
        _frame.torn        = std::ceil(_low) != std::ceil(_high);
        _frame.speed       = shown.speed;
        _frame.copies      = shown.copies;
        _frame.shown       = shown;
        _before            = now;
        return _frame;
    }

private:
    uint32_t _zero = 0, _begin = 0;
    float _low = 0, _high = 0;
    Frame _frame;
};

class Profile : public Meter {
public:
    // A finger that turns the eye fast and lets it run out: before the keys, and after them as fast as it goes, again
    // and again, with a key each time and with the name, which a tap turns on.
    bool finger(uint32_t now, int& x, int& y)
    {
        if (_first == 0) _first = _last = now;
        if (_flick == 0 && now - _first > 1500) _flick = 1, _flick_time = now;
        if (_flick == 2 && _presses >= AllPresses && now - _last > 1500) {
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
        if (_flick == 3 && since < TapTime) {
            x = y = 233;
            return since < 60;
        }
        const float angle = _flick == 3 ? (since - TapTime) * 0.060f : since * 0.028f;
        x                 = 233 + int(200.0f * std::cos(angle));
        y                 = 233 + int(200.0f * std::sin(angle));
        return (_flick == 3 ? (since - TapTime) % FlickTime : since) < 130;
    }

    // Presses the keys: through all eyes and back again, with time for each change, and then quickly.
    int step(uint32_t now)
    {
        if (_flick == 3 && _flick_time != 0 && now - _flick_time >= TapTime + _flick_presses * FlickTime + 200u) {
            ++_flick_presses;
            return 1;
        }
        if (_flick != 2) return 0;
        const bool quick = _presses >= 2 * Eyes;
        // Printing takes long: it has to be while the eye rests.
        if (!_reported && now - _last > 850u) {
            report();
            _reported = true;
            return 0;
        }
        if (now - _last < (quick && _presses > 2 * Eyes ? 130u : 1250u) || _presses >= AllPresses) return 0;
        _last     = now;
        _reported = false;
        ++_presses;
        return _presses > Eyes && _presses <= 2 * Eyes ? -1 : 1;
    }
    void done(uint32_t now, uint32_t stack)
    {
        if (_flick != 4 || _ended || now - _last < 100) return;
        std::printf("STACK of the other core: %lu bytes left\n", stack);
        total();
        _ended = true;
    }

    void finish(const Shown& shown)
    {
        const Frame frame = close(shown);
        if (flicking()) {
            add(frame);
        } else if (_count < int(_frames.size())) {
            _frames[_count++] = frame;
        }
    }

private:
    static constexpr int Eyes       = 27;
    static constexpr int AllPresses = 2 * Eyes + 16;
    static constexpr uint32_t TapTime = 600, FlickTime = 1300;  // Milliseconds.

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
    int _flick           = 0;  // 1 and 3 while the eye runs.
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
        const int at        = int(std::fabs(frame.speed) / 4.0f);
        Band& band          = _bands[at < 7 ? at : 7];
        const uint32_t work = frame.prepare + frame.draw;
        const bool late     = frame.gap > period * (frame.shown.rhythm + 0.3f);
        ++band.frames;
        band.late += late;
        band.torn += frame.torn;
        band.slow += frame.shown.rhythm > 1;
        band.work += work;
        if (work > band.most) band.most = work;
        if ((late || frame.torn) && _odds < int(_odd.size())) _odd[_odds++] = frame;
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

    int _all = 0, _all_torn = 0, _all_late = 0;
    uint64_t _sum_work = 0, _sum_gap = 0;
    uint32_t _max_work = 0, _max_gap = 0;

    static void print(const char* what, int i, const Frame& f)
    {
        const Shown& s = f.shown;
        std::printf("%s %2d prep=%lu draw=%lu strip=%lu total=%lu gap=%lu lag=%.2f..%.2f %s v=%.1f n=%d "
                    "step=%d/%d here=%lu there=%lu partner=%lu dma=%lu line=%lu slot=%lu",
                    what, i, f.prepare, f.draw, f.worst, f.total, f.gap, f.low, f.high, f.torn ? "TORN" : "", f.speed,
                    f.copies, s.steps, s.rhythm, s.here, s.there, s.partner, s.dma, f.line, s.slot);
        const PartTimes& p = s.parts;
        std::printf(" figure=%lu iris=%lu table=%lu blur=%lu outlines=%lu sort=%lu fill=%lu lookup=%lu dim=%lu "
                    "edges=%lu lay=%lu\n",
                    p.figure, p.iris, p.table, p.blur, p.outlines, p.sort, p.fill, p.lookup, p.dim, p.edges, p.lay);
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
