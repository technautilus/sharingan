/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The long tests on the watch, without a hand: -DSTOPWATCH_EYES_SOAK=1 to 6. Each one takes up to five minutes, makes
// its keys and its finger itself, always in the same way, and prints what it has measured. The app gets them in place
// of the real ones, and does the same as always with them. With STOPWATCH_EYES_SOAK_ALL defined here, it also prints
// for each picture how late in its refresh it began, how far it fell behind the reading line, its work, and how it was
// drawn.
#ifdef STOPWATCH_EYES_SOAK
#include "profile.h"
#include "engine/view/eye_screen.h"
#include <esp_heap_caps.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <hal/hal.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>

namespace eyes {

class Soak : public Meter {
public:
    static constexpr int Run = STOPWATCH_EYES_SOAK;
    enum { Changes = 1, Turning = 2, Mixed = 3, Doors = 4, Rest = 5, Battery = 6 };

    // ------------------------------------------------ What the app gets
    // ------------------------------------------------

    void open(uint32_t now)
    {
        if (!_running) {
            _running = true;
            _start = _report = now;
            _status          = now;
            _late            = static_cast<Late*>(heap_caps_calloc(MostLate, sizeof(Late), MALLOC_CAP_SPIRAM));
            std::printf("SOAK run %d seed %lu\n", Run, (unsigned long)Seed);
        }
        _opened = now;
        _before = 0;
        if (Run == Doors) door();
    }
    // The largest gap in the fast memory: the parts of the picture need one of 44 KB and one of 40 KB.
    void memory(const char* when)
    {
        if (Run != Doors || _rounds > 3) return;
        std::printf("HEAP %s, round %d: largest %u\n", when, _rounds, unsigned(fast_memory_piece()));
    }
    // Once for each time that the app runs: decides what the keys and the finger do now.
    void begin(uint32_t now)
    {
        _now               = now;
        const uint32_t at = now - _start;
        if (_ended) return;
        switch (Run) {
            case Changes: changes(at); break;
            case Turning: turning(at); break;
            case Mixed: mixed(at); break;
            case Doors: doors(now - _opened); break;
            case Rest: rest(at); break;
            case Battery: battery(at); break;
        }
        // The reports of the touch panel since the last time.
        _count = 0;
        for (; now - _report >= ReportMs; _report += ReportMs) {
            auto& move = _moves[_count % _moves.size()];
            move       = {_report + ReportMs, -1, -1, false};
            const uint32_t since = move.time - _finger.from;
            if (int32_t(since) >= 0 && since < _finger.lasts && !(_finger.lost > 0.0f && chance(_finger.lost))) {
                const float t = since * 0.001f, a = _finger.angle + _finger.turn * t;
                move.x    = int16_t(std::clamp(_finger.x + _finger.radius * std::cos(a) + _finger.vx * t, 0.0f,
                    465.0f));
                move.y    = int16_t(std::clamp(_finger.y + _finger.radius * std::sin(a) + _finger.vy * t, 0.0f,
                    465.0f));
                move.down = true;
            }
            _last = move;
            ++_count;
        }
    }
    bool left() const
    {
        return _now < _keys[0];
    }
    bool right() const
    {
        return _now < _keys[1];
    }
    Hal::TouchPoint point() const
    {
        return _last.down ? Hal::TouchPoint{1, _last.x, _last.y} : Hal::TouchPoint{};
    }
    int moves(std::array<Hal::TouchMove, Hal::MaxTouchMoves>& moves) const
    {
        moves = _moves;
        return std::min(_count, int(_moves.size()));
    }
    // With power from the cable, but now and then an answer fails.
    bool power()
    {
        ++_asked;
        return Run != Battery && _asked % 20 != 7;
    }

    // --------------------------------------------- What it says about itself
    // --------------------------------------------

