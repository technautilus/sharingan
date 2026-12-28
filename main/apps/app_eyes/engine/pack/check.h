/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../play/longest.h"
#include "fields.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>

/**
 * Whether bytes are a sound pack (FORMAT.md). They may come from anybody: so nothing in them is believed. Every length is
 * held against what is left before it is used, every count against the greatest that the engine takes and against what
 * the pack said it would be, and every number against the range of its table. What is not sound is refused as a whole,
 * with what is wrong and where.
 *
 * It allocates nothing, throws nothing, and reads nothing beyond the end.
 */
namespace eyes::pack {

static_assert(std::endian::native == std::endian::little, "The points of a pack are read as they lie in the file.");

enum class Wrong : uint8_t {
    Nothing,
    Address,     // The file does not lie at a multiple of 4.
    Mark,        // It is no pack.
    Version,     // It is one of another major version,
    Vocabulary,  // or needs words that this engine does not have.
    Length,      // Something is longer than what is left for it, or shorter than what it says.
    Checksum,
    Order,     // Records and fields go up by their numbers, and each is there once.
    Missing,   // A record or a field that must be there.
    Unknown,   // A record that must be understood, and is not.
    Type,      // A field has another type, or another number of numbers, than its table says.
    Range,     // A number, or how many there are of something, is not in its range,
    Sizes,     // or there are more of it than the record `sizes` says.
    Finite,    // A number that is none.
    Text,      // A text is not UTF-8, or has a zero in it.
    Outline,   // A contour names an outline that is not there.
    Word,      // An eye has a kind or a tag that the pack does not list, or has it twice.
    Place,     // An eye has a look or a character that the pack does not have.
    Rule,      // What Values::rule says.
    Rest,      // What is left up to a multiple of 4 is not zero.
    Room,      // The place for the table is too small, or not where it should be.
};

/**
 * @brief Why a pack was refused. As a condition it is true if something is wrong.
 */
struct Fault {
    Wrong what         = Wrong::Nothing;
    uint16_t record    = 0;        // The kind of the record, 0 for the head,
    int one            = -1;       // which value of its list, from 0 on,
    const char* value  = nullptr;  // what kind of value,
    uint16_t number    = 0;        // and which field of it.
    const char* field  = nullptr;  // Its name, if the engine knows it.
    std::size_t at     = 0;        // The place in the file, in bytes.
    const char* rule   = nullptr;

