/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>

namespace eyes::pack {

/**
 * @brief The size of the iris that a file asks the tables of the drawing for: the field `iris` of its record `sizes`,
 * in parts of the radius of the screen (engine/pack/FORMAT.md). The compiler can work it out, from bytes that it knows:
 * so a build can say what its pack takes of the memory. It is for the file of the build, which its writer has checked.
 * 0 if the file does not say it.
 */
constexpr float iris_said(std::span<const uint8_t> bytes)
{
    constexpr std::size_t Head = 24, SizesKind = 2, IrisField = 9;
    const auto number = [&](std::size_t at, int count) {
        uint32_t made = 0;
        for (int i = 0; i < count; ++i) made |= uint32_t(bytes[at + std::size_t(i)]) << 8 * i;
        return made;
    };
    for (std::size_t record = Head; record + 8 <= bytes.size();) {
        const std::size_t body = record + 8, length = number(record + 4, 4);
        if (number(record, 2) == SizesKind) {
            // Its fields all are one number, in the 4 bytes behind the 4 that say which.
            for (std::size_t field = body + 4; field + 8 <= body + length; field += 8)
                if (number(field, 2) == IrisField) return std::bit_cast<float>(number(field + 4, 4));
            return 0.0f;
        }
        record = body + (length + 3) / 4 * 4;
    }
    return 0.0f;
}

}  // namespace eyes::pack
