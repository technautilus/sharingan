/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The poses in which an eye is shown on a sheet: its lids in the style that it wears, and its look no further than its
// style and its character let it go. For tools/eyes_preview/gaze_preview.cpp, and for the tests.
#include "../main/apps/app_eyes/engine/model/life.h"
#include <algorithm>
#include <utility>
#include <vector>

namespace eyes {

// What a picture shows, and the pose.
inline std::vector<std::pair<const char*, Life::Pose>> poses_of(const EyeDesign& eye)
{
    constexpr float Apart = effects::afterimage.tracks[0].keys[0].to.times;  // The two images of an afterimage, at most.
    const Style& style    = styles::of(eye);
    const Habits& habits  = characters::of(eye);
    const float Lights    = habits.glare_light;  // In the glare its iris is so much lighter.
    const float U = style.upper_rest, L = style.lower_rest;
    // The looks are those of an eye that looks far. One that does not goes to the end of its own way.
    const float side = style.look_wide * habits.side_to;
    const float up = std::min(0.24f, style.look_up), down = std::min(0.30f, style.look_down);
    const float away = std::min(0.2f, 0.7f * style.look_down);
    // Of a fight, slantwise: seven tenths of the way to a side, and as much up or down.
    const float out = std::min(0.6f, 0.71f * style.look_wide), rise = std::min(0.35f, 0.71f * style.fight_up),
                fall = std::min(0.34f, 0.71f * style.fight_down);
    return {
        {"at rest", {.upper = U, .lower = L, .white = 1}},
        {"looks into the outer corner",
         {.look = {std::min(0.72f, side), -0.06f}, .upper = U, .lower = L, .follow = -0.06f, .white = 1}},
        {"looks into the inner corner",
         {.look = {-std::min(0.70f, side), 0.12f}, .upper = U, .lower = L, .follow = 0.12f, .white = 1}},
        {"looks up", {.look = {0.0f, -up}, .upper = U, .lower = L, .follow = -up, .white = 1}},
        {"looks down", {.look = {0.0f, down}, .upper = U, .lower = L, .follow = down, .white = 1}},
        {"the stare",
         {.upper = style.upper_wide,
          .lower = style.lower_wide,
          .white = 1,
          .near  = habits.stare_near,
          .tight = habits.stare_tight}},
        {"the glare", {.upper = U, .lower = L, .glare = 1, .bright = habits.glare_light, .white = 1}},
        {"half way to the glare", {.upper = U, .lower = L, .glare = 0.5f, .bright = 0.5f * habits.glare_light, .white = 1}},
        {"bored", {.upper = style.upper_bored, .lower = style.lower_bored, .white = 1}},
        {"half shut", {.upper = 0.55f, .lower = L, .white = 1, .press = 0.01f}},
        {"nearly shut", {.upper = 0.85f, .lower = L, .white = 1, .press = 0.02f}},
        {"bored, and looks away",
         {.look   = {std::min(0.45f, 0.6f * style.look_wide), away},
          .upper  = style.upper_bored,
          .lower  = style.lower_bored,
          .follow = away,
          .white  = 1}},
        {"alert", {.upper = style.upper_alert, .lower = style.lower_alert, .white = 1}},
        {"the fight, far right",
         {.look = {style.look_wide, 0.0f}, .upper = style.upper_alert, .lower = style.lower_alert, .white = 1}},
        {"the fight, far left",
         {.look = {-style.look_wide, 0.0f}, .upper = style.upper_alert, .lower = style.lower_alert, .white = 1}},
        {"the white comes up", {.upper = U, .lower = L, .white = 0.4f}},
        {"the fight, up",
         {.look   = {0.0f, -style.fight_up},
          .upper  = style.upper_alert,
          .lower  = style.lower_alert,
          .follow = -style.fight_up,
          .white  = 1}},
        {"the fight, down",
         {.look   = {0.0f, style.fight_down},
          .upper  = style.upper_alert,
          .lower  = style.lower_alert,
          .follow = style.fight_down,
          .white  = 1}},
        {"the fight, up and out",
         {.look = {out, -rise}, .upper = style.upper_alert, .lower = style.lower_alert, .follow = -rise, .white = 1}},
        {"the fight, down and in",
         {.look = {-out, fall}, .upper = style.upper_alert, .lower = style.lower_alert, .follow = fall, .white = 1}},
        {"the afterimage of the power",
         {.upper = style.upper_wide,
          .lower = style.lower_wide,
          .white = 1,
          .near  = habits.stare_near,
          .tight = habits.stare_tight,
          .split = Apart}},
        {"the afterimage, going together again",
         {.upper = style.upper_wide,
          .lower = style.lower_wide,
          .white = 1,
          .near  = habits.stare_near,
          .tight = habits.stare_tight,
          .split = 0.4f * Apart}},
        {"the glow of the power",
         {.upper = style.upper_wide,
          .lower = style.lower_wide,
          .white = 1,
          .near  = habits.stare_near,
          .tight = habits.stare_tight,
          .glow  = 1}},
        {"the glare glows", {.upper = U, .lower = L, .glare = 1, .bright = habits.glare_light, .white = 1, .glow = habits.glare_glow}},
        {"the eye glows by itself", {.upper = U, .lower = L, .glare = 0.2f, .bright = 0.2f * habits.glare_light, .white = 1, .glow = 0.6f}},
        {"the negative of the power", {.upper = U, .lower = L, .white = 1, .negative = {0.0f, 1.0f}}},
        {"the negative, as it bursts out", {.upper = U, .lower = L, .white = 1, .negative = {0.0f, 0.5f}}},
        {"the negative, as the picture comes back", {.upper = U, .lower = L, .white = 1, .negative = {0.5f, 1.0f}}},
        {"the blood of the power", {.upper = U, .lower = L, .white = 1, .blood = {0.0f, 1.0f}}},
        {"the blood, as it wells up", {.upper = U, .lower = L, .white = 1, .blood = {0.0f, 0.14f}}},
        {"the blood, as it runs", {.upper = U, .lower = L, .white = 1, .blood = {0.0f, 0.45f}}},
        {"the blood, as it runs off", {.upper = U, .lower = L, .white = 1, .blood = {0.55f, 1.0f}}},
        {"the blood below the stare",
         {.upper = style.upper_wide,
          .lower = style.lower_wide,
          .white = 1,
          .near  = habits.stare_near,
          .tight = habits.stare_tight,
          .blood = {0.0f, 1.0f}}},
        {"a smile", {.upper = U, .lower = L, .white = 1, .smile = 1}},
        {"a third of a smile", {.upper = U, .lower = L, .white = 1, .smile = 0.33f}},
        {"laughing with shut eyes", {.upper = 1, .lower = L, .white = 1, .smile = 1}},
        {"worried", {.upper = U, .lower = L, .white = 1, .slant = -1}},
        {"angry", {.upper = U, .lower = L, .white = 1, .slant = 1}},
    };
}

}  // namespace eyes
