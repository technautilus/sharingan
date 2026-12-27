/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_order.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

// What a character shows when it uses its power: its list of effects. A pack says which effects are built
// (EYES_EFFECTS), and that is all that its eyes can have. A character says which of them are its own, and how often
// each comes:
//
//     inline constexpr Listed Effects[] = {{"Heartbeat", 3}, {"Glow"}, {.effect = "Negative", .closes_of = 2}};
//
// The first name is the signature: what people know this eye by. The place says it, and not the share, because a
// signature may be the rare one.
//
// An eye shows nothing that is not on the list of its character. A list with the one word "every" is every effect of
// the pack, each as often as the others, and one with the one word "none" is no effect at all.
//
// A character has a second list of this kind, its gestures: small things that it does by itself, now and then, and
// without a tap. They are effects too, and the pack builds them in the same line:
//
//     inline constexpr Listed Gestures[] = {{"NodOff", 3}, {"Grin"}};
//
// How often one of them comes at all is said by GestureOf and GestureEvery (habits.h). A gesture closes nothing, and
// "every" is no list of gestures: the effects of the power are none.

namespace eyes {

struct Listed {
    std::string_view effect;  // Its name in EYES_EFFECTS.
    int share = 1;            // It begins a use of the power so many times as often as an effect with a share of 1.
    // Only of an effect that closes the power (Effect::closes()): one time in so many it comes, in place of what its
    // own file says. For such an effect the share counts for nothing.
    int closes_of = 0;
};

inline constexpr std::string_view EveryEffect = "every", NoEffect = "none";
inline constexpr int MostShare = 100, MostClosesOf = 255;

// Such a list in the numbers of a build that has so many effects: for each effect of the pack, by its place in
// EYES_EFFECTS. There is room for as many as the pack names, and for no more: each character has one of these.
template <int Built>
struct SharesOf {
    static constexpr int Room = Built > 0 ? Built : 1;  // Not every compiler likes an array without a place.
    std::array<uint8_t, Room> share{};                  // 0: the character does not have it.
    std::array<uint8_t, Room> closes_of{};              // 0: as the effect says itself.
    bool every = false;                                 // The character says no list of its own.
};
using Shares = SharesOf<names_in(EYES_TEXT(EYES_EFFECTS))>;

template <typename Numbers, std::size_t count>
constexpr Numbers shares_in(const Listed (&list)[count], std::string_view built)
{
    Numbers all;
    if (count == 1 && list[0].effect == EveryEffect) {
        all.every = true;
        for (int i = 0; i < names_in(built) && i < Numbers::Room; ++i) all.share[i] = 1;
        return all;
    }
    for (const Listed& one : list) {
        // What the pack does not build cannot be shown: a character of the shelf may be tried on in any watch. That a
        // pack builds all that its characters name is asked by its test (tests/eye_pack_test.cpp).
        const int at = place_in(built, one.effect);
        if (at < 0 || at >= Numbers::Room) continue;
        all.share[at]     = uint8_t(one.share);
        all.closes_of[at] = uint8_t(one.closes_of);
    }
    return all;
}

// The first name of a list that the pack does not build, or an empty one.
template <std::size_t count>
constexpr std::string_view not_built(const Listed (&list)[count], std::string_view built)
{
    if (count == 1 && (list[0].effect == EveryEffect || list[0].effect == NoEffect)) return {};
    for (const Listed& one : list)
        if (place_in(built, one.effect) < 0) return one.effect;
    return {};
}

// The same for both lists of a character.
template <std::size_t effects, std::size_t gestures>
constexpr std::string_view not_built(const Listed (&shown)[effects], const Listed (&made)[gestures],
                                     std::string_view built)
{
    const std::string_view first = not_built(shown, built);
    return first.empty() ? not_built(made, built) : first;
}

// Whether a list is one: no effect stands in it twice, "every" and "none" stand alone, and the numbers are in their
// ranges.
template <std::size_t count>
constexpr bool sound_list(const Listed (&list)[count])
{
    for (std::size_t i = 0; i < count; ++i) {
        const Listed& one = list[i];
        if (one.effect.empty() || one.share < 1 || one.share > MostShare || one.closes_of < 0 ||
            one.closes_of > MostClosesOf)
            return false;
        if (count > 1 && (one.effect == EveryEffect || one.effect == NoEffect)) return false;
        for (std::size_t other = 0; other < i; ++other)
            if (list[other].effect == one.effect) return false;
    }
    return true;
}

// The same for a list of gestures.
template <std::size_t count>
constexpr bool sound_gestures(const Listed (&list)[count])
{
    for (const Listed& one : list)
        if (one.effect == EveryEffect || one.closes_of != 0) return false;
    return sound_list(list);
}

}  // namespace eyes
