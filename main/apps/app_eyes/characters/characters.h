/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The characters of a build, as its pack names them (choice.h): one for all its eyes, and beside it those that single
// eyes have.
//
//     #define EYES_CHARACTER restless                         the character of the pack: a file of this folder
//     #define EYES_CHARACTERS (sleepy, itachi), (veteran, madara, shisui)
//                                                             and beside it: (a file, the eyes that have it), ...
//
// An eye that the second line does not name has the character of the pack. A file says what it changes: what it leaves
// out is as in the character of the pack, and what that leaves out is the engine's own number (habits.h). Each file is
// read once, and from then on the build holds complete values and nothing else: characters::All, and for each eye its
// place there. The life has one of them (EYES_HAS_A_CHARACTER, below).
#include "../choice.h"
#include "../engine/beside.h"
#include "../engine/model/eye_design.h"
#include "../engine/model/eye_order.h"
#include "../engine/kinds/character.h"
#include "../engine/kinds/habits.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>

#ifdef EYES_CHARACTERS
#define EYES_CHARACTER_SLOTS EYES_COUNT(EYES_CHARACTERS)
#else
#define EYES_CHARACTER_SLOTS 0
#endif
#if EYES_CHARACTER_SLOTS > 32
#error "EYES_CHARACTERS names more than 32 characters: a pack has room for so many beside its own."
#endif

// Where each number is written that is seen from a namespace: by this a character tells what a file says of its own.
#define EYES_HABIT_PLACE(number, type, name, Name, own, unit, least, greatest, text) &Name,
#define EYES_HABIT_PLACES                                         \
    ::eyes::characters::Written                                   \
    {                                                             \
        &Powers, &Events, &Changes, EYES_HABITS(EYES_HABIT_PLACE) \
    }

// The numbers and lists that the table of the events gives (engine/kinds/events.h). No file writes them beside it.
#define EYES_NOT_WRITTEN(Name) same_place(Name, ::eyes::characters::Name)
#define EYES_ONLY_THE_TABLE                                                                              \
    (EYES_NOT_WRITTEN(OnShake) && EYES_NOT_WRITTEN(OnShakeHard) && EYES_NOT_WRITTEN(AfterShake) &&       \
     EYES_NOT_WRITTEN(AfterShakeHard) && EYES_NOT_WRITTEN(OnFinger) && EYES_NOT_WRITTEN(FingerBlinks) && \
     EYES_NOT_WRITTEN(FingerCasts) && EYES_NOT_WRITTEN(Effects) && EYES_NOT_WRITTEN(Gestures))

// What the table and the lists of names must keep, wherever a character writes one.
#define EYES_LISTED_WELL                                                                                             \
    static_assert(EYES_ONLY_THE_TABLE,                                                                               \
                  "A character says OnShake, AfterShake, OnFinger, Effects, Gestures or another line that is now a " \
                  "row of its table Events: python3 tools/eyes/to_events.py <file> rewrites it");                    \
    static_assert(sound_events(Events),                                                                              \
                  "The table Events of a character has an event twice, an answer that its event "                    \
                  "cannot have, or effects beside an answer that shows none");                                       \
    static_assert(one_list_each(To),                                                                                 \
                  "Two rows of the table Events of a character have other gestures, or a power "                     \
                  "that is not that of the tap: no eye can do that yet (README.md of the app)");                     \
    static_assert(sound_list(To.effects()),                                                                          \
                  "The effects of the tap of a character name one twice, or beside \"every\" or "                    \
                  "\"none\", or have a share that is not 1 to 100");                                                 \
    static_assert(sound_gestures(To.gestures()),                                                                     \
                  "The gestures of a character name one twice, or beside \"none\", or say "                          \
                  "\"every\" or closes_of, or have a share that is not 1 to 100");                                   \
    static_assert(sound_list(Changes), "The list Changes of a character names a change twice, or beside \"none\"")

