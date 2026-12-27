/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// An eye that gets bored when nobody comes, and more so the longer that lasts (engine/model/life.h). Built with the
// pack tests/packs/blinks.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <cmath>
#include <string>

using namespace eyes;

namespace {

static_assert(characters::Bored);
static_assert(Habits{}.away_most == 0);  // Whoever says nothing does not get bored.

constexpr int Lives = 120;

struct Watched {
    Life life;

    explicit Watched(uint32_t seed) : life(seed)
    {
        life.be(designs()[eye_named("sarada")]);
        while (!life.awake()) life.update(Refresh, true);
    }
    // How often its look goes away in this time. Its look never leaves you for anything else.
    int away(float seconds)
    {
        int times = 0;
        bool gone = false;
        for (float time = 0.0f; time < seconds; time += Refresh) {
            life.update(Refresh, true);
            const Look look = life.pose().look;
            const bool far  = std::hypot(look.x, look.y) > 0.08f;
            times += far && !gone, gone = far;
        }
        return times;
    }
};

// Left alone it looks away more and more often, and after BoredAfter not more than that.
void more_and_more()
{
    int first = 0, middle = 0, late = 0, later = 0;
    for (uint32_t seed = 1; seed <= Lives; ++seed) {
        Watched eye(seed);
        eye.life.cast();
        first += eye.away(20.0f);
        eye.away(20.0f);
        middle += eye.away(20.0f);
        eye.away(45.0f);
        late += eye.away(20.0f);
        eye.away(400.0f);
        later += eye.away(20.0f);
    }
    const std::string found = std::to_string(first) + ", " + std::to_string(middle) + ", " + std::to_string(late) +
                              ", " + std::to_string(later);
    need(late > 40, "left alone it looks away often: " + found);
    need(first * 3 < late && first < middle && middle < late, "and the more often the longer that lasts: " + found);
    need(std::abs(later - late) * 3 < late, "but it does not go on growing for ever: " + found);
}

// Whoever comes ends it: with a tap, a finger, shaking, or a key and all else that is no rest.
void somebody_comes()
{
    const auto after = [](auto comes) {
        int times = 0;
        for (uint32_t seed = 1; seed <= Lives; ++seed) {
            Watched eye(seed);
            eye.away(150.0f);
            while (std::hypot(eye.life.look().x, eye.life.look().y) > 0.02f) eye.life.update(Refresh, true);
            comes(eye.life);
            // What was on its way, and the answer. After a key it wakes anew, and looks around once.
            eye.life.update(Refresh, true);
            while (!eye.life.awake()) eye.life.update(Refresh, true);
            eye.away(6.0f);
            times += eye.away(14.0f);
        }
        return times;
    };
    const int alone      = after([](Life&) {});
    const auto need_less = [&](int times, const char* who) {
        need(times * 3 < alone, std::string(who) + " ends its boredom: it looks away " + std::to_string(times) +
                                    " times, and " + std::to_string(alone) + " times when nobody comes");
    };
    need_less(after([](Life& life) { life.cast(); }), "a tap");
    need_less(after([](Life& life) {
                  for (int i = 0; i < 30; ++i) life.touch({true, true, {0.0f, 0.0f}}), life.update(Refresh, true);
                  life.touch({});
              }),
              "a finger");
    need_less(after([](Life& life) {
                  for (int i = 0; i < 30; ++i) life.update(Refresh, true, 0.5f);
              }),
              "shaking");
    need_less(after([](Life& life) {
                  for (int i = 0; i < 30; ++i) life.update(Refresh, false);
              }),
              "a key");
}

}  // namespace

int main()
{
    more_and_more();
    somebody_comes();
    std::puts("ok");
}
