/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: what an eye of the size of eye_smallest.h is in the pack of the
// tests (tests/packs/three_sizes), written out as one complete style. A build that has it as its only style has a
// pattern of that size, and draws those eyes flat; the pack has a larger pattern and draws them on a ball that is
// smaller than it. The pictures of the whole eye are alike (tests/eye_sizes_test.cpp).
#define IrisSize IrisSizeOfSkinned
#include "eye_skinned.h"
#undef IrisSize
#include "eye_smallest.h"