    explicit operator bool() const
    {
        return what != Wrong::Nothing;
    }
};

// A fault as a line of text: "the record eyes, its value 3, the field contour.outline, at byte 1204: ...".
inline void tell(const Fault& fault, char* text, std::size_t size)
{
    static constexpr const char* Says[] = {
        "nothing is wrong",
        "the file does not lie at a multiple of 4",
        "this is no pack",
        "this engine does not read this version",
        "it needs more words than this engine has",
        "a length is not what is there",
        "the checksum is another one",
        "the numbers must go up",
        "it must be there",
        "this engine does not know it, and it is marked as needed",
        "it has another type than it should have",
        "it is out of its range",
        "there are more than the record sizes says",
        "it is no finite number",
        "it is no UTF-8 text",
        "there is no such outline",
        "it has a word that the pack does not list, or has one twice",
        "the pack does not have so many of them",
        "it breaks a rule",
        "there must be zeros up to the next multiple of 4",
        "there is no room for it",
    };
    static_assert(std::size(Says) == std::size_t(Wrong::Room) + 1);
    const char* record = nullptr;
    for (const Record& one : Records<EyeDesign>)
        if (one.kind == fault.record) record = one.name;
    std::size_t used = 0;
    const auto add   = [&](const char* form, auto... parts) {
        if (used < size) used += std::size_t(std::max(std::snprintf(text + used, size - used, form, parts...), 0));
    };
    if (record) add("the record %s, ", record);
    else if (fault.record) add("the record %d, ", int(fault.record));
    if (fault.one >= 0) add("its value %d, ", fault.one);
    if (fault.field) add("the field %s.%s, ", fault.value, fault.field);
    else if (fault.number) add("the field %s.%d, ", fault.value ? fault.value : "", int(fault.number));
    add("at byte %u: %s", unsigned(fault.at), fault.rule ? fault.rule : Says[int(fault.what)]);
}

// The CRC-32 of zlib.
inline uint32_t checksum(std::span<const uint8_t> bytes)
{
    static constexpr auto Each = [] {
        std::array<uint32_t, 16> each{};
        for (uint32_t i = 0; i < 16; ++i) {
            each[i] = i;
            for (int bit = 0; bit < 4; ++bit) each[i] = each[i] >> 1 ^ (each[i] & 1 ? 0xEDB88320u : 0u);
        }
        return each;
    }();
    uint32_t sum = ~0u;
    for (const uint8_t byte : bytes) {
        sum ^= byte;
        sum = sum >> 4 ^ Each[sum & 15];
        sum = sum >> 4 ^ Each[sum & 15];
    }
    return ~sum;
}

// Whether a text is UTF-8, without a zero: the engine ends its texts with one.
inline bool is_text(std::span<const uint8_t> text)
{
    for (std::size_t at = 0; at < text.size();) {
        const uint8_t head = text[at++];
        if (head == 0) return false;
        if (head < 0x80) continue;
        const int more = head >= 0xF0 ? 3 : head >= 0xE0 ? 2 : 1;
        if (head < 0xC2 || head > 0xF4 || text.size() - at < std::size_t(more)) return false;
        uint32_t letter = head & (0x3F >> more);
        for (int i = 0; i < more; ++i, ++at) {
            if ((text[at] & 0xC0) != 0x80) return false;
            letter = letter << 6 | (text[at] & 0x3F);
        }
        // Neither longer than it need be, nor half of a pair, nor beyond the last one.
        if (letter < (more == 3 ? 0x10000u : more == 2 ? 0x800u : 0x80u) || letter > 0x10FFFF) return false;
        if (letter >= 0xD800 && letter < 0xE000) return false;
    }
    return true;
}

inline constexpr std::array<uint8_t, 4> Mark = {0x45, 0x59, 0x45, 0x50};  // EYEP
inline constexpr std::size_t HeadBytes = 24, RecordBytes = 8;
// What is written. Version 1 is read too: it said what a character does at each event in nine fields (Field::before).
inline constexpr uint16_t Major = 2, Minor = 0, FirstMajor = 1;
// What the head says of the words that a pack needs: those of its effects, and 0 without that record.
inline constexpr uint32_t Vocabulary   = play::Vocabulary;
inline constexpr uint16_t Needed     = 1;  // The mark of a record.
inline constexpr uint16_t EyesKind = 5, EffectsKind = 8, ChangesKind = 9;
inline constexpr std::size_t RoomAlign = alignof(Eye);

// The size of the largest value that a pack has, of this kind or in its lists.
constexpr std::size_t largest_of(const Values& values)
{
    std::size_t size = values.size;
    for (const Field& field : values.fields)
        if (field.held == Held::List) size = std::max(size, largest_of(*field.of));
    return size;
}

/**
 * @brief Goes through a pack from its beginning to its end. Without a room it looks at everything, and counts how much
 * room there must be. With one it puts there what the engine keeps.
 */
class Walk {
public:
    Walk(std::span<const uint8_t> bytes, std::byte* room) : _bytes(bytes), _room(room) {}

    template <typename Kept>
    Fault through(Pack<Kept>& pack)
    {
        _sizes  = &pack.sizes;
        _words  = &pack.words;
        _points = &pack.outlines.points;
        _characters = &pack.characters.characters;
        if (records(Records<Kept>, &pack) && as_many(6, pack.sizes.looks, pack.looks.looks.size()) &&
            as_many(7, pack.sizes.characters, pack.characters.characters.size())) {
            pack.effects.given = _has_effects;
            static_cast<void>(inks(pack.eyes.eyes) && effects(pack.effects.effects, pack.effects.given) &&
                              changes(pack.changes));
        }
        return _fault;
    }
    // How much of a room it needs, or has used.
    std::size_t used() const
    {
        return _used;
    }

private:
    // For a value of a list while it is read. Those of an eye lie in one another, and the stack of a watch is small: so
    // they do not take the room of the largest.
    static constexpr std::size_t Small = sizeof(Eye), Large = [] {
        std::size_t size = 0;
        for (const Record& record : Records<EyeDesign>) size = std::max(size, largest_of(record.values));
        return size;
    }();
    template <std::size_t size>
    struct Place {
        alignas(RoomAlign) std::byte bytes[size];
    };

