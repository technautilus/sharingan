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
// Nobody, below. Each row has a list of its own, and one without has that of the first row with the same answer: for a
// power that is the row of the tap, if it has one. How often, how long and how hard are numbers of the character, as
// ever: GestureOf, CastEvery, HardFrom, AfterFrom.
//
// Only at rest an eye may do two things, now and then each: a gesture, and its power. They are two rows, in this order.
// Its power by itself (CastEvery) is that of the tap, and needs a row only if it is another one.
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
                     // at you, or blinks when the finger has gone or the shaking is over.
    Power     = 3,   // It uses its power. After shaking that is one effect of the list, alone, and it blinks if it can
                     // show none, or has only just used it.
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
    {Does::Nothing, Takes::Nothing, bits({On::Rest, On::Tap, On::Finger, On::AfterFinger})},
    {Does::Look, Takes::Nothing, bits({On::Tap, On::Finger})},
    {Does::Gesture, Takes::Effects, bits({On::Rest, On::Tap, On::AfterFinger}) | WhileShaken | WhenOver},
    {Does::Power, Takes::Effects, bits({On::Rest, On::Tap, On::AfterFinger}) | WhenOver},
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

// Two rows of one table, in this order: each event stands there once, in the order of their numbers, and only rest may
// have both a gesture and a power.
constexpr bool in_order(const Row& one, const Row& next)
{
    return one.on < next.on || (one.on == On::Rest && next.on == On::Rest && one.does == Does::Gesture &&
                                next.does == Does::Power);
}

// Whether a table is one: no event stands in it twice, but for the two rows of rest, each answer is one that its event
// may have, and only an answer that shows effects has a list of them. Each list is one, too: that of a gesture has the
// names of its effects, and closes nothing.
constexpr bool sound_events(std::span<const Event> rows)
{
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (!possible(rows[i].on, rows[i].does)) return false;
        const std::span<const Listed> list = rows[i].list();
        const bool gesture = rows[i].does == Does::Gesture, power = rows[i].does == Does::Power;
        if (!list.empty() && !(gesture ? sound_gestures(list) : power && sound_list(list))) return false;
        for (std::size_t other = 0; other < i; ++other)
            if (rows[other].on == rows[i].on && !in_order({rows[other].on, rows[other].does, {}}, {rows[i].on, rows[i].does, {}}))
                return false;
    }
    return true;
}

// The answer to every event: what a character is when its own rows, those of its pack and those of nobody are put
// together.
struct Answered {
    std::array<Event, EventCount> to;
    Event by_itself = {On::Rest, Does::Nothing};  // Its power at rest, if it has a row of its own.

    constexpr const Event& operator[](On on) const
    {
        return to[std::size_t(on)];
    }
    // The same with the rows of a character put in the place of these. Who says what it does at rest says all of it.
    constexpr Answered with(std::span<const Event> rows) const
    {
        Answered all = *this;
        for (const Event& row : rows)
            if (row.on == On::Rest) all.to[0] = all.by_itself = {On::Rest, Does::Nothing};
        for (const Event& row : rows)
            (row.on == On::Rest && row.does == Does::Power ? all.by_itself : all.to[std::size_t(row.on)]) = row;
        return all;
    }
    // The list of the first row with this answer, the tap before the others. None: {{"none"}}.
    constexpr std::span<const Listed> first(Does does) const
    {
        const Event& tap = (*this)[On::Tap];
        if (does == Does::Power && tap.does == does && !tap.list().empty()) return tap.list();
        if (by_itself.does == does && !by_itself.list().empty()) return by_itself.list();
        for (const Event& row : to)
            if (row.does == does && !row.list().empty()) return row.list();
        return None;
    }
    // Complete, in the order of the events: what a list that is left out stands for is said. They point into this value.
    struct Rows {
        std::array<Row, EventCount + 1> all{};
        std::size_t count = 0;

        constexpr operator std::span<const Row>() const
        {
            return {all.data(), count};
        }
    };
    constexpr Rows rows() const
    {
        Rows rows;
        const auto add = [&](const Event& row) {
            Row& one = rows.all[rows.count++];
            one      = {row.on, row.does, row.list()};
            if (one.effects.empty() && (row.does == Does::Gesture || row.does == Does::Power))
                one.effects = first(row.does);
        };
        const bool power = by_itself.does == Does::Power;
        if (!power || to[0].does != Does::Nothing) add(to[0]);
        if (power) add(by_itself);
        for (std::size_t i = 1; i < to.size(); ++i) add(to[i]);
        return rows;
    }

private:
    static constexpr Listed None[] = {{NoEffect}};
};
// The list of an answer to an event in such rows. Empty: it has none, or does not do that then.
constexpr std::span<const Listed> list_in(std::span<const Row> rows, On on, Does does)
{
    for (const Row& row : rows)
        if (row.on == on && row.does == does) return row.effects;
    return {};
}
inline constexpr Answered Nobody = {{{{On::Rest, Does::Nothing},
                                      {On::Tap, Does::Look},
                                      {On::Finger, Does::Look},
                                      {On::AfterFinger, Does::Nothing},
                                      {On::ShakeLight, Does::Disturbed},
                                      {On::AfterShakeLight, Does::Blink},
                                      {On::ShakeHard, Does::AsLight},
                                      {On::AfterShakeHard, Does::AsLight}}}};

}  // namespace eyes
