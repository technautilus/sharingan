/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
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

// The eye is alive. After a change it rests like a pattern, then suddenly blinks and glances left and right. Later it
// blinks now and then. When the watch is shaken it fights: the look jumps around, and at the end it stares at you.
// Lengths are in radii of the iris.
#ifdef STOPWATCH_EYES_STILL
inline constexpr bool Alive        = false;  // Off: the iris fills the screen, never blinks and never looks around.
#else
inline constexpr bool Alive        = true;
#endif
inline constexpr uint32_t LifeSeed = 2463534242u;  // The same seed gives the same times and points again.
inline constexpr float IrisSize    = 0.55f;  // The iris takes this part of the screen: black room around it for the look.
inline constexpr float Size        = Alive ? IrisSize : 1.0f;  // Always the same, so that nothing announces a blink.
inline constexpr float FirstFrom   = 2.0f;   // Seconds of rest before the first blink: nobody can guess the moment.
inline constexpr float FirstTo     = 5.0f;
inline constexpr float AgainFrom   = 4.0f;   // And before each later blink, as with a calm person who stares.
inline constexpr float AgainTo     = 12.0f;
inline constexpr float LidShut     = 0.085f;  // The lids snap shut in five pictures,
inline constexpr float LidHeld     = 0.05f;   // stay shut for three,
inline constexpr float LidOpen     = 0.20f;   // and open in twelve, softly at the end.
inline constexpr float PauseFrom   = 0.25f;  // Between a blink and the glance after it.
inline constexpr float PauseTo     = 0.50f;
inline constexpr float JumpTime    = 0.034f;  // A jump of the look takes two pictures,
inline constexpr float FarJumpTime = 0.050f;  // or three if it goes further than FarJump.
inline constexpr float FarJump     = 0.9f;
inline constexpr float SideFrom    = 0.45f;  // A calm glance goes this part of the way to the corner,
inline constexpr float SideTo      = 0.75f;
inline constexpr float SideLockFrom = 0.35f;  // and stays there this long.
inline constexpr float SideLockTo   = 0.80f;
inline constexpr int GlanceOf      = 3;      // One of so many later blinks has a glance after it.
// The fight. How hard the watch is shaken is a number from 0 to 1.
inline constexpr float FightFrom   = 0.15f;  // From here on the eye fights,
inline constexpr float FightUntil  = 0.08f;  // until the shaking is weaker than this.
inline constexpr float LockFrom    = 0.10f;  // The look stays locked on a point this long when the shaking is hardest,
inline constexpr float LockTo      = 0.35f;  // and this long when it is weakest.
inline constexpr float FightNear   = 0.55f;  // Then the jumps go this part of the way to the outline, and all of it when hardest.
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
inline constexpr float GlareIn     = 0.60f;  // After the fight the eye has found you: the lids narrow slowly, in this time,
inline constexpr float GlareFrom   = 1.4f;   // hold the stare for so long,
inline constexpr float GlareTo     = 2.4f;
inline constexpr float GlareLight  = 0.30f;  // and the iris is this much lighter in it. A blink ends it.
inline constexpr float QuickEnd    = 0.05f;  // A key or a finger: the lids are open and the look is back after this.
inline constexpr float LidFollow   = 0.30f;  // The upper lid goes this part of the way up and down with the look.
inline constexpr float Eyeball     = 2.2f;   // Its radius. The pattern gets narrower as on a ball that turns.

}  // namespace eyes::feel