    void finish(const Shown& shown, const EyeScreen& screen, int brightness, uint32_t other_stack)
    {
        const Frame f       = close(shown);
        _drawn              = true;
        const uint32_t work = f.prepare + f.draw;
        const bool changing = screen.figure().changing();
        _other_stack        = std::min(_other_stack, other_stack);
        _brightness         = brightness;
        for (Sums* sums : {&_all, &_part}) {
            ++sums->pictures;
            sums->torn += f.torn;
            sums->slow += shown.rhythm > 1;
            sums->work += work;
            sums->most = std::max(sums->most, work);
            if (f.gap == 0) continue;
            sums->gap = std::max(sums->gap, f.gap);
            sums->late += f.gap > period * (shown.rhythm + 0.3f);
        }
#ifdef STOPWATCH_EYES_SOAK_ALL
        if (!_each) _each = static_cast<Each*>(heap_caps_calloc(MostEach, sizeof(Each), MALLOC_CAP_SPIRAM));
        if (_each && _eaches < MostEach) {
            _each[_eaches++] = {shown.left, uint16_t(std::clamp(shown.behind, int32_t(0), int32_t(65535))),
                uint16_t(work / 2),
                                uint8_t(shown.rhythm | f.torn << 7 | (shown.copies & 3) << 2 |
                                        screen.life().casting() << 4),
                                    uint8_t(screen.current() + 1)};
        }
#endif
        const bool late = f.gap > period * (shown.rhythm + 0.3f);
        if ((late || f.torn) && _late && _lates < MostLate) {
            _late[_lates++] = {_now - _start,   f.gap,          work, screen.figure().way(), f.speed,
                uint8_t(screen.current() + 1),
                               uint8_t(shown.rhythm), uint8_t(f.copies), changing, screen.life().casting(), f.torn};
        }
        _top = std::max(_top, std::fabs(f.speed));
        // The speed is that of the figure plus that of the hand, and each of the two has feel::TopSpeed as its
        // limit: the figure where a key takes over what the hand has done, and the hand in the wheel. A key while
        // the finger still turns adds them up. Beyond twice that limit something has run away.
        if (!std::isfinite(f.speed) || std::fabs(f.speed) > 2.0f * feel::TopSpeed) wrong("speed", f.speed);
        if (_still != 0 && _now >= _still) {
            _still = 0;
            ++_stops;
            if (f.speed != 0.0f) wrong("a finger does not stop it", f.speed);
        }
        if (_woke != 0 && changing) {
            std::printf("SOAK the key was answered after %lu ms, brightness %d\n", (unsigned long)(_now - _woke),
                brightness);
            _woke = 0;
        }
    }
    // After each time: the eye must be the one that the presses lead to.
    void end(int eye)
    {
        _eye = eye;
        // A dark screen gets no picture, and the dark is not a gap between two of them.
        if (!_drawn) _before = 0;
        _drawn = false;
        if (_ended) return;
        const uint32_t at = _now - _start;
        if (_check != 0 && _now >= _check) {
            _check = 0;
            ++_checks;
            const int eyes = int(designs().size());
            if (eye != ((_expected % eyes) + eyes) % eyes) wrong("eye", float(eye));
        }
        if (at >= Lasts[Run]) {
            _ended = true;
            status();
            for (int i = 0; i < _lates; ++i) {
                const Late& l = _late[i];
                std::printf("L t=%lu eye=%d %s way=%.2f v=%.1f power=%d n=%d rhythm=%d gap=%lu work=%lu%s\n",
                            (unsigned long)l.time, l.eye, l.changing ? "change" : "free", l.way, l.speed, l.power,
                                l.copies, l.rhythm,
                            (unsigned long)l.gap, (unsigned long)l.work, l.torn ? " TORN" : "");
                vTaskDelay(2);
            }
#ifdef STOPWATCH_EYES_SOAK_ALL
            for (int i = 0; i < _eaches; ++i) {
                const Each& e = _each[i];
                std::printf("E %ld %u %u %u %u\n", (long)e.left, e.behind, e.work * 2, e.rhythm, e.eye);
                if (i % 20 == 0) vTaskDelay(2);
            }
#endif
            print("ALL", _all);
            std::printf("END run %d: presses=%d taps=%d touches=%d stops=%d checks=%d rounds=%d wrong=%d top speed=%.1f\n", Run,
                        _presses, _taps, _touches, _stops, _checks, _rounds, _wrong, _top);
        } else if (_now - _status >= 10000 && Run != Doors) {
            status();
        }
    }
    // The launcher is on the screen: true when it is time to open the app again.
    bool closed(uint32_t now)
    {
        if (_left == 0) {
            _left = now;
            return false;
        }
        if (_ended || now - _left < 600) return false;
        _left = 0;
        ++_rounds;
        if (_rounds > 3) {
            // The first rounds may fill what is kept for good.
            const uint32_t internal = heap_caps_get_free_size(MALLOC_CAP_INTERNAL);
            const uint32_t outside  = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
            _low_internal = std::min(_low_internal, internal), _high_internal = std::max(_high_internal, internal);
            _low_outside = std::min(_low_outside, outside), _high_outside = std::max(_high_outside, outside);
        }
        if (_rounds % 10 == 1) {
            _now = now;
            status();
            std::printf("SOAK round %d in the launcher: internal %lu..%lu, PSRAM %lu..%lu since the third round\n",
                _rounds,
                        (unsigned long)_low_internal, (unsigned long)_high_internal, (unsigned long)_low_outside,
                        (unsigned long)_high_outside);
        }
        return true;
    }

private:
    static constexpr uint32_t Seed        = 20261226 + Run;
    static constexpr uint32_t ReportMs    = 9;
    static constexpr int MostLate         = 400;
    // How long each of them lasts, in milliseconds. 1 and 2 go through all eyes, and these times are made for the
    // 27 that the watch has: with more of them, such a script ends where it is when its time is up.
    static constexpr uint32_t Lasts[]     = {0, 285000, 285000, 290000, 285000, 290000, 275000};

