/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: Tanjiro Kamado's, of Demon Slayer. An earnest, kind boy who takes in whoever is before him
// and comes back to them. He rests on you for a long time, his glances aside are short, and he never loses interest in
// you. Before he strikes he breathes: his lids open and the ball comes nearer. Shaken, he holds on to one point for
// longer than others do, and there is no light in his eye at any time. The page of his pack says where each of these
// comes from (packs/kimetsu/README.md). characters/uchiha.h says what each number is.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next, of a hundred times. He glances aside and is back at once; he does not lose interest, does not
// press on you with a stare, and his eye does not glow.
inline constexpr int GlanceOf = 24;
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 0;
inline constexpr int EmberOf  = 0;

// A blink: ordinary and whole.
inline constexpr float LidShut     = 0.075f;  // The lids come down in four or five pictures,
inline constexpr float LidHeld     = 0.045f;  // stay shut for three,
inline constexpr float LidOpen     = 0.17f;   // and open in ten.
inline constexpr float HoldFrom    = 4.0f;    // He rests on you for four to eight seconds,
inline constexpr float HoldTo      = 8.0f;
inline constexpr int TwiceOf       = 14;  // and one of so many blinks comes twice.
inline constexpr float BlinkVaries = 0.12f;
inline constexpr int QuickOf       = 12;
inline constexpr float QuickFrom   = 0.62f;
inline constexpr float QuickTo     = 0.80f;
inline constexpr int SlowOf        = 6;
inline constexpr float SlowFrom    = 1.30f;
inline constexpr float SlowTo      = 1.70f;
inline constexpr int HalfOf        = 0;  // No blink of his stops half way: nothing about him is lazy.
inline constexpr int BriefOf       = 6;
inline constexpr float BriefFrom   = 1.5f;
inline constexpr int LongOf        = 12;
inline constexpr float LongTo      = 11.0f;
inline constexpr int LongTwiceOf   = 5;

// The lids. They follow the ball promptly and open readily, but they are not torn open.
inline constexpr float FollowPace = 50.0f;
inline constexpr float SnapPace   = 60.0f;
inline constexpr float LidPace    = 22.0f;
inline constexpr float SettlePace = 6.0f;

// The look. A glance is short and not far, and he comes back to you.
inline constexpr float JumpLeast    = 0.030f;
inline constexpr float JumpEach     = 0.045f;
inline constexpr float BlinkJump    = 0.90f;
inline constexpr float BlinkDip     = 0.40f;
inline constexpr float DipTime      = 0.14f;
inline constexpr float PauseFrom    = 0.30f;
inline constexpr float PauseTo      = 0.60f;
inline constexpr float SideFrom     = 0.25f;
inline constexpr float SideTo       = 0.55f;
inline constexpr float SideLockFrom = 0.25f;
inline constexpr float SideLockTo   = 0.60f;
inline constexpr float TinyJump     = 0.028f;
inline constexpr float TinyFrom     = 0.60f;
inline constexpr float TinyTo       = 1.80f;
// He never loses interest and never stares by himself, so the times of those two are not said here.

// The power. First the breath in: the ball comes a little nearer and the lids open, every time. He is no Uchiha, and
// pays the same whatever kind of eye the table takes his for. It costs him an effort and does not tire him. The pattern
// does not draw together here: it does so only when he has the thread, and that is the effect.
inline constexpr float StareNear  = 0.030f;
inline constexpr float StareTight = 0.0f;
inline constexpr Power Powers[]   = {
    {0.45f, 0.25f, 4.4f, false},
    {0.45f, 0.25f, 4.4f, false},
    {0.45f, 0.25f, 4.4f, false},
    {0.45f, 0.25f, 4.4f, false},
};
inline constexpr float CastHoldFrom = 0.50f;  // The breath in.
inline constexpr float CastHoldTo   = 0.90f;
inline constexpr int OpenOf         = 100;  // His lids always open for it,
inline constexpr int StillOf        = 0;
inline constexpr float OpenLeast    = 0.80f;  // and nearly always as far.
inline constexpr float PaceVaries   = 0.05f;
inline constexpr float CastAgain    = 0.30f;
inline constexpr int FollowOf       = 4;  // One time in so many a second effect follows the first.

// What is around a use of its power: of four of them so many begin with a blink, and so many with a look aside. Of
// three so many end in a blink.
inline constexpr int BlinkBefore     = 1;
inline constexpr int AsideBefore     = 1;
inline constexpr int BlinkAfterPower = 2;

// Shaken. He fights: he holds one point for longer than others, is thrown off it and comes back to it, as in the rooms
// that turn, in episodes 11 to 13. His jumps are short in his own eye; three numbers make them seen in a round one. At
// the hardest he loses for half a second, with the white eye and the tiny pupil of the comic moments of his series, and
// is back with a whole blink. Afterwards he looks at you for a moment without a light.
// clang-format off
inline constexpr Event Events[] = {
    // A tap shows the four effects that the eyes of the pack share. The effects of its own are not built yet.
    {On::Tap,             Does::Power, {{"Afterimage"}, {"Glow"}, {"Heartbeat"}, {"Negative"}}},
    {On::ShakeLight,      Does::Fight},
    {On::AfterShakeLight, Does::Glare},
    {On::ShakeHard,       Does::KnockedOut},
};
// clang-format on
inline constexpr Sign KnockOut     = Sign::Pinpoint;
inline constexpr float KnockHeld   = 0.50f;
inline constexpr float HardFrom    = 0.80f;
inline constexpr float FightFrom   = 0.18f;
inline constexpr float FightUntil  = 0.08f;
inline constexpr float FightReach  = 2.3f;
inline constexpr float FightLids   = 0.40f;
inline constexpr float FightBall   = 0.05f;
inline constexpr int FightHome     = 50;
inline constexpr float LockFrom    = 0.22f;
inline constexpr float LockTo      = 0.55f;
inline constexpr float FightNear   = 0.40f;
inline constexpr float GlarePace   = 9.0f;
inline constexpr float GlareFrom   = 1.0f;
inline constexpr float GlareTo     = 1.6f;
inline constexpr float AlertTime   = 8.0f;
// While he fights his lids are angry by a part, until the look after it is over. He is kind, so it is not the whole.
inline constexpr float AngerMost   = 0.6f;
inline constexpr float FightSlant  = 1.0f;
inline constexpr float GlareGlow   = 0.0f;  // No light: no page that was opened for him has his eyes shine.
inline constexpr float GlareLight  = 0.0f;  // The iris is no lighter either when the lids narrow.

// His eye has an above and a below, and he stands straight again soon.
inline constexpr float UprightPace = 9.0f;

}  // namespace eyes::feel
