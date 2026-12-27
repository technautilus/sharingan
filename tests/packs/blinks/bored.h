/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It hardly ever loses interest while somebody is there, and often when nobody has come for long. It does nothing
// else that takes its look from you.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr bool Turns       = false;  // So a finger does not end its life, and only touches it.
inline constexpr int GlanceOf     = 0;
inline constexpr int AwayOf       = 2;
inline constexpr int AwayMost     = 35;
inline constexpr float BoredAfter = 100.0f;
inline constexpr int StareOf      = 0;
inline constexpr int EmberOf      = 0;

}  // namespace eyes::feel
