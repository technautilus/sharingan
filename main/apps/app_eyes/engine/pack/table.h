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
    // What the file says of itself.
    const About& about() const
    {
        return _pack.about;
    }

    // Its looks and its characters, that of the pack first. A file may have none of them.
    std::span<const Style> looks() const
    {
        return _pack.looks.looks;
    }
    std::span<const Character> characters() const
    {
        return _pack.characters.characters;
    }
    // Its own effects, and its word for the heavy scenes: At30, or NoWordAt30 if the file has no record of effects.
    std::span<const OwnEffect> effects() const
    {
        return _pack.effects.effects;
    }
    uint8_t at_30() const
    {
        return _pack.effects.at_30;
    }
    // Its own changes, and what it says of all of them. OwnChanges::at_30 is NoWordAt30 if the file has no such record.
    const OwnChanges& changes() const
    {
        return _pack.changes;
    }
    // That of one of its eyes, always at the same place: who wears it knows it by that. Nothing for an eye that is not of
    // this table, and nothing if the file has none.
    const Style* look(const EyeDesign& eye) const
    {
        const Worn* const worn = worn_by(eye);
        return worn && !looks().empty() ? &looks()[worn->look] : nullptr;
    }
    const Character* character(const EyeDesign& eye) const
    {
        const Worn* const worn = worn_by(eye);
        return worn && !characters().empty() ? &characters()[worn->character] : nullptr;
    }
    // The size of the iris of its first look, for which the engine makes its tables, in parts of the radius of the screen.
    // 0 if the file has no looks.
    float iris() const
    {
        return _pack.sizes.iris;
    }

    // How large its room is, in bytes.
    std::size_t size() const
    {
        return _size;
    }

private:
    const Worn* worn_by(const EyeDesign& eye) const
    {
        const auto at = reinterpret_cast<std::uintptr_t>(&eye), first = reinterpret_cast<std::uintptr_t>(eyes().data());
        const std::size_t place = (at - first) / sizeof(EyeDesign);
        return at >= first && place < eyes().size() ? &_pack.eyes.worn[place] : nullptr;
    }

    Pack<EyeDesign> _pack{};
    std::size_t _size = 0;
};

}  // namespace eyes::pack
