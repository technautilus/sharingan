/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Whether a style is in the ranges of its table (engine/kinds/style.h). A loop over the table: no field is named here, and
// one that the table gets is checked without a line more.
#pragma once
#include "../main/apps/app_eyes/engine/kinds/style.h"
#include <cstdio>
#include <cstring>
#include <string>

namespace eyes {

// The first field of a style that is outside its range, in words. Nothing if all of them are inside.
inline std::string outside(const Style& style)
{
    const auto* bytes = reinterpret_cast<const unsigned char*>(&style);
    for (const StyleField& field : StyleFields) {
        for (int i = 0; i < field.numbers(); ++i) {
            float number = 0.0f, least = field.least, greatest = field.greatest;
            if (field.type == StyleField::Type::Colour || field.type == StyleField::Type::Flag) {
                number = bytes[field.place + i];
            } else {
                std::memcpy(&number, bytes + field.place + i * sizeof(float), sizeof(float));
            }
            // The third number of an arc is how hard it is pulled.
            if (field.type == StyleField::Type::Arc && i == 2) least = PullLeast, greatest = PullMost;
            if (number >= least && number <= greatest) continue;  // A number that is none is outside.
            char text[160];
            std::snprintf(text, sizeof(text), "%s (field %d) is %g, and may be %g to %g", field.name, int(field.number),
                          double(number), double(least), double(greatest));
            return text;
        }
    }
    return {};
}

}  // namespace eyes
