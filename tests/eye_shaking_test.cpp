/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What starts a fight of the eye and what does not, with movements that are made up from how strong and how fast they
// are.
//
//   c++ -std=c++20 -Wall -Wextra tests/eye_shaking_test.cpp -o build/eye_shaking_test && build/eye_shaking_test
#undef NDEBUG
#include "../main/apps/app_eyes/engine/model/shaking.h"
#include <cassert>
#include <cstdio>
#include <functional>

using eyes::Shaking;
namespace feel = eyes::feel;

namespace {

constexpr float Pi      = 3.14159265f;
constexpr float Refresh = 0.016822f;

using Movement = std::function<Shaking::Motion(float time)>;

struct Seen {
    float begins = -1.0f, ends = -1.0f;  // Seconds, or -1.
    float strongest = 0.0f;
};

// Rest for a second, then the movement for some seconds, then rest. The sensor has noise and gives a new value a hundred
// times a second.
Seen watch(const Movement& movement, float lasts, float phase = 0.0f, const std::function<bool(float)>& used = {})
{
    Shaking shaking;
    Seen seen;
    uint32_t random = 12345;
    const auto noise = [&](float size) {
        random ^= random << 13, random ^= random >> 17, random ^= random << 5;
        return size * (float(random >> 8) / 8388608.0f - 1.0f);
    };
    for (float t = -1.0f + phase * Refresh; t < lasts + 2.0f; t += Refresh) {
        const float sampled = std::floor(t * 100.0f) / 100.0f;
        Shaking::Motion m{{0.0f, 0.3f, 0.954f}, {}};
        if (sampled >= 0.0f && sampled < lasts) {
            const auto moved = movement(sampled);
            for (int i = 0; i < 3; ++i) m.force[i] += moved.force[i], m.turn[i] += moved.turn[i];
        }
        for (float& f : m.force) f = std::clamp(f + noise(0.01f), -4.0f, 4.0f);  // What the sensor can tell.
        for (float& w : m.turn) w = std::clamp(w + noise(1.0f), -2000.0f, 2000.0f);
        shaking.update(Refresh, m, used && used(t));
        assert((shaking.strength() > 0.0f) == shaking.shaken());
        if (shaking.shaken() && seen.begins < 0.0f) seen.begins = t;
        if (shaking.shaken()) seen.ends = t, seen.strongest = std::max(seen.strongest, shaking.strength());
    }
    return seen;
}

Movement push(float g, float hertz, std::array<float, 3> way = {1.0f, 0.0f, 0.0f})
{
    return [=](float t) {
        const float f = g * std::sin(2.0f * Pi * hertz * t);
        return Shaking::Motion{{f * way[0], f * way[1], f * way[2]}, {}};
    };
}
Movement twist(float degrees, float hertz)
{
    return [=](float t) {
        // The hand turns around a point beside the watch: that pushes it a little, too.
        return Shaking::Motion{{0.0f, 0.15f * std::sin(2.0f * Pi * hertz * t), 0.0f},
                               {0.0f, 0.0f, degrees * std::cos(2.0f * Pi * hertz * t)}};
    };
}
// A short push that dies away: a knock, a step or a key.
float knock(float t, float lasts)
{
    return t < 0.0f ? 0.0f : std::exp(-t / lasts) * std::cos(2.0f * Pi * t / (4.0f * lasts));
}

void shakes()
{
    float slowest = 0.0f, longest = 0.0f, weakest = 1.0f;
    for (const float hertz : {2.2f, 3.0f, 4.0f, 5.0f, 6.5f}) {
        for (int kind = 0; kind < 4; ++kind) {
            for (int phase = 0; phase < 8; ++phase) {
                const Movement movement = kind == 0   ? push(1.2f, hertz)
                                          : kind == 1 ? push(2.5f, hertz, {0.6f, 0.5f, 0.62f})
                                          : kind == 2 ? push(1.0f, hertz, {0.0f, 0.0f, 1.0f})
                                                      : twist(400.0f, hertz);
                const Seen seen = watch(movement, 2.0f, phase / 8.0f);
                assert(seen.begins >= 0.0f && seen.ends > 1.7f);
                // Three strokes are a turn and a quarter of the movement.
                assert(seen.begins < 1.35f / hertz + 0.05f);
                if (hertz >= 4.0f) slowest = std::max(slowest, seen.begins);
                longest = std::max(longest, seen.ends - 2.0f);
                weakest = std::min(weakest, seen.strongest);
            }
        }
    }
    std::printf("shaking to and fro four times a second: seen after at most %.2f s; it is over after at most %.2f s\n",
                slowest, longest);
    assert(slowest <= 0.35f && longest <= 0.40f && weakest >= feel::FightFrom);

    const float weak = watch(push(0.9f, 4.0f), 2.0f).strongest, hard = watch(push(3.0f, 5.0f), 2.0f).strongest;
    std::printf("weak shaking counts %.2f, hard shaking %.2f\n", weak, hard);
    assert(weak < 0.4f && hard > 0.8f);
}

void everything_else()
{
    const auto never = [](const char* name, const Movement& movement, float lasts) {
        for (int phase = 0; phase < 8; ++phase) {
            const Seen seen = watch(movement, lasts, phase / 8.0f);
            if (seen.begins >= 0.0f) std::printf("%s starts a fight after %.2f s\n", name, seen.begins);
            assert(seen.begins < 0.0f);
        }
    };
    never("lying still", [](float) { return Shaking::Motion{}; }, 5.0f);
    // An arm that swings, and a step twice as often.
    never("walking", [](float t) {
        const float swing = 2.0f * Pi * 0.95f * t, step = std::fmod(t, 0.526f);
        return Shaking::Motion{{0.35f * std::sin(swing), 0.25f * std::cos(2.0f * swing), 0.6f * knock(step, 0.03f)},
                               {30.0f * std::sin(swing), 150.0f * std::cos(swing), 40.0f * std::sin(2.0f * swing)}};
    }, 10.0f);
    // Turned to be looked at: up in 0.4 s, and down again after a while.
    never("turning the wrist", [](float t) {
        const auto part = [](float at) { return std::clamp(at / 0.4f, 0.0f, 1.0f); };
        const float up = part(t) - part(t - 1.5f), way = t < 1.0f ? t : t - 1.5f;
        const bool moves = way >= 0.0f && way < 0.4f;
        const float side = t < 1.0f ? 1.0f : -1.0f, angle = up * Pi / 2.0f;
        const float speed = moves ? side * 225.0f * (1.0f - std::cos(2.0f * Pi * way / 0.4f)) : 0.0f;
        const float start = moves ? side * 0.8f * std::sin(2.0f * Pi * way / 0.4f) : 0.0f;
        return Shaking::Motion{{std::sin(angle) + start, 0.0f, std::cos(angle) - 1.0f}, {0.0f, speed, 0.0f}};
    }, 3.0f);
    never("a knock", [](float t) { return Shaking::Motion{{0.0f, 0.0f, 3.5f * knock(t - 0.1f, 0.006f)}, {}}; }, 1.0f);
    never("knocks five times a second", [](float t) {
        return Shaking::Motion{{0.0f, 0.0f, 2.5f * knock(std::fmod(t, 0.2f), 0.006f)}, {}};
    }, 3.0f);
    never("something that rattles, to one side and to the other", [](float t) {
        const float side = std::fmod(t, 0.2f) < 0.1f ? 1.0f : -1.0f;
        return Shaking::Motion{{side * 2.5f * knock(std::fmod(t, 0.1f), 0.006f), 0.0f, 0.0f}, {}};
    }, 3.0f);
    never("typing on the table", [](float t) {
        return Shaking::Motion{{0.0f, 0.05f * knock(std::fmod(t, 0.09f), 0.01f), 0.3f * knock(std::fmod(t, 0.13f), 0.01f)}, {}};
    }, 5.0f);
    never("a car", [](float t) {
        return Shaking::Motion{{0.10f * std::sin(9.0f * t), 0.12f * std::sin(13.0f * t), 0.3f * std::sin(11.0f * t)}, {}};
    }, 10.0f);
    never("put down on the table", [](float t) {
        return Shaking::Motion{{0.0f, 0.0f, 2.0f * knock(t - 0.5f, 0.012f)}, {120.0f * knock(t - 0.5f, 0.05f), 0.0f, 0.0f}};
    }, 2.0f);
    // One flick and its stop.
    never("one flick to and fro", push(2.0f, 3.0f), 1.0f / 3.0f);
}

// A key or a finger: nothing counts while it is there and for a moment afterwards, but shaking goes on after that.
void in_use()
{
    const auto used = [](float t) { return t >= 0.5f && t < 1.0f; };
    Seen seen       = watch(push(2.0f, 4.0f), 0.9f, 0.0f, [](float t) { return t >= -0.5f && t < 0.9f; });
    assert(seen.begins < 0.0f);
    seen = watch([&](float t) { return t < 1.0f ? Shaking::Motion{} : push(2.0f, 4.0f)(t); }, 3.0f, 0.0f, used);
    assert(seen.begins > 1.0f + feel::ShakeWait);
}

}  // namespace

int main()
{
    shakes();
    everything_else();
    in_use();
    std::puts("ok");
}
