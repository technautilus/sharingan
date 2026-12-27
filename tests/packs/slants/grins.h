/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It fights with angry lids, and then it makes one of its gestures. It makes none by itself.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr After AfterShake  = After::Gesture;
inline constexpr float AngerMost   = 1.0f;
inline constexpr float WorryMost   = 1.0f;
inline constexpr float SmileMost   = 1.0f;
inline constexpr float FightSlant  = 0.7f;
inline constexpr Listed Gestures[] = {{"Moods"}};
inline constexpr Listed Effects[]  = {{"Glow"}};

}  // namespace eyes::feel
