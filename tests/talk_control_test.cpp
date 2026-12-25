/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Runs on the computer:
//   clang++ -std=c++20 -Wall -Wextra -Imain tests/talk_control_test.cpp main/apps/app_talk/model/talk_control.cpp \
//       -o /tmp/talk_control_test && /tmp/talk_control_test
#include <apps/app_talk/model/talk_control.h>
#include <cstdio>
#include <cstdlib>

using model::TalkControl;
using Phase = TalkControl::Phase;

#define CHECK(condition)                                              \
    if (!(condition)) {                                               \
        std::printf("failed at line %d: %s\n", __LINE__, #condition); \
        std::exit(1);                                                 \
    }

namespace {

constexpr uint32_t StepMs = 5;  // As on the watch.

struct Watch {
    TalkControl control;
    // Starts just before the millisecond counter wraps.
    TalkControl::Input input{.now = UINT32_MAX - 100, .button = false, .allowed = true, .listening = true};
    TalkControl::Output output;
    int cues         = 0;
    uint32_t open_ms = 0;

    void run(uint32_t ms)
    {
        for (uint32_t t = 0; t < ms; t += StepMs) {
            input.now += StepMs;
            output = control.update(input);
            cues += output.cue;
            open_ms += output.open ? StepMs : 0;
        }
    }
    Phase phase() const
    {
        return control.phase();
    }
};

void press_and_release()
{
    Watch watch;
    watch.run(1000);
    CHECK(watch.phase() == Phase::Off && watch.cues == 0 && watch.open_ms == 0);

    watch.input.button = true;
    watch.run(StepMs + TalkControl::DebounceMs);
    CHECK(watch.phase() == Phase::Talking && watch.cues == 1 && !watch.output.open);
    watch.run(TalkControl::CueMs + TalkControl::CueSettleMs - StepMs);
    CHECK(!watch.output.open);
    watch.run(StepMs);
    CHECK(watch.output.open);

    watch.run(1000);
    watch.input.button = false;
    watch.run(StepMs + TalkControl::DebounceMs);
    CHECK(watch.phase() == Phase::Tail && watch.output.open);
    watch.run(TalkControl::TailMs - StepMs);
    CHECK(watch.output.open);
    watch.run(StepMs);
    CHECK(watch.phase() == Phase::Off && !watch.output.open && watch.cues == 1);
}

void bounce_is_ignored()
{
    Watch watch;
    for (int i = 0; i < 20; ++i) {
        watch.input.button = !watch.input.button;
        watch.run(StepMs);
    }
    CHECK(watch.phase() == Phase::Off && watch.cues == 0);
}

void press_during_the_tail_continues()
{
    Watch watch;
    watch.input.button = true;
    watch.run(500);
    for (int i = 0; i < 4; ++i) {
        watch.input.button = false;
        watch.run(100);
        CHECK(watch.phase() == Phase::Tail && watch.output.open);
        watch.input.button = true;
        watch.run(100);
        CHECK(watch.phase() == Phase::Talking && watch.output.open);
    }
    CHECK(watch.cues == 1);
}

void very_short_press_never_opens_early()
{
    Watch watch;
    watch.input.button = true;
    watch.run(20);
    watch.input.button = false;
    watch.run(1000);
    CHECK(watch.cues == 1 && watch.phase() == Phase::Off);
    CHECK(watch.open_ms <= TalkControl::TailMs);
}

void cue_waits_for_the_computer()
{
    Watch watch;
    watch.input.listening = false;
    watch.input.button    = true;
    watch.run(1000);
    CHECK(watch.cues == 0 && watch.phase() == Phase::Off);
    watch.input.listening = true;
    watch.run(StepMs);
    CHECK(watch.cues == 1 && watch.phase() == Phase::Talking && !watch.output.open);
    watch.run(200);
    CHECK(watch.output.open);

    watch.input.listening = false;
    watch.run(StepMs);
    CHECK(!watch.output.open && watch.phase() == Phase::Off);
}

void losing_permission_needs_a_new_press()
{
    Watch watch;
    watch.input.button = true;
    watch.run(500);
    watch.input.allowed = false;
    watch.run(StepMs);
    CHECK(!watch.output.open && watch.phase() == Phase::Off);
    watch.input.allowed = true;
    watch.run(1000);
    CHECK(watch.phase() == Phase::Off && watch.cues == 1);
    watch.input.button = false;
    watch.run(100);
    watch.input.button = true;
    watch.run(100);
    CHECK(watch.phase() == Phase::Talking && watch.cues == 2);
}

void stuck_button_is_cut()
{
    Watch watch;
    watch.input.button = true;
    watch.run(TalkControl::LimitMs);
    CHECK(watch.phase() == Phase::Talking);
    watch.run(100);
    CHECK(watch.phase() == Phase::LetGo && !watch.output.open);
    watch.run(TalkControl::LimitMs * 2);
    CHECK(watch.phase() == Phase::LetGo && watch.cues == 1);
    watch.input.button = false;
    watch.run(100);
    CHECK(watch.phase() == Phase::Off);
    watch.input.button = true;
    watch.run(200);
    CHECK(watch.output.open && watch.cues == 2);
}

}  // namespace

int main()
{
    press_and_release();
    bounce_is_ignored();
    press_during_the_tail_continues();
    very_short_press_never_opens_early();
    cue_waits_for_the_computer();
    losing_permission_needs_a_new_press();
    stuck_button_is_cut();
    std::puts("ok");
}
