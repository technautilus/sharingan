/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "listed.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <span>
#include <string_view>

// What follows what: the one table in which a character says how it answers. A row is an event, one answer, and the
// effects that belong to it, with their shares (listed.h):
//
//     inline constexpr Event Events[] = {
//         {On::Rest,           Does::Gesture, {{"Snicker"}}},
//         {On::Tap,            Does::Power,   {{"Moonlight", 3}, {"Glow"}}},
//         {On::ShakeLight,     Does::Gesture},
//         {On::ShakeHard,      Does::Fight},
//     };
//
// An event without a row is answered as by the character of the pack, and if that has none either, as by nobody:
// Nobody, below. A gesture without a list has that of the first row that has one. How often, how long and how hard are
// numbers of the character, as ever: GestureOf, CastEvery, HardFrom, AfterFrom.
namespace eyes {

enum class On : uint8_t {
    Rest            = 0,  // Nobody touches it.
    Tap             = 1,
    Finger          = 2,  // One is held down, on an eye whose pattern does not turn. One that turns goes with it.
    AfterFinger     = 3,  // It has gone.
    ShakeLight      = 4,
    AfterShakeLight = 5,
    ShakeHard       = 6,  // From HardFrom on, until the shaking is over.
    AfterShakeHard  = 7,
};
inline constexpr int EventCount = 8;

// What an answer looks like is in engine/model/life.h. The numbers of both stand in the files of packs: a new one gets
// the next number, and none is used twice.
enum class Does : uint8_t {
    Nothing = 0,     // It goes on with what it does.
    Look    = 1,     // At a tap at you, and at a finger along with it.
    Gesture = 2,     // One of its list, and while it is shaken one after another. Without any that it can show it looks
                     // at you, or blinks when the shaking is over.
    Power     = 3,   // It uses its power. After shaking it blinks if it cannot, or has only just done so.
    Blink     = 4,   // Once.
    SlowBlink = 5,   // It waits a moment and blinks once, slowly.
    Glare     = 6,   // The lids narrow and the eye glows, a blink ends that, and for a while it is more awake.
    Gaze      = 7,   // It looks at you for long, blinks slowly and looks away.
    Sleep     = 8,   // The lids sink shut, stay so for some seconds, and open slowly.
    Push      = 9,   // The finger pushes the iris along, which comes back when it is let go.
    Disturbed = 10,  // The look slips a little and the lids sink a little.
    Fight     = 11,  // The lids are wide open, and the look jumps from point to point, locked between the jumps.
    Unmoved   = 12,  // It looks at you and nothing moves. What shows its power goes on to its end.
    Rocked    = 13,  // The lids sink, a little further with every nod, and the look comes to rest.
    Shut      = 14,  // The lids shut, not fast, and stay shut until it is over.
    Dizzy     = 15,  // The look swims in a circle and the lids hang unevenly. When it has gone on for a while, a sign
                     // stands in the place of the pattern and turns (Daze), and slows down when the shaking is over.
    KnockedOut = 16,  // For a moment the eye goes out and shows another sign (KnockOut). Then it goes on as in light
                      // shaking, and that does not happen again for some seconds.
    AsLight = 17,     // The same as for light shaking, or after it.
};

// What may stand in the place of the pattern for a while, in the colours of the eye itself: engine/view/signs.h. It
// comes and goes behind shut lids.
enum class Sign : uint32_t {
    None     = 0,  // The pattern of the eye.
    Spiral   = 1,
    Cross    = 2,  // An X.
    Pinpoint = 3,  // The eye is all white, with a dot in it.
};

// What a file calls them, by their numbers.
inline constexpr std::string_view EventNames[] = {
    "Rest", "Tap", "Finger", "AfterFinger", "ShakeLight", "AfterShakeLight", "ShakeHard", "AfterShakeHard"};
inline constexpr std::string_view AnswerNames[] = {"Nothing", "Look",   "Gesture", "Power", "Blink",      "SlowBlink",
                                                   "Glare",   "Gaze",   "Sleep",   "Push",  "Disturbed",  "Fight",
                                                   "Unmoved", "Rocked", "Shut",    "Dizzy", "KnockedOut", "AsLight"};

// What an answer takes with it: effects, or a sign.
enum class Takes : uint8_t { Nothing, Effects, Sign };

// Which answers each event may have. The compiler asks it here.
struct Possible {
    Does does;
    Takes takes;
    uint32_t to;  // A bit for each event.
};
constexpr uint32_t bits(std::initializer_list<On> events)
{
    uint32_t all = 0;
    for (const On on : events) all |= 1u << uint32_t(on);
    return all;
}
inline constexpr uint32_t WhileShaken   = bits({On::ShakeLight, On::ShakeHard}),
                          WhenOver      = bits({On::AfterShakeLight, On::AfterShakeHard});
inline constexpr Possible EveryAnswer[] = {
    {Does::Nothing, Takes::Nothing, bits({On::Rest, On::Finger, On::AfterFinger})},
    {Does::Look, Takes::Nothing, bits({On::Tap, On::Finger})},
    {Does::Gesture, Takes::Effects, bits({On::Rest}) | WhileShaken | WhenOver},
    {Does::Power, Takes::Effects, bits({On::Tap, On::AfterFinger}) | WhenOver},
    {Does::Blink, Takes::Nothing, bits({On::AfterFinger}) | WhenOver},
    {Does::SlowBlink, Takes::Nothing, WhenOver},
    {Does::Glare, Takes::Nothing, WhenOver},
    {Does::Gaze, Takes::Nothing, WhenOver},
    {Does::Sleep, Takes::Nothing, WhenOver},
    {Does::Push, Takes::Nothing, bits({On::Finger})},
    {Does::Disturbed, Takes::Nothing, WhileShaken},
    {Does::Fight, Takes::Nothing, WhileShaken},
    {Does::Unmoved, Takes::Nothing, WhileShaken},
    {Does::Rocked, Takes::Nothing, WhileShaken},
    {Does::Shut, Takes::Nothing, WhileShaken},
    {Does::Dizzy, Takes::Sign, WhileShaken},
    {Does::KnockedOut, Takes::Sign, bits({On::ShakeHard})},
    {Does::AsLight, Takes::Nothing, bits({On::ShakeHard, On::AfterShakeHard})},
};
static_assert(std::size(EventNames) == EventCount && std::size(AnswerNames) == std::size(EveryAnswer));
constexpr bool possible(On on, Does does)
{
    for (const Possible& one : EveryAnswer)
        if (one.does == does) return (one.to >> uint32_t(on)) & 1u;
    return false;
}

// A row. It has room for so many effects, and ends at the first one without a name.
inline constexpr int MostInRow = 12;
struct Event {
    On on;
    Does does;
    Listed effects[MostInRow]{};

