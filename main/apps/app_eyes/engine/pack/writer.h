/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "check.h"
#include <algorithm>
#include <string>
#include <vector>

/**
 * Writes a pack as bytes: every field of every table, also where it is the default. It is for tools on a computer, and no
 * watch has it: it takes memory as it likes. What it is given must be sound, and check() says whether it was.
 */
namespace eyes::pack {

namespace writing {

// Goes through a value and all values in its lists: visit(table, value).
template <typename Visit>
void every(const Values& table, const void* value, const Visit& visit)
{
    visit(table, value);
    for (const Field& field : table.fields) {
        if (field.held != Held::List || field.before) continue;
        const auto [first, count] = field.of->get(static_cast<const std::byte*>(value) + field.place);
        for (std::size_t i = 0; i < count; ++i)
            every(*field.of, static_cast<const std::byte*>(first) + i * field.of->kept_size, visit);
    }
}

inline const int16_t* points_at(const void* value, const Field& field)
{
    const int16_t* points;
    std::memcpy(&points, static_cast<const std::byte*>(value) + field.place, sizeof points);
    return points;
}

// The place of an outline among those of the pack. The same points are the same outline, wherever they lie.
inline std::size_t place_of(const int16_t* points, std::span<const int16_t> all)
{
    std::size_t place = 0;
    while (place < all.size() && !std::equal(points, points + NumbersEach, all.begin() + long(place))) place += NumbersEach;
    return place / NumbersEach;
}

struct Bytes {
    std::vector<uint8_t> all;
    std::span<const int16_t> points;
    const Words* words;
    uint32_t vocabulary = 1;  // The lowest that has all words that were written.

    void number(uint32_t value, std::size_t bytes)
    {
        for (std::size_t i = 0; i < bytes; ++i) all.push_back(uint8_t(value >> 8 * i));
    }
    void set(std::size_t at, uint32_t value, std::size_t bytes)
    {
        for (std::size_t i = 0; i < bytes; ++i) all[at + i] = uint8_t(value >> 8 * i);
    }
    void rest()
    {
        while (all.size() % 4 != 0) all.push_back(0);
    }

    void value(const Values& table, const void* from)
    {
        const std::size_t begin = all.size();
        const auto written      = [](const Field& one) { return !one.before; };
        number(uint32_t(std::count_if(table.fields.begin(), table.fields.end(), written)), 2);
        number(0, 2);
        for (const Field& one : table.fields)
            if (written(one)) field(one, from);
        set(begin + 2, uint32_t((all.size() - begin) / 4), 2);
    }
    void field(const Field& field, const void* from)
    {
        const std::byte* const place = static_cast<const std::byte*>(from) + field.place;
        number(field.number, 2);
        number(uint32_t(field.type), 1);
        number(field.count, 1);
        const std::size_t each = size_of(field.type);
        if (field.held == Held::Points) {
            number(uint32_t(place_of(points_at(from, field), points)), each);
        } else if (field.count > 0) {
            for (int i = 0; i < field.count; ++i) {
                uint32_t bits = 0;
                std::memcpy(&bits, place + i * each, field.held == Held::Word ? 1 : each);
                vocabulary = std::max(vocabulary, words_of(field, bits));
                number(bits, each);
            }
        } else if (field.held == Held::List) {
            const auto [first, count] = field.of->get(place);
            number(uint32_t(count), 4);
            for (std::size_t i = 0; i < count; ++i)
                value(*field.of, static_cast<const std::byte*>(first) + i * field.of->kept_size);
        } else if (field.type == Type::Row) {
            const auto& row = *reinterpret_cast<const std::span<const int16_t>*>(place);
            number(uint32_t(row.size()), 4);
            for (const int16_t one : row) number(uint16_t(one), 2);
        } else {
            std::string_view text;
            std::string carried;
            if (field.held == Held::Words) {
                uint16_t bits;
                std::memcpy(&bits, place, sizeof bits);
                std::string_view rest = words->*field.words;
                for (; !rest.empty(); bits >>= 1) {
                    const std::string_view word = next_word(rest);
                    if (bits & 1) carried += (carried.empty() ? "" : " ") + std::string(word);
                }
                text = carried;
            } else if (field.held == Held::Copied) text = *reinterpret_cast<const char* const*>(place);
            else text = *reinterpret_cast<const std::string_view*>(place);
            number(uint32_t(text.size()), 4);
            all.insert(all.end(), text.begin(), text.end());
        }
        rest();
    }
    // The head of a file in front of records that are there already.
    void head(uint32_t records, bool effects)
    {
        set(8, uint32_t(all.size()), 4);
        set(16, effects ? vocabulary : 0, 4);
        set(20, records, 4);
        set(12, checksum(std::span<const uint8_t>(all).subspan(HeadBytes)), 4);
    }
    void begin()
    {
        all.assign(Mark.begin(), Mark.end());
        number(Major, 2);
        number(Minor, 2);
        all.resize(HeadBytes);
    }
};

}  // namespace writing

// The outlines of these eyes, each once, in the order in which they are first needed.
inline std::vector<int16_t> outlines_of(std::span<const Eye> eyes)
{
    std::vector<int16_t> all;
    for (const Eye& eye : eyes)
        writing::every(AnEye<Eye>, &eye, [&](const Values& table, const void* value) {
            for (const Field& field : table.fields) {
                if (field.held != Held::Points) continue;
                const int16_t* const points = writing::points_at(value, field);
                if (writing::place_of(points, all) * NumbersEach == all.size()) all.insert(all.end(), points, points + NumbersEach);
            }
        });
    return all;
}

// The characters of a pack, each with its table of events. One that was read from a file of version 1 has none: its
// rows are made of its answers and of its two lists.
struct WithEvents {
    std::vector<Character> all;
    std::vector<std::array<Row, EventCount>> rows;

