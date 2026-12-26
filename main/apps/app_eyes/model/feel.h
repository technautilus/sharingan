/*
 * SPDX-FileCopyrightText: 2026 Tech Nautilus
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "eye_design.h"
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace eyes {

/**
 * @brief A piece of the way of a change. The way goes from 0 to 1 with the spin, fast at first and slow at the end.
 */
struct Span {
    float from = 0.0f;
    float to   = 1.0f;

    constexpr Span() = default;
    constexpr Span(float to) : to(to) {}  // From the beginning.
    constexpr Span(float from, float to) : from(from), to(to) {}

    // How much of the piece is done, 0..1.
    constexpr float part(float way) const
    {
        return to > from ? std::clamp((way - from) / (to - from), 0.0f, 1.0f) : way >= to ? 1.0f : 0.0f;
    }
    // The same piece of a change that runs the other way.
    constexpr Span mirrored() const
    {
        return {1.0f - to, 1.0f - from};
    }
};

// What the colours of the iris do in a change.
enum class Colours : uint8_t {
    Spread,   // The new ones spread softly from the middle.
    Ripples,  // A front runs out from the pupil and pushes the old ones to the rim. Backward it runs in.
};

/**
 * @brief One kind of change from an eye to another. All of it follows the way that the spin has gone, so that it is
 * one movement.
 */
struct Change {
    float turn;    // Radians that the whole eye spins.
    float pace;    // Of the spin, per second.
    float bounce;  // Part of the way that the spin runs past the end. The outlines and colours do not.
    float pull = 0.0f;  // Part by which the shapes draw together at full speed.
    float glow = 0.0f;  // Part by which the iris lights up then.

    // The shapes that stay get their new outlines in this piece of the way.
    Span morph;

    float shutter;  // Part of a frame in which the movement is blurred.
    // A blur that is longer than the movement: this many radians more. With a whole turn all shapes are rings.
    float smear = 0.0f;
    Span rings{0.0f, 0.0f};  // The piece of the way with all of it,
    float dissolve = 0.0f;   // and the part of the way that it takes to get there, and to get back.

    // The pupil gets this many pixels larger, for all of this piece and with the same way there and back. It covers the
    // gaps that the shapes leave beside it before they have closed around the middle.
    float swell = 0.0f;
    Span swollen{0.0f, 0.0f};

    // The shapes of a second pattern come in from the rim in this piece and join the first one, which only turns.
    // Backward they leave.
    Span guests{0.0f, 0.0f};
    float swing = 0.0f;  // Radians that shapes turn further on their way between their place and the rim or the pupil.

    Colours colours = Colours::Spread;
    Span spread;  // The new colours go from the middle to the rim in this piece.

    // The same kind for the way back.
    constexpr Change reversed() const
    {
        Change back  = *this;
        back.morph   = morph.mirrored();
        back.rings   = rings.mirrored();
        back.swollen = swollen.mirrored();
        back.guests  = guests.mirrored();
        back.spread  = spread.mirrored();
        return back;
    }
    // How much there is of something that is complete in a piece of the way, 0..1.
    constexpr float around(Span piece, float way) const
    {
        if (dissolve <= 0.0f) return 0.0f;
        const float rise = (way - piece.from) / dissolve + 1.0f;
        const float fall = (piece.to - way) / dissolve + 1.0f;
        return std::clamp(rise, 0.0f, 1.0f) * std::clamp(fall, 0.0f, 1.0f);
    }
    // The way up to which the outlines are still the old ones.
    constexpr float begun() const
    {
        return guests.to > guests.from ? std::min(morph.from, guests.from) : morph.from;
    }
    // The way from which nothing changes any more but the spin.
    constexpr float formed() const
    {
        return std::max({morph.to, smear > 0.0f ? rings.to + dissolve : 0.0f, guests.to, spread.to});
    }
};

}  // namespace eyes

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

// The spin from one eye to the next: the same spring for every kind of change.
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

// The ripples of the last eyes. The front runs from the pupil to the rim, where it dies away with its waves.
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

// 1 <-> 2 <-> 3 tomoe: a calm turn. The new tomoe splits off from an old one, or melts into it.
inline constexpr Change Tomoe = {
        .turn    = 120.0f * Degree,
        .pace    = Pace,
        .bounce  = Bounce,
        .pull    = 0.03f,
        .glow    = 0.06f,
        .morph   = {0.05f, 0.90f},
        .shutter = Shutter,
        .spread  = 0.9f,
};

