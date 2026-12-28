/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "answers.h"
#include "character.h"
#include <array>
#include <cstddef>
#include <cstdint>

// What a file of characters/ says, as one value: the life holds a character so, and reads no number from a file. A file
// is one way to write it; characters.h makes the values of a build from the files that its pack names.
//
// One line for each number of a character: its number in the table of fields, which is never used for anything else;
// its type; its name in the value; its name in a file of characters/, and the engine's own number; its unit, the least
// and the greatest that it may be, and what it is. The value, its table, the engine's own numbers and the reading of a
// file are all made from these lines, so they cannot disagree. What the power costs comes before them, and is not in
// the list: it is four numbers for each of the four kinds of eye (character.h).
//
// A new number is a new line, at the end and with the next number of the table. Its own number of the engine is the one
// that means "as before", and no file of characters/ has to change. Is it a trait, which not everybody has, then "as
// before" is said by the files of those who had it, and its own number is that of nobody.
#define EYES_HABITS(number)                                                                                            \
    number(17, uint32_t, glance_of, GlanceOf, 20, Hundred, 0, 90,                                                      \
           "Of a hundred times that it decides what comes next, so often it glances aside")                            \
    number(18, uint32_t, away_of, AwayOf, 0, Hundred, 0, 90,                                                           \
           "So often it loses interest. Not while it is still awake after a fight")                                    \
    number(19, uint32_t, stare_of, StareOf, 0, Hundred, 0, 90,                                                         \
           "So often it stares. Not sooner than stare_every after the last one")                                       \
    number(20, uint32_t, ember_of, EmberOf, 0, Hundred, 0, 90,                                                         \
           "So often it glows by itself. Not sooner than ember_every")                                                 \
    number(21, float, lid_shut, LidShut, 0.085f, Seconds, 0.01f, 3.0f,                                                 \
           "A blink: the lids shut in this time")                                                                      \
    number(22, float, lid_held, LidHeld, 0.05f, Seconds, 0.0f, 10.0f,                                                  \
           "They stay shut so long")                                                                                   \
    number(23, float, lid_open, LidOpen, 0.20f, Seconds, 0.01f, 5.0f,                                                  \
           "They open in this time")                                                                                   \
    number(24, float, hold_from, HoldFrom, 2.5f, Seconds, 0.0f, 120.0f,                                                \
           "It rests on you so long before it blinks, or longer")                                                      \
    number(25, float, hold_to, HoldTo, 6.5f, Seconds, 0.0f, 120.0f,                                                    \
           "It rests on you so long at most, but for a long look")                                                     \
    number(26, uint32_t, twice_of, TwiceOf, 12, OneOf, 1, 1000,                                                        \
           "One of so many blinks comes twice")                                                                        \
    number(27, float, blink_varies, BlinkVaries, 0.14f, Part, 0.0f, 0.9f,                                              \
           "A blink takes this part more or less time")                                                                \
    number(28, uint32_t, quick_of, QuickOf, 10, Hundred, 0, 100,                                                       \
           "Of a hundred blinks so many are quick")                                                                    \
    number(29, float, quick_from, QuickFrom, 0.60f, Times, 0.1f, 2.0f,                                                 \
           "A quick blink takes so many times the time of a blink, or more")                                           \
    number(30, float, quick_to, QuickTo, 0.78f, Times, 0.1f, 2.0f,                                                     \
           "A quick blink takes so many times that time at most")                                                      \
    number(31, uint32_t, slow_of, SlowOf, 10, Hundred, 0, 100,                                                         \
           "Of a hundred blinks so many are slow and heavy")                                                           \
    number(32, float, slow_from, SlowFrom, 1.45f, Times, 0.1f, 10.0f,                                                  \
           "A slow blink takes so many times the time of a blink, or more")                                            \
    number(33, float, slow_to, SlowTo, 2.10f, Times, 0.1f, 10.0f,                                                      \
           "A slow blink takes so many times that time at most")                                                       \
    number(34, uint32_t, half_of, HalfOf, 5, Hundred, 0, 100,                                                          \
           "Of a hundred blinks so many go only a part of the way")                                                    \
    number(35, float, half_from, HalfFrom, 0.45f, Part, 0.0f, 1.0f,                                                    \
           "So far the lid comes down in one of those, of the way to shut, or further")                                \
    number(36, float, half_to, HalfTo, 0.72f, Part, 0.0f, 1.0f,                                                        \
           "So far it comes down at most")                                                                             \
    number(37, uint32_t, brief_of, BriefOf, 8, Hundred, 0, 100,                                                        \
           "Of a hundred times that it rests on you, so often it blinks again after a moment")                         \
    number(38, float, brief_from, BriefFrom, 0.7f, Seconds, 0.0f, 120.0f,                                              \
           "That moment is so long or longer, up to hold_from")                                                        \
    number(39, uint32_t, long_of, LongOf, 8, Hundred, 0, 100,                                                          \
           "Of a hundred times that it rests on you, so often it looks for a long time")                               \
    number(40, float, long_to, LongTo, 9.5f, Seconds, 0.0f, 600.0f,                                                    \
           "A long look takes so long at most, from hold_to on")                                                       \
    number(41, uint32_t, long_twice_of, LongTwiceOf, 4, OneOf, 1, 1000,                                                \
           "One of so many blinks after a long look comes twice")                                                      \
    number(42, float, follow_pace, FollowPace, 45.0f, Pace, 1.0f, 200.0f,                                              \
           "How fast the lids follow the ball up and down")                                                            \
    number(43, float, snap_pace, SnapPace, 45.0f, Pace, 1.0f, 200.0f,                                                  \
           "How fast the lids fly open")                                                                               \
    number(44, float, lid_pace, LidPace, 20.0f, Pace, 1.0f, 200.0f,                                                    \
           "How fast the lids change in the ordinary way, and a light goes out that is cut short")                     \
    number(45, float, settle_pace, SettlePace, 7.0f, Pace, 1.0f, 200.0f,                                               \
           "How fast lids and ball come back from the stare")                                                          \
    number(46, float, jump_least, JumpLeast, 0.030f, Seconds, 0.005f, 1.0f,                                            \
           "The smallest jump of the look takes this time")                                                            \
    number(47, float, jump_each, JumpEach, 0.040f, Seconds, 0.0f, 2.0f,                                                \
           "A jump takes so much longer for each radius of the iris that it goes")                                     \
    number(48, float, blink_jump, BlinkJump, 0.80f, Iris, 0.0f, 100.0f,                                                \
           "A jump this far or further may have a small blink at its start")                                           \
    number(49, float, blink_dip, BlinkDip, 0.55f, Part, 0.0f, 1.0f,                                                    \
           "That blink closes the lid this far")                                                                       \
    number(50, float, dip_time, DipTime, 0.15f, Seconds, 0.01f, 5.0f,                                                  \
           "It takes this time, down and up")                                                                          \
    number(51, float, pause_from, PauseFrom, 0.25f, Seconds, 0.0f, 60.0f,                                              \
           "Between the first blink and the glance after it, or longer")                                               \
    number(52, float, pause_to, PauseTo, 0.50f, Seconds, 0.0f, 60.0f,                                                  \
           "That pause at most")                                                                                       \
    number(53, float, side_from, SideFrom, 0.30f, Part, 0.0f, 1.0f,                                                    \
           "A calm glance goes this part of the way to the corner, or further")                                        \
    number(54, float, side_to, SideTo, 0.60f, Part, 0.0f, 1.0f,                                                        \
           "It goes this part of that way at most")                                                                    \
    number(55, float, side_lock_from, SideLockFrom, 0.40f, Seconds, 0.0f, 60.0f,                                       \
           "It stays there so long or longer")                                                                         \
    number(56, float, side_lock_to, SideLockTo, 1.10f, Seconds, 0.0f, 60.0f,                                           \
           "It stays there so long at most")                                                                           \
    number(57, float, tiny_jump, TinyJump, 0.035f, Iris, 0.0f, 0.1f,                                                   \
           "While the look holds a point it makes tiny jumps, so far at most")                                         \
    number(58, float, tiny_from, TinyFrom, 0.45f, Seconds, 0.0f, 60.0f,                                                \
           "The next tiny jump comes after this time or later")                                                        \
    number(59, float, tiny_to, TinyTo, 1.40f, Seconds, 0.0f, 60.0f,                                                    \
           "It comes after this time at most")                                                                         \
    number(60, float, away_from, AwayFrom, 0.9f, Seconds, 0.0f, 60.0f,                                                 \
           "An eye that loses interest looks away in this time, or more slowly")                                       \
    number(61, float, away_to, AwayTo, 1.5f, Seconds, 0.0f, 60.0f,                                                     \
           "It takes this time for that at most")                                                                      \
    number(62, float, away_held_from, AwayHeldFrom, 0.6f, Seconds, 0.0f, 60.0f,                                        \
           "It stays away so long or longer")                                                                          \
    number(63, float, away_held_to, AwayHeldTo, 1.8f, Seconds, 0.0f, 60.0f,                                            \
           "It stays away so long at most")                                                                            \
    number(64, float, stare_from, StareFrom, 0.9f, Seconds, 0.0f, 60.0f,                                               \
           "A stare lasts so long or longer")                                                                          \
    number(65, float, stare_to, StareTo, 1.5f, Seconds, 0.0f, 60.0f,                                                   \
           "A stare lasts so long at most")                                                                            \
    number(66, float, stare_near, StareNear, 0.0f, Part, 0.0f, 0.1f,                                                   \
           "In the stare the ball comes this part nearer")                                                             \
    number(67, float, stare_tight, StareTight, 0.0f, Part, 0.0f, 0.1f,                                                 \
           "In the stare the pattern draws together by this part")                                                     \
    number(68, float, stare_every, StareEvery, 18.0f, Seconds, 0.0f, 3600.0f,                                          \
           "It does not stare by itself more often than this")                                                         \
    number(69, float, cast_hold_from, CastHoldFrom, 0.30f, Seconds, 0.0f, 10.0f,                                       \
           "The stare before the power takes so long or longer")                                                       \
    number(70, float, cast_hold_to, CastHoldTo, 0.80f, Seconds, 0.0f, 10.0f,                                           \
           "That stare takes so long at most")                                                                         \
    number(71, uint32_t, open_of, OpenOf, 0, Hundred, 0, 100,                                                          \
           "Of a hundred times that it uses its power, so often its lids open for it")                                 \
    number(72, uint32_t, still_of, StillOf, 100, Hundred, 0, 100,                                                      \
           "So often they hardly move. The other times they narrow")                                                   \
    number(73, float, open_least, OpenLeast, 0.25f, Part, 0.0f, 1.0f,                                                  \
           "Lids that open do it by this part of what its kind of eye opens them, or more")                            \
    number(74, float, still_most, StillMost, 0.0f, Part, 0.0f, 1.0f,                                                   \
           "Lids that hardly move open by this part of it at most")                                                    \
    number(75, float, still_hold, StillHold, 0.5f, Times, 0.0f, 2.0f,                                                  \
           "With such lids the stare before the power takes so many times its time")                                   \
    number(76, float, narrow_weak, NarrowWeak, 0.80f, Part, 0.0f, 1.0f,                                                \
           "Lids that narrow go so far on the way to the glare at most, for an eye that would open them all the way")  \
    number(77, float, narrow_strong, NarrowStrong, 0.22f, Part, 0.0f, 1.0f,                                            \
           "They go so far at most for an eye that would not open them")                                               \
    number(78, float, narrow_least, NarrowLeast, 0.45f, Part, 0.0f, 1.0f,                                              \
           "They go by this part of that, or more")                                                                    \
    number(79, float, pace_varies, PaceVaries, 0.08f, Part, 0.0f, 0.9f,                                                \
           "Each time it uses its power this part faster or slower")                                                   \
    number(80, float, cast_every, CastEvery, 45.0f, Seconds, 0.0f, 3600.0f,                                            \
           "It does not use its power by itself more often than this")                                                 \
    number(81, uint32_t, cast_of, CastOf, 2, OneOf, 1, 1000,                                                           \
           "After that time one of so many stares goes on to the power")                                               \
    number(82, float, cast_again, CastAgain, 0.20f, Seconds, 0.0f, 60.0f,                                              \
           "A tap counts again so long after the power has been used")                                                 \
    number(83, float, fight_from, FightFrom, 0.15f, Part, 0.01f, 1.0f,                                                 \
           "It answers when the watch is shaken so hard: 0 not at all, 1 as hard as can be")                           \
    number(84, float, fight_until, FightUntil, 0.08f, Part, 0.001f, 1.0f,                                              \
           "It does so until the shaking is weaker than this")                                                         \
    number(85, float, lock_from, LockFrom, 0.10f, Seconds, 0.0f, 10.0f,                                                \
           "In a fight the look stays on a point so long when the shaking is hardest")                                 \
    number(86, float, lock_to, LockTo, 0.35f, Seconds, 0.0f, 10.0f,                                                    \
           "It stays there so long when the shaking is weakest")                                                       \
    number(87, float, fight_near, FightNear, 0.55f, Part, 0.0f, 1.0f,                                                  \
           "With the weakest shaking its jumps go this part of the way to the corners")                                \
    number(88, float, glare_pace, GlarePace, 8.0f, Pace, 1.0f, 200.0f,                                                 \
           "How fast the lids narrow to the glare after a fight")                                                      \
    number(89, float, glare_from, GlareFrom, 1.4f, Seconds, 0.0f, 60.0f,                                               \
           "They hold the glare so long or longer")                                                                    \
    number(90, float, glare_to, GlareTo, 2.4f, Seconds, 0.0f, 60.0f,                                                   \
           "They hold it so long at most")                                                                             \
    number(91, float, alert_time, AlertTime, 9.0f, Seconds, 0.0f, 600.0f,                                              \
           "So long after a fight it stays more awake: wider, and less patient")                                       \
    number(92, float, glare_glow, GlareGlow, 0.0f, Part, 0.0f, 1.0f,                                                   \
           "In the glare it glows so much")                                                                            \
    number(93, float, ember_every, EmberEvery, 60.0f, Seconds, 0.0f, 3600.0f,                                          \
           "It does not glow by itself more often than this")                                                          \
    number(94, float, ember_from, EmberFrom, 0.45f, Part, 0.0f, 1.0f,                                                  \
           "By itself it glows so much or more")                                                                       \
    number(95, float, ember_to, EmberTo, 0.75f, Part, 0.0f, 1.0f,                                                      \
           "By itself it glows so much at most")                                                                       \
    number(96, float, ember_held_from, EmberHeldFrom, 1.4f, Seconds, 0.0f, 60.0f,                                      \
           "It holds that light so long or longer, with the time in which it comes")                                   \
    number(97, float, ember_held_to, EmberHeldTo, 2.6f, Seconds, 0.0f, 60.0f,                                          \
           "It holds that light so long at most")                                                                      \
    number(98, float, ember_out_from, EmberOutFrom, 1.5f, Seconds, 0.0f, 60.0f,                                        \
           "The blink that ends it comes so long after that or later")                                                 \
    number(99, float, ember_out_to, EmberOutTo, 2.3f, Seconds, 0.0f, 60.0f,                                            \
           "That blink comes so long after it at most")                                                                \
    number(100, float, ember_narrow, EmberNarrow, 0.35f, Part, 0.0f, 1.0f,                                             \
           "While it glows its lids narrow so far on the way to the glare at most")                                    \
    number(101, float, upright_pace, UprightPace, 6.0f, Pace, 1.0f, 20.0f,                                             \
           "How fast an eye that stands upright swings back to that when the finger has gone")                         \
    number(102, float, glare_light, GlareLight, 0.0f, Part, 0.0f, 0.5f,                                                \
           "The iris is lighter by this part when the lids are narrowed all the way to the glare")                     \
    number(103, float, home_x, HomeX, 0.0f, Part, -1.0f, 1.0f,                                                         \
           "Its look rests this part of the way to the right corner, or below 0 to the left one. 0: on you")           \
    number(104, float, home_y, HomeY, 0.0f, Part, -1.0f, 1.0f,                                                         \
           "It rests this part of the way down that it can look, or below 0 up. 0: on you")                            \
    number(105, float, blink_every, BlinkEvery, 0.0f, Seconds, 0.0f, 600.0f,                                           \
           "Above 0 it blinks like a clock, once in this time, and at no rest, stare or glow")                         \
    number(106, float, blink_spread, BlinkSpread, 0.0f, Seconds, 0.0f, 60.0f,                                          \
           "Such a blink comes so much sooner or later at most")                                                       \
    number(107, uint32_t, blink_of, BlinkOf, 100, Hundred, 0, 100,                                                     \
           "Of a hundred times that it has rested on you, so many end in a blink. 0: none, for one who does not blink")\
    number(108, uint32_t, blink_ends, BlinkEnds, 100, Hundred, 0, 100,                                                 \
           "Of a hundred stares, glows and glares so many end in a blink")                                             \
    number(110, Shake, on_shake, OnShake, Shake::Disturbed, Choice, 0, 8,                                              \
           "What it does while the watch is shaken: answers.h")                                                        \
    number(111, Shake, on_shake_hard, OnShakeHard, Shake::AsWeak, Choice, 0, 8,                                        \
           "What it does from the moment the shaking has been hard for a while, until it is over")                     \
    number(112, After, after_shake, AfterShake, After::Blink, Choice, 0, 7,                                            \
           "What it does when the shaking is over")                                                                    \
    number(113, float, hard_from, HardFrom, 0.60f, Part, 0.01f, 1.0f,                                                  \
           "The shaking is hard when so much of it has got to the eye: feel::WornIn")                                  \
    number(114, float, after_from, AfterFrom, 2.0f, Seconds, 0.0f, 60.0f,                                              \
           "After the shaking it looks at you, or sleeps, so long or longer")                                          \
    number(115, float, after_to, AfterTo, 3.5f, Seconds, 0.0f, 60.0f,                                                  \
           "It does so long at most")                                                                                  \
    number(116, float, fight_reach, FightReach, 1.0f, Times, 0.1f, 4.0f,                                               \
           "In a fight the look goes so many times as far as its style says, and never off the screen")                \
    number(117, float, fight_lids, FightLids, 0.0f, Part, 0.0f, 1.0f,                                                  \
           "With each jump of a fight the lids come together by this part and fly open again")                        \
    number(118, float, fight_ball, FightBall, 0.0f, Part, 0.0f, 0.2f,                                                  \
           "With each jump of a fight the ball comes nearer by this part, and is back when the look has stopped")      \
    number(119, uint32_t, fight_home, FightHome, 0, Hundred, 0, 100,                                                   \
           "Of a hundred jumps of a fight from a point aside so many go back to the middle: it holds on to you")       \
    number(120, Sign, daze, Daze, Sign::Spiral, Choice, 0, 3,                                                          \
           "Dizzy: what turns in the place of the pattern, or nothing: answers.h")                                     \
    number(121, Sign, knock_out, KnockOut, Sign::Cross, Choice, 0, 3,                                                  \
           "Knocked out: what stands in the place of the pattern for a moment")                                        \
    number(122, float, knock_held, KnockHeld, 0.9f, Seconds, 0.1f, 5.0f,                                               \
           "Knocked out: it stands there for so long")                                                                 \
    number(123, float, spin_pace, SpinPace, 1.7f, Times, 0.0f, 4.0f,                                                   \
           "Dizzy: it turns so many times in a second at most")                                                        \
    number(124, After, after_shake_hard, AfterShakeHard, After::AsWeak, Choice, 0, 7,                                  \
           "What it does when the shaking is over and has been hard")                                                  \
    number(125, float, spring_open, SpringOpen, 0.0f, Part, 0.0f, 1.0f,                                                \
           "When the shaking becomes hard the lids spring open once, so far on the way to wide open")                  \
    number(126, float, spring_held, SpringHeld, 0.35f, Seconds, 0.05f, 5.0f,                                           \
           "They stay so for so long, and come back")                                                                  \
    number(127, float, blow_tight, BlowTight, 0.0f, Part, -0.2f, 0.2f,                                                 \
           "Unmoved, but shaken hard: each blow draws the pattern in by this part, or pushes it out if below 0")       \
    number(128, float, blow_gathers, BlowGathers, 0.0f, Part, 0.0f, 1.0f,                                              \
           "This part of it stays, blow after blow, until the shaking is over")                                        \
    number(129, float, fight_slant, FightSlant, 0.0f, Part, -1.0f, 1.0f,                                               \
           "In a fight, and until that has ended, the lids are angry by this part of AngerMost, or below 0 worried")   \
    number(130, float, shaken_slant, ShakenSlant, 0.0f, Part, -1.0f, 1.0f,                                             \
           "The same while shaking makes it dizzy or disturbs it, and until that has ended")                           \
    number(131, float, rest_slant, RestSlant, 0.0f, Part, -1.0f, 1.0f,                                                 \
           "The same at any other time")                                                                               \
    number(140, float, tap_wait_from, TapWaitFrom, 0.0f, Seconds, 0.0f, 3.0f,                                          \
           "After a tap it does nothing yet for so long or longer: it only shows that it has felt you")                \
    number(141, float, tap_wait_to, TapWaitTo, 0.0f, Seconds, 0.0f, 3.0f,                                              \
           "It lets you wait so long at most")                                                                         \
    number(142, float, tap_comes, TapComes, 0.0f, Seconds, 0.0f, 3.0f,                                                 \
           "For its power the look comes to you in this time, softly. 0: it jumps")                                    \
    number(143, uint32_t, blink_before, BlinkBefore, 0, None, 0, 4,                                                    \
           "Of four uses of its power so many begin with a blink")                                                     \
    number(144, uint32_t, aside_before, AsideBefore, 0, None, 0, 4,                                                    \
           "Of four uses of its power so many begin with a look aside")                                                \
    number(145, uint32_t, blink_after_power, BlinkAfterPower, 3, None, 0, 3,                                           \
           "Of three uses of its power so many end in a blink. One that tires it always does, unless this is 0")       \
    number(146, uint32_t, gesture_of, GestureOf, 0, Hundred, 0, 90,                                                    \
           "Of a hundred times it does one of its gestures: the list Gestures")                                        \
    number(147, float, gesture_every, GestureEvery, 20.0f, Seconds, 0.0f, 3600.0f,                                     \
           "It makes no gesture more often than this")                                                                 \
    number(148, float, droop, Droop, 0.0f, Part, 0.0f, 0.6f,                                                           \
           "At rest its upper lid hangs so far on the way to shut. What takes it up: LiftAtTap and the two after it")  \
    number(149, uint32_t, follow_of, FollowOf, 0, OneOf, 0, 1000,                                                      \
           "One time in so many a second effect follows the first. 0: never")                                          \
    number(160, uint32_t, turns, Turns, 0, None, 0, 1,                                                                 \
           "A finger turns its pattern, and its power and a change may turn it too")                                   \
    number(161, Finger, on_finger, OnFinger, Finger::Look, Choice, 0, 2,                                               \
           "What it does under a finger if its pattern does not turn: answers.h")                                      \
    number(162, float, finger_pace, FingerPace, 14.0f, Pace, 1.0f, 50.0f,                                              \
           "How fast the look or the iris goes to where the finger takes it")                                          \
    number(163, float, finger_back, FingerBack, 8.0f, Pace, 0.5f, 50.0f,                                               \
           "How fast it comes back when the finger has gone")                                                          \
    number(164, float, finger_far, FingerFar, 0.9f, Part, 0.0f, 1.0f,                                                  \
           "It goes with the finger this part of the way that the eye looks at most")                                  \
    number(165, float, finger_tight, FingerTight, 0.015f, Part, 0.0f, 0.1f,                                            \
           "Under a finger its pattern is drawn together by this part, at once")                                       \
    number(166, uint32_t, finger_blinks, FingerBlinks, 0, None, 0, 1,                                                  \
           "It blinks when the finger has gone")                                                                       \
    number(167, uint32_t, finger_casts, FingerCasts, 0, None, 0, 1,                                                    \
           "It uses its power when a finger has gone that was more than a tap")                                        \
    number(170, float, smile_most, SmileMost, 0.0f, Part, 0.0f, 1.0f,                                                  \
           "An effect that smiles with the lids takes this eye so far at most: 0 is an eye that never smiles")         \
    number(171, float, worry_most, WorryMost, 0.0f, Part, 0.0f, 1.0f,                                                  \
           "One that lets the lids worry takes it so far")                                                             \
    number(172, float, anger_most, AngerMost, 0.0f, Part, 0.0f, 1.0f,                                                  \
           "And one that makes them angry so far")                                                                     \
    number(173, float, laugh_most, LaughMost, 0.0f, Part, 0.0f, 1.0f,                                                  \
           "While it smiles and its lids are shut, they bend up so far: 0 is an eye that never laughs")                \
    number(174, float, lift_at_tap, LiftAtTap, 1.0f, Part, 0.0f, 1.0f,                                                 \
           "At a tap so much of Droop goes away, until its power shows. 0: the lid stays where it hangs")              \
    number(175, float, lift_at_power, LiftAtPower, 1.0f, Part, 0.0f, 1.0f,                                             \
           "While it shows its power, and for AlertTime after it, so much of Droop is gone")                           \
    number(176, float, lift_in_fight, LiftInFight, 1.0f, Part, 0.0f, 1.0f,                                             \
           "In a fight and in the glare after it so much of Droop is gone")                                            \
    number(177, float, tap_look, TapLook, 0.0f, Part, 0.0f, 1.0f,                                                      \
           "At a tap it looks to the place of it first, this part of the way that the eye looks at most. 0: at you")  \
    number(178, float, rest_smile, RestSmile, 0.0f, Part, 0.0f, 1.0f,                                                  \
           "When nothing happens its lids smile by this part of SmileMost")                                            \
    number(179, uint32_t, away_most, AwayMost, 0, Hundred, 0, 90,                                                      \
           "It gets bored: when nobody comes, AwayOf grows to this. 0: it stays as it is")                             \
    number(180, float, bored_after, BoredAfter, 120.0f, Seconds, 1.0f, 3600.0f,                                        \
           "It has grown so far after this time without a tap, a key, a finger or shaking")                            \
    number(181, float, glow_in, GlowIn, 5.0f, Pace, 1.0f, 200.0f,                                                      \
           "How fast the light comes when the eye glows by itself or in the glare")                                    \
    number(182, float, glow_out, GlowOut, 2.2f, Pace, 1.0f, 200.0f,                                                    \
           "And how fast it goes")

