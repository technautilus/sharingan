/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Runs on the computer:
//   c++ -std=c++20 -O1 -Wall -Wextra -fsanitize=address,undefined -Icomponents/mooncake-ui/include \
//       tests/talk_press_test.cpp components/mooncake-ui/src/core/animator.cc -o /tmp/talk_press_test && \
//       /tmp/talk_press_test
#include "../main/apps/app_talk/view/press_gather.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>

using talk::Mode;
using talk::PressGather;
using talk::State;

#define CHECK(condition)                                                         \
    if (!(condition)) {                                                          \
        std::printf("%s: line %d failed: %s\n", __func__, __LINE__, #condition); \
        std::exit(1);                                                            \
    }

using talk::theme::PressMs;

namespace {

constexpr uint32_t FrameMs = 4;  // Finer than the screen, so that a jump cannot hide in a step.

struct Picture {
    PressGather gather;
    State state{.mode = Mode::Ready};
    float speed   = 0.0f;  // Per millisecond.
    float highest = 0.0f;

    explicit Picture(Mode mode, float listening = 0.5f) : gather(listening)
    {
        state.mode = mode;
        run(100);
    }
    void run(uint32_t ms)
    {
        for (uint32_t t = 0; t < ms; t += FrameMs) {
            const float before = gather.value();
            gather.update(state, FrameMs);
            const float now = (gather.value() - before) / FrameMs;
            // The strongest pull is 1.25 * 900 per second squared, so neither place nor speed can jump.
            CHECK(std::fabs(now - speed) < 0.0065f && std::fabs(now) < 0.02f);
            speed   = now;
            highest = std::max(highest, gather.value());
        }
    }
    void press(uint32_t ms)
    {
        state.pressing = true;
        run(ms);
        state.pressing = false;
    }
};

void answers_in_the_first_frame()
{
    for (const Mode mode : {Mode::Ready, Mode::HandsFree, Mode::Tail}) {
        Picture picture(mode);
        CHECK(picture.gather.value() == 0.0f);
        picture.state.pressing = true;
        picture.gather.update(picture.state, 16);
        CHECK(picture.gather.value() > 0.02f);
    }
}

void gathers_until_it_is_decided()
{
    Picture picture(Mode::Ready);
    picture.state.pressing = true;
    float before           = 0.0f;
    for (int t = 0; t < int(PressMs); t += FrameMs) {
        picture.run(FrameMs);
        CHECK(picture.gather.value() > before);
        before = picture.gather.value();
    }
    CHECK(before > 0.85f && before < 1.0f);

    Picture listening(Mode::HandsFree);
    listening.press(PressMs);
    CHECK(listening.gather.value() > 0.42f && listening.gather.value() < 0.5f);
}

void flows_on_whatever_becomes_of_it()
{
    for (const Mode from : {Mode::Ready, Mode::HandsFree}) {
        for (uint32_t ms = FrameMs; ms <= PressMs; ms += FrameMs) {
            // A tap, a hold, a cancelled press, the cable pulled, and leaving.
            for (const Mode to :
                 {from == Mode::Ready ? Mode::HandsFree : Mode::Ready, Mode::Talking, from, Mode::NotConnected}) {
                Picture picture(from);
                picture.press(ms);
                const float decided = picture.gather.value();
                picture.state.mode  = to;
                picture.run(40);
                // A hold goes on gathering.
                CHECK(to != Mode::Talking || !(decided > 0.05f) || picture.gather.value() > decided);
                picture.run(1000);
                CHECK(picture.gather.value() == 0.0f && picture.highest < 1.25f);
            }
            Picture leaving(from);
            leaving.press(ms);
            leaving.state.pressing = true;
            leaving.state.leaving  = true;
            leaving.run(1000);
            CHECK(leaving.gather.value() == 0.0f);
        }
    }
}

void a_quick_tap_can_be_seen()
{
    Picture picture(Mode::Ready);
    picture.press(50);
    picture.state.mode = Mode::HandsFree;
    picture.run(1000);
    CHECK(picture.highest > 0.25f);
}

void nothing_moves_where_a_press_does_nothing()
{
    for (const Mode mode : {Mode::Starting, Mode::Failed, Mode::NotConnected, Mode::Talking, Mode::LetGo}) {
        Picture picture(mode);
        picture.press(PressMs);
        CHECK(picture.highest == 0.0f);
    }
    Picture still(Mode::HandsFree, 0.0f);
    still.press(PressMs);
    CHECK(still.highest == 0.0f);
}

}  // namespace

int main()
{
    answers_in_the_first_frame();
    gathers_until_it_is_decided();
    flows_on_whatever_becomes_of_it();
    a_quick_tap_can_be_seen();
    nothing_moves_where_a_press_does_nothing();
    std::puts("ok");
}