// Three tomoe to the first Mangekyo: the strongest. The tomoe draw together, stretch and are flung into the pattern.
inline constexpr Change Awakening = {
        .turn     = 380.0f * Degree,
        .pace     = Pace,
        .bounce   = Bounce,
        .pull     = 0.24f,
        .glow     = 0.35f,
        .morph    = {0.12f, 0.70f},
        .shutter  = Shutter,
        .smear    = 50.0f * Degree,
        .rings    = {0.30f, 0.34f},
        .dissolve = 0.30f,
        .swell    = 14.0f,
        .swollen  = {0.55f, 0.66f},
        .spread   = {0.68f, 0.97f},  // The middle lights up when the pattern is there.
};

// From one Mangekyo to another: the old pattern dissolves into rings, and the new one comes out of them.
inline constexpr Change Rings = {
        .turn     = 300.0f * Degree,
        .pace     = Pace,
        .bounce   = Bounce,
        .pull     = 0.07f,
        .glow     = 0.14f,
        .morph    = {0.18f, 0.68f},
        .shutter  = Shutter,
        .smear    = AllRings,
        .rings    = {0.30f, 0.55f},
        .dissolve = 0.30f,
        .spread   = {0.15f, 0.75f},
};

// From a Mangekyo to the Eternal one of the same person: the own pattern stays and only turns, while the brother's turns
// in from the rim and joins it. Nothing is blurred more than it moves, and nothing draws together. The turn is changed
// so much that the own pattern lands exactly in its place: by up to 60 degrees where it is the same after every 120.
inline constexpr Change Eternal = {
        .turn    = 240.0f * Degree,
        .pace    = Pace,
        .bounce  = Bounce,
        .glow    = 0.18f,
        .morph   = {0.10f, 0.94f},  // Of a brother's part that was still on its way.
        .shutter = Shutter,
        .guests  = {0.10f, 0.94f},
        .swing   = 100.0f * Degree,
        .spread  = {0.66f, 0.97f},  // The middle changes when both patterns are there.
};

// To and between the Rinnegan: ripples. Little spin; the shapes go with the front.
inline constexpr Change Ripples = {
        .turn    = 60.0f * Degree,
        .pace    = Pace,
        .bounce  = Bounce,
        .pull    = 0.0f,
        .glow    = 0.5f,
        .morph   = 0.9f,
        .shutter = Shutter,
        .swing   = 40.0f * Degree,
        .colours = Colours::Ripples,
        .spread  = {0.0f, 1.0f},
};

// The eye is alive. After a change it rests like a pattern, then suddenly blinks, and from then on it is a whole eye
// that looks at you, looks about, loses interest and finds you again. When the watch is shaken it fights: the look
// jumps around, and at the end it glares at you. Lengths are in radii of the iris.
#ifdef STOPWATCH_EYES_STILL
inline constexpr bool Alive        = false;  // Off: the iris fills the screen, never blinks and never looks around.
#else
inline constexpr bool Alive        = true;
#endif
inline constexpr uint32_t LifeSeed = 2463534242u;  // The same seed gives the same times and points again.
// Off: no light beside the iris. After the first blink it is still the round pattern, between its lids and on its
// ball, which is much less work for each picture: the white, or the whole eye of the Rinnegan, is most of the rest.
inline constexpr bool WholeEye     = true;
inline constexpr float IrisSize    = 0.42f;  // The iris takes this part of the screen: the eye is 2.3 times as long.
inline constexpr float Size        = Alive ? IrisSize : 1.0f;  // Always the same, so that nothing announces a blink.
inline constexpr float FirstFrom   = 2.0f;   // Seconds of rest before the first blink: nobody can guess the moment.
inline constexpr float FirstTo     = 5.0f;
inline constexpr float WhiteIn     = 0.35f;  // The white comes up in this time, from the moment the lids open.
// A key or a finger: after this the white is out, the lids are open and the look is back. The white goes out where it
// stands: the lids hold back at first, so that the outline of the eye is never seen to fly open.
inline constexpr float QuickEnd    = 0.05f;

