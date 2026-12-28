/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "track.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace eyes::play {

// The least and the greatest that a character may have for its settle pace (engine/kinds/habits.h).
inline constexpr float SettleLeast = 1.0f, SettleMost = 200.0f;

/**
 * @brief How long a description can last, from its beginning until nothing of it is left and nobody waits for it.
 *
 * A use of the power waits for its effects, so one that takes an hour holds the eye for an hour, and one whose value
 * creeps back to rest is never over. `eye_pace` is the least pace of the eyes that show it, as their characters say:
 * what is counted in that takes so much longer. The player never takes longer than this, and mostly less.
 *
 * What takes long is mostly the way back to rest, and how far that is says no target of a key: a value that goes fast
 * when a slow key takes it over swings far beyond. So the furthest and the fastest are carried on from key to key. On a
 * spring of the pace w, d away from its target and with the speed v, the value comes no further from the target than d
 * + v / (e * w), and gets no faster than v + w * d / e. After x / w of its way back there are (1 + x) * exp(-x) of d +
 * v / w left at most.
 */
inline float longest(const Effect& effect, float eye_pace = 1.0f)
{
    if (effect.moves.motion != Motion::None) return effect.moves.out + effect.moves.held.to + effect.moves.back;
    constexpr float E = 2.7182818f;
    const auto least  = [](const Pace& pace) { return pace.named == Character::None ? pace.number : SettleLeast; };
    const auto most   = [](const Pace& pace) { return pace.named == Character::None ? pace.number : SettleMost; };
    const auto pace    = [&](const Key& key) { return key.pace_per == Per::Pace ? key.pace * eye_pace : key.pace; };
    const auto seconds = [&](const Time& time) {
        const float length = time.times * time.varies.to;
        return time.per == Per::Pace ? length / eye_pace : length;
    };
    float whole = 0.0f, before = 0.0f;
    for (const Track& track : effect.tracks) {
        float last = 0.0f, held = 0.0f, slowest = std::numeric_limits<float>::infinity();
        std::array<float, MostKeys> to{};
        for (int at = 0; at < track.keys.count; ++at) {
            const Key& key      = track.keys[at];
            const float of_dice = std::max(std::fabs(key.to.of.from), std::fabs(key.to.of.to));
            to[at]              = std::fabs(key.to.times) * (key.to.like >= 0 ? to[key.to.like] : of_dice) +
                                  (key.to.less != Character::None ? 1.0f : 0.0f);
            last                = std::max(last, seconds(key.at));
            held                = std::max(held, key.held);
            // At this pace it goes back to rest: that of its way back, or its own if it is one that sends it there.
            if (key.held > 0.0f)
                slowest = std::min(slowest, least(key.back));
            else if (to[at] == 0.0f || settles(track))
                slowest = std::min(slowest, pace(key));
        }
        last += (track.follows ? before : 0.0f) + float(track.beats.to - 1) * seconds(track.every);
        before     = last;
        float tail = SettleEnd / slowest;
        if (!settles(track)) {
            float far = 0.0f, fast = 0.0f;
            const auto go = [&](float target, float slow_pace, float fast_pace) {
                const float way = far + target;
                far             = target + way + fast / (E * slow_pace);
                fast += fast_pace * way / E;
            };
            for (int beat = 0; beat < track.beats.to; ++beat)
                for (int at = 0; at < track.keys.count; ++at) {
                    const Key& key = track.keys[at];
                    go(to[at], pace(key), pace(key));
                    if (key.held > 0.0f) go(0.0f, least(key.back), most(key.back));
                }
            const float parts = std::log(std::max((far + fast / slowest) / track.gone, 1.0f));
            tail              = (parts + std::log(1.0f + parts) + 1.0f) / slowest;
        }
        const After& after = track.after;
        const Key& key     = track.keys[track.keys.count - 1];
        const float says = std::max({after.held, after.over, after.left}) / (after.per == Per::Key ? pace(key) : 1.0f);
        const float gone   = after.per == Per::Key ? after.left_gone / slowest : after.left_gone;
        whole              = std::max(whole, last + held + std::max({tail, says, gone}));
    }
    return whole;
}

}  // namespace eyes::play
