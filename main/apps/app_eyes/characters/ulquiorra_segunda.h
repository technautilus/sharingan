/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: Ulquiorra in his second release, of Bleach. It says what it changes, and all else is the
// character of its pack, which is ulquiorra. His look stays on you and hardly ever goes anywhere else, and his power
// takes longer to come. What moves is his lids: every few seconds they sink a part of the way, hang there and come back
// slowly, and seldom they shut. So his stillness is seen as heaviness, and the watch does not look stopped.
#include "../engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GlanceOf       = 1;
inline constexpr int StareOf        = 3;
inline constexpr float HoldFrom     = 2.4f;  // With the lids on their way something moves every four to seven seconds.
inline constexpr float HoldTo       = 4.6f;
inline constexpr int LongOf         = 0;
inline constexpr float LidShut      = 0.45f;  // The lids sink in this time,
inline constexpr float LidHeld      = 0.30f;  // hang there,
inline constexpr float LidOpen      = 1.40f;  // and come up as if they were heavy.
inline constexpr int HalfOf         = 76;     // So often they sink only a part of the way,
inline constexpr float HalfFrom     = 0.35f;  // so far or further,
inline constexpr float HalfTo       = 0.60f;
inline constexpr int QuickOf        = 24;  // and else they shut, which takes a little less time.
inline constexpr float QuickFrom    = 0.55f;
inline constexpr float QuickTo      = 0.75f;
inline constexpr int SlowOf         = 0;
inline constexpr float TinyJump     = 0.0f;
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest,   Does::Gesture, {{"Sorrow"}}},
    // What his power shows: the light goes out. Seldom he is too fast to be followed.
    {On::Tap,    Does::Power, {{"Eclipse", 12}, {"Afterimage"}}},
    {On::Finger, Does::Nothing},  // He goes on looking at you.
};
// clang-format on
inline constexpr float CastHoldFrom = 1.40f;
inline constexpr float CastHoldTo   = 2.20f;

// What he does by himself, beside the heavy lids: for some seconds he is sad.
inline constexpr int GestureOf      = 22;
inline constexpr float GestureEvery = 26.0f;
inline constexpr float WorryMost    = 0.80f;

}  // namespace eyes::feel