// A blink.
inline constexpr float LidShut     = 0.085f;  // The lids snap shut in five pictures,
inline constexpr float LidHeld     = 0.05f;   // stay shut for three,
inline constexpr float LidOpen     = 0.20f;   // and open in twelve, softly at the end.
inline constexpr float PressMost   = 0.030f;  // A shut lid presses the ball flat by this part.
inline constexpr float HoldFrom    = 2.2f;   // Seconds that the eye rests on you before it blinks,
inline constexpr float HoldTo      = 5.5f;
inline constexpr int TwiceOf       = 6;      // and one of so many blinks comes twice.
// No two blinks are the same, and they do not come like a clock. Each takes a little more or less time. Of a hundred,
// so many are quick ones, so many are slow and heavy, and so many are only half: the lid comes down a part of the way
// and goes up again. And of a hundred times that the eye rests on you, so often it blinks again after a moment, and
// so often it looks for a long time without a blink; after that it mostly blinks twice.
inline constexpr float BlinkVaries = 0.14f;  // This part more or less time.
inline constexpr int QuickOf       = 20;
inline constexpr float QuickFrom   = 0.60f;  // Times the time of a blink,
inline constexpr float QuickTo     = 0.78f;
inline constexpr int SlowOf        = 16;
inline constexpr float SlowFrom    = 1.45f;
inline constexpr float SlowTo      = 2.10f;
inline constexpr int HalfOf        = 12;
inline constexpr float HalfFrom    = 0.45f;  // So far the lid comes down, of the way to shut.
inline constexpr float HalfTo      = 0.72f;
inline constexpr int BriefOf       = 16;
inline constexpr float BriefFrom   = 0.7f;   // Seconds, up to HoldFrom.
inline constexpr int LongOf        = 14;
inline constexpr float LongTo      = 9.5f;   // Seconds, from HoldTo on.
inline constexpr int LongTwiceOf   = 2;      // One of so many blinks after a long look comes twice.

// The lids. Each has a number from 0, wide open, to 1, shut; the lower one has a short way.
inline constexpr float UpperRest   = 0.19f;  // At rest the lids are those of the calm eye: the upper one hides the top third
inline constexpr float LowerRest   = 0.40f;  // of the iris, and the lower one cuts a little off its bottom. Less is wider open.
inline constexpr float UpperWide   = 0.00f;  // The stare: both stand clear of the iris, with white all around it.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.14f;  // In a fight, and for a while after it: more open, but not torn open.
inline constexpr float LowerAlert  = 0.36f;
inline constexpr float UpperBored  = 0.31f;  // When it has lost interest.
inline constexpr float LowerBored  = 0.46f;
inline constexpr float LidFollow   = 0.60f;  // The upper lid goes this part of the way up and down with the look,
inline constexpr float LowerFollow = 0.30f;  // and the lower one this part.
inline constexpr float FollowPace  = 45.0f;  // They come a little after the ball. A pace of 47 arrives in a tenth of a second.
inline constexpr float SnapPace    = 80.0f;  // Lids that fly open,
inline constexpr float LidPace     = 20.0f;  // that change in the ordinary way,
inline constexpr float SettlePace  = 7.0f;   // and that come back from the stare, slowly.
// The shadow of the upper lid, as a cel has it: one flat tone with a clean edge.
inline constexpr float ShadowDeep  = 0.20f;  // Radii that it reaches below the lid where it is deepest: none in the corners.
inline constexpr float ShadowOut   = 0.20f;  // Its edge turns this part of the way further towards the outer corner than the lid.
inline constexpr float ShadowLight = 0.75f;  // It leaves this much of the light.

// The look. It jumps; how long a jump takes belongs to how far it goes.
inline constexpr float JumpLeast   = 0.030f;  // Seconds for the smallest jump,
inline constexpr float JumpEach    = 0.040f;  // and so many more for each radius.
inline constexpr float LookWide    = 0.85f;  // As far to a side as it goes: there the iris is in the corner.
inline constexpr float LookUp      = 0.26f;
inline constexpr float LookDown    = 0.32f;
inline constexpr float BlinkJump   = 0.80f;  // A jump from here on may have a small blink at its start,
inline constexpr float BlinkDip    = 0.55f;  // which closes the lid this far,
inline constexpr float DipTime     = 0.15f;  // in this time, down and up.
inline constexpr float PauseFrom   = 0.25f;  // Between a blink and the glance after it.
inline constexpr float PauseTo     = 0.50f;
inline constexpr float SideFrom    = 0.50f;  // A calm glance goes this part of the way to the corner,
inline constexpr float SideTo      = 0.90f;
inline constexpr float SideLockFrom = 0.40f;  // and stays there this long.
inline constexpr float SideLockTo   = 1.10f;
// While the look holds a point it is never quite still: now and then a tiny jump.
inline constexpr float TinyJump    = 0.035f;  // So far at most,
inline constexpr float TinyFrom    = 0.45f;   // after so many seconds.
inline constexpr float TinyTo      = 1.40f;
// It loses interest: the look goes away slowly and the lids sink. Then it is back on you with one jump.
inline constexpr float AwayFrom    = 0.9f;   // Seconds on the way,
inline constexpr float AwayTo      = 1.5f;
inline constexpr float AwayHeldFrom = 0.6f;  // and there.
inline constexpr float AwayHeldTo   = 1.8f;
// The stare: suddenly it is on you, and the lids fly wide open.
inline constexpr float StareFrom   = 0.9f;   // It holds that so long,
inline constexpr float StareTo     = 1.5f;
inline constexpr float StareNear   = 0.025f;  // comes this part nearer,
inline constexpr float StareTight  = 0.045f;  // and its pattern draws together by this part.
inline constexpr float StareEvery  = 18.0f;   // Not more often than this.