    struct Finger {
        uint32_t from = 0, lasts = 0;  // Milliseconds.
        float x = 233, y = 233, radius = 0, angle = 0, turn = 0, vx = 0, vy = 0;  // A circle that may move on.
        float lost = 0;  // How likely the panel loses it in a report.
    };
    struct Sums {
        int pictures = 0, torn = 0, late = 0, slow = 0;
        uint64_t work = 0;
        uint32_t most = 0, gap = 0;
    };
    struct Late {
        uint32_t time, gap, work;
        float way, speed;
        uint8_t eye, rhythm, copies;
        bool changing, power, torn;  // Power: the eye was using it.
    };

#ifdef STOPWATCH_EYES_SOAK_ALL
    struct Each {
        int32_t left;
        uint16_t behind, work;
        uint8_t rhythm, eye;
    };
    static constexpr int MostEach = 18000;
    Each* _each = nullptr;
    int _eaches = 0;
#endif

    bool _running = false, _ended = false;
    bool _drawn = false;  // A picture in this round of the app.
    uint32_t _now = 0, _start = 0, _opened = 0, _status = 0, _report = 0;
    uint32_t _random = Seed;
    std::array<uint32_t, 2> _keys{};  // Down until then.
    Finger _finger;
    std::array<Hal::TouchMove, Hal::MaxTouchMoves> _moves{};
    Hal::TouchMove _last{};
    int _count = 0, _asked = 0;

    Sums _all, _part;
    Late* _late = nullptr;
    int _lates = 0, _eye = 0, _brightness = 0;
    int _presses = 0, _taps = 0, _touches = 0, _stops = 0, _checks = 0, _rounds = 0, _wrong = 0;
    int _expected   = 0;  // The eye by the presses.
    uint32_t _check = 0, _still = 0, _woke = 0, _left = 0;
    float _top            = 0.0f;
    uint32_t _other_stack = UINT32_MAX;
    uint32_t _low_internal = UINT32_MAX, _high_internal = 0, _low_outside = UINT32_MAX, _high_outside = 0;
    // Where a script is.
    uint32_t _next = 0, _next_touch = 0;
    int _step = 0, _phase = 0, _mode = 0;
    uint32_t _leave = 0;

    void wrong(const char* what, float value)
    {
        if (++_wrong <= 20) std::printf("WRONG at %lu: %s %.2f, eye %d\n", (unsigned long)(_now - _start), what,
            value, _eye + 1);
        _before = 0;
    }
    static void print(const char* what, const Sums& s)
    {
        std::printf("%s pictures=%d torn=%d late=%d slow=%d gap max=%.1f work avg=%.1f max=%.1f ms\n", what,
            s.pictures, s.torn,
                    s.late, s.slow, s.gap / 1000.0, s.work / 1000.0 / std::max(s.pictures, 1), s.most / 1000.0);
    }
    void status()
    {
        char what[40];
        std::snprintf(what, sizeof(what), "SOAK %3lu s eye=%d light=%d", (unsigned long)((_now - _start) / 1000),
            _eye + 1, _brightness);
        print(what, _part);
        std::printf("SOAK stack left: %lu here, %lu on the other core; free: internal %lu (least %lu), "
                    "PSRAM %lu (least %lu)\n",
                    (unsigned long)uxTaskGetStackHighWaterMark(nullptr), (unsigned long)_other_stack,
                    (unsigned long)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
                    (unsigned long)heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL),
                    (unsigned long)heap_caps_get_free_size(MALLOC_CAP_SPIRAM),
                    (unsigned long)heap_caps_get_minimum_free_size(MALLOC_CAP_SPIRAM));
        _part   = {};
        _status = _now;
        _before = 0;  // Printing is not part of the app.
    }