    std::span<const uint8_t> _bytes;
    std::byte* _room;
    std::size_t _used = 0;
    std::size_t _at   = 0, _end = 0;  // Where it is, and where what it reads ends.
    bool _has_effects = false;  // Whether the file has that record.
    const Sizes* _sizes                     = nullptr;
    const Words* _words                     = nullptr;
    const std::span<const int16_t>* _points = nullptr;
    const std::span<const Character>* _characters = nullptr;
    Fault _here;  // Where it is, in names.
    Fault _fault;

    bool wrong(Wrong what, const char* rule = nullptr)
    {
        _fault      = _here;
        _fault.what = what;
        _fault.at   = _at;
        _fault.rule = rule;
        return false;
    }
    // The eyes were held against what `sizes` says of a list that comes after them: so it must be true.
    bool as_many(uint16_t record, std::size_t said, std::size_t are)
    {
        _here = {.record = record};
        return said == are || wrong(Wrong::Sizes, "the record sizes says another number of them");
    }
    // Every shape has an ink that its eye has, and every light has one. And there is room for all of them together:
    // each of the two lists was held against it alone. It is asked where the eyes lie in the room, with their lists.
    template <typename Kept>
    bool inks(std::span<const Kept> all)
    {
        if (!_room) return true;
        _at = begin_of(EyesKind);
        for (std::size_t i = 0; i < all.size(); ++i) {
            const EyeDesign* design;
            if constexpr (std::is_same_v<Kept, EyeDesign>)
                design = &all[i];
            else
                design = &all[i].design;
            _here = {.record = EyesKind, .one = int(i), .value = "contour"};
            for (const Contour& contour : design->contours)
                if (contour.ink > design->inks.size()) return wrong(Wrong::Rule, "a shape has an ink that its eye has");
            if (design->lights.empty()) continue;
            int shapes  = 0;
            float edges = 0.0f;
            for (const auto& all_of_them : {design->contours, design->lights})
                for (const Contour& contour : all_of_them)
                    shapes += contour.repeat, edges += AContour.edges(&contour, *_sizes);
            for (const Contour& contour : design->lights)
                if (contour.ink == 0 || contour.ink > design->inks.size() || contour.pupil)
                    return wrong(Wrong::Rule, "a light has an ink that its eye has, and is not the pupil");
            if (shapes > MostShapes) return wrong(Wrong::Rule, "an eye has no more than 36 shapes with its lights");
            if (edges > edges_for(iris_for_edges(*_sizes)))
                return wrong(Wrong::Rule,
                             "the shapes of an eye have more edges than an iris of this size has room for");
        }
        return true;
    }
    // What no single number of an effect can say: whether the player can carry it out, and what the effects of a pack
    // must keep among themselves. It is asked where they lie in the room, as they are played: one of them is too large
    // for the stack of a watch.
    template <typename Own>
    bool effects(std::span<const Own> all, bool there)
    {
        if (!there) return true;
        _at   = 16;
        _here = {};
        if (number(_at, 4) == 0)
            return wrong(Wrong::Vocabulary, "a pack with the record effects says in its head which words it needs");
        if (!_room) return true;
        _at = begin_of(EffectsKind);
        for (std::size_t i = 0; i < all.size(); ++i) {
            _here = {.record = EffectsKind, .one = int(i), .value = "effect"};
            if constexpr (std::is_same_v<Own, OwnEffect>) {
                if (!effect(all[i].effect)) return false;
            } else {
                if (!effect(all[i].kept().effect)) return false;
            }
            const auto of_name = [&](const char* name) {
                return std::find_if(all.begin(), all.end(),
                                    [&](const Own& one) { return std::string_view(name_of(one)) == name; });
            };
            if (of_name(name_of(all[i])) != all.begin() + long(i))
                return wrong(Wrong::Rule, "no two effects have one name");
            const char* const joins = joins_of(all[i]);
            if (!joins || joins[0] == 0) continue;
            const auto other = of_name(joins);
            if (other == all.end()) return wrong(Wrong::Rule, "an effect goes with one that the pack has");
            const char* const on = joins_of(*other);
            if ((on && on[0] != 0) || closes_of(*other) > 0)
                return wrong(Wrong::Rule,
                             "an effect goes with one that goes with no other and does not close the power");
        }
        return true;
    }
    static const char* name_of(const OwnEffect& one)
    {
        return one.effect.name;
    }
    static const char* name_of(const EffectSaid& one)
    {
        return one.name;
    }
    static const char* joins_of(const OwnEffect& one)
    {
        return one.effect.joins;
    }
    static const char* joins_of(const EffectSaid& one)
    {
        return one.joins;
    }
    static int closes_of(const OwnEffect& one)
    {
        return one.effect.closes_of;
    }
    static int closes_of(const EffectSaid& one)
    {
        return one.closes_of;
    }
    bool effect(const play::Effect& one)
    {
        if (const play::Broken broken = play::broken(one)) return wrong(Wrong::Rule, broken.rule);
        const std::string_view name = one.name;
        if (name == EveryEffect || name == NoEffect)
            return wrong(Wrong::Rule, "no effect is called \"every\" or \"none\"");
        // The eye waits for its power: so an effect that takes an hour would hold it for an hour.
        if (!(play::longest(one) <= MostSeconds))
            return wrong(Wrong::Rule, "an effect is over after 30 seconds at most");
        return play::longest(one, slowest()) <= MostSeconds ||
               wrong(Wrong::Rule, "an effect is over after 30 seconds at most, also for the slowest eye of the pack");
    }
    // The least pace that the power of an eye can have, by the characters of the file: 1 if none is slower than that.
    float slowest() const
    {
        float pace = 1.0f;
        for (const Character& one : *_characters)
            for (const Power& power : one.habits.powers)
                pace = std::min(pace, power.pace * (1.0f - one.habits.pace_varies));
        return pace;
    }
    // Where a record that is there begins.
    std::size_t begin_of(uint16_t kind) const
    {
        std::size_t at = HeadBytes;
        while (number(at, 2) != kind) at += RecordBytes + (number(at + 4, 4) + 3) / 4 * 4;
        return at;
    }
    // What the changes of a pack must keep among themselves. It is asked where they lie in the room.
    bool changes(const OwnChanges& own)
    {
        if (!own.said() || !_room) return true;
        _at                = begin_of(ChangesKind);
        const auto of_name = [&](std::string_view name) {
            return std::find_if(own.changes.begin(), own.changes.end(),
                                [&](const OwnChange& one) { return one.name == name; });
        };
        for (std::size_t i = 0; i < own.changes.size(); ++i) {
            _here = {.record = ChangesKind, .one = int(i), .value = "change"};
            if (of_name(own.changes[i].name) != own.changes.begin() + long(i))
                return wrong(Wrong::Rule, "no two changes have one name");
        }
        _here = {.record = ChangesKind};
        if (own.common.empty()) return true;
        const auto common = of_name(own.common);
        if (common == own.changes.end())
            return wrong(Wrong::Rule, "the change for every two eyes is one that the pack has");
        return needs_of(common->how) == Needs::Nothing ||
               wrong(Wrong::Rule,
                     "the change for every two eyes has no ripples and no guests: not every two can have it");
    }
    std::size_t left() const
    {
        return _end - _at;
    }
    uint32_t number(std::size_t at, int bytes) const
    {
        uint32_t made = 0;
        for (int i = 0; i < bytes; ++i) made |= uint32_t(_bytes[at + i]) << 8 * i;
        return made;
    }
    void* take(std::size_t size, std::size_t align)
    {
        _used             = (_used + align - 1) / align * align;
        void* const taken = _room ? _room + _used : nullptr;
        _used += size;
        return taken;
    }

