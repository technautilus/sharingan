/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: it says one thing, a size of its own, and leaves all else to the
// style of its pack. The eye is six tenths of the pattern of the pack of the tests (tests/packs/three_sizes): about as
// small beside it as the packs ask for. It is also near the smallest iris that a pack can have as its own, and the
// tests need such a pack to compare with: the room for the edges of an eye is made for the size of the pattern
// (EyeRaster::MaxLinks).

namespace eyes::feel {

inline constexpr float IrisSize = 0.27f;

}  // namespace eyes::feel