    // The same numbers in every run.
    uint32_t random()
    {
        _random ^= _random << 13, _random ^= _random >> 17, _random ^= _random << 5;
        return _random;
    }
    float between(float low, float high)
    {
        return low + (high - low) * float(random() >> 8) / float(1 << 24);
    }
    bool chance(float part)
    {
        return between(0.0f, 1.0f) < part;
    }

    void press(int direction, uint32_t hold = 60)
    {
        _keys[direction > 0] = _now + hold;
        _expected += direction;
        ++_presses;
    }
    void touch(const Finger& finger)
    {
        _finger      = finger;
        _finger.from = _now;
        ++_touches;
    }
    void tap()
    {
        touch({.lasts = 70, .x = 200, .y = 260});
        ++_taps;
    }

    // --------------------------------------------------- The scripts
    // ---------------------------------------------------

    // 1: every change both ways with time for each, then fast series, and to and fro. Then a tap asks the eye for
    // its power, the next key cuts that short, and all of it comes once more.
    void changes(uint32_t at)
    {
        struct Phase {
            int presses, direction;
            uint32_t each;
        };
        const int round      = int(designs().size());  // Once through all eyes.
        const Phase phases[] = {{round, 1, 1150}, {round, -1, 1150}, {2 * round, 1, 130}, {2 * round, -1, 130},
                                {40, 0, 260},     {round, 1, 420},   {round, -1, 420}};
        const int count      = int(std::size(phases));
        if (at < 1500 || at < _next || _phase >= 2 * count) return;
        if (_step == 0 && _phase == count && _taps == 0) {
            tap();
            _next = at + 700;
            return;
        }
        const Phase& phase = phases[_phase % count];
        // To and fro: two on and one back.
        press(phase.direction != 0 ? phase.direction : _step % 3 == 2 ? -1 : 1);
        _next = at + phase.each;
        if (++_step < phase.presses) return;
        _step = 0;
        ++_phase;
        _next  = at + 1600;
        _check = _now + 1500;
    }

    // 2: a wheel under a finger, ten seconds for each eye.
    void turning(uint32_t at)
    {
        if (at < 1500 || at < _next || _phase >= int(designs().size())) return;
        const float way = _phase % 2 ? -1.0f : 1.0f, radius = between(90, 215), angle = between(0, 6.28f);
        const auto wheel = [&](float speed, uint32_t lasts) {
            touch({.lasts = lasts, .radius = radius, .angle = angle, .turn = speed * way});
        };
        const auto hold = [&](uint32_t lasts) {
            wheel(0.0f, lasts);
            _still = _now + 200;
        };
        switch (_step++) {
            case 0: wheel(1.0f, 1300), _next = at + 1500; break;
            case 1: wheel(between(5, 10), 130), _next = at + 900; break;
            case 2: hold(280), _next = at + 400; break;
            case 3: wheel(-20.0f, 120), _next = at + 700; break;
            case 4: wheel(-35.0f, 100), _next = at + 1100; break;
            case 5: hold(280), _next = at + 400; break;
            case 6: wheel(70.0f, 90), _next = at + 500; break;
            case 7: wheel(70.0f, 90), _next = at + 1500; break;
            case 8: wheel(-15.0f, 130), _next = at + 600; break;
            case 9: hold(280), _next = at + 400; break;
            case 10:
                // A circle beside the middle.
                touch({.lasts = 1300, .x = 233 + 90 * way, .y = 270, .radius = 50, .angle = angle,
                    .turn = 12.0f * way});
                _next = at + 1500;
                break;
            default:
                press(1);
                _next  = at + 400;
                _check = _now + 100;
                _step  = 0;
                ++_phase;
        }
    }