namespace eyes::characters {
#define EYES_ONE(number, type, name, Name, own, unit, least, greatest, text) +1
using Written = std::array<const void*, 3 EYES_HABITS(EYES_ONE)>;
#undef EYES_ONE
// Whether two files say the same of their own. Place by place: not every compiler compares two such tables as a whole
// while it compiles.
constexpr bool same_places(const Written& one, const Written& other)
{
    for (std::size_t i = 0; i < one.size(); ++i) {
        if (one[i] != other[i]) return false;
    }
    return true;
}
// Whether a name means what it means in the engine: no file has written it.
template <typename Said, typename Own>
constexpr bool same_place(const Said& said, const Own& own)
{
    if constexpr (std::is_same_v<Said, Own>) return &said == &own;
    return false;
}
// The lists of a character that the file of a pack has too, with the names: for the tools that write one.
struct Lists {
    std::span<const Listed> effects;
    std::span<const std::string_view> never;
    std::span<const Listed> gestures;
    std::span<const Named> changes;
};
}  // namespace eyes::characters

// The character of the pack. Its file is written in the namespace eyes::feel, as every part of the shelf is, and is
// read here into one of its own that lies inside that of the engine's numbers.
#define feel characters::pack
#include EYES_FILE(., EYES_CHARACTER)
#undef feel

namespace eyes::characters {
namespace pack {
// For a name that is asked with its namespace, as feel::GlanceOf is: what the file leaves out is the engine's.
using namespace eyes::characters;
inline constexpr Answered To    = Nobody.with(Events);
inline constexpr Habits Whole   = answering(EYES_HABITS_HERE, To);
inline constexpr Written Places = EYES_HABIT_PLACES;
inline constexpr Shares Share   = shares_in<Shares>(To.effects(), EYES_TEXT(EYES_EFFECTS));
inline constexpr Shares Moves   = shares_in<Shares>(To.gestures(), EYES_TEXT(EYES_EFFECTS));
EYES_LISTED_WELL;
inline constexpr std::string_view NotBuilt     = not_built(To.effects(), To.gestures(), EYES_TEXT(EYES_EFFECTS));
inline constexpr ::eyes::Places Ways           = places_in<::eyes::Places>(Changes, EYES_TEXT(EYES_CHANGES));
inline constexpr std::string_view WaysNotBuilt = not_built(Changes, EYES_TEXT(EYES_CHANGES));
inline constexpr Lists Said = {To.effects(), Never, gestures_said(To.gestures()), changes_said(Changes)};
}  // namespace pack
// The character at a place of the line EYES_CHARACTERS, from 1 on. slot.h says what it is for each place that the line
// has.
template <int place>
inline constexpr Habits Slot = pack::Whole;
template <int place>
inline constexpr Shares SlotShare = pack::Share;
template <int place>
inline constexpr Shares SlotMoves = pack::Moves;
template <int place>
inline constexpr std::string_view SlotNotBuilt = pack::NotBuilt;
template <int place>
inline constexpr ::eyes::Places SlotWays = pack::Ways;
template <int place>
inline constexpr std::string_view SlotWaysNotBuilt = pack::WaysNotBuilt;
template <int place>
inline constexpr Lists SlotLists = pack::Said;
}  // namespace eyes::characters

#define EYES_SLOT 1
#include "slot.h"
#define EYES_SLOT 2
#include "slot.h"
#define EYES_SLOT 3
#include "slot.h"
#define EYES_SLOT 4
#include "slot.h"
#define EYES_SLOT 5
#include "slot.h"
#define EYES_SLOT 6
#include "slot.h"
#define EYES_SLOT 7
#include "slot.h"
#define EYES_SLOT 8
#include "slot.h"
#define EYES_SLOT 9
#include "slot.h"
#define EYES_SLOT 10
#include "slot.h"
#define EYES_SLOT 11
#include "slot.h"
#define EYES_SLOT 12
#include "slot.h"
#define EYES_SLOT 13
#include "slot.h"
#define EYES_SLOT 14
#include "slot.h"
#define EYES_SLOT 15
#include "slot.h"
#define EYES_SLOT 16
#include "slot.h"
#define EYES_SLOT 17
#include "slot.h"
#define EYES_SLOT 18
#include "slot.h"
#define EYES_SLOT 19
#include "slot.h"
#define EYES_SLOT 20
#include "slot.h"
#define EYES_SLOT 21
#include "slot.h"
#define EYES_SLOT 22
#include "slot.h"
#define EYES_SLOT 23
#include "slot.h"
#define EYES_SLOT 24
#include "slot.h"
#define EYES_SLOT 25
#include "slot.h"
#define EYES_SLOT 26
#include "slot.h"
#define EYES_SLOT 27
#include "slot.h"
#define EYES_SLOT 28
#include "slot.h"
#define EYES_SLOT 29
#include "slot.h"
#define EYES_SLOT 30
#include "slot.h"
#define EYES_SLOT 31
#include "slot.h"
#define EYES_SLOT 32
#include "slot.h"

