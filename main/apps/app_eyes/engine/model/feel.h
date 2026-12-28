/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../../choice.h"
#include "eye_design.h"
// The shape of the eye and its character, as the pack of this build names them, one for each eye or one for all: the
// styles (styles/styles.h) and the characters (characters/characters.h).
#include EYES_FILE(../../characters, characters)
#include EYES_FILE(../../styles, styles)
#include <algorithm>
#include <cmath>
#include <cstdint>

/**
 * @brief How the eye feels when it moves: all the numbers to adjust. Angles are in radians, times in seconds, lengths
 * in pixels.
 */
namespace eyes::feel {

// The wheel that a finger turns. This is a disc with a weight, gripped where the finger touches it.
// With Grip off it is the wheel as it was first: a hard limit of 28, no Lead, no Circles, and slower after a short flick.
inline constexpr bool Grip      = true;
inline constexpr float RunTime  = 1.5f;    // Friction that grows with the speed: a third of it is left after this.
inline constexpr float Drag     = 0.45f;   // Friction that is always the same, for each second. It ends the run.
inline constexpr float LeastRun = 0.35f;   // A finger that lifts slower than this only lets go.
inline constexpr float FreeTop  = 20.0f;   // Up to here the wheel gets all the speed of the finger.
inline constexpr float TopSpeed = 45.0f;   // Faster flicks come nearer and nearer to this: seven turns a second.
inline constexpr float Momentum = 0.7f;    // What a quick next flick in the same direction keeps of the speed,
inline constexpr float Brake    = 0.35f;   // and what one in the other direction has to work against.
inline constexpr float Lead     = 0.024f;  // The picture is seen a little later: so far the wheel goes ahead of the finger.
inline constexpr bool Circles   = true;    // Small circles beside the middle turn the wheel, too.

// An eye whose pattern does not turn may look at the finger. So far from the middle, in parts of the way to the rim of
// the screen, the finger has taken the look as far as it goes: an eye that is hardly longer than its iris moves enough
// to be seen.
inline constexpr float FingerRim = 0.6f;
// A tap this near to the middle is on you: there is no other place to look at.
inline constexpr float TapMiddle = 0.15f;

// An eye that stands upright (EyeDesign::upright) swings back when the finger has gone. The pace of it is that of the
// eye. The three to turn first if it feels wrong: Catch, Bounce and Ease, in this order.
inline constexpr float UprightCatch  = 2.5f;    // A wheel that runs is let run, and taken over when it is this slow.
                                                // Lower: it nearly stops before it turns home. Higher: it is held back.
inline constexpr float UprightBounce = 0.046f;  // Part of the way that it runs past the end, once, before it comes
                                                // back: as Bounce, below. 0.2 is a toy, and 0.001 a door that closes.
inline constexpr float UprightEase   = 0.15f;   // Its pull comes in over this time, as that of a muscle does. A spring
                                                // that was held and let go would be 0.
inline constexpr float UprightFar    = 1.5708f;  // From further away than this it takes longer: twice as long from four
                                                 // times as far. So half a turn is no whirl.

// The spin from one eye to the next: the same spring for every kind of change. The kinds themselves are files in
// changes/.
inline constexpr float Pace    = 9.6f;    // Higher is faster: it reaches the end after about 2.8 / Pace.
inline constexpr float Bounce  = 0.046f;  // Part of the way that it runs past the end, once, before it comes back.
inline constexpr float Shutter = 0.85f;   // Part of a frame in which the movement is blurred.
inline constexpr float Degree  = 3.14159265f / 180.0f;
inline constexpr float AllRings = 2.0f * 3.14159265f;  // A blur of a whole turn.
// A change in the middle of another one takes over its long blur, which is gone after this part of the way.
inline constexpr float SmearLeft = 0.3f;

// At full speed the shapes draw together and the iris lights up. Both follow the speed this fast.
inline constexpr float FullSpeed  = 16.0f;
inline constexpr float StrainTime = 0.05f;
inline constexpr float DarkTime   = 0.08f;  // Seconds in which the light comes back at the soonest after a dark change.

// The ripples of an eye without a white. The front runs from the pupil to the rim, where it dies away with its waves.
inline constexpr float Reach      = 236.0f;  // Just beyond the rim: what is pushed out is gone there.
inline constexpr float WaveEnd    = 45.0f;   // This near to it the front and the waves get weaker.
inline constexpr float WaveLength = 26.0f;   // From one dark wave behind the front to the next.
inline constexpr float WaveFade   = 20.0f;   // After this distance a wave has a third of its depth.
inline constexpr float WaveDepth  = 0.85f;   // Of the first wave behind the front. The front itself is black.
inline constexpr float WaveReach  = 64.0f;   // Behind the front there are waves this far.
inline constexpr float FrontLine  = 2.0f;    // The black line of the front is about this wide.
// A shape that rides on the front slows down from this part of its way and lets the front go on.
inline constexpr float Landing = 0.7f;

// Pressed colours lose their fine rings, which would flicker: from this many times narrower on, and all of them when
// they are so many times narrower.
inline constexpr float SoftFrom  = 1.2f;
inline constexpr float SoftFully = 2.6f;
inline constexpr float SoftWidth = 10.0f;  // The fine rings are spread over this distance to both sides.

// Where the front is when this part of its way is done. The way of a change is slow at first, then fast, and slow
// again at the end: this makes the front run evenly instead.
inline float front(float part, bool inward)
{
    const float even = 0.5f * part + 0.5f * (1.0f - std::sqrt(std::max(1.0f - part, 0.0f)));
    return (inward ? 1.0f - even : even) * Reach;
}

// The eye is alive. After a change it rests like a pattern, then suddenly blinks, and from then on it is a whole eye
// that looks at you, looks about, loses interest and finds you again. When the watch is shaken it fights: the look
// jumps around, and at the end it glares at you. Lengths are in radii of the iris. What the eye looks like, its lids,
// its white and its ball, is its style: a file in styles/. What it does, how often and how fast, is its character: a
// file in characters/. The pack of the build names both: choice.h.
#ifdef STOPWATCH_EYES_STILL
inline constexpr bool Alive        = false;  // Off: the iris fills the screen, never blinks and never looks around.
#else
inline constexpr bool Alive        = true;
#endif
inline constexpr uint32_t LifeSeed = 2463534242u;  // The same seed gives the same times and points again.
inline constexpr float Size        = Alive ? feel::IrisSize : 1.0f;  // Always the same, so that nothing announces a blink.
inline constexpr float FirstFrom   = 2.0f;   // Seconds of rest before the first blink: nobody can guess the moment.
inline constexpr float FirstTo     = 5.0f;
inline constexpr float SeenWhole   = 6.0f;   // Radians per second: up to this turn an eye that never blinks is whole.
inline constexpr float WhiteIn     = 0.35f;  // The white comes up in this time, from the moment the lids open.
// An eye with a size of its own (engine/model/sized.h) is the pattern of the pack until its white comes, and has drawn
// to its own size when this part of the white is there: behind the lids of its first blink, which are not yet half
// open then. With 1 it would be seen to shrink for as long as the white comes.
inline constexpr float SizeIn      = 0.25f;
// A key or a finger: after this the white is out, the lids are open and the look is back. The white goes out where it
// stands: the lids hold back at first, so that the outline of the eye is never seen to fly open.
inline constexpr float QuickEnd    = 0.05f;

// What counts as shaking (engine/model/shaking.h): strokes to and fro, one soon after the other. How hard the watch is shaken
// is a number from 0 to 1.
inline constexpr float ShakeForce  = 0.55f;   // A stroke pushes the watch with this much more than its weight, in g,
inline constexpr float ShakeTurn   = 200.0f;  // or turns it this fast, in degrees per second.
inline constexpr float ShakeOn     = 0.6f;    // While it is shaken this part of both is enough to go on.
inline constexpr int ShakeStrokes  = 3;       // So many strokes start the fight: to, fro, to.
inline constexpr float StrokeLeast = 0.025f;  // Seconds that a stroke lasts at least. A knock is shorter.
inline constexpr float StrokeGap   = 0.32f;   // The next one comes within this time, or it is over.
inline constexpr float ShakeHard   = 4.5f;    // The hardest shaking: so many times ShakeForce or ShakeTurn.
inline constexpr float ShakeFade   = 0.30f;   // The strength falls to a third in this time after a stroke.
inline constexpr float ShakeWait   = 0.30f;   // After a key or a finger, which push the watch too, nothing counts so long.
// How much of the shaking has got to the eye, 0..1. What takes its time to come and to go follows this and not the
// strength, which rises and falls with every stroke of a hand: so nothing flickers.
inline constexpr float WornIn  = 0.8f;  // It comes two thirds of the way to the strength in this time,
inline constexpr float WornOut = 3.0f;  // and all of it is gone after this one.

// An upper lid that hangs by itself (Habits::droop) and that a tap or a fight has woken sinks again at this pace, per
// second: in about two seconds.
inline constexpr float DroopPace = 1.8f;

// The answers to shaking that are no fight (engine/kinds/answers.h), in seconds and as parts of a way.
inline constexpr float SlipFar  = 0.15f;  // Disturbed: the look slips so far of its way at most,
inline constexpr float SlipLids = 0.12f;  // and the upper lid sinks this part of the way from its rest to shut.
inline constexpr float BlowLeast = 0.26f;  // Unmoved: a blow on the pattern follows the last one so soon at most,
inline constexpr float BlowIn    = 0.07f;  // draws it in for so long,
inline constexpr float BlowBack  = 16.0f;  // and lets it go so fast.
inline constexpr float RockFrom = 0.45f;  // Rocked: the lid sinks so far at first,
inline constexpr float RockTo   = 0.80f;  // and so far just before the shaking would be hard.
inline constexpr float RockBack = 0.16f;  // With every nod it comes up so far again,
inline constexpr float RockDown = 1.0f;   // and the two take this long.
inline constexpr float RockUp   = 0.6f;
inline constexpr float RockPace = 5.0f;
inline constexpr float AgainFrom = 0.10f;  // Gestures while it is shaken: so long it only looks at you between two.
inline constexpr float AgainTo   = 0.45f;
inline constexpr float ShutIn   = 0.45f;  // Shut: the lids take so long to shut. Nobody is frightened here.
inline constexpr float ShutOn   = 2.0f;   // They stay shut so long after the end,
inline constexpr float ShutOpen = 0.70f;  // and open in this time.
inline constexpr float SlowShut = 0.30f;  // The slow blink that comes afterwards,
inline constexpr float SlowHeld = 0.18f;
inline constexpr float SlowOpen = 0.55f;
inline constexpr float SleepIn  = 1.10f;  // and the sleep: the lids sink,
inline constexpr float SleepOut = 0.90f;  // and open again.
// Dizzy, and knocked out. How much of the shaking has got to the eye decides, as for what is hard: HardFrom.
inline constexpr float DazeFrom   = 0.38f;  // From here on the sign of the dizziness stands in the eye,
inline constexpr float DazeOut    = 0.15f;  // until so little is left. Then the eye is itself again.
inline constexpr float SwimTurns  = 1.1f;   // The look goes round so often in a second,
inline constexpr float SwimWide   = 0.65f;  // so far of its way to a side,
inline constexpr float SwimHigh   = 0.60f;  // and up and down.
inline constexpr float SwimPace   = 9.0f;
inline constexpr float SwimLids   = 0.50f;  // The upper lid goes this part of its rest up and down.
inline constexpr float SignLids   = 0.35f;  // Behind a sign the lids are open: so much is left of their rest.
inline constexpr float KnockLeast = 0.7f;   // What it did before being knocked out has been seen for so long,
inline constexpr float KnockAgain = 3.0f;   // and so long passes before it is knocked out again.
inline constexpr float Tremble    = 0.02f;  // Knocked out it trembles so far, and less and less.

// An eye that glows, after the halo in the middle of the Settings icon of the launcher: a bright core, and one soft
// light around it that falls off with the distance from it and has no edge anywhere. The core is the iris: it is so
// much lighter, and its colour so much of the way to white where it is brightest.
inline constexpr float GlowLight   = 0.30f;
inline constexpr float GlowHeat    = 0.30f;
// The eye glows with its power (effects/glow.h), and by itself: how much and how often is a matter of its character.
// Then the light comes and goes slowly.
inline constexpr float GlowIn      = 5.0f;   // The light comes at this pace,
inline constexpr float GlowOut     = 2.2f;   // and goes at this one: in two seconds.
inline constexpr float GlowGone    = 0.02f;  // Less than this nobody sees.
// The halo: the light of the iris around it, in its colour. It is strongest at the rim and falls off fast at first
// and runs out softly, as the square of what is left of its way.
inline constexpr float HaloReach   = 0.85f;  // Radii of the iris from its rim to where the halo ends.
// A white of the eye is lit by it: at the rim it has this part of all the light of that colour on it, and with all
// of it, it would be this much of the way on to the colour itself.
inline constexpr float HaloLight   = 0.85f;
inline constexpr float HaloTint    = 0.25f;
// The night beyond a lid has this part of the colour (engine/view/halo.h): well below the tone of the eye, so the lid stays
// a clean line.
inline constexpr float HaloNight   = 0.42f;
inline constexpr float HaloBeyond  = 30.0f;  // Pixels from a lid to where it ends in the night, at most.
inline constexpr float HaloOpen    = 28.0f;  // Where the eye is less than so many pixels high it has less of it:
inline constexpr float HaloBeside  = 14.0f;  // what counts is how high it is within so many pixels to the left and right.

}  // namespace eyes::feel
