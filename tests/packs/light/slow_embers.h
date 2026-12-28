/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It glows by itself as embers.h does. Its light comes at a quarter of that pace, and goes at half of it.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GlanceOf        = 0;  // All of them together are 90 of a hundred times at most.
inline constexpr int AwayOf          = 0;
inline constexpr int StareOf         = 0;
inline constexpr int EmberOf         = 90;
inline constexpr float EmberEvery    = 0.0f;
inline constexpr float EmberHeldFrom = 6.0f;
inline constexpr float EmberHeldTo   = 6.0f;
inline constexpr float EmberOutFrom  = 8.0f;
inline constexpr float EmberOutTo    = 8.0f;
inline constexpr float GlowIn        = 1.25f;
inline constexpr float GlowOut       = 1.10f;

}  // namespace eyes::feel
