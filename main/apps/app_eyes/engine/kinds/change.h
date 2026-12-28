/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// What every change from one eye to another is made of. changes/changes.h lists the changes, and says which of them
// two eyes get.
#include "../model/eye_design.h"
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
    constexpr Span(float to) : to(to)
    {
    }  // From the beginning.
    constexpr Span(float from, float to) : from(from), to(to)
    {
    }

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
    float turn;          // Radians that the whole eye spins.
    float pace;          // Of the spin, per second.
    float bounce;        // Part of the way that the spin runs past the end. The outlines and colours do not.
    // Part by which the shapes draw together at full speed. Not while a change waits for its morph to begin: then the
    // shapes stand as they are.
    float pull  = 0.0f;
    float flare = 0.0f;  // Part by which the iris lights up then.

    // The shapes that stay get their new outlines in this piece of the way.
    Span morph;

    float shutter;  // Part of a frame in which the movement is blurred.
    // A blur that is longer than the movement: this many radians more. With a whole turn all shapes are rings.
    float smear = 0.0f;
    Span rings{0.0f, 0.0f};  // The piece of the way with all of it,
    float dissolve = 0.0f;   // and the part of the way that it takes to get there, and to get back.

    // The pupil gets this many pixels larger than `pupil` below, for all of this piece and with the same way there and back. It covers the
    // gaps that the shapes leave beside it before they have closed around the middle. The red middle that some eyes
    // have over their shapes (EyeDesign, core) is not covered.
    float swell = 0.0f;
    Span swollen{0.0f, 0.0f};

    // The shapes of a second pattern come in from the rim in this piece and join the first one, which only turns.
    // Backward they leave.
    Span guests{0.0f, 0.0f};
    float swing = 0.0f;  // Radians that shapes turn further on their way between their place and the rim or the pupil.

    Colours colours = Colours::Spread;
    Span spread;  // The new colours go from the middle to the rim in this piece.

    // Each shape grows out of nothing where it stands, and sinks back there. None turns into another one: only one that
    // both eyes have in the same place stays. Without this a shape comes from the nearest old one, or from the middle.
    bool in_place = false;
    // Only the shapes of the lesser eye do so, and in this piece. Those of the greater one come out of the middle in
    // `morph`. Backward the greater ones go into the middle, and the lesser ones come out where they stand.
    Span sink{0.0f, 0.0f};

    // The iris gets darker by this part in this piece of the way, 1 is black. It takes `dissolve` to get there, and to
    // get back. What lies around the iris keeps its light.
    float dark = 0.0f;
    Span darkened{0.0f, 0.0f};

    // The radius of the pupil that begins to swell, in pixels: that of the eyes that the change is for. Only for `swell`.
    float pupil = 0.0f;

    // The same kind for the way back. Every piece lies in a mirror then: a change whose pieces do not lie evenly around
    // the middle of the way looks different there.
    constexpr Change reversed() const
    {
        Change back  = *this;
        back.morph   = morph.mirrored();
        back.rings   = rings.mirrored();
        back.swollen = swollen.mirrored();
        back.guests  = guests.mirrored();
        back.spread  = spread.mirrored();
        back.darkened = darkened.mirrored();
        back.sink     = sink.mirrored();
        return back;
    }
    // Without its turn it would be another change: it spins into rings, or its shapes swing on their way.
    constexpr bool lives_by_its_turn() const
    {
        return smear > 0.0f || swing != 0.0f;
    }
    // The same for eyes that do not turn.
    constexpr Change unturned() const
    {
        Change still = *this;
        still.turn   = 0.0f;
        still.bounce = 0.0f;
        return still;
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
        const float first = sinks() ? std::min(morph.from, sink.from) : morph.from;
        return guests.to > guests.from ? std::min(first, guests.from) : first;
    }
    constexpr bool sinks() const
    {
        return sink.to > sink.from;
    }
    // The way from which nothing changes any more but the spin.
    constexpr float formed() const
    {
        return std::max({morph.to, smear > 0.0f ? rings.to + dissolve : 0.0f, guests.to, spread.to,
                         sinks() ? sink.to : 0.0f, dark > 0.0f ? darkened.to + dissolve : 0.0f});
    }
};

// Whether a change is the one between two eyes, and which way it runs then. It is made for the way from the lesser eye
// to the greater one, and runs backward for the way back: so the way back is the way there, seen in a mirror.
enum class Way : uint8_t { None, Forward, Backward };

// What a change needs on the screen. A change that begins in the middle of another one goes on from what is there,
// and if that is not what it needs, the last change of the list is taken in its place.
enum class Needs : uint8_t {
    Nothing,
    Whole,  // An eye that has its form: something that can be pushed out.
    Own,    // The shapes of the lesser of the two eyes, which the other shapes join.
};

// Whether an eye has all shapes of another one, and more: it is what that one has grown into. Its first contours are
// those that it had before.
inline bool contains(const EyeDesign& eye, const EyeDesign& own)
{
    return !own.contours.empty() && own.contours.size() < eye.contours.size() &&
           std::equal(
               own.contours.begin(), own.contours.end(), eye.contours.begin(),
               [](auto& a, auto& b) {
                   return a.points == b.points && a.radius == b.radius && a.angle == b.angle && a.repeat == b.repeat;
               });
}

// Whether an eye stands before another one in the list of the eyes. Whoever changes eyes while they are shown has them
// in other places than their list says, and answers this itself.
#ifdef EYES_ORDER_GIVEN
bool stands_before(const EyeDesign& eye, const EyeDesign& other);
#else
inline bool stands_before(const EyeDesign& eye, const EyeDesign& other)
{
    return &eye < &other;
}
#endif

// The way from one eye to another by their kinds: forward to a higher kind of eye, and between two of the same kind
// to the one that stands later in the list of the eyes.
inline Way upward(const EyeDesign& from, const EyeDesign& to)
{
    return to.kind < from.kind || (to.kind == from.kind && stands_before(to, from)) ? Way::Backward : Way::Forward;
}

}  // namespace eyes