    // Zeros up to the next multiple of 4. They are there: the file and every value end at one.
    bool rest()
    {
        for (; _at % 4 != 0; ++_at)
            if (_bytes[_at] != 0) return wrong(Wrong::Rest);
        return true;
    }

    bool records(std::span<const Record> known, void* pack)
    {
        if (reinterpret_cast<std::uintptr_t>(_bytes.data()) % 4 != 0) return wrong(Wrong::Address);
        if (_bytes.size() < HeadBytes) return wrong(Wrong::Length);
        if (!std::equal(Mark.begin(), Mark.end(), _bytes.begin())) return wrong(Wrong::Mark);
        if (number(4, 2) < FirstMajor || number(4, 2) > Major) return wrong(Wrong::Version);
        // What lies behind the file is not of it: it may stand at the beginning of a larger place.
        _end = number(8, 4);
        if (_end < HeadBytes || _end > _bytes.size() || _end % 4 != 0) return wrong(Wrong::Length);
        if (checksum(_bytes.subspan(HeadBytes, _end - HeadBytes)) != number(12, 4)) return wrong(Wrong::Checksum);
        if (number(16, 4) > Vocabulary) return wrong(Wrong::Vocabulary);
        const uint32_t count = number(20, 4);
        const std::size_t file = _end;
        _at                  = HeadBytes;
        std::size_t next     = 0;
        const auto missing   = [&](uint32_t before) {
            for (; next < known.size() && known[next].kind < before; ++next) {
                _here = {.record = known[next].kind};
                if (known[next].must) return !wrong(Wrong::Missing);
                known[next].values.begin(static_cast<std::byte*>(pack) + known[next].place);
            }
            return false;
        };
        int last = 0;
        for (uint32_t i = 0; i < count; ++i) {
            _here = {};
            if (left() < RecordBytes) return wrong(Wrong::Length);
            const int kind    = int(number(_at, 2));
            const bool needed = number(_at + 2, 2) & Needed;
            const std::size_t length = number(_at + 4, 4);
            if (missing(uint32_t(kind))) return false;
            _here = {.record = uint16_t(kind)};
            if (kind <= last) return wrong(Wrong::Order);
            last = kind;
            if (length > left() - RecordBytes) return wrong(Wrong::Length);
            _at += RecordBytes;
            if (next < known.size() && known[next].kind == kind) {
                _end = _at + length;
                if (!value(known[next].values, static_cast<std::byte*>(pack) + known[next].place)) return false;
                if (_at != _end) return wrong(Wrong::Length);
                _end = file;
                _has_effects |= kind == EffectsKind;
                ++next;
            } else if (needed) {
                return wrong(Wrong::Unknown);
            } else {
                _at += length;
            }
            if (!rest()) return false;
        }
        if (missing(~0u)) return false;
        _here = {};
        return _at == file || wrong(Wrong::Length);
    }

