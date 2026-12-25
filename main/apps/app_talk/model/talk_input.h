/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <array>
#include <cstdint>

namespace model {

enum class TalkEvent : uint8_t {
    None,
    Press,    // Something went down. It is not known yet whether it will be a tap or a hold.
    Tap,      // It was released soon.
    HoldEnd,  // It was released after a long press.
    Cancel,   // The second button went down: forget the press.
    Leave,    // Both buttons were held.
};

/**
 * @brief Turns the two buttons and the touch screen into one stream of events; all three work the same.
 *
 * After every press, and at the start, everything must be released before the next press counts. A finger that is
 * still down from the launcher therefore starts nothing.
 */
class TalkInput {
public:
    static constexpr uint32_t ButtonDebounceMs = 10;
    static constexpr uint32_t TouchReleaseMs   = 60;   // A shaking finger may lose contact for a moment.
    static constexpr uint32_t TouchCooldownMs  = 200;  // A new touch this soon after the last one is ignored.
    static constexpr uint32_t TapMs            = 400;  // Released sooner than this is a tap.
    static constexpr uint32_t LeaveMs          = 500;

    struct Raw {
        uint32_t now = 0;  // Milliseconds.
        bool yellow  = false;
        bool blue    = false;
        bool touch   = false;  // Where the finger is does not matter, so it may move.
    };

    // The touch panel is square, and also reports a hand that holds the watch, in the corners outside the round glass.
    static bool isOnGlass(int x, int y);

    // Call it every few milliseconds.
    TalkEvent update(const Raw& raw);
    // Forgets the current press, without an event.
    void reset();
    // Anything is pressed or touched.
    bool active() const;

private:
    enum Source { Yellow, Blue, Touch, SourceCount };
    enum class Stage : uint8_t { WaitForRelease, Idle, Pressed };

    struct Contact {
        bool raw         = false;
        bool down        = false;
        uint32_t changed = 0;  // When raw changed last.

        void update(bool now_down, uint32_t now, uint32_t press_ms, uint32_t release_ms);
    };

    std::array<Contact, SourceCount> _contacts;
    Stage _stage         = Stage::WaitForRelease;
    Source _source       = Yellow;
    uint32_t _press_time = 0;
    bool _touched        = false;  // _touch_end is valid.
    uint32_t _touch_end  = 0;
    bool _both           = false;
    bool _left           = false;
    uint32_t _both_time  = 0;

    TalkEvent updatePress();
};

}  // namespace model
