/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It drifts by glances and is at home for less than half of its time, never blinks, glows by a gesture, and a tap puts
// it out. That is all of its answer: it holds nothing afterwards.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr float HoldFrom           = 0.4f;
inline constexpr float HoldTo             = 1.0f;
inline constexpr float JumpLeast          = 1.0f;  // A glance takes a second or more on its way.
inline constexpr float JumpEach           = 2.0f;
inline constexpr float SideFrom           = 0.2f;
inline constexpr float SideTo             = 1.0f;
inline constexpr float SideLockFrom       = 0.3f;
inline constexpr float SideLockTo         = 1.5f;
inline constexpr float TinyJump           = 0.0f;
inline constexpr float GestureEvery       = 4.0f;
inline constexpr float CastHoldFrom       = 0.0f;
inline constexpr float CastHoldTo         = 0.0f;
inline constexpr uint32_t GlanceOf        = 50;
inline constexpr uint32_t GestureOf       = 40;
inline constexpr uint32_t BlinkOf         = 0;
inline constexpr uint32_t BlinkEnds       = 0;
inline constexpr uint32_t BlinkBefore     = 0;
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest,            Does::Gesture, {{"Glow"}}},
    {On::Tap,             Does::Power, {{"Nightfall"}}},
    {On::ShakeLight,      Does::Disturbed},
    {On::AfterShakeLight, Does::Power, {{"Nightfall"}}},
};
// clang-format on
inline constexpr std::string_view Never[] = {"stares", "tires", "turns", "looks away"};

}  // namespace eyes::feel
