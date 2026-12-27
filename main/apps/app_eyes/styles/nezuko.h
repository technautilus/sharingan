/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the eye of Nezuko Kamado in Demon Slayer: Kimetsu no Yaiba, after stills of the anime. It
// says what it changes, and all else is the style of its pack, which is kimetsu.
#include "../engine/model/eye_design.h"

namespace eyes::feel {

// Her lids are those of her brother. Her line is blue black, as heavy as his over the iris and twice as heavy at the
// outer corner, where it leaves the eye as a lash that climbs. In the still, on the character page of the arc of
// Mugen Train, that lash is three times as long: here the round screen ends. The lower line is a little stronger than
// his. The small lashes at its ends are too small for a line.
inline constexpr Rgb LidLine        = {16, 20, 24};
inline constexpr float UpperLineIn  = 0.10f;
inline constexpr float UpperLine    = 0.32f;
inline constexpr float UpperLineOut = 0.22f;
inline constexpr float LowerLine    = 0.07f;
inline constexpr float TipOut       = 0.26f;
inline constexpr float TipOutDrop   = -0.38f;

inline constexpr Rgb Skin = {248, 224, 200};  // Paler than his, in the same still.

}  // namespace eyes::feel