namespace eyes {

namespace characters {

inline constexpr int Beside = EYES_CHARACTER_SLOTS;  // Characters that the pack names beside its own.
#ifdef EYES_CHARACTERS_LIVE
// A build that is given characters while it runs: whoever gives them says which one an eye has. This is asked for every
// eye, those of the pack too, and built() below says what the build would have said. The same eye gets the same
// character at the same place, for as long as it is the same: by the place the life knows whether the next eye has
// another one. Every watch is built so, too (watch_pack.cpp).
const Habits& given(const EyeDesign& eye);
const Shares& given_shares(const EyeDesign& eye);  // And what it shows of its power,
const Shares& given_moves(const EyeDesign& eye);   // what it does by itself,
const Places& given_ways(const EyeDesign& eye);    // and the changes that it names for itself.
// Any number can change here, so nothing may be left out because no character of the pack has it: every switch that is
// asked of All when the code is compiled begins with "Live ||", as with the styles.
inline constexpr bool Live = true;
#else
inline constexpr bool Live = false;
#endif
// All of them, complete: that of the pack first.
template <std::size_t... place>
constexpr std::array<Habits, sizeof...(place)> all(std::index_sequence<place...>)
{
    return {{Slot<int(place)>...}};
}
inline constexpr std::array<Habits, 1 + Beside> All = all(std::make_index_sequence<1 + Beside>{});
// As styles::number_of(): a constant, if all characters of the build say the same.
template <auto number>
constexpr auto number_of(const Habits& habits)
{
    if constexpr (!Live &&
                  std::all_of(All.begin(), All.end(), [](const Habits& one) { return one.*number == All[0].*number; }))
        return All[0].*number;
    else
        return habits.*number;
}

// The effects of each of them, in the same order: what it shows of its power, and how often (engine/kinds/listed.h).
// Beside its numbers and not among them, as only who picks an effect asks for it: once for a use of the power.
template <std::size_t... place>
constexpr std::array<Shares, sizeof...(place)> all_shares(std::index_sequence<place...>)
{
    return {{SlotShare<int(place)>...}};
}
inline constexpr std::array<Shares, 1 + Beside> Share = all_shares(std::make_index_sequence<1 + Beside>{});
// And what it does by itself, in the same way.
template <std::size_t... place>
constexpr std::array<Shares, sizeof...(place)> all_moves(std::index_sequence<place...>)
{
    return {{SlotMoves<int(place)>...}};
}
inline constexpr std::array<Shares, 1 + Beside> Moves = all_moves(std::make_index_sequence<1 + Beside>{});
// The first name on the lists of each of them that the pack does not build, or an empty one. For the test of a pack.
template <std::size_t... place>
constexpr std::array<std::string_view, sizeof...(place)> all_not_built(std::index_sequence<place...>)
{
    return {{SlotNotBuilt<int(place)>...}};
}
inline constexpr std::array<std::string_view, 1 + Beside> NotBuilt =
    all_not_built(std::make_index_sequence<1 + Beside>{});
// The changes that each of them names for itself, and the first name that the pack does not build, in the same way.
template <std::size_t... place>
constexpr std::array<Places, sizeof...(place)> all_ways(std::index_sequence<place...>)
{
    return {{SlotWays<int(place)>...}};
}
inline constexpr std::array<Places, 1 + Beside> Ways = all_ways(std::make_index_sequence<1 + Beside>{});
template <std::size_t... place>
constexpr std::array<std::string_view, sizeof...(place)> all_ways_not_built(std::index_sequence<place...>)
{
    return {{SlotWaysNotBuilt<int(place)>...}};
}
inline constexpr std::array<std::string_view, 1 + Beside> WaysNotBuilt =
    all_ways_not_built(std::make_index_sequence<1 + Beside>{});
// Whether some eye of the build names a change for itself. If not, the build has nothing of it.
constexpr bool names_ways()
{
    for (const Places& ways : Ways)
        if (ways.at[0] != Places::None) return true;
    return false;
}
inline constexpr bool NameWays = Live || names_ways();

template <std::size_t... place>
constexpr std::array<Lists, sizeof...(place)> all_lists(std::index_sequence<place...>)
{
    return {{SlotLists<int(place)>...}};
}
inline constexpr std::array<Lists, 1 + Beside> AllLists = all_lists(std::make_index_sequence<1 + Beside>{});
// Whether some eye of the build answers to shaking with something else than a fight and its glare. If not, the build
// has nothing of the other answers (engine/model/life.h).
constexpr bool only_fights(const Habits& habits)
{
    return habits.on_shake == Shake::Fight && habits.after_shake == After::Glare &&
           (habits.after_shake_hard == After::AsWeak || habits.after_shake_hard == After::Glare) &&
           (habits.on_shake_hard == Shake::AsWeak || habits.on_shake_hard == Shake::Fight);
}
constexpr bool only_fight()
{
    for (const Habits& habits : All)
        if (!only_fights(habits)) return false;
    return true;
}
inline constexpr bool Answers = Live || !only_fight();
// Whether some eye of the build may show a sign in the place of its pattern. If not, the drawing knows nothing of them.
// A build that is given its characters has them all: nobody knows what they will say.
constexpr bool some_sign()
{
    for (const Habits& habits : All)
        if (habits.on_shake == Shake::Dizzy || habits.on_shake_hard == Shake::Dizzy ||
            habits.on_shake_hard == Shake::KnockedOut)
            return true;
    return false;
}
inline constexpr bool Signs = Live || some_sign();
// Whether a finger turns the pattern of every eye of the build. If so, the build has nothing of what a finger does
// else.
constexpr bool all_turn()
{
    for (const Habits& habits : All)
        if (!habits.turns) return false;
    return true;
}
inline constexpr bool AllTurn = !Live && all_turn();
// Whether a finger does something else to some eye of the build: its pattern does not turn, or it lets you wait after a
// tap and shows before that that it has felt you. If not, the build has nothing of it.
constexpr bool one_feels()
{
    for (const Habits& habits : All)
        if (!habits.turns || habits.tap_wait_to > 0.0f) return true;
    return false;
}
inline constexpr bool Feels = Live || one_feels();

// Whether this one makes gestures while the watch is shaken, or when that is over.
constexpr bool shaken_gestures(const Habits& habits)
{
    return habits.on_shake == Shake::Gesture || habits.on_shake_hard == Shake::Gesture ||
           habits.after_shake == After::Gesture || habits.after_shake_hard == After::Gesture;
}
// Whether some eye of the build makes a gesture, by itself or for shaking. If not, the build has nothing of it.
constexpr bool one_moves()
{
    for (std::size_t place = 0; place < All.size(); ++place)
        for (const uint8_t share : Moves[place].share)
            if (share > 0 && (All[place].gesture_of > 0 || shaken_gestures(All[place]))) return true;
    return false;
}
inline constexpr bool Gesture = Live || one_moves();

// Whether some eye of the build uses its power when the shaking is over. If not, the build has nothing of it.
constexpr bool one_strikes()
{
    for (const Habits& habits : All)
        if (habits.after_shake == After::Power || habits.after_shake_hard == After::Power) return true;
    return false;
}
inline constexpr bool Strikes = Live || one_strikes();

// Whether the lids of some eye of the build slant or smile without an effect. If not, the build has nothing of it.
constexpr bool one_slants()
{
    for (const Habits& habits : All)
        if (habits.fight_slant != 0.0f || habits.shaken_slant != 0.0f || habits.rest_slant != 0.0f ||
            habits.rest_smile != 0.0f)
            return true;
    return false;
}
inline constexpr bool Slants = Live || one_slants();

// Whether some eye of the build blinks like a clock. If not, the build has nothing of it.
constexpr bool one_beats()
{
    for (const Habits& habits : All)
        if (habits.blink_every > 0.0f) return true;
    return false;
}
inline constexpr bool Beats = Live || one_beats();

// Whether this one never blinks: not by itself, and not around its power. Then no blink opens it either.
constexpr bool never_blinks(const Habits& habits)
{
    return habits.blink_of == 0 && habits.blink_ends == 0 && habits.blink_every == 0.0f && habits.blink_before == 0 &&
           habits.blink_after_power == 0;
}
constexpr bool one_never_blinks()
{
    for (const Habits& habits : All)
        if (never_blinks(habits)) return true;
    return false;
}
inline constexpr bool Unblinking = Live || one_never_blinks();

// Whether some eye of the build looks to the place of a tap. If not, the build does not even keep where that was.
constexpr bool one_looks_there()
{
    for (const Habits& habits : All)
        if (habits.tap_look > 0.0f) return true;
    return false;
}
inline constexpr bool LooksThere = Live || one_looks_there();

// Whether some eye of the build gets bored when nobody comes. If not, the build does not count that time.
constexpr bool one_is_bored()
{
    for (const Habits& habits : All)
        if (habits.away_most > habits.away_of) return true;
    return false;
}
inline constexpr bool Bored = Live || one_is_bored();

// Which eye has which: for each eye of EYES_ORDER the place of its character in All (engine/beside.h).
#ifdef EYES_CHARACTERS
inline constexpr beside::Wearers Worn_by = beside::wearers(EYES_TEXT(EYES_CHARACTERS), Order);
#else
inline constexpr beside::Wearers Worn_by{};
#endif
EYES_WORN_WELL(Worn_by, Beside, "EYES_CHARACTERS", "character");

// The place in All of the character of an eye of the build. An eye that is not one of designs() has that of the pack.
inline std::size_t place_of(const EyeDesign& eye)
{
    const auto eyes = designs();
    const auto at = std::uintptr_t(&eye), first = std::uintptr_t(eyes.data());
    const std::size_t place = (at - first) / sizeof(EyeDesign);
    return at >= first && place < eyes.size() && place < Worn_by.of.size() ? Worn_by.of[place] : 0;
}
// The character that the pack of the build gives an eye.
inline const Habits& built(const EyeDesign& eye)
{
    return All[Beside > 0 ? place_of(eye) : 0];
}
inline const Shares& built_shares(const EyeDesign& eye)
{
    return Share[Beside > 0 ? place_of(eye) : 0];
}
inline const Shares& built_moves(const EyeDesign& eye)
{
    return Moves[Beside > 0 ? place_of(eye) : 0];
}
inline const Places& built_ways(const EyeDesign& eye)
{
    return Ways[Beside > 0 ? place_of(eye) : 0];
}
// What the character of an eye shows of its power.
inline const Shares& shares_of(const EyeDesign& eye)
{
#ifdef EYES_CHARACTERS_LIVE
    return given_shares(eye);
#else
    return built_shares(eye);
#endif
}
// The signature of an eye by its place in EYES_EFFECTS, or -1 (engine/kinds/listed.h). Only asked if Strikes.
inline int8_t signature_of(const EyeDesign& eye)
{
#ifdef EYES_CHARACTERS_LIVE
    return shares_of(eye).first;
#else
    static constexpr auto First = [] {
        std::array<int8_t, AllLists.size()> first{};
        for (std::size_t i = 0; i < first.size(); ++i)
            first[i] = signature_in(AllLists[i].effects, EYES_TEXT(EYES_EFFECTS));
        return first;
    }();
    return First[Beside > 0 ? place_of(eye) : 0];
#endif
}
// The changes that the character of an eye names for itself.
inline const Places& ways_of(const EyeDesign& eye)
{
#ifdef EYES_CHARACTERS_LIVE
    return given_ways(eye);
#else
    return built_ways(eye);
#endif
}
// The character of an eye.
inline const Habits& of(const EyeDesign& eye)
{
#ifdef EYES_CHARACTERS_LIVE
    return given(eye);
#else
    return built(eye);
#endif
}
// Whether a change between two eyes may turn: only if the patterns of both do.
inline bool both_turn(const EyeDesign& one, const EyeDesign& other)
{
    return AllTurn || (of(one).turns && of(other).turns);
}
// What it does by itself.
inline const Shares& moves_of(const EyeDesign& eye)
{
#ifdef EYES_CHARACTERS_LIVE
    return given_moves(eye);
#else
    return built_moves(eye);
#endif
}

}  // namespace characters

}  // namespace eyes

