/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Whether a character is in the ranges of its table (engine/kinds/habits.h), and keeps what several of its numbers must keep
// together. The ranges are a loop over the table: no field is named there, and one that the table gets is checked
// without a line more.
#pragma once
#include "../main/apps/app_eyes/engine/kinds/habits.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>

namespace eyes {

// A field of a character, as a number.
inline float number_in(const Habits& habits, const HabitField& field)
{
    const auto* bytes = reinterpret_cast<const unsigned char*>(&habits) + field.place;
    if (field.type == HabitField::Type::Flag) return *bytes;
    if (field.type == HabitField::Type::Count || field.type == HabitField::Type::Choice) {
        uint32_t count;
        std::memcpy(&count, bytes, sizeof(count));
        return float(count);
    }
    float number;
    std::memcpy(&number, bytes, sizeof(number));
    return number;
}

// The first field of a character that is outside its range, in words. Nothing if all of them are inside.
inline std::string outside(const Habits& habits)
{
    for (const HabitField& field : HabitFields) {
        const float number = number_in(habits, field);
        if (number >= field.least && number <= field.greatest) continue;  // A number that is none is outside.
        char text[160];
        std::snprintf(text, sizeof(text), "%s (field %d) is %g, and may be %g to %g", field.name, int(field.number),
                      double(number), double(field.least), double(field.greatest));
        return text;
    }
    return {};
}

// What the life relies on beyond the ranges: the first thing that does not hold, in words, or nothing. `picture` is the
// time of one, in seconds.
inline std::string broken(const Habits& habits, float picture)
{
    if (habits.away_most > 0 && habits.away_most <= habits.away_of)
        return "AwayMost is more than AwayOf: it is what that grows to. 0 if it does not grow";
    if (habits.glance_of + std::max(habits.away_of, habits.away_most) + habits.stare_of + habits.ember_of +
            habits.gesture_of >
        90)
        return "GlanceOf, AwayOf or AwayMost, StareOf, EmberOf and GestureOf are 90 together at most: the other times "
               "it rests on "
               "you and blinks";
    if (habits.quick_of + habits.slow_of + habits.half_of > 100) return "QuickOf, SlowOf and HalfOf are 100 together at most";
    if (habits.brief_of + habits.long_of > 100) return "BriefOf and LongOf are 100 together at most";
    if (habits.open_of + habits.still_of > 100) return "OpenOf and StillOf are 100 together at most";
    if (habits.lid_held * std::min({habits.quick_from, habits.slow_from, 1.0f - habits.blink_varies}) < picture)
        return "the shortest blink is shut for a picture, or it may never be seen shut: LidHeld times QuickFrom, or SlowFrom";
    if (habits.fight_until >= habits.fight_from)
        return "FightUntil is less than FightFrom, or a fight would begin and end in every picture";
    if (habits.tap_wait_from > habits.tap_wait_to) return "TapWaitFrom is TapWaitTo at most";
    if (habits.tap_wait_to > 0.0f && habits.finger_tight < 0.01f)
        return "an eye that lets you wait after a tap shows at once that it has felt it: FingerTight is 0.01 or more";
    if (habits.blink_every > 0.0f &&
        habits.blink_every < 2.0f * habits.blink_spread + habits.lid_shut + habits.lid_held + habits.lid_open)
        return "BlinkEvery is more than twice BlinkSpread and a blink, or two of them would run into each other";
    if (habits.blink_before + habits.aside_before > 4) return "BlinkBefore and AsideBefore are 4 together at most";
    if (habits.after_from > habits.after_to) return "AfterFrom is AfterTo at most";
    if (habits.on_shake == Shake::AsWeak)
        return "light shaking has an answer of its own: AsLight is only for ShakeHard";
    if (habits.after_shake == After::AsWeak)
        return "the end of light shaking has an answer of its own: AsLight is only for AfterShakeHard";
    if (std::min({habits.fight_slant, habits.shaken_slant, habits.rest_slant}) < 0.0f && habits.worry_most == 0.0f)
        return "lids that slant below 0 are worried, and WorryMost says how far this eye worries: it is 0";
    if (std::max({habits.fight_slant, habits.shaken_slant, habits.rest_slant}) > 0.0f && habits.anger_most == 0.0f)
        return "lids that slant above 0 are angry, and AngerMost says how angry this eye gets: it is 0";
    if (habits.rest_smile > 0.0f && habits.smile_most == 0.0f)
        return "RestSmile is a part of SmileMost, which says how far this eye smiles: it is 0";
    if (habits.on_shake == Shake::KnockedOut)
        return "nobody is knocked out by light shaking: KnockedOut is only for ShakeHard";
    if (habits.on_shake_hard == Shake::KnockedOut && habits.knock_out == Sign::None) return "KnockOut names a sign";
    return {};
}

}  // namespace eyes
