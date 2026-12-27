/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A character for the tests: that of the watch, but it never stares and never glows by itself. No character of the app
// has a share of none for either.
#define StareOf StareOfTheWatch
#define EmberOf EmberOfTheWatch
#include "../main/apps/app_eyes/characters/uchiha.h"
#undef StareOf
#undef EmberOf

namespace eyes::feel {

inline constexpr int StareOf = 0;
inline constexpr int EmberOf = 0;

}  // namespace eyes::feel
