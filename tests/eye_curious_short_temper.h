/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A character for the tests, which no part of the app has: what an eye with the short temper is in the pack of the tests
// (tests/packs/three_characters), written out as one complete character. A build that has it as its only character has
// its numbers as constants, and the pack has them as variables: the eyes live the same life.
#define GlanceOf GlanceOfOfCurious
#define StareEvery StareEveryOfCurious
#define StareNear StareNearOfCurious
#define StareTight StareTightOfCurious
#define SettlePace SettlePaceOfCurious
#define EmberOf EmberOfOfCurious
#define Powers PowersOfCurious
#include "../main/apps/app_eyes/characters/curious.h"
#undef GlanceOf
#undef StareEvery
#undef StareNear
#undef StareTight
#undef SettlePace
#undef EmberOf
#undef Powers
#include "eye_short_temper.h"
