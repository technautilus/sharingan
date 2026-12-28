/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It smiles a little when nothing happens, and laughs with shut lids. It does not smile in a fight, nor while it shows
// its power.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr float SmileMost = 0.8f;
inline constexpr float LaughMost = 1.0f;
inline constexpr float AngerMost = 0.6f;
inline constexpr float RestSmile = 0.25f;

// By itself it makes a gesture that smiles, worries and is angry.
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest, Does::Gesture, {{"Moods"}}},
};
// clang-format on
inline constexpr uint32_t GestureOf = 15;
inline constexpr float GestureEvery = 6.0f;

}  // namespace eyes::feel
