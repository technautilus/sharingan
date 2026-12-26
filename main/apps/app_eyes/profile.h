/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Presses the keys by itself and prints the times of every change. Only with -DSTOPWATCH_EYES_PROFILE=ON.
#ifdef STOPWATCH_EYES_PROFILE
#include "view/part_times.h"
#include <esp_timer.h>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>

namespace eyes {

class Profile {
public:
    static constexpr int Strips = 30;

    // The panel: microseconds for a refresh and for a line, and when it read line 0 before the last signal.
    float period = 16821.65f, line = 34.9f;

    int step(uint32_t now)  // Presses the keys: every 1.5 s, at the end quickly.
    {
        if (_first == 0) _first = _last = now;
        const bool quick = _presses >= 30;
        if (now - _last < (quick ? 130u : 1500u) || _presses >= 46) return 0;
        _last = now;
        if (!quick || _presses == 30) report();
        ++_presses;
        return 1;
    }
    bool done(uint32_t now)
    {
        if (_presses < 46 || now - _last < 1500 || _ended) return false;
        report();
        total();
        return _ended = true;
    }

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
    };
    void finish(const Shown& shown)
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
        if (_count < int(_frames.size())) _frames[_count++] = _frame;
    }

private:
    struct Frame {
        uint32_t prepare = 0, draw = 0, worst = 0, total = 0, gap = 0, line = 0;
        Shown shown;
        float low = 0, high = 0, speed = 0;
        int copies = 0;
        bool torn  = false;
    };
    std::array<Frame, 64> _frames;
    int _count      = 0;
    int _presses    = 0;
    uint32_t _first = 0, _last = 0, _zero = 0, _begin = 0, _before = 0;
    float _low = 0, _high = 0;
    bool _ended = false;
    Frame _frame;

    int _all = 0, _all_torn = 0, _all_late = 0;
    uint64_t _sum_work = 0, _sum_gap = 0;
    uint32_t _max_work = 0, _max_gap = 0;

    void report()
    {
        int torn = 0, late = 0;
        for (int i = 1; i < _count; ++i) {
            const Frame& f      = _frames[i];
            const uint32_t work = f.prepare + f.draw;
            torn += f.torn;
            late += f.gap > period * 1.3f;
            _sum_work += work, _sum_gap += f.gap;
            _max_work = work > _max_work ? work : _max_work;
            _max_gap  = f.gap > _max_gap ? f.gap : _max_gap;
        }
        std::printf("EYE %d frames=%d torn=%d late=%d\n", _presses, _count, torn, late);
        if (_presses == 4 || _presses == 7 || _presses == 13 || _presses == 19 || _presses == 27 || _presses == 46) {
            for (int i = 0; i < _count; ++i) {
                const Frame& f = _frames[i];
                const Shown& s = f.shown;
                std::printf("F %2d prep=%lu draw=%lu strip=%lu total=%lu gap=%lu lag=%.2f..%.2f %s v=%.1f n=%d "
                            "step=%d/%d here=%lu there=%lu partner=%lu dma=%lu line=%lu slot=%lu",
                            i, f.prepare, f.draw, f.worst, f.total, f.gap, f.low, f.high, f.torn ? "TORN" : "", f.speed,
                            f.copies, s.steps, s.rhythm, s.here, s.there, s.partner, s.dma, f.line, s.slot);
                const PartTimes& p = s.parts;
                std::printf(" figure=%lu iris=%lu table=%lu blur=%lu outlines=%lu sort=%lu fill=%lu lookup=%lu dim=%lu "
                            "edges=%lu lay=%lu\n",
                            p.figure, p.iris, p.table, p.blur, p.outlines, p.sort, p.fill, p.lookup, p.dim, p.edges,
                            p.lay);
            }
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
