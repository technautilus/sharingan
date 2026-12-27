/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests: the lens, styles/renzu.h, with WholeEye off. So nothing is drawn beside its iris, and the lids
// need only the columns in which that is seen. No style of the app has it off.
#define WholeEye WholeEyeOfTheLens
#include "../main/apps/app_eyes/styles/renzu.h"
#undef WholeEye

namespace eyes::feel {

inline constexpr bool WholeEye = false;

}  // namespace eyes::feel