/**
 * @brief Who has a character: the life, and an effect while it plays. Its class begins with the line
 * EYES_HAS_A_CHARACTER. From then on it reads the numbers as _habits->glance_of, and never from a file of characters/.
 *
 * As with the styles (EYES_WEARS_A_STYLE in styles/styles.h), a build with one character has them as constants: who has
 * it holds nothing, and every number is folded into the code as if it were written there. A build whose eyes have
 * characters of their own, or are given them while it runs, holds a pointer. This is the only place that knows which of
 * the two a build is. And it is a line in the class and not a class to inherit from, for the reason that is written there.
 *
 * What the line gives:
 *   behave_as(whose)   takes on the character of an eye, that of somebody else who has one, or a character itself.
 *   habits()           the character that it has.
 *   behaves_as(eye)    whether that is the character of this eye.
 *   _habits            the pointer to it, for the class itself.
 */
#if EYES_CHARACTER_SLOTS == 0 && !defined(EYES_CHARACTERS_LIVE)
#define EYES_HAS_A_CHARACTER                                                                                           \
public:                                                                                                                \
    template <typename Whose>                                                                                          \
    static constexpr void behave_as(const Whose&)                                                                      \
    {                                                                                                                  \
    }                                                                                                                  \
    static constexpr const ::eyes::Habits& habits()                                                                    \
    {                                                                                                                  \
        return *_habits;                                                                                               \
    }                                                                                                                  \
    static constexpr bool behaves_as(const ::eyes::EyeDesign&)                                                         \
    {                                                                                                                  \
        return true;                                                                                                   \
    }                                                                                                                  \
                                                                                                                       \
