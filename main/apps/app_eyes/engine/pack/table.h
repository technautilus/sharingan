/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "reader.h"

namespace eyes::pack {

/**
 * @brief The eyes of one file as the engine draws from them: what a front end gives out as designs().
 *
 * The eyes of a table lie one behind the other, and two that have an outline together point to the same points: the
 * engine knows by the one which eye comes first, and by the other which belong together.
 */
class Table {
public:
    // `room(size)` gives so many bytes at a multiple of RoomAlign, or nullptr. They, and the bytes of the file, stay as
    // long as the table is used. A file that is refused leaves the table as it was.
    template <typename Room>
    Fault fill(std::span<const uint8_t> bytes, const Room& room)
    {
        std::size_t needs = 0;
        if (const Fault fault = check(bytes, &needs)) return fault;
        std::byte* const place = room(needs);
        if (!place || reinterpret_cast<std::uintptr_t>(place) % RoomAlign != 0) return {.what = Wrong::Room};
        Pack<EyeDesign> pack;
        if (const Fault fault = Walk(bytes, place).through(pack)) return fault;
        _pack = pack;
        _size = needs;
        return {};
    }

    std::span<const EyeDesign> eyes() const
    {
        return _pack.eyes.eyes;
    }
    // The place of the eye that is shown first.
    int first() const
    {
        return _pack.eyes.first;
    }
    const Words& words() const
    {
        return _pack.words;
    }
    // How large its room is, in bytes.
    std::size_t size() const
    {
        return _size;
    }

private:
    Pack<EyeDesign> _pack{};
    std::size_t _size = 0;
};

}  // namespace eyes::pack
