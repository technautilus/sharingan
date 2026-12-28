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
#include <span>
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
    uint16_t share = 1;       // It begins a use of the power so many times as often as an effect with a share of 1.
    // Only of an effect that closes the power (Effect::closes()): one time in so many it comes, in place of what its
    // own file says. For such an effect the share counts for nothing.
    uint16_t closes_of = 0;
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
#ifdef EYES_CHARACTERS_LIVE
    // Its signature: see signature_by(). Any other build knows it from the list itself, and only if one of its eyes
    // asks for it (characters::signature_of).
    int8_t first = -1;
#endif
};
// A file may bring so many effects of its own. In a build that is given a file while it runs they have the numbers
// behind those of EYES_EFFECTS: engine/play/own.h.
inline constexpr int MostOwnEffects = 32;
#ifdef EYES_CHARACTERS_LIVE
using Shares = SharesOf<names_in(EYES_TEXT(EYES_EFFECTS)) + MostOwnEffects>;
#else
using Shares = SharesOf<names_in(EYES_TEXT(EYES_EFFECTS))>;
#endif

// The place of the signature in EYES_EFFECTS: the first name of a list. -1: the list is "every" or "none", or the pack
// does not build that effect.
template <typename Place>
constexpr int8_t signature_by(std::span<const Listed> list, const Place& place)
{
    if (list.empty() || list[0].effect == EveryEffect || list[0].effect == NoEffect) return -1;
    return int8_t(place(list[0].effect));
}
constexpr int8_t signature_in(std::span<const Listed> list, std::string_view built)
{
    return signature_by(list, [&](std::string_view name) { return place_in(built, name); });
}

// `place` gives the number of a name, or -1, and "every" is each of `count` numbers from `first` on.
template <typename Numbers, typename Place>
constexpr Numbers shares_by(std::span<const Listed> list, int first, int count, const Place& place)
{
    Numbers all;
#ifdef EYES_CHARACTERS_LIVE
    all.first = signature_by(list, place);
#endif
    if (list.size() == 1 && list[0].effect == EveryEffect) {
        all.every = true;
        for (int i = first; i < first + count && i < Numbers::Room; ++i) all.share[i] = 1;
        return all;
    }
    for (const Listed& one : list) {
        // What the pack does not build cannot be shown: a character of the shelf may be tried on in any watch. That a
        // pack builds all that its characters name is asked by its test (tests/eye_pack_test.cpp).
        const int at = place(one.effect);
        if (at < 0 || at >= Numbers::Room) continue;
        all.share[at]     = uint8_t(one.share);
        all.closes_of[at] = uint8_t(one.closes_of);
    }
    return all;
}
template <typename Numbers>
constexpr Numbers shares_in(std::span<const Listed> list, std::string_view built)
{
    return shares_by<Numbers>(list, 0, names_in(built), [&](std::string_view name) { return place_in(built, name); });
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
        if (one.effect.empty() || one.share < 1 || one.share > MostShare || one.closes_of > MostClosesOf) return false;
        if (count > 1 && (one.effect == EveryEffect || one.effect == NoEffect)) return false;
        for (std::size_t other = 0; other < i; ++other)
            if (list[other].effect == one.effect) return false;
    }
    return true;
}

// The change that an eye names for itself: how it turns into the next one, whatever the list of its pack says of two
// such eyes. The names are those of EYES_CHANGES, and the first that the two eyes can have is taken:
//
//     inline constexpr Named Changes[] = {{"Kindle"}};
//
// Of two eyes the lesser one is asked first and then the other: so the way back is what was seen, in a mirror. If none
// of them names one that they can have, the list of the pack decides. {{"none"}} is no change of its own.
struct Named {
    std::string_view change;  // Its name in EYES_CHANGES.
};
inline constexpr std::string_view NoChange = "none";

// Such a list in the numbers of a build that has so many changes: their places in EYES_CHANGES, in the order in which
// they are asked, and then None.
template <int Built>
struct PlacesOf {
    static constexpr int Room    = Built > 0 ? Built : 1;
    static constexpr int8_t None = -1;
    std::array<int8_t, Room> at  = filled();

    static constexpr std::array<int8_t, Room> filled()
    {
        std::array<int8_t, Room> all{};
        for (int8_t& one : all) one = None;
        return all;
    }
};
// The changes that a file may bring. A build that is given its characters has places for them in every list, behind
// those of EYES_CHANGES: see GivenChanges in own_change.h.
inline constexpr int MostOwnChanges = 16;
#ifdef EYES_CHARACTERS_LIVE
using Places = PlacesOf<names_in(EYES_TEXT(EYES_CHANGES)) + MostOwnChanges>;
#else
using Places = PlacesOf<names_in(EYES_TEXT(EYES_CHANGES))>;
#endif

// `place` says the place of a name, or -1.
template <typename Numbers, typename Place>
constexpr Numbers places_by(std::span<const Named> list, const Place& place_of)
{
    Numbers all;
    int known = 0;
    for (const Named& one : list) {
        // As with the effects: what the pack does not build is left out, and its test asks for it.
        const int place = place_of(one.change);
        // A file may name one twice, and that is asked once: so there is always room for every change of the build.
        bool again = place < 0;
        for (int i = 0; i < known; ++i) again = again || all.at[i] == place;
        if (!again) all.at[known++] = int8_t(place);
    }
    return all;
}
template <typename Numbers>
constexpr Numbers places_in(std::span<const Named> list, std::string_view built)
{
    return places_by<Numbers>(list, [&](std::string_view name) { return place_in(built, name); });
}

// As above, for the changes: the first name that the pack does not build, and whether a list is one.
template <std::size_t count>
constexpr std::string_view not_built(const Named (&list)[count], std::string_view built)
{
    if (count == 1 && list[0].change == NoChange) return {};
    for (const Named& one : list)
        if (place_in(built, one.change) < 0) return one.change;
    return {};
}
template <std::size_t count>
constexpr bool sound_list(const Named (&list)[count])
{
    for (std::size_t i = 0; i < count; ++i) {
        if (list[i].change.empty() || (count > 1 && list[i].change == NoChange)) return false;
        for (std::size_t other = 0; other < i; ++other)
            if (list[other].change == list[i].change) return false;
    }
    return true;
}

// The gestures as a file says them. {{"none"}} is what a character has that says nothing of them, and then the file
// says nothing either.
constexpr std::span<const Listed> gestures_said(std::span<const Listed> list)
{
    return list.size() == 1 && list[0].effect == NoEffect ? std::span<const Listed>{} : list;
}
// The changes of its own in the same way.
constexpr std::span<const Named> changes_said(std::span<const Named> list)
{
    return list.size() == 1 && list[0].change == NoChange ? std::span<const Named>{} : list;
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