private:                                                                                                               \
    static constexpr const ::eyes::Habits* _habits = &::eyes::characters::All[0];
#else
#define EYES_HAS_A_CHARACTER                                                                                           \
public:                                                                                                                \
    void behave_as(const ::eyes::EyeDesign& eye)                                                                       \
    {                                                                                                                  \
        _habits = &::eyes::characters::of(eye);                                                                        \
    }                                                                                                                  \
    void behave_as(const ::eyes::Habits& habits)                                                                       \
    {                                                                                                                  \
        _habits = &habits;                                                                                             \
    }                                                                                                                  \
    template <typename Whose>                                                                                          \
    void behave_as(const Whose& other)                                                                                 \
    {                                                                                                                  \
        _habits = &other.habits();                                                                                     \
    }                                                                                                                  \
    const ::eyes::Habits& habits() const                                                                               \
    {                                                                                                                  \
        return *_habits;                                                                                               \
    }                                                                                                                  \
    bool behaves_as(const ::eyes::EyeDesign& eye) const                                                                \
    {                                                                                                                  \
        return _habits == &::eyes::characters::of(eye);                                                                \
    }                                                                                                                  \
                                                                                                                       \
private:                                                                                                               \
    const ::eyes::Habits* _habits = &::eyes::characters::All[0];
#endif

namespace eyes {

// The numbers of the character of the pack by their names, as the tests and the previews ask for them: feel::GlanceOf.
namespace feel {
using namespace characters::pack;
}

}  // namespace eyes