namespace eyes {

// The engine's own numbers, as a file of characters/ says them: what a character leaves out is found here. They are those
// of nobody: an eye that rests on you, blinks now and then and never twice alike, and glances about a little. It has no
// mood, does not stare, glow or tire, and has no effect of its own. Whatever is a trait of somebody is said by a file of
// characters/, also that of the watch as it comes.
namespace characters {
inline constexpr int Kinds      = 4;  // Of eyes: so many lines has the table of what the power costs.
inline constexpr Power Powers[] = {
    {0.00f, 0.00f, 4.0f, false},
    {0.00f, 0.00f, 4.0f, false},
    {0.00f, 0.00f, 4.0f, false},
    {0.00f, 0.00f, 4.0f, false},
};
#define EYES_ONE(number, type, name, Name, own, unit, least, greatest, text) inline constexpr type Name = own;
EYES_HABITS(EYES_ONE)
#undef EYES_ONE
// What it never does: words for the maker, and for the check that asks them of the eye (tests/eye_sheet.cpp). The
// engine does not read them.
inline constexpr std::string_view Never[] = {""};
inline constexpr struct Gone {} Effects, Gestures;  // Two lines of before the table: characters.h looks whether one is still written.
inline constexpr Event Events[]   = {{On::Tap, Does::Look}};  // What follows what: events.h, which has the rest of it.
inline constexpr Named Changes[]  = {{NoChange}};  // Into the next eye, in the same way.

template <std::size_t count>
constexpr std::array<Power, Kinds> each_kind(const Power (&powers)[count])
{
    static_assert(count == Kinds, "Powers of a character has one line for each of the four kinds of eye");
    return {powers[0], powers[1], powers[2], powers[3]};
}
}  // namespace characters

/**
 * @brief What an eye does by itself, how often and how fast, and how it takes a tap and the shaking: its character.
 * Plain numbers, and nothing else. Times are in seconds, and lengths in radii of the iris. A value without anything
 * written in it is the character of the engine.
 */
struct Habits {
    std::array<Power, characters::Kinds> powers = characters::each_kind(characters::Powers);  // By the kind of the eye.
#define EYES_ONE(number, type, name, Name, own, unit, least, greatest, text) type name = own;
    EYES_HABITS(EYES_ONE)
#undef EYES_ONE