// The power. Now and then the eye uses it, and a tap makes it do so at once. First the stare: it is on you, its lids
// open further and it holds that. Then its pattern turns by itself, a whole turn: pushed once, it runs and comes to
// rest like a weight. The last eyes are rings, which show no turn: those around the pupil draw together slowly, and
// then all of them are pushed out at once and come back.
// What that costs an eye is seen in its lids, as an actor would show it. The weakest tears them open, strains while
// the pattern turns, and is tired afterwards; the strongest hardly moves them, and takes its time.
struct Power {
    float open;    // The lids open this part of the way from their rest to wide open,
    float strain;  // and the lower one comes this part of that way back while the pattern turns.
    float pace;    // Of the turn, per second: it is fastest after 1 / pace, and there after TurnEnd / pace.
    bool tires;    // Afterwards the lids sink for a while.
};
inline constexpr Power Powers[] = {  // By level: tomoe, Mangekyo, the Eternal one, Rinnegan.
        {1.00f, 0.55f, 5.6f, true},
        {0.62f, 0.35f, 4.6f, true},
        {0.37f, 0.00f, 3.8f, false},
        {0.16f, 0.00f, 3.2f, false},
};
inline constexpr float CastTurn     = -2.0f * 3.14159265f;  // Against the clock: the heads of the tomoe lead.
inline constexpr float TurnEnd      = 8.0f;   // Then a hair's breadth is left of the turn, which is done at once.
inline constexpr float TurnHeld     = 4.5f;   // The lids hold their pose until here: the last sixteenth runs out slowly.
inline constexpr float CastHoldFrom = 0.30f;  // The stare before the power, in seconds.
inline constexpr float CastHoldTo   = 0.80f;
// No two times are the same. The kinds of eye stay apart all the same: the strongest opens its lids least, and turns
// most slowly, every time.
// Nor does it look at you for it the same way every time. Of a hundred times, only so often its lids open: a little,
// or all the way that its kind of eye opens them. So often they hardly move at all, and the power comes at once. The
// other times they narrow instead.
inline constexpr int OpenOf         = 20;
inline constexpr int StillOf        = 45;
inline constexpr float OpenLeast    = 0.25f;  // Open, this part of what the eye opens them at most, or more.
inline constexpr float StillMost    = 0.10f;  // Hardly moving, this part of it at most,
inline constexpr float StillHold    = 0.5f;   // and the stare before the power is so much shorter.
inline constexpr float NarrowWeak   = 0.80f;  // Narrowed: so far on the way to the glare for the weakest eye at most,
inline constexpr float NarrowStrong = 0.22f;  // and for one that opens nothing,
inline constexpr float NarrowLeast  = 0.45f;  // and this part of it or more.
inline constexpr float PaceVaries   = 0.08f;  // The pace of the turn is this part higher or lower.
inline constexpr int BackwardOf     = 4;      // One of so many turns goes with the clock.
inline constexpr int BothOf         = 4;      // One of so many times the turn and the afterimage follow each other.
inline constexpr float GatherTight  = 0.16f;  // The rings around the pupil draw together by this part,
inline constexpr float GatherPace   = 3.5f;   // slowly,
inline constexpr float GatherTime   = 1.3f;   // for so long.
inline constexpr float PushNear     = 0.12f;  // Then all rings are this part further out, as if the ball came nearer,
inline constexpr float PushPace     = 40.0f;  // fast,
inline constexpr float PushHeld     = 0.15f;  // stay there for so long,
inline constexpr float PushTime     = 0.6f;   // and come back in this time, before the lids let go.
// Or, instead of the turn, the pattern is seen twice for a moment: an afterimage parts from it to both sides, and
// the two go together again slowly. One of the two shows the power, and not the same as the last time.
inline constexpr float SplitFar     = 0.32f;  // Radians between the two images at most, a little more or less,
inline constexpr float SplitPace    = 28.0f;  // which they reach fast,
inline constexpr float SplitHeldFrom = 0.15f;  // and keep for so long.
inline constexpr float SplitHeldTo   = 0.40f;
inline constexpr float MergePace    = 1.3f;   // They go together at so many times the pace of the eye's turn.
inline constexpr float MergeHeld    = 3.0f;   // The lids hold their pose until here, as with the turn,
inline constexpr float MergeLeft    = 3.5f;   // and this is left until the two are one.
inline constexpr float MergeDone    = 5.0f;   // A turn that follows them waits until here: they are as good as one.
inline constexpr float SplitGone    = 0.006f; // Radians: nearer than this nobody can tell them apart.
inline constexpr float CastEvery    = 45.0f;  // By itself not more often than this,
inline constexpr int CastOf         = 2;      // and then one of so many stares goes on to it.
inline constexpr float CastAgain    = 0.20f;  // A tap counts again so long after the power has been used.

