/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Runs on the computer:
//   clang++ -std=c++20 -Wall -Wextra -Imain tests/talk_control_test.cpp main/apps/app_talk/model/talk_input.cpp \
//       main/apps/app_talk/model/talk_session.cpp -o /tmp/talk_control_test && /tmp/talk_control_test
#include <apps/app_talk/model/talk_input.h>
#include <apps/app_talk/model/talk_session.h>
#include <cstdio>
#include <cstdlib>

using model::TalkEvent;
using model::TalkInput;
using model::TalkSession;
using Phase = TalkSession::Phase;

#define CHECK(condition)                                                         \
    if (!(condition)) {                                                          \
        std::printf("%s: line %d failed: %s\n", __func__, __LINE__, #condition); \
        std::exit(1);                                                            \
    }

namespace {

constexpr uint32_t StepMs = 5;  // As on the watch.
constexpr uint32_t OpenMs = TalkSession::OpenMs;
constexpr uint32_t HoldMs = TalkInput::HoldMs;
// These tests pass with and without a wait for the start cue.
constexpr bool OpensAtOnce = OpenMs == 0;
// What the computer misses when a hold takes over from listening. The microphone closes before the cue.
constexpr uint32_t TakeoverMs = OpensAtOnce ? 0 : StepMs + OpenMs;

// The input and the session together, as the audio task runs them.
struct Watch {
    TalkInput input;
    TalkSession session;
    // Starts just before the millisecond counter wraps.
    TalkInput::Raw raw{.now = UINT32_MAX - 300, .yellow = false, .blue = false, .touch = false};
    bool allowed       = true;
    bool listening     = true;
    bool open          = false;
    int starts         = 0;
    int aligns         = 0;
    int ends           = 0;
    int pulses         = 0;
    int leaves         = 0;
    int events         = 0;
    uint32_t opened_ms = 0;
    uint32_t step      = StepMs;
    bool talked        = false;  // It has been in push-to-talk.

    explicit Watch(bool settle = true)
    {
        if (settle) run(100);
    }
    void run(uint32_t ms)
    {
        for (uint32_t t = 0; t < ms; t += step) {
            raw.now += step;
            if (!allowed) input.reset();
            const auto event  = input.update(raw);
            const auto output = session.update({raw.now, event, allowed, listening});
            // The end cue never comes while the microphone is open, nor in the 5 ms in which it fades out.
            CHECK(!(output.end && (output.open || open)));
            // The start cue does only if nothing waits for it.
            CHECK(OpensAtOnce || !(output.start && (output.open || open)));
            CHECK(!(output.start && output.end) && (!output.pulse || output.start || output.end));
            // Only silence may be dropped.
            CHECK(!output.align || (output.start && !open));
            aligns += output.align;
            starts += output.start;
            ends += output.end;
            pulses += output.pulse;
            open = output.open;
            leaves += event == TalkEvent::Leave;
            events += event != TalkEvent::None;
            opened_ms += open ? step : 0;
            talked |= session.phase() == Phase::Talking;
        }
    }
    void press(bool TalkInput::Raw::* source, uint32_t ms)
    {
        raw.*source = true;
        run(ms);
        raw.*source = false;
    }
    Phase phase() const
    {
        return session.phase();
    }
};

constexpr bool TalkInput::Raw::* Sources[] = {&TalkInput::Raw::yellow, &TalkInput::Raw::blue, &TalkInput::Raw::touch};

void hold_talks_until_release()
{
    for (auto source : Sources) {
        Watch watch;
        CHECK(watch.phase() == Phase::Off && watch.starts == 0 && !watch.open);
        watch.raw.*source = true;
        watch.run(HoldMs);
        CHECK(watch.phase() == Phase::Off && watch.starts == 0 && watch.events == 0);
        // It begins without waiting for the release.
        watch.run(StepMs);
        CHECK(watch.phase() == Phase::Talking && watch.starts == 1 && watch.pulses == 1);
        for (uint32_t ms = 0; ms < OpenMs; ms += StepMs, watch.run(StepMs)) CHECK(!watch.open);
        CHECK(watch.open);
        watch.run(2000);
        CHECK(watch.phase() == Phase::Talking);

        watch.raw.*source = false;
        watch.run(StepMs + TalkInput::TouchReleaseMs);
        CHECK(watch.phase() == Phase::Tail && watch.open);
        watch.run(TalkSession::TailMs);
        CHECK(watch.phase() == Phase::Off && !watch.open && watch.starts == 1);
        // Push-to-talk: a pulse at the start only, and the end cue after the tail.
        watch.run(StepMs);
        CHECK(watch.ends == 1 && watch.pulses == 1);
        watch.run(1000);
        CHECK(watch.ends == 1 && watch.pulses == 1);
    }
}

void tap_opens_and_tap_closes()
{
    for (auto on : Sources) {
        for (auto off : Sources) {
            Watch watch;
            watch.press(on, 60);
            watch.run(100);
            CHECK(watch.phase() == Phase::HandsFree && watch.starts == 1 && watch.pulses == 1);
            watch.run(2 * TalkSession::LimitMs);
            CHECK(watch.phase() == Phase::HandsFree && watch.open && watch.ends == 0 && watch.pulses == 1);

            // The press changes nothing yet. The release closes, without a tail, and is felt and heard straight after
            // the fade.
            watch.press(off, 100);
            CHECK(watch.phase() == Phase::HandsFree && watch.open && watch.ends == 0);
            watch.run(off == &TalkInput::Raw::touch ? TalkInput::TouchReleaseMs : TalkInput::ButtonDebounceMs);
            CHECK(watch.phase() == Phase::HandsFree && watch.open && watch.ends == 0);
            watch.run(StepMs);
            CHECK(watch.phase() == Phase::Off && !watch.open && watch.ends == 0);
            watch.run(StepMs);
            CHECK(watch.ends == 1 && watch.pulses == 2);
            watch.run(500);
            CHECK(watch.phase() == Phase::Off && !watch.open);
            CHECK(watch.starts == 1 && watch.ends == 1 && watch.pulses == 2 && !watch.talked);
        }
    }
}

// The gate itself, in steps of one millisecond.
void a_press_becomes_a_tap_or_a_hold()
{
    for (auto source : Sources) {
        const uint32_t release_ms =
            source == &TalkInput::Raw::touch ? TalkInput::TouchReleaseMs : TalkInput::ButtonDebounceMs;
        for (uint32_t held : {11u, 50u, 150u, HoldMs - 2, HoldMs - 1, HoldMs, HoldMs + 1, 1000u}) {
            TalkInput input;
            TalkInput::Raw raw{.now = UINT32_MAX - 150};
            for (int i = 0; i < 100; ++i, ++raw.now) CHECK(input.update(raw) == TalkEvent::None);
            const bool is_hold = held >= HoldMs;
            for (uint32_t ms = 0; ms < held + 1000; ++ms, ++raw.now) {
                raw.*source       = ms <= held;  // Still down at that millisecond.
                const auto event  = input.update(raw);
                const uint32_t up = held + 1;
                // Nothing is said before it is decided, and then only one of the two.
                const auto expected = is_hold && ms == HoldMs             ? TalkEvent::Hold
                                      : is_hold && ms == up + release_ms  ? TalkEvent::HoldEnd
                                      : !is_hold && ms == up + release_ms ? TalkEvent::Tap
                                                                          : TalkEvent::None;
                CHECK(event == expected);
            }
        }
    }
}

void nothing_changes_until_it_is_decided()
{
    for (auto source : Sources) {
        for (bool from_listening : {false, true}) {
            for (bool is_hold : {false, true}) {
                Watch watch;
                if (from_listening) watch.press(source, 100);
                watch.run(1000);
                watch.step        = 1;
                const auto before = watch.phase();
                const int cues    = watch.starts + watch.ends + watch.pulses + watch.events;
                const auto opened = watch.opened_ms;
                watch.raw.*source = true;
                watch.run(HoldMs);  // The last of them is one millisecond too early for a hold.
                CHECK(watch.phase() == before && watch.open == from_listening);
                CHECK(watch.input.pressing());  // Only the picture may know.
                CHECK(watch.starts + watch.ends + watch.pulses + watch.events == cues);
                CHECK(watch.opened_ms - opened == (from_listening ? HoldMs : 0));
                watch.talked      = false;
                watch.raw.*source = is_hold;
                watch.run(1);
                CHECK(watch.phase() == (is_hold ? Phase::Talking : before));
                CHECK(watch.input.pressing() == !is_hold);
                watch.raw.*source = false;
                watch.run(1000);
                CHECK(watch.talked == is_hold && !watch.input.pressing());
                CHECK(watch.phase() == (is_hold || from_listening ? Phase::Off : Phase::HandsFree));
            }
        }
    }
}

void the_second_button_cancels_before_it_is_decided()
{
    constexpr auto yellow = &TalkInput::Raw::yellow;
    constexpr auto blue   = &TalkInput::Raw::blue;
    for (auto [first, second] : {std::pair{yellow, blue}, std::pair{blue, yellow}}) {
        for (uint32_t gap = 0; gap < HoldMs; ++gap) {
            for (uint32_t together : {20u, 400u, 1000u}) {
                Watch watch;
                watch.step       = 1;
                watch.raw.*first = true;
                watch.run(gap);
                watch.raw.*second = true;
                watch.run(together);
                watch.raw.*first = false;
                watch.run(500);
                watch.raw.*second = false;
                watch.run(1000);
                CHECK(watch.starts == 0 && watch.pulses == 0 && watch.opened_ms == 0 && watch.phase() == Phase::Off);
                CHECK(watch.leaves == (together == 1000));
            }
        }
    }
}

void holding_while_listening_becomes_push_to_talk()
{
    for (auto source : Sources) {
        Watch watch;
        watch.press(&TalkInput::Raw::yellow, 100);
        watch.run(1000);
        const uint32_t before = watch.opened_ms;
        watch.raw.*source     = true;
        watch.run(HoldMs);
        CHECK(watch.phase() == Phase::HandsFree && watch.open);
        watch.run(StepMs);
        CHECK(watch.phase() == Phase::Talking);
        for (uint32_t ms = 0; ms < TakeoverMs; ms += StepMs, watch.run(StepMs)) CHECK(!watch.open);
        CHECK(watch.open && watch.starts == 2 && watch.pulses == 2);
        watch.run(TalkSession::LimitMs - HoldMs - StepMs - TakeoverMs);
        // The queue still holds what was said before, so it is not realigned.
        CHECK(watch.phase() == Phase::Talking && watch.opened_ms - before == TalkSession::LimitMs - TakeoverMs);
        CHECK(watch.starts == 2 && watch.ends == 0 && watch.pulses == 2 && watch.aligns == 1);
        // The limit counts from this press.
        watch.run(2 * StepMs);
        CHECK(watch.phase() == Phase::LetGo && !watch.open);
    }
}

void a_tap_during_the_tail_starts_listening()
{
    Watch watch;
    watch.press(&TalkInput::Raw::yellow, 1000);
    watch.run(50);
    watch.press(&TalkInput::Raw::blue, 60);
    CHECK(watch.phase() == Phase::Tail && watch.open);
    watch.run(1000);
    // It gives its own cue, and that replaces the end cue.
    CHECK(watch.phase() == Phase::HandsFree && watch.open);
    CHECK(watch.starts == 2 && watch.ends == 0 && watch.pulses == 2 && watch.aligns == 1);
}

void bounce_is_ignored()
{
    for (auto source : Sources) {
        Watch watch;
        for (int i = 0; i < 21; ++i) {
            watch.raw.*source = !(watch.raw.*source);
            watch.run(StepMs);
        }
        watch.raw.*source = false;
        watch.run(100);
        CHECK(watch.events == 0 && watch.starts == 0);
    }
}

void touch_survives_short_gaps()
{
    Watch watch;
    for (int i = 0; i < 20; ++i) {
        watch.press(&TalkInput::Raw::touch, 100);
        watch.run(TalkInput::TouchReleaseMs - StepMs);
    }
    CHECK(watch.phase() == Phase::Talking && watch.starts == 1 && watch.events == 1);
}

void touch_cooldown()
{
    // Too soon: a tap is ignored.
    Watch early;
    early.press(&TalkInput::Raw::touch, 100);
    early.run(TalkInput::TouchCooldownMs - StepMs);
    CHECK(early.phase() == Phase::HandsFree);
    early.press(&TalkInput::Raw::touch, HoldMs - StepMs);
    early.run(100);
    CHECK(early.phase() == Phase::HandsFree && early.open);
    CHECK(early.pulses == 1 && early.ends == 0);
    // An ignored touch does not extend the cooldown.
    early.press(&TalkInput::Raw::touch, 100);
    early.run(100);
    CHECK(early.phase() == Phase::Off && early.pulses == 2 && early.ends == 1);

    Watch later;
    later.press(&TalkInput::Raw::touch, 100);
    later.run(TalkInput::TouchCooldownMs);
    later.press(&TalkInput::Raw::touch, 100);
    later.run(100);
    CHECK(later.phase() == Phase::Off && later.ends == 1);

    // The buttons have no cooldown.
    Watch button;
    button.press(&TalkInput::Raw::touch, 100);
    button.run(80);
    button.press(&TalkInput::Raw::yellow, 50);
    button.run(50);
    CHECK(button.phase() == Phase::Off && button.ends == 1);
}

void both_buttons_leave_and_cancel()
{
    constexpr auto yellow = &TalkInput::Raw::yellow;
    constexpr auto blue   = &TalkInput::Raw::blue;
    for (auto [first, second] : {std::pair{yellow, blue}, std::pair{blue, yellow}}) {
        for (uint32_t gap : {0u, 5u, 30u, 80u, 300u, 1000u}) {
            Watch watch;
            watch.raw.*first = true;
            watch.run(gap);
            watch.raw.*second = true;
            watch.run(StepMs + TalkInput::ButtonDebounceMs);
            CHECK(watch.phase() == Phase::Off && !watch.open && watch.leaves == 0);
            // Nothing starts before it is decided.
            CHECK(gap > HoldMs || watch.opened_ms == 0);
            const uint32_t heard = watch.opened_ms;
            watch.run(TalkInput::LeaveMs);
            CHECK(watch.leaves == 1);
            watch.run(2000);
            CHECK(watch.leaves == 1);
            // Released one after the other: nothing starts.
            watch.raw.*first = false;
            watch.run(300);
            watch.raw.*second = false;
            watch.run(1000);
            CHECK(watch.phase() == Phase::Off && watch.opened_ms == heard && watch.starts <= 1);
        }
    }

    // In hands-free mode, both buttons end it.
    Watch watch;
    watch.press(yellow, 100);
    watch.run(1000);
    watch.raw.yellow = true;
    watch.run(50);
    watch.raw.blue = true;
    watch.run(20);
    watch.run(StepMs);
    CHECK(watch.phase() == Phase::Off && !watch.open && watch.ends == 1);
}

void nothing_starts_unless_the_computer_reads()
{
    for (auto source : Sources) {
        Watch watch;
        watch.listening = false;
        watch.press(source, 100);
        watch.run(100);
        CHECK(watch.phase() == Phase::Off && watch.starts == 0 && watch.session.blocked());
        CHECK(watch.ends == 0 && watch.pulses == 0);
        watch.run(TalkSession::BlockedMs);
        CHECK(!watch.session.blocked());
        // The tap is over and must not come back to life.
        watch.listening = true;
        watch.run(1000);
        CHECK(watch.starts == 0 && watch.phase() == Phase::Off);
    }

    // Still held when the computer starts reading: the cue comes then.
    Watch watch;
    watch.listening = false;
    watch.raw.touch = true;
    watch.run(5000);
    CHECK(watch.session.blocked() && watch.starts == 0);
    watch.listening = true;
    watch.run(StepMs);
    CHECK(!watch.session.blocked() && watch.starts == 1 && watch.phase() == Phase::Talking);
    CHECK(watch.open == OpensAtOnce);
    watch.run(OpenMs);
    CHECK(watch.open);
}

void ends_when_the_computer_stops_reading()
{
    Watch watch;
    watch.press(&TalkInput::Raw::yellow, 100);
    watch.run(1000);
    watch.listening = false;
    watch.run(StepMs);
    CHECK(watch.phase() == Phase::Off && !watch.open && !watch.session.blocked());
    watch.run(StepMs);
    CHECK(watch.ends == 1 && watch.pulses == 2);
    watch.listening = true;
    watch.run(1000);
    CHECK(watch.phase() == Phase::Off && watch.starts == 1 && watch.ends == 1);

    // Push-to-talk gives the end cue without a pulse, and only once, also when this happens in the tail.
    for (uint32_t tail : {0u, 100u}) {
        Watch held;
        held.raw.yellow = true;
        held.run(1000);
        held.raw.yellow = tail == 0;
        held.run(tail);
        held.listening = false;
        held.run(1000);
        CHECK(held.phase() == Phase::Off && held.starts == 1 && held.ends == 1 && held.pulses == 1);
    }
}

void losing_permission_needs_a_new_press()
{
    for (uint32_t held : {100u, 1000u}) {
        Watch watch;
        watch.press(&TalkInput::Raw::yellow, held);
        watch.raw.yellow = held > HoldMs;
        watch.run(300);
        CHECK(watch.open);
        watch.allowed = false;
        watch.run(StepMs);
        CHECK(watch.phase() == Phase::Off && !watch.open);
        watch.allowed = true;
        watch.run(1000);
        CHECK(watch.phase() == Phase::Off && watch.starts == 1);
        watch.raw.yellow = false;
        watch.run(100);
        watch.press(&TalkInput::Raw::yellow, 500);
        CHECK(watch.phase() == Phase::Talking && watch.starts == 2);
    }
}

void a_finger_still_down_from_the_launcher_starts_nothing()
{
    Watch watch(false);
    watch.press(&TalkInput::Raw::touch, 1000);
    watch.run(100);
    CHECK(watch.events == 0 && watch.phase() == Phase::Off);
    watch.press(&TalkInput::Raw::touch, 100);
    watch.run(100);
    CHECK(watch.phase() == Phase::HandsFree);
}

void a_hand_on_the_rim_is_no_touch()
{
    CHECK(TalkInput::isOnGlass(233, 233) && TalkInput::isOnGlass(233, 10) && TalkInput::isOnGlass(456, 233));
    CHECK(TalkInput::isOnGlass(80, 80) && TalkInput::isOnGlass(385, 385));
    // This one ended a recording on the watch.
    CHECK(!TalkInput::isOnGlass(15, 5));
    CHECK(!TalkInput::isOnGlass(0, 233) && !TalkInput::isOnGlass(465, 465) && !TalkInput::isOnGlass(60, 60));
}

void a_stuck_button_is_cut()
{
    for (auto source : Sources) {
        Watch watch;
        watch.raw.*source = true;
        watch.run(TalkSession::LimitMs);
        CHECK(watch.phase() == Phase::Talking);
        watch.run(100);
        CHECK(watch.phase() == Phase::LetGo && !watch.open && watch.ends == 1 && watch.pulses == 1);
        watch.run(2 * TalkSession::LimitMs);
        CHECK(watch.phase() == Phase::LetGo && watch.starts == 1);
        watch.raw.*source = false;
        watch.run(300);
        CHECK(watch.phase() == Phase::Off);
        watch.press(source, 1000);
        CHECK(watch.open && watch.starts == 2);
    }
}

/* -------------------------------- The table -------------------------------- */
enum class From { Off, EndCue, Listening, Tail, Blocked, TalkingByAnother, LimitByAnother };
enum class Do { Short, Long, JustTap, JustHold, Double, BothButtons };

struct Row {
    From from;
    Do action;
    Phase during;  // Just before the last release.
    Phase after;   // Long after it. What another input held is still held.
    int starts;
    int ends;
    int pulses;
};

constexpr Phase Off       = Phase::Off;
constexpr Phase Talking   = Phase::Talking;
constexpr Phase Listening = Phase::HandsFree;
constexpr Phase LetGo     = Phase::LetGo;

// The same for all three inputs, except that a double tap on the glass is too quick to count twice.
constexpr Row Rows[] = {
    {From::Off, Do::Short, Off, Listening, 1, 0, 1},
    {From::Off, Do::Long, Talking, Off, 1, 1, 1},
    {From::Off, Do::JustTap, Off, Listening, 1, 0, 1},
    {From::Off, Do::JustHold, Talking, Off, 1, 1, 1},
    {From::Off, Do::Double, Listening, Off, 1, 1, 2},
    {From::Off, Do::BothButtons, Off, Off, 0, 0, 0},

    {From::EndCue, Do::Short, Off, Listening, 1, 0, 1},
    {From::EndCue, Do::Long, Talking, Off, 1, 1, 1},
    {From::EndCue, Do::JustTap, Off, Listening, 1, 0, 1},
    {From::EndCue, Do::JustHold, Talking, Off, 1, 1, 1},
    {From::EndCue, Do::Double, Listening, Off, 1, 1, 2},
    {From::EndCue, Do::BothButtons, Off, Off, 0, 0, 0},

    {From::Listening, Do::Short, Listening, Off, 0, 1, 1},
    {From::Listening, Do::Long, Talking, Off, 1, 1, 1},
    {From::Listening, Do::JustTap, Listening, Off, 0, 1, 1},
    {From::Listening, Do::JustHold, Talking, Off, 1, 1, 1},
    {From::Listening, Do::Double, Off, Listening, 1, 1, 2},
    {From::Listening, Do::BothButtons, Off, Off, 0, 1, 1},

    // The tail goes on while nothing is decided. A hold is decided only after it.
    {From::Tail, Do::Short, Phase::Tail, Listening, 1, 0, 1},
    {From::Tail, Do::Long, Talking, Off, 1, 2, 1},
    {From::Tail, Do::JustTap, Off, Listening, 1, 1, 1},
    {From::Tail, Do::JustHold, Talking, Off, 1, 2, 1},
    {From::Tail, Do::Double, Listening, Off, 1, 1, 2},
    {From::Tail, Do::BothButtons, Off, Off, 0, 1, 0},

    {From::Blocked, Do::Short, Off, Off, 0, 0, 0},
    {From::Blocked, Do::Long, Off, Off, 0, 0, 0},
    {From::Blocked, Do::JustTap, Off, Off, 0, 0, 0},
    {From::Blocked, Do::JustHold, Off, Off, 0, 0, 0},
    {From::Blocked, Do::Double, Off, Off, 0, 0, 0},
    {From::Blocked, Do::BothButtons, Off, Off, 0, 0, 0},

    // A button and the glass. (Both buttons cancel, which has rows of its own.)
    {From::TalkingByAnother, Do::Short, Talking, Talking, 0, 0, 0},
    {From::TalkingByAnother, Do::Long, Talking, Talking, 0, 0, 0},
    {From::TalkingByAnother, Do::JustTap, Talking, Talking, 0, 0, 0},
    {From::TalkingByAnother, Do::JustHold, Talking, Talking, 0, 0, 0},
    {From::TalkingByAnother, Do::Double, Talking, Talking, 0, 0, 0},
    {From::TalkingByAnother, Do::BothButtons, Off, Off, 0, 1, 0},

    {From::LimitByAnother, Do::Short, LetGo, LetGo, 0, 0, 0},
    {From::LimitByAnother, Do::Long, LetGo, LetGo, 0, 0, 0},
    {From::LimitByAnother, Do::JustTap, LetGo, LetGo, 0, 0, 0},
    {From::LimitByAnother, Do::JustHold, LetGo, LetGo, 0, 0, 0},
    {From::LimitByAnother, Do::Double, LetGo, LetGo, 0, 0, 0},
    {From::LimitByAnother, Do::BothButtons, Off, Off, 0, 0, 0},
};

// A touch within the cooldown after a touch.
constexpr Row CooldownRows[] = {
    {From::EndCue, Do::Short, Off, Off, 0, 0, 0},
    {From::EndCue, Do::Long, Talking, Off, 1, 1, 1},
    {From::EndCue, Do::JustTap, Off, Off, 0, 0, 0},
    {From::EndCue, Do::JustHold, Talking, Off, 1, 1, 1},
    {From::Listening, Do::Short, Listening, Listening, 0, 0, 0},
    {From::Listening, Do::Long, Talking, Off, 1, 1, 1},
    {From::Listening, Do::JustTap, Listening, Listening, 0, 0, 0},
    {From::Listening, Do::JustHold, Talking, Off, 1, 1, 1},
    // The tail is over before a touch can prove to be a hold: the end cue comes, then a new start.
    {From::Tail, Do::Short, Phase::Tail, Off, 0, 1, 0},
    {From::Tail, Do::Long, Talking, Off, 1, 2, 1},
    {From::Tail, Do::JustTap, Off, Off, 0, 1, 0},
    {From::Tail, Do::JustHold, Talking, Off, 1, 2, 1},
};

using Button = bool TalkInput::Raw::*;

constexpr Button Yellow = &TalkInput::Raw::yellow;
constexpr Button Blue   = &TalkInput::Raw::blue;
constexpr Button Touch  = &TalkInput::Raw::touch;

void enter(Watch& watch, From from, Button by, bool too_soon)
{
    switch (from) {
        case From::Off:
            watch.run(1000);
            break;
        case From::EndCue:
            // A closing tap is the only end that comes within the cooldown.
            watch.press(Blue, 100);
            watch.run(1000);
            watch.press(by, 100);
            for (int i = 0; i < 100 && watch.ends == 0; ++i) watch.run(StepMs);
            CHECK(watch.ends == 1);
            break;
        case From::Listening:
            watch.press(by, 100);
            watch.run(too_soon ? 100 : 1000);
            CHECK(watch.phase() == Listening);
            break;
        case From::Tail:
            watch.press(by, 1000);
            watch.run(by == Touch ? 70 : 20);
            CHECK(watch.phase() == Phase::Tail && watch.open);
            break;
        case From::Blocked:
            watch.listening = false;
            watch.press(by, 100);
            watch.run(500);
            CHECK(watch.session.blocked());
            break;
        case From::TalkingByAnother:
            watch.raw.*by = true;
            watch.run(1000);
            CHECK(watch.phase() == Talking && watch.open);
            break;
        case From::LimitByAnother:
            watch.raw.*by = true;
            watch.run(TalkSession::LimitMs + 100);
            CHECK(watch.phase() == LetGo);
            break;
    }
    watch.starts = watch.ends = watch.pulses = 0;
    watch.talked                             = false;
}

void check_row(const Row& row, Button by, Button source, bool too_soon)
{
    const bool held_by_another = row.from == From::TalkingByAnother || row.from == From::LimitByAnother;
    Watch watch;
    enter(watch, row.from, by, too_soon);

    Row expected = row;
    if (row.action == Do::BothButtons) {
        // One of them may be the one that is held already.
        const Button second = source == Yellow ? Blue : Yellow;
        watch.raw.*source   = true;
        watch.run(50);
        watch.raw.*second = true;
        watch.run(100);
    } else if (row.action == Do::Double) {
        watch.press(source, 80);
        watch.run(80);
        watch.raw.*source = true;
        watch.run(80);
        if (source == Touch && !held_by_another && row.from != From::Blocked) {
            // Only the first of the two counts.
            for (const Row& first : Rows) {
                if (first.from == row.from && first.action == Do::Short) expected = first;
            }
            expected.during = expected.after;
        }
    } else {
        const uint32_t ms = row.action == Do::Short     ? 100
                            : row.action == Do::Long    ? 1500
                            : row.action == Do::JustTap ? HoldMs - StepMs
                                                        : HoldMs + StepMs;
        watch.press(source, ms);
        watch.raw.*source = true;
    }
    if (watch.phase() != expected.during) {
        std::printf("from %d, action %d: phase %d while pressed\n", int(row.from), int(row.action), int(watch.phase()));
        std::exit(1);
    }
    CHECK(row.from != From::Blocked || row.action == Do::BothButtons || watch.session.blocked());

    const bool was_held = held_by_another && by != source;
    watch.raw.yellow = watch.raw.blue = watch.raw.touch = false;
    if (was_held && row.action != Do::BothButtons) watch.raw.*by = true;
    watch.run(1000);
    if (watch.phase() != expected.after || watch.starts != expected.starts || watch.ends != expected.ends ||
        watch.pulses != expected.pulses) {
        std::printf("from %d, action %d: phase %d, starts %d, ends %d, pulses %d\n", int(row.from), int(row.action),
                    int(watch.phase()), watch.starts, watch.ends, watch.pulses);
        std::exit(1);
    }
    CHECK(watch.open == (expected.after == Listening || expected.after == Talking));
    // Only a hold leads through push-to-talk.
    const bool is_hold = row.action == Do::Long || row.action == Do::JustHold;
    CHECK(watch.talked ==
          (row.from == From::TalkingByAnother || (is_hold && row.from != From::Blocked && !held_by_another)));

    // Whatever happened, the next press works.
    watch.raw       = {.now = watch.raw.now};
    watch.listening = true;
    watch.run(3000);
    if (watch.phase() == Listening) watch.press(source, 100);
    watch.run(1000);
    CHECK(watch.phase() == Off);
    watch.press(source, 1000);
    CHECK(watch.phase() == Talking && watch.open);
}

void every_action_in_every_state()
{
    for (const Row& row : Rows) {
        for (auto by : Sources) {
            for (auto source : Sources) {
                const bool held_by_another = row.from == From::TalkingByAnother || row.from == From::LimitByAnother;
                if (row.action == Do::BothButtons && source == Touch) continue;
                if (held_by_another &&
                    (by == source || (row.action != Do::BothButtons && by != Touch && source != Touch)))
                    continue;
                // The touch must be after the cooldown here.
                if (by == Touch && source == Touch && (row.from == From::EndCue || row.from == From::Tail)) continue;
                check_row(row, by, source, false);
            }
        }
    }
    for (const Row& row : CooldownRows) check_row(row, Touch, Touch, true);
}

void changing_from_one_input_to_another()
{
    for (auto first : Sources) {
        for (auto second : Sources) {
            // Two buttons together cancel.
            if (first == second || (first != Touch && second != Touch)) continue;

            // Letting go always ends a hold, although the other is still down. That one must be pressed again.
            Watch hold;
            hold.raw.*first = true;
            hold.run(1000);
            hold.raw.*second = true;
            hold.run(1000);
            hold.raw.*first = false;
            hold.run(3000);
            CHECK(hold.phase() == Off && !hold.open && hold.starts == 1 && hold.ends == 1 && hold.pulses == 1);
            hold.raw.*second = false;
            hold.run(1000);
            CHECK(hold.phase() == Off && hold.starts == 1);
            hold.press(second, 1000);
            CHECK(hold.phase() == Talking && hold.starts == 2);

            // However shortly before the release the other goes down.
            for (uint32_t overlap : {5u, 10u, 50u, 399u}) {
                Watch late;
                late.raw.*first = true;
                late.run(1000);
                late.raw.*second = true;
                late.run(overlap);
                late.raw.*first = false;
                late.run(3000);
                CHECK(late.phase() == Off && !late.open && late.starts == 1 && late.ends == 1);
            }

            // The same after listening, and after the limit.
            Watch listening;
            listening.press(first, 100);
            listening.run(1000);
            listening.raw.*first = true;
            listening.run(1000);
            listening.raw.*second = true;
            listening.run(1000);
            listening.raw.*first = false;
            listening.run(1000);
            CHECK(listening.phase() == Off && listening.starts == 2 && listening.ends == 1);
            Watch limit;
            limit.raw.*first = true;
            limit.run(TalkSession::LimitMs + 100);
            limit.raw.*second = true;
            limit.run(1000);
            limit.raw.*first = false;
            limit.run(1000);
            CHECK(limit.phase() == Off && limit.starts == 1);

            // Pressed just after letting go, it counts.
            Watch next;
            next.press(first, 1000);
            next.run(5);
            next.press(second, 1000);
            CHECK(next.phase() == Talking && next.open);

            // Touching briefly while the other is held does nothing.
            Watch brush;
            brush.raw.*first = true;
            brush.run(1000);
            brush.press(second, 200);
            brush.run(1000);
            CHECK(brush.phase() == Talking && brush.events == 1);

            // Two overlapping taps are one.
            Watch together;
            together.raw.*first = true;
            together.run(50);
            together.raw.*second = true;
            together.run(50);
            together.raw.*first = false;
            together.run(50);
            together.raw.*second = false;
            together.run(1000);
            CHECK(together.phase() == Listening && together.starts == 1);

            // One tap straight after the other: both count.
            Watch quick;
            quick.press(first, 100);
            quick.run(20);
            quick.press(second, 100);
            quick.run(1000);
            CHECK(quick.phase() == Off && quick.starts == 1 && quick.ends == 1 && quick.pulses == 2);

            // A tap, and the other stays down: it is a hold.
            Watch stays;
            stays.raw.*first = true;
            stays.run(100);
            stays.raw.*second = true;
            stays.run(50);
            stays.raw.*first = false;
            stays.run(HoldMs);
            CHECK(stays.phase() == Talking && stays.starts == 2);
            stays.raw.*second = false;
            stays.run(1000);
            CHECK(stays.phase() == Off && stays.ends == 1);
        }
    }
}

void a_hold_that_began_while_listening_can_be_interrupted()
{
    for (uint32_t held : {100u, 1000u}) {
        const bool took_over = held > HoldMs;
        // The second button.
        Watch cancel;
        cancel.press(Yellow, 100);
        cancel.run(1000);
        cancel.raw.yellow = true;
        cancel.run(held);
        cancel.raw.blue = true;
        cancel.run(100);
        CHECK(cancel.phase() == Off && cancel.ends == 1 && cancel.pulses == 2);

        // The computer stops reading. Holding on starts again when it comes back.
        for (auto source : Sources) {
            Watch stop;
            stop.press(Yellow, 100);
            stop.run(1000);
            stop.raw.*source = true;
            stop.run(held);
            stop.listening = false;
            stop.run(1000);
            CHECK(stop.phase() == Off && stop.ends == 1 && stop.pulses == 2 && stop.session.blocked());
            stop.listening = true;
            stop.run(300);
            CHECK(stop.phase() == Talking && stop.open && stop.starts == (took_over ? 3 : 2));
            stop.raw.*source = false;
            stop.run(1000);
            CHECK(stop.phase() == Off && stop.ends == 2);
        }
    }
}

void the_cue_of_a_hold_while_listening_can_be_interrupted()
{
    for (auto source : Sources) {
        for (uint32_t after = 0; after <= OpenMs + 2 * StepMs; after += StepMs) {
            for (int way = 0; way < 4; ++way) {
                Watch watch;
                watch.press(source, 100);
                watch.run(1000);
                watch.raw.*source = true;
                watch.run(StepMs + HoldMs);
                CHECK(watch.phase() == Talking && watch.open == OpensAtOnce);
                watch.run(after);
                if (way == 0) watch.raw.*source = false;
                if (way == 1) watch.raw.yellow = watch.raw.blue = true;
                if (way == 2) watch.listening = false;
                if (way == 3) watch.allowed = false;
                watch.run(2000);
                CHECK(watch.phase() == Off && !watch.open && watch.ends == 1);
                CHECK(watch.starts == 2 || (!OpensAtOnce && after == 0 && watch.starts == 1));

                // Nothing is stuck.
                watch.raw = {.now = watch.raw.now};
                watch.run(100);
                watch.listening = watch.allowed = true;
                watch.run(1000);
                CHECK(watch.phase() == Off && watch.ends == 1);
                watch.press(source, 1000);
                CHECK(watch.phase() == Talking && watch.open);
            }
        }
    }
}

}  // namespace

int main()
{
    the_cue_of_a_hold_while_listening_can_be_interrupted();
    every_action_in_every_state();
    changing_from_one_input_to_another();
    a_hold_that_began_while_listening_can_be_interrupted();
    hold_talks_until_release();
    tap_opens_and_tap_closes();
    a_press_becomes_a_tap_or_a_hold();
    nothing_changes_until_it_is_decided();
    the_second_button_cancels_before_it_is_decided();
    holding_while_listening_becomes_push_to_talk();
    a_tap_during_the_tail_starts_listening();
    bounce_is_ignored();
    touch_survives_short_gaps();
    touch_cooldown();
    both_buttons_leave_and_cancel();
    nothing_starts_unless_the_computer_reads();
    ends_when_the_computer_stops_reading();
    losing_permission_needs_a_new_press();
    a_finger_still_down_from_the_launcher_starts_nothing();
    a_hand_on_the_rim_is_no_touch();
    a_stuck_button_is_cut();
    std::puts("ok");
}