    // What its power costs an eye of this kind. A kind beyond the table pays as the last line says, and so does an eye
    // without a kind.
    constexpr const Power& power(uint8_t kind) const
    {
        return powers[kind < characters::Kinds ? kind : characters::Kinds - 1];
    }
};

// The character that the numbers of a file give: written in a namespace, it takes each of them from there, or from the
// nearest one around it that has it.
#define EYES_HABIT_READ(number, type, name, Name, own, unit, least, greatest, text) Name,
#define EYES_HABITS_HERE                                                                                               \
    ::eyes::Habits                                                                                                     \
    {                                                                                                                  \
        ::eyes::characters::each_kind(Powers), EYES_HABITS(EYES_HABIT_READ)                                            \
    }

/**
 * @brief The table of the fields of a character: for each its number, name, type, unit, the least and the greatest
 * that it may be, where it lies in the value, and a line of text. What reads a character from bytes or writes it,
 * checks its ranges, or shows it to somebody who adjusts it, is a loop over this table. The default of a field is what
 * a Habits{} has at its place.
 */
struct HabitField {
    enum class Type : uint8_t {
        Number,  // One float.
        Count,   // One whole number, four bytes.
        Flag,    // One byte: 0 or 1.
        Choice,  // One of the names of answers.h, by its number: four bytes.
    };
    enum class Unit : uint8_t {
        None,
        Seconds,
        Pace,     // Per second: at a pace of 47 something arrives in a tenth of a second.
        Hundred,  // Of a hundred times, so many.
        OneOf,    // One time in so many.
        Part,     // Parts of one.
        Times,    // So many times something else.
        Iris,     // Parts of the radius of the iris.
        Choice,   // A name and no measure.
    };
    uint16_t number;
    const char* name;
    Type type;
    Unit unit;
    float least, greatest;
    uint16_t place;  // In the value, in bytes.
    const char* text;

