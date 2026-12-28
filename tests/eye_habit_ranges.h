/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Whether a character is in the ranges of its table (engine/kinds/habits.h): a loop over the table, so no field is
// named here, and one that the table gets is checked without a line more. What several numbers must keep together says
// engine/kinds/habit_limits.h.
#pragma once
#include "../main/apps/app_eyes/engine/kinds/habits.h"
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

}  // namespace eyes