    bool value(const Values& table, void* to)
    {
        _here.value = table.name;
        name(nullptr);
        if (left() < 4) return wrong(Wrong::Length);
        const uint32_t count     = number(_at, 2);
        const std::size_t length = 4 * number(_at + 2, 2);
        if (length < 4 || length > left()) return wrong(Wrong::Length);
        const std::size_t outside = _end;
        _end                      = _at + length;
        _at += 4;
        table.begin(to);
        std::size_t next = 0;
        int last         = 0;
        for (uint32_t i = 0; i < count; ++i) {
            if (left() < 4) return wrong(Wrong::Length);
            const int which  = int(number(_at, 2));
            const Type type  = Type(_bytes[_at + 2]);
            const uint8_t of = _bytes[_at + 3];
            for (; next < table.fields.size() && table.fields[next].number < which; ++next)
                if (!left_out(table.fields[next], to)) return false;
            const bool known = next < table.fields.size() && table.fields[next].number == which;
            if (known) name(&table.fields[next]);
            else _here.number = uint16_t(which), _here.field = nullptr;
            if (which <= last) return wrong(Wrong::Order);
            last = which;
            if (known && (type != table.fields[next].type || of != table.fields[next].count)) return wrong(Wrong::Type);
            _at += 4;
            if (!(known ? field(table.fields[next], to) : skip(type, of)) || !rest()) return false;
            next += known;
        }
        for (; next < table.fields.size(); ++next)
            if (!left_out(table.fields[next], to)) return false;
        name(nullptr);
        if (_at != _end) return wrong(Wrong::Length);
        _end = outside;
        if (table.holds && !table.holds(to)) return wrong(Wrong::Rule, table.rule);
        // Without a room its lists have a length and nothing else.
        if (_room && table.settle) table.settle(to);
        return true;
    }
    void name(const Field* field)
    {
        _here.number = field ? field->number : 0;
        _here.field  = field ? field->name : nullptr;
    }