// The fight. How hard the watch is shaken is a number from 0 to 1.
inline constexpr float FightFrom   = 0.15f;  // From here on the eye fights,
inline constexpr float FightUntil  = 0.08f;  // until the shaking is weaker than this.
inline constexpr float LockFrom    = 0.10f;  // The look stays locked on a point this long when the shaking is hardest,
inline constexpr float LockTo      = 0.35f;  // and this long when it is weakest.
inline constexpr float FightNear   = 0.55f;  // Then the jumps go this part of the way to the corners, and all of it when hardest.
// In a fight the look goes much further up and down than a calm eye ever looks: half of the iris goes behind a lid,
// and the white is seen at the other side of it. So up, down, left and right are four clear directions.
inline constexpr float FightUp     = 0.50f;
inline constexpr float FightDown   = 0.48f;
// What counts as shaking (model/shaking.h): strokes to and fro, one soon after the other.
inline constexpr float ShakeForce  = 0.55f;   // A stroke pushes the watch with this much more than its weight, in g,
inline constexpr float ShakeTurn   = 200.0f;  // or turns it this fast, in degrees per second.
inline constexpr float ShakeOn     = 0.6f;    // While it is shaken this part of both is enough to go on.
inline constexpr int ShakeStrokes  = 3;       // So many strokes start the fight: to, fro, to.
inline constexpr float StrokeLeast = 0.025f;  // Seconds that a stroke lasts at least. A knock is shorter.
inline constexpr float StrokeGap   = 0.32f;   // The next one comes within this time, or it is over.
inline constexpr float ShakeHard   = 4.5f;    // The hardest shaking: so many times ShakeForce or ShakeTurn.
inline constexpr float ShakeFade   = 0.30f;   // The strength falls to a third in this time after a stroke.
inline constexpr float ShakeWait   = 0.30f;   // After a key or a finger, which push the watch too, nothing counts so long.
inline constexpr float GlarePace   = 8.0f;   // After the fight the eye has found you: the lids narrow slowly,
inline constexpr float GlareFrom   = 1.4f;   // hold the glare for so long,
inline constexpr float GlareTo     = 2.4f;
inline constexpr float GlareLight  = 0.30f;  // and the iris is this much lighter in it. A blink ends it.
inline constexpr float AlertTime   = 9.0f;   // So long after a fight the eye stays more awake: wider, and less patient.

// The eye as a whole, from the first blink on: the white around the iris, painted like a cel. It is one even tone
// from the iris to the lids, so that the whole outline of the eye is read from corner to corner, and nothing glows or
// fades. The last eyes have none: their rings go on to the corners.
// Light and a little cool: the tone that the owner chose. It is one colour of the panel, in the middle between its
// neighbours: so it has no pattern of thresholds, and its tint stays when the light changes a little.
inline constexpr Rgb White     = {192, 192, 208};
inline constexpr float RimLine = 4.5f;  // Pixels of the clean black line around the iris, when the white is there.

// The ball behind the iris (view/eyeball.h). Lengths are in radii of the iris.
inline constexpr float BallDeep = 1.55f;  // From the middle of the ball to the rim of the iris: less turns it more.
// The iris is a slightly raised dome, like the clear front of an eye: its middle lies before its rim. So the pupil
// leads a little towards the side that the eye looks to, and the far half of the pattern is squeezed more than the
// near one. A hollow iris, with a number above zero, lets the pupil lag behind: such an eye seems to look elsewhere.
inline constexpr float BallBowl = -0.10f;
inline constexpr float BallMost = 0.82f;  // The sine of the angle that the ball turns at most.
inline constexpr float PressDrop = 1.2f;  // A lid that presses the ball by a part pushes it down by so many parts.

}  // namespace eyes::feel