    constexpr std::span<const Listed> list() const
    {
        std::size_t count = 0;
        while (count < std::size_t(MostInRow) && !effects[count].effect.empty()) ++count;
        return {effects, count};
    }
};

// The same as the file of a pack has it, and as it lies in the memory: with a list as long as it is.
struct Row {
    On on     = On::Rest;
    Does does = Does::Nothing;
    std::span<const Listed> effects;
};

// Whether a table is one: no event stands in it twice, each answer is one that its event may have, and only an answer
// that shows effects has a list of them.
constexpr bool sound_events(std::span<const Event> rows)
{
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (!possible(rows[i].on, rows[i].does)) return false;
        const bool shows = rows[i].does == Does::Gesture || rows[i].does == Does::Power;
        if (!shows && !rows[i].list().empty()) return false;
        for (std::size_t other = 0; other < i; ++other)
            if (rows[other].on == rows[i].on) return false;
    }
    return true;
}

// The answer to every event: what a character is when its own rows, those of its pack and those of nobody are put
// together.
struct Answered {
    std::array<Event, EventCount> to;

    constexpr const Event& operator[](On on) const
    {
        return to[std::size_t(on)];
    }
    // The same with the rows of a character put in the place of these.
    constexpr Answered with(std::span<const Event> rows) const
    {
        Answered all = *this;
        for (const Event& row : rows) all.to[std::size_t(row.on)] = row;
        return all;
    }
    constexpr std::array<Does, EventCount> does() const
    {
        std::array<Does, EventCount> all{};
        for (std::size_t i = 0; i < all.size(); ++i) all[i] = to[i].does;
        return all;
    }
    // Its power is what a tap shows.
    constexpr std::span<const Listed> effects() const
    {
        const Event& tap = (*this)[On::Tap];
        return tap.does == Does::Power && !tap.list().empty() ? tap.list() : std::span<const Listed>(None);
    }
    constexpr std::span<const Listed> gestures() const
    {
        for (const Event& row : to)
            if (row.does == Does::Gesture && !row.list().empty()) return row.list();
        return None;
    }
    // Complete: what a list that is left out stands for is said, and a power beside a list of its own keeps that. A row
    // points into this value.
    constexpr std::array<Row, EventCount> rows() const
    {
        std::array<Row, EventCount> all{};
        for (std::size_t i = 0; i < all.size(); ++i) {
            const Event& row = to[i];
            all[i]           = {row.on, row.does, row.list()};
            if (all[i].effects.empty() && row.does == Does::Gesture) all[i].effects = gestures();
            if (all[i].effects.empty() && row.does == Does::Power) all[i].effects = effects();
        }
        return all;
    }

private:
    static constexpr Listed None[] = {{NoEffect}};
};
inline constexpr Answered Nobody = {{{{On::Rest, Does::Nothing},
                                      {On::Tap, Does::Look},
                                      {On::Finger, Does::Look},
                                      {On::AfterFinger, Does::Nothing},
                                      {On::ShakeLight, Does::Disturbed},
                                      {On::AfterShakeLight, Does::Blink},
                                      {On::ShakeHard, Does::AsLight},
                                      {On::AfterShakeHard, Does::AsLight}}}};

}  // namespace eyes