    // A field that the engine does not know.
    bool skip(Type type, uint8_t count)
    {
        std::size_t length = count * size_of(type);
        if (type == Type::Text || type == Type::Row || type == Type::List) {
            if (left() < 4) return wrong(Wrong::Length);
            const uint32_t many = number(_at, 4);
            _at += 4;
            if (type == Type::List) {
                for (uint32_t i = 0; i < many; ++i) {
                    if (left() < 4) return wrong(Wrong::Length);
                    const std::size_t each = 4 * number(_at + 2, 2);
                    if (each < 4 || each > left()) return wrong(Wrong::Length);
                    _at += each;
                }
                return true;
            }
            if (many > left()) return wrong(Wrong::Length);  // Where a size has 32 bits, twice as many could be few.
            length = many * (type == Type::Row ? 2 : 1);
        } else if (size_of(type) == 0) {
            return wrong(Wrong::Type);
        }
        if (length > left()) return wrong(Wrong::Length);
        _at += length;
        return true;
    }

    // What a value has where the file says nothing.
    bool left_out(const Field& field, void* to)
    {
        name(&field);
        if (field.held == Held::Points) return outline(uint32_t(field.own), field, to);
        if (field.count == 0) return field.least == 0.0f || wrong(Wrong::Missing);
        if (field.begins) return true;
        for (int i = 0; i < field.count; ++i) {
            const uint32_t whole = uint32_t(field.own);
            void* const place    = static_cast<std::byte*>(to) + field.place + i * size_of(field.type);
            if (field.type == Type::F32) std::memcpy(place, &field.own, 4);
            else std::memcpy(place, &whole, field.held == Held::Word ? 1 : size_of(field.type));
        }
        return true;
    }
    // Words that an eye has, as bits: each is in the list of the pack, and is there once.
    bool words(std::string_view text, const Field& field, void* to)
    {
        uint16_t bits = 0;
        while (!text.empty()) {
            const std::size_t before = text.size();
            const std::string_view word = next_word(text);
            const int place = word.empty() || word.size() + 1 == before ? -1 : place_of(word, _words->*field.words);
            if (place < 0 || bits >> place & 1) return wrong(Wrong::Word);
            bits |= uint16_t(1u << place);
        }
        std::memcpy(static_cast<std::byte*>(to) + field.place, &bits, sizeof bits);
        return true;
    }
    bool outline(uint32_t which, const Field& field, void* to)
    {
        if (which >= _points->size() / NumbersEach) return wrong(Wrong::Outline);
        const int16_t* const points = _points->data() + which * NumbersEach;
        std::memcpy(static_cast<std::byte*>(to) + field.place, &points, sizeof points);
        return true;
    }

