/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <cstdint>

// What an eye may answer with. A character names one of these: OnShake = Shake::Fight. What each looks like is in
// engine/model/life.h. The numbers are written out, as they stand for the names wherever a character is kept: a new
// answer gets the next number, and none is used twice.
namespace eyes {

// While the watch is shaken.
enum class Shake : uint32_t {
    Disturbed = 0,   // The look slips a little and the lids sink a little. That is nobody's trait.
    Fight     = 1,   // The lids are wide open, and the look jumps from point to point, locked between the jumps.
    Unmoved   = 2,   // It looks at you and nothing moves. What shows its power goes on to its end.
    Rocked    = 3,   // The lids sink, a little further with every nod, and the look comes to rest.
    Shut      = 4,   // The lids shut, not fast, and stay shut until it is over.
    AsWeak    = 5,   // Only for hard shaking: the same as for weak.
    Dizzy     = 6,   // The look swims in a circle and the lids hang unevenly. When it has gone on for a while, a sign
                     // stands in the place of the pattern and turns (Daze), and slows down when the shaking is over.
    KnockedOut = 7,  // Only for hard shaking: for a moment the eye goes out and shows another sign (KnockOut). Then it
                     // goes on as in weak shaking, and that does not happen again for some seconds.
    Gesture = 8,     // It looks at you and makes its gestures (the list Gestures), one after another: a laugh, for one.
                     // Without any that it can show it only looks at you.
};

// When it is over.
enum class After : uint32_t {
    Blink     = 0,  // It blinks once.
    Glare     = 1,  // The lids narrow and the eye glows, a blink ends that, and for a while it is more awake.
    SlowBlink = 2,  // It waits a moment and blinks once, slowly.
    Gaze      = 3,  // It looks at you for long, blinks slowly and looks away.
    Sleep     = 4,  // The lids sink shut, stay so for some seconds, and open slowly.
    AsWeak    = 5,  // Only after hard shaking: the same as after weak.
    Gesture   = 6,  // It makes one of its gestures (the list Gestures): a grin, for one. Without any it blinks.
    Power = 7,  // It uses its power, as after a tap: its signature, the first name of its list Effects, and only that.
                // It blinks if that names none, if its drawing cannot show it, or if it has only just used its power.
};

// What may stand in the place of the pattern for a while, in the colours of the eye itself: engine/view/signs.h. It
// comes and goes behind shut lids.
enum class Sign : uint32_t {
    None     = 0,  // The pattern of the eye.
    Spiral   = 1,
    Cross    = 2,  // An X.
    Pinpoint = 3,  // The eye is all white, with a dot in it.
};

// While a finger is on an eye whose pattern does not turn. The pattern of one that turns goes with the finger.
enum class Finger : uint32_t {
    Look    = 0,  // The eye looks at the finger, and goes with it. That is nobody's trait.
    Push    = 1,  // The finger pushes the iris along, which comes back when it is let go.
    Nothing = 2,  // The eye does what it does.
};

}  // namespace eyes
