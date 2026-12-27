/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: what an eye with the bright ball is in the pack of the tests
// (tests/packs/three_styles), written out as one complete style. A build that has it as its only style draws those
// eyes with constants, and the pack draws them with variables: the pictures are the same.
#define White WhiteOfGentle
#define RimLine RimLineOfGentle
#define PressMost PressMostOfGentle
#define BallDeep BallDeepOfGentle
#include "../main/apps/app_eyes/styles/gentle.h"
#undef White
#undef RimLine
#undef PressMost
#undef BallDeep
#include "eye_bright_ball.h"