    // A field that the engine knows.
    bool field(const Field& field, void* to)
    {
        std::byte* const place = static_cast<std::byte*>(to) + field.place;
        if (field.count > 0) {
            const std::size_t each = size_of(field.type);
            if (left() < each * field.count) return wrong(Wrong::Length);
            for (int i = 0; i < field.count; ++i, _at += each) {
                const uint32_t bits = number(_at, int(each));
                const double one    = field.type == Type::F32   ? double(std::bit_cast<float>(bits))
                                      : field.type == Type::I32 ? double(int32_t(bits))
                                      : field.type == Type::I16 ? double(int16_t(bits))
                                                                : double(bits);
                if (!std::isfinite(one)) return wrong(Wrong::Finite);
                if (one < double(field.least) || one > double(field.greatest)) return wrong(Wrong::Range);
                if (field.within && one > double(_sizes->*field.within)) return wrong(Wrong::Sizes);
                if (field.place_in && bits > 0 && bits >= _sizes->*field.place_in) return wrong(Wrong::Place);
                if (field.held == Held::Points) {
                    if (!outline(bits, field, to)) return false;
                } else {
                    if (field.held == Held::Word && bits != NoWord && int(bits) >= count_of(_words->*field.words))
                        return wrong(Wrong::Word);
                    std::memcpy(place + i * each, &bits, field.held == Held::Word ? 1 : each);
                }
            }
            return true;
        }
        if (left() < 4) return wrong(Wrong::Length);
        const uint32_t many = number(_at, 4);
        if (double(many) < double(field.least) || double(many) > double(field.greatest)) return wrong(Wrong::Range);
        if (field.most && many > uint32_t(_sizes->*field.most) * field.each) return wrong(Wrong::Sizes);
        _at += 4;
        if (field.held == Held::List)
            return field.of->size <= Small ? list<Small>(field, many, place) : list<Large>(field, many, place);
        // A text or a row: it lies in the file as it is.
        const std::size_t length = many * (field.type == Type::Row ? 2 : 1);
        if (length > left()) return wrong(Wrong::Length);
        if (many % field.each != 0) return wrong(Wrong::Range);
        const uint8_t* const first = _bytes.data() + _at;
        if (field.type == Type::Row) {
            ::new (place) std::span<const int16_t>(reinterpret_cast<const int16_t*>(first), many);
        } else {
            if (!is_text({first, many})) return wrong(Wrong::Text);
            const char* text = reinterpret_cast<const char*>(first);
            if (field.held == Held::Copied) {
                char* const copy = static_cast<char*>(take(many + 1, 1));
                if (copy) {
                    std::memcpy(copy, text, many);
                    copy[many] = 0;
                }
                text = copy;
                std::memcpy(place, &text, sizeof text);
            } else if (field.held == Held::Words) {
                if (!words({text, many}, field, to)) return false;
            } else {
                ::new (place) std::string_view(text, many);
            }
        }
        _at += length;
        return true;
    }

    template <std::size_t size>
    [[gnu::noinline]] bool list(const Field& field, uint32_t many, void* place)
    {
        const Values& of       = *field.of;
        std::byte* const first = static_cast<std::byte*>(take(many * of.kept_size, of.kept_align));
        std::byte* const beside = of.beside_size > 0 ? static_cast<std::byte*>(take(many * of.beside_size, 1)) : nullptr;
        Place<size> places[2];
        int total            = 0;
        float edges          = 0.0f;
        const Fault outside  = _here;
        const bool of_record = outside.one < 0;
        for (uint32_t i = 0; i < many; ++i) {
            void *const now = places[i % 2].bytes, *const before = i > 0 ? places[(i + 1) % 2].bytes : nullptr;
            if (of_record) _here.one = int(i);
            if (!value(of, now)) return false;
            if (of.follows && !of.follows(before, now)) return wrong(Wrong::Rule, of.rule);
            if (const char* rule = of.against ? of.against(now, i, *_sizes) : nullptr) return wrong(Wrong::Rule, rule);
            if (field.most_in_all && (total += of.counts(now)) > int(_sizes->*field.most_in_all)) return wrong(Wrong::Sizes);
            if (of.edges && (edges += of.edges(now, *_sizes)) > edges_for(iris_for_edges(*_sizes)))
                return wrong(Wrong::Rule,
                             "the shapes of an eye have more edges than an iris of this size has room for");
            if (first) of.keep(first + i * of.kept_size, now);
            if (beside) of.keep_beside(beside + i * of.beside_size, now);
        }
        if (of.follows && many > 0 && !of.follows(places[(many - 1) % 2].bytes, nullptr))
            return wrong(Wrong::Rule, of.rule);
        _here = outside;
        of.put(place, first, many);
        if (of.beside_size > 0) of.put_beside(static_cast<std::byte*>(place) - field.place + field.beside, beside, many);
        return true;
    }
};

// Whether this is a sound pack, and how large a room its table needs. What its effects and its changes are as a whole
// is asked when they lie in that room: read() in reader.h, or Table::fill(), may still refuse it for that.
template <typename Kept = EyeDesign>
Fault check(std::span<const uint8_t> bytes, std::size_t* room = nullptr)
{
    Pack<Kept> pack;
    Walk walk(bytes, nullptr);
    const Fault fault = walk.through(pack);
    if (room) *room = fault ? 0 : walk.used();
    return fault;
}

}  // namespace eyes::pack