    // 3: keys and a finger that know nothing of each other.
    void mixed(uint32_t at)
    {
        if (at < 1000) return;
        if (at >= Lasts[Run] - 5000) {  // Then it must come to rest.
            if (_check == 0 && _mode == 0) _mode = 1, _check = _now + 3500, _still = _now + 4900;
            // A hand that rests on the glass, longer than a tap: a tap would ask the eye for its power, and then
            // it may turn its pattern by itself.
            if (_mode == 1 && at >= Lasts[Run] - 4000) _mode = 2, touch({.lasts = 600, .x = 300, .y = 300});
            return;
        }
        if (at >= _next) {
            const int side = random() & 1;
            const uint32_t hold = uint32_t(between(35, 220));
            // The same key can only go down when it has been up, and both together for long would leave the app.
            if (_now >= _keys[side] + 40) press(side ? 1 : -1, hold);
            _next = at + uint32_t(chance(0.3f) ? between(40, 200) : between(200, 1600));
        }
        if (at >= _next_touch && _now - _finger.from >= _finger.lasts) {
            Finger finger;
            finger.lost = chance(0.4f) ? 0.05f : 0.0f;
            switch (random() % 6) {
                case 0:  // A tap.
                    finger.lasts = uint32_t(between(10, 200));
                    finger.x = between(120, 350), finger.y = between(120, 350);
                    ++_taps;
                    break;
                case 1:  // At the edge, or beyond the round glass.
                    finger.lasts = uint32_t(between(20, 900));
                    finger.x = chance(0.5f) ? between(0, 30) : between(435, 465), finger.y = between(0, 465);
                    finger.vx = between(-600, 600), finger.vy = between(-600, 600);
                    break;
                case 2:  // Round the middle.
                    finger.lasts  = uint32_t(between(60, 1200));
                    finger.radius = between(30, 230), finger.angle = between(0, 6.28f), finger.turn = between(-60, 60);
                    break;
                case 3:  // Round somewhere else.
                    finger.lasts = uint32_t(between(200, 1500));
                    finger.x = between(100, 366), finger.y = between(100, 366);
                    finger.radius = between(10, 90), finger.turn = between(-20, 20);
                    break;
                case 4:  // Straight on.
                    finger.lasts = uint32_t(between(40, 500));
                    finger.x = between(60, 400), finger.y = between(60, 400);
                    finger.vx = between(-2500, 2500), finger.vy = between(-2500, 2500);
                    break;
                default:  // It rests.
                    finger.lasts = uint32_t(between(300, 900));
                    finger.x = between(60, 400), finger.y = between(60, 400);
            }
            touch(finger);
            _next_touch = at + finger.lasts + uint32_t(chance(0.3f) ? between(5, 80) : between(80, 1500));
        }
    }

    // 4: the app is opened again and again, and left in every state.
    void door()
    {
        _keys   = {};
        _finger = {};
        _step   = 0;
        _mode   = _rounds % 5;
        _leave  = uint32_t(between(150, 900));
    }
    void doors(uint32_t at)
    {
        // Both keys together, until the app is closed: 500 ms.
        if (at >= _leave) _keys = {_now + 100, _now + 100};
        const auto once = [&](int step, uint32_t time) { return _step == step && at >= time && ++_step; };
        switch (_mode) {
            case 0: break;  // Only the change that the two keys make themselves.
            case 1:         // In the middle of a change that a press has begun just before.
                if (once(0, _leave - 100)) _keys[_rounds / 5 % 2] = _now + 60;
                break;
            case 2:  // In a fast spin.
                if (once(0, _leave + 250)) touch({.lasts = 120, .radius = 180, .turn = _rounds & 1 ? 50.0f : -50.0f});
                break;
            case 3:  // With a tap that has just lifted.
                if (once(0, _leave + 400)) tap(), _finger.lasts = 75;
                break;
            default:  // Asked for its power as it opens, and with a finger on the glass.
                if (once(0, 30)) tap();
                if (once(1, _leave + 200)) touch({.lasts = 2000, .radius = 150, .turn = 3.0f});
        }
    }

    // 5: nothing for almost five minutes, with the eye that is the most work at rest. Then a key.
    void rest(uint32_t at)
    {
        if (_step < 18 && at >= 500 + _step * 100u) {
            press(1);
            ++_step;
        }
        if (_step == 18 && at >= 286000) {
            press(1);
            ++_step;
            _woke = _now;
        }
        if (_step == 19 && at >= 288000) {
            touch({.lasts = 120, .radius = 180, .turn = 15.0f});
            ++_step;
            _check = _now + 500;
        }
    }

    // 6: without power it gets dark after two minutes. The first press or touch only wakes it, the next one counts.
    // The light is out 123 seconds after the last key, the three of its way down included: at 124 s here, and at
    // 250.5 s after the key at 127.5 s. Each waking comes two seconds or more after that: on the way down a key still
    // counts, and the script is not to stand on that edge.
    void battery(uint32_t at)
    {
        const auto once = [&](int step, uint32_t time) { return _step == step && at >= time && ++_step; };
        if (once(0, 1000)) press(1);
        if (once(1, 126000)) press(1), --_expected;
        if (once(2, 127000)) _check = _now;
        if (once(3, 127500)) press(1), _woke = _now;
        if (once(4, 129000)) _check = _now;
        if (once(5, 253000)) tap();
        if (once(6, 254500)) press(1), _woke = _now;
        if (once(7, 256000)) _check = _now;
    }
};

}  // namespace eyes
#endif