    explicit WithEvents(std::span<const Character> given) : all(given.begin(), given.end()), rows(given.size())
    {
        for (std::size_t i = 0; i < all.size(); ++i) {
            Character& one = all[i];
            if (!one.events.empty()) continue;
            for (int k = 0; k < EventCount; ++k) {
                const On on         = On(k);
                const Does does     = one.habits[on];
                Row& row            = rows[i][std::size_t(k)];
                row                 = {on, does, {}};
                const bool all_same = on == On::Tap || on == On::AfterFinger || one.effects.empty() ||
                                      one.effects[0].effect == EveryEffect;
                if (does == Does::Gesture) row.effects = one.gestures;
                // After shaking it is the first one, and only that.
                if (does == Does::Power) row.effects = all_same ? one.effects : one.effects.first(1);
            }
            one.events = rows[i];
        }
    }
    WithEvents(const WithEvents&) = delete;  // The characters point into it.
};

// How much this pack has of everything.
inline Sizes sizes_of(Pack<Eye> pack)
{
    const WithEvents characters(pack.characters.characters);
    pack.characters.characters = characters.all;
    Sizes sizes;
    const auto most = [&](uint16_t Sizes::* which, std::size_t count) {
        if (which) sizes.*which = std::max(sizes.*which, uint16_t(count));
    };
    for (const Record& record : Records<Eye>)
        writing::every(record.values, reinterpret_cast<const std::byte*>(&pack) + record.place,
                       [&](const Values& table, const void* value) {
                           for (const Field& field : table.fields) {
                               const std::byte* const place = static_cast<const std::byte*>(value) + field.place;
                               if (field.before) continue;
                               if (field.type == Type::Row)
                                   most(field.most, reinterpret_cast<const std::span<const int16_t>*>(place)->size() / field.each);
                               if (field.within) {
                                   float one;
                                   std::memcpy(&one, place, sizeof one);
                                   sizes.*field.within = std::max(sizes.*field.within, one);
                               }
                               if (field.held != Held::List) continue;
                               const auto [first, count] = field.of->get(place);
                               most(field.most, count);
                               if (!field.most_in_all) continue;
                               int total = 0;
                               for (std::size_t i = 0; i < count; ++i)
                                   total += field.of->counts(static_cast<const std::byte*>(first) + i * field.of->kept_size);
                               most(field.most_in_all, std::size_t(total));
                           }
                       });
    return sizes;
}

inline std::vector<uint8_t> write(Pack<Eye> pack)
{
    const WithEvents characters(pack.characters.characters);
    pack.characters.characters = characters.all;
    pack.sizes.listed          = std::max(pack.sizes.listed, sizes_of(pack).listed);
    writing::Bytes bytes{.all = {}, .points = pack.outlines.points, .words = &pack.words};
    bytes.begin();
    // A pack that says nothing of effects or of changes is written without that record: then it has those of the engine
    // that shows it.
    const bool effects = pack.effects.given, changes = pack.changes.said();
    for (const Record& record : Records<Eye>) {
        if ((record.kind == EffectsKind && !effects) || (record.kind == ChangesKind && !changes)) continue;
        const std::size_t begin = bytes.all.size();
        bytes.number(record.kind, 2);
        bytes.number(record.needed ? Needed : 0, 2);
        bytes.number(0, 4);
        bytes.value(record.values, reinterpret_cast<const std::byte*>(&pack) + record.place);
        bytes.set(begin + 4, uint32_t(bytes.all.size() - begin - RecordBytes), 4);
        bytes.rest();
    }
    bytes.head(uint32_t(Records<Eye>.size() - !effects - !changes), effects);
    return std::move(bytes.all);
}

}  // namespace eyes::pack