    // How many bytes of the value it is.
    constexpr int size() const
    {
        return type == Type::Flag ? 1 : 4;
    }
};

namespace characters {
constexpr HabitField::Type type_of(float)
{
    return HabitField::Type::Number;
}
constexpr HabitField::Type type_of(uint32_t)
{
    return HabitField::Type::Count;
}
constexpr HabitField::Type type_of(Shake)
{
    return HabitField::Type::Choice;
}
constexpr HabitField::Type type_of(After)
{
    return HabitField::Type::Choice;
}
constexpr HabitField::Type type_of(Sign)
{
    return HabitField::Type::Choice;
}
constexpr HabitField::Type type_of(Finger)
{
    return HabitField::Type::Choice;
}
}  // namespace characters

inline constexpr auto HabitFields = std::to_array<HabitField>({
#define EYES_POWER(number, kind, name, type, unit, least, greatest, text)                                              \
    {number, "power_" #kind "_" #name, HabitField::Type::type, HabitField::Unit::unit, least, greatest,                \
     uint16_t(offsetof(Habits, powers) + (kind - 1) * sizeof(Power) + offsetof(Power, name)), text},
#define EYES_KIND(kind)                                                                                                \
    EYES_POWER(4 * kind - 3, kind, open, Number, Part, 0.0f, 1.0f,                                                     \
               "For its power this kind of eye opens its lids this part of the way from their rest to wide open")      \
    EYES_POWER(4 * kind - 2, kind, strain, Number, Part, 0.0f, 1.0f,                                                   \
               "While the power shows the lower lid comes this part of that way back")                                 \
    EYES_POWER(4 * kind - 1, kind, pace, Number, Pace, 0.5f, 20.0f,                                                    \
               "How fast it does things then: an effect takes about so many times 1 / pace")                           \
    EYES_POWER(4 * kind, kind, tires, Flag, None, 0.0f, 1.0f, "Afterwards its lids sink for a while")
    EYES_KIND(1)
    EYES_KIND(2)
    EYES_KIND(3)
    EYES_KIND(4)
#undef EYES_KIND
#undef EYES_POWER
#define EYES_ONE(number, type, name, Name, own, unit, least, greatest, text)                                           \
    {number, #name, characters::type_of(type{}), HabitField::Unit::unit, least, greatest,                              \
     uint16_t(offsetof(Habits, name)), text},
    EYES_HABITS(EYES_ONE)
#undef EYES_ONE
});

// The answers of a character in its numbers, as the life and the file of a pack have them until both have the table
// itself: OnShake and those after it. A file of characters/ does not write these numbers.
constexpr Shake shake_of(Does does)
{
    switch (does) {
        case Does::Gesture:
            return Shake::Gesture;
        case Does::Fight:
            return Shake::Fight;
        case Does::Unmoved:
            return Shake::Unmoved;
        case Does::Rocked:
            return Shake::Rocked;
        case Does::Shut:
            return Shake::Shut;
        case Does::Dizzy:
            return Shake::Dizzy;
        case Does::KnockedOut:
            return Shake::KnockedOut;
        case Does::AsLight:
            return Shake::AsWeak;
        default:
            return Shake::Disturbed;
    }
}
constexpr After after_of(Does does)
{
    switch (does) {
        case Does::Gesture:
            return After::Gesture;
        case Does::Power:
            return After::Power;
        case Does::SlowBlink:
            return After::SlowBlink;
        case Does::Glare:
            return After::Glare;
        case Does::Gaze:
            return After::Gaze;
        case Does::Sleep:
            return After::Sleep;
        case Does::AsLight:
            return After::AsWeak;
        default:
            return After::Blink;
    }
}
constexpr Habits answering(Habits habits, const Answered& all)
{
    const Does finger       = all[On::Finger].does;
    habits.on_shake         = shake_of(all[On::ShakeLight].does);
    habits.on_shake_hard    = shake_of(all[On::ShakeHard].does);
    habits.after_shake      = after_of(all[On::AfterShakeLight].does);
    habits.after_shake_hard = after_of(all[On::AfterShakeHard].does);
    habits.on_finger = finger == Does::Push ? Finger::Push : finger == Does::Nothing ? Finger::Nothing : Finger::Look;
    habits.finger_blinks = all[On::AfterFinger].does == Does::Blink;
    habits.finger_casts  = all[On::AfterFinger].does == Does::Power;
    return habits;
}

// And back: the answer to an event that these numbers and the two lists of a character give.
constexpr Does does_of(Shake shake)
{
    for (uint32_t i = 0; i < uint32_t(std::size(AnswerNames)); ++i)
        if (possible(On::ShakeHard, Does(i)) && shake_of(Does(i)) == shake) return Does(i);
    return Does::Disturbed;
}
constexpr Does does_of(After after)
{
    for (uint32_t i = 0; i < uint32_t(std::size(AnswerNames)); ++i)
        if (possible(On::AfterShakeHard, Does(i)) && after_of(Does(i)) == after) return Does(i);
    return Does::Blink;
}
constexpr Does answer_of(const Habits& habits, On on, bool has_effects, bool has_gestures)
{
    switch (on) {
        case On::Rest:
            return has_gestures ? Does::Gesture : Does::Nothing;
        case On::Tap:
            return has_effects ? Does::Power : Does::Look;
        case On::Finger:
            return habits.on_finger == Finger::Push      ? Does::Push
                   : habits.on_finger == Finger::Nothing ? Does::Nothing
                                                         : Does::Look;
        case On::AfterFinger:
            return habits.finger_casts ? Does::Power : habits.finger_blinks ? Does::Blink : Does::Nothing;
        case On::ShakeLight:
            return does_of(habits.on_shake);
        case On::AfterShakeLight:
            return does_of(habits.after_shake);
        case On::ShakeHard:
            return does_of(habits.on_shake_hard);
        case On::AfterShakeHard:
            return does_of(habits.after_shake_hard);
    }
    return Does::Nothing;
}

// What the life cannot do yet: another list of gestures for each event, and after shaking another power than the first
// one of a tap. So the lists of the rows have to say the same.
constexpr bool one_list_each(const Answered& all)
{
    const std::span<const Listed> effects = all.effects(), gestures = all.gestures();
    for (const Event& row : all.to) {
        const std::span<const Listed> list = row.list();
        if (row.does == Does::Gesture && !list.empty()) {
            if (list.size() != gestures.size()) return false;
            for (std::size_t i = 0; i < list.size(); ++i)
                if (list[i].effect != gestures[i].effect || list[i].share != gestures[i].share) return false;
        }
        if (row.does != Does::Power || row.on == On::Tap) continue;
        const bool any = effects[0].effect == EveryEffect || effects[0].effect == NoEffect;
        if (row.on == On::AfterFinger || any ? !list.empty() : list.size() != 1 || list[0].effect != effects[0].effect)
            return false;
    }
    return true;
}

}  // namespace eyes
