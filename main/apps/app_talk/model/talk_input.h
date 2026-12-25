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
    Tap,      // Something was pressed and released soon.
    Hold,     // Something has been down for HoldMs, and still is.
    HoldEnd,  // It was released.
    Cancel,   // Both buttons are down: no tap or hold comes from them.
    Leave,    // Both buttons were held.
};

/**
 * @brief Turns the two buttons and the touch screen into one stream of events; all three work the same.
 *
 * The gate for everything a press may do, and the only place that tells a tap from a hold. It says nothing until that
 * is decided. Every press becomes exactly one of the two, unless it is cancelled. One press counts at a time. Something
 * that goes down during another press, or a touch right after the last one, may be an accident: it counts only once it
 * has become a hold. Releasing a hold always ends it: whatever else went down during it must be released before it
 * counts.
 *
 * What is down at the start or at a reset must be released before it counts. A finger that is still down from the
 * launcher therefore starts nothing.
 */
class TalkInput {
public:
    static constexpr uint32_t ButtonDebounceMs = 10;
    static constexpr uint32_t TouchReleaseMs   = 60;   // A shaking finger may lose contact for a moment.
    static constexpr uint32_t TouchCooldownMs  = 200;  // A tap this soon after the last touch is ignored.
    static constexpr uint32_t HoldMs           = 200;  // Released sooner is a tap.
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
    // Something is down that may still become a tap or a hold. For the picture only: nothing else may depend on it.
    bool pressing() const;
    // Anything is pressed or touched.
    bool active() const;

private:
    enum Source { Yellow, Blue, Touch, SourceCount, NoSource = SourceCount };

    struct Contact {
        bool raw         = false;
        bool down        = false;
        bool spent       = true;   // Must be released before it can count.
        bool quiet       = false;  // Counts only as a hold.
        uint32_t changed = 0;      // When raw changed last.
        uint32_t since   = 0;      // When it went down.

        // Returns true when it has just gone down.
        bool update(bool now_down, uint32_t now, uint32_t press_ms, uint32_t release_ms);
        // It is still down, or was at that time.
        bool covers(uint32_t time) const
        {
            return raw || static_cast<int32_t>(time - changed) < 0;
        }
        bool isHold(uint32_t now) const
        {
            return raw && now - since >= HoldMs;
        }
    };

    std::array<Contact, SourceCount> _contacts;
    Source _press       = NoSource;  // The press that counts now.
    bool _held          = false;     // It is a hold. Otherwise that is not decided yet.
    bool _touched       = false;     // _touch_end is valid.
    uint32_t _touch_end = 0;
    bool _both          = false;
    bool _left          = false;
    uint32_t _both_time = 0;

    TalkEvent updatePress(uint32_t now);
    bool canHold(const Contact& contact, uint32_t now) const;
    bool hasEnded() const;
    void dropOverlapping(const Contact& press);
};

}  // namespace model
