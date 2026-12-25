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
    int ends           = 0;
    int pulses         = 0;
    int leaves         = 0;
    int events         = 0;
    uint32_t opened_ms = 0;

    explicit Watch(bool settle = true)
    {
        if (settle) run(100);
    }
    void run(uint32_t ms)
    {
        for (uint32_t t = 0; t < ms; t += StepMs) {
            raw.now += StepMs;
            if (!allowed) input.reset();
            const auto event  = input.update(raw);
            const auto output = session.update({raw.now, event, allowed, listening});
            // No cue may be given while the microphone is open, nor in the 5 ms in which it fades out.
            CHECK(!((output.start || output.end) && (output.open || open)));
            CHECK(!(output.start && output.end) && (!output.pulse || output.start || output.end));
            starts += output.start;
            ends += output.end;
            pulses += output.pulse;
            open = output.open;
            leaves += event == TalkEvent::Leave;
            events += event != TalkEvent::None;
            opened_ms += open ? StepMs : 0;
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
        watch.run(StepMs + TalkInput::ButtonDebounceMs);
        CHECK(watch.phase() == Phase::Talking && watch.starts == 1 && !watch.open);
        watch.run(OpenMs - StepMs);
        CHECK(!watch.open);
        watch.run(StepMs);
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
            CHECK(watch.phase() == Phase::HandsFree && watch.starts == 1);
            watch.run(2 * TalkSession::LimitMs);
            CHECK(watch.phase() == Phase::HandsFree && watch.open && watch.ends == 0 && watch.pulses == 1);

            // The closing press works at once, without a tail, and is felt and heard straight after the fade.
            watch.raw.*off = true;
            watch.run(StepMs + TalkInput::ButtonDebounceMs);
            CHECK(watch.phase() == Phase::Off && !watch.open && watch.ends == 0);
            watch.run(StepMs);
            CHECK(watch.ends == 1 && watch.pulses == 2);
            watch.raw.*off = false;
            watch.run(500);
            CHECK(watch.phase() == Phase::Off && !watch.open);
            CHECK(watch.starts == 1 && watch.ends == 1 && watch.pulses == 2);
        }
    }
}

void tap_and_hold_are_told_apart_at_the_limit()
{
    for (auto source : Sources) {
        Watch tap;
        tap.press(source, TalkInput::TapMs - StepMs);
        tap.run(1000);
        CHECK(tap.phase() == Phase::HandsFree);
        Watch hold;
        hold.press(source, TalkInput::TapMs);
        hold.run(1000);
        CHECK(hold.phase() == Phase::Off && hold.starts == 1);
    }
}

void the_microphone_stays_open_from_press_to_hands_free()
{
    Watch watch;
    watch.press(&TalkInput::Raw::yellow, 200);
    watch.run(1000);
    CHECK(watch.opened_ms == 1200 - TalkInput::ButtonDebounceMs - OpenMs);
}

void holding_the_closing_press_does_not_talk()
{
    for (auto source : Sources) {
        Watch watch;
        watch.press(&TalkInput::Raw::yellow, 100);
        watch.run(1000);
        watch.press(source, 5000);
        CHECK(watch.phase() == Phase::Off && !watch.open && watch.starts == 1);
        watch.run(1000);
        CHECK(watch.phase() == Phase::Off && watch.starts == 1);
    }
}

void pressing_during_the_tail_continues()
{
    Watch watch;
    watch.press(&TalkInput::Raw::yellow, 1000);
    for (int i = 0; i < 4; ++i) {
        watch.run(100);
        CHECK(watch.phase() == Phase::Tail && watch.open);
        watch.press(&TalkInput::Raw::blue, 600);
        CHECK(watch.phase() == Phase::Talking && watch.open);
    }
    CHECK(watch.starts == 1);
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
    // Starting too soon: ignored, however long it lasts.
    Watch early;
    early.press(&TalkInput::Raw::touch, 100);
    early.run(TalkInput::TouchCooldownMs - StepMs);
    CHECK(early.phase() == Phase::HandsFree);
    early.press(&TalkInput::Raw::touch, 1000);
    early.run(200);
    CHECK(early.phase() == Phase::HandsFree && early.open);
    CHECK(early.pulses == 1 && early.ends == 0);
    // An ignored touch does not extend the cooldown.
    early.press(&TalkInput::Raw::touch, 100);
    CHECK(early.phase() == Phase::Off && early.pulses == 2 && early.ends == 1);

    Watch later;
    later.press(&TalkInput::Raw::touch, 100);
    later.run(TalkInput::TouchCooldownMs);
    later.press(&TalkInput::Raw::touch, 100);
    CHECK(later.phase() == Phase::Off && later.ends == 1);

    // The buttons have no cooldown.
    Watch button;
    button.press(&TalkInput::Raw::touch, 100);
    button.run(80);
    button.press(&TalkInput::Raw::yellow, 50);
    CHECK(button.phase() == Phase::Off && button.ends == 1);
}

void a_second_input_changes_nothing()
{
    Watch watch;
    watch.raw.yellow = true;
    watch.run(500);
    watch.press(&TalkInput::Raw::touch, 100);
    watch.run(500);
    CHECK(watch.phase() == Phase::Talking && watch.events == 1);
    // A palm that is still on the screen starts nothing after the button is released.
    watch.raw.touch = true;
    watch.run(100);
    watch.raw.yellow = false;
    watch.run(1000);
    CHECK(watch.phase() == Phase::Off && watch.starts == 1);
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
            // Nothing was heard if they were pressed at about the same time.
            CHECK(gap > OpenMs || watch.opened_ms == 0);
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
    CHECK(!watch.session.blocked() && watch.starts == 1 && watch.phase() == Phase::Talking && !watch.open);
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
        watch.raw.yellow = held > TalkInput::TapMs;
        watch.run(100);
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
    CHECK(watch.phase() == Phase::Talking);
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
        watch.press(source, 500);
        CHECK(watch.open && watch.starts == 2);
    }
}

}  // namespace

int main()
{
    hold_talks_until_release();
    tap_opens_and_tap_closes();
    tap_and_hold_are_told_apart_at_the_limit();
    the_microphone_stays_open_from_press_to_hands_free();
    holding_the_closing_press_does_not_talk();
    pressing_during_the_tail_continues();
    bounce_is_ignored();
    touch_survives_short_gaps();
    touch_cooldown();
    a_second_input_changes_nothing();
    both_buttons_leave_and_cancel();
    nothing_starts_unless_the_computer_reads();
    ends_when_the_computer_stops_reading();
    losing_permission_needs_a_new_press();
    a_finger_still_down_from_the_launcher_starts_nothing();
    a_hand_on_the_rim_is_no_touch();
    a_stuck_button_is_cut();
    std::puts("ok");
}
