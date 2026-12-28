/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "check.h"
#include <cerrno>
#include <cstdlib>
#include <optional>
#include <string>
#include <vector>

/**
 * A pack as JSON: the same content with the names of the tables in place of their numbers. It is for people, and for
 * tools that compare or change a pack. An engine reads bytes, and no watch has this.
 *
 * It goes from the bytes to the text and back, and both ways are loops over the tables. What a table does not know is
 * not in the text.
 */
namespace eyes::pack {

namespace spelling {

struct Out {
    std::span<const uint8_t> bytes;
    std::string text;
    std::size_t at = 0;

    uint32_t number(std::size_t from, std::size_t size) const
    {
        uint32_t made = 0;
        for (std::size_t i = 0; i < size; ++i) made |= uint32_t(bytes[from + i]) << 8 * i;
        return made;
    }
    void line(int deep)
    {
        text += '\n';
        text.append(std::size_t(2 * deep), ' ');
    }
    void quoted(std::string_view what)
    {
        text += '"';
        for (const char letter : what) {
            char escaped[8];
            if (letter == '"' || letter == '\\') text += '\\', text += letter;
            else if (letter == '\n') text += "\\n";
            else if (uint8_t(letter) < 0x20) std::snprintf(escaped, sizeof escaped, "\\u%04x", unsigned(letter)), text += escaped;
            else text += letter;
        }
        text += '"';
    }
    void one(Type type, std::size_t from)
    {
        char made[32];
        const uint32_t bits = number(from, size_of(type));
        // Nine digits are enough to get the same bits back.
        if (type == Type::F32) std::snprintf(made, sizeof made, "%.9g", double(std::bit_cast<float>(bits)));
        else if (type == Type::I16 || type == Type::Row) std::snprintf(made, sizeof made, "%d", int(int16_t(bits)));
        else if (type == Type::I32) std::snprintf(made, sizeof made, "%ld", long(int32_t(bits)));
        else std::snprintf(made, sizeof made, "%lu", static_cast<unsigned long>(bits));
        text += made;
    }

    // The value at this place, which is sound. Then the place is behind it.
    void value(const Values& table, int deep)
    {
        const uint32_t count  = number(at, 2);
        const std::size_t end = at + 4 * number(at + 2, 2);
        at += 4;
        text += '{';
        bool first = true;
        for (uint32_t i = 0; i < count; ++i) {
            const uint32_t which = number(at, 2);
            const Type type      = Type(bytes[at + 2]);
            const uint32_t of    = bytes[at + 3];
            at += 4;
            const Field* known = nullptr;
            for (const Field& field : table.fields)
                if (field.number == which) known = &field;
            if (known) {
                if (!first) text += ',';
                first = false;
                line(deep + 1);
                quoted(known->name);
                text += ": ";
            }
            field(type, of, known, deep + 1);
            at = (at + 3) / 4 * 4;
        }
        at = end;
        if (!first) line(deep);
        text += '}';
    }
    void field(Type type, uint32_t count, const Field* known, int deep)
    {
        if (count == 0) count = number(at, 4), at += 4;
        if (type == Type::List) {
            if (known) text += '[';
            for (uint32_t i = 0; i < count; ++i) {
                if (known) {
                    text += i > 0 ? ", " : "";
                    value(*known->of, deep);
                } else {
                    at += 4 * number(at + 2, 2);
                }
            }
            if (known) text += ']';
            return;
        }
        const std::size_t each = type == Type::Text ? 1 : size_of(type), from = at;
        at += count * each;
        if (!known) return;
        if (type == Type::Text) return quoted({reinterpret_cast<const char*>(bytes.data()) + from, count});
        const bool row = type == Type::Row;
        if (row || count > 1) text += '[';
        for (uint32_t i = 0; i < count; ++i) {
            if (i > 0) text += row ? "," : ", ";
            if (row && i % known->each == 0) line(deep + 1);
            one(type, from + i * each);
        }
        if (row || count > 1) text += ']';
    }
};

// Reads such a text. What it makes is not checked: that is what check() is for.
struct In {
    std::string_view text;
    std::size_t at = 0;
    std::vector<uint8_t> bytes;
    std::string wrong;
    uint32_t vocabulary = 1;  // The lowest that has all words that were read.

    bool fail(const std::string& what)
    {
        if (wrong.empty()) wrong = what + ", at letter " + std::to_string(at);
        return false;
    }
    void add(uint32_t value, std::size_t size)
    {
        for (std::size_t i = 0; i < size; ++i) bytes.push_back(uint8_t(value >> 8 * i));
    }
    void set(std::size_t place, uint32_t value, std::size_t size)
    {
        for (std::size_t i = 0; i < size; ++i) bytes[place + i] = uint8_t(value >> 8 * i);
    }
    void rest()
    {
        while (bytes.size() % 4 != 0) bytes.push_back(0);
    }

    bool is(char letter)
    {
        while (at < text.size() && std::string_view(" \t\r\n").find(text[at]) != std::string_view::npos) ++at;
        if (at >= text.size() || text[at] != letter) return false;
        ++at;
        return true;
    }
    bool must(char letter)
    {
        return is(letter) || fail(std::string("there must be a ") + letter);
    }
    std::optional<uint32_t> four()
    {
        uint32_t made = 0;
        for (int i = 0; i < 4; ++i, ++at) {
            const char letter = at < text.size() ? text[at] : ' ';
            const int digit   = letter >= '0' && letter <= '9'   ? letter - '0'
                                : letter >= 'a' && letter <= 'f' ? letter - 'a' + 10
                                : letter >= 'A' && letter <= 'F' ? letter - 'A' + 10
                                                                 : -1;
            if (digit < 0) return std::nullopt;
            made = made << 4 | uint32_t(digit);
        }
        return made;
    }
    bool quoted(std::string& made)
    {
        made.clear();
        if (!must('"')) return false;
        while (at < text.size() && text[at] != '"') {
            if (text[at] != '\\') {
                made += text[at++];
                continue;
            }
            const char letter = ++at < text.size() ? text[at++] : ' ';
            static constexpr std::string_view Names = "\"\\/bfnrt", Letters = "\"\\/\b\f\n\r\t";
            if (const auto which = Names.find(letter); which != std::string_view::npos) {
                made += Letters[which];
                continue;
            }
            if (letter != 'u') return fail("no such letter in a text");
            auto code = four();
            if (code && *code >= 0xD800 && *code < 0xDC00 && text.substr(at, 2) == "\\u") {
                at += 2;
                const auto second = four();
                if (!second || *second < 0xDC00 || *second > 0xDFFF) return fail("half of a letter");
                code = 0x10000 + ((*code - 0xD800) << 10) + (*second - 0xDC00);
            }
            if (!code) return fail("no such letter in a text");
            const uint32_t c = *code;
            if (c < 0x80) made += char(c);
            else if (c < 0x800) made += {char(0xC0 | c >> 6), char(0x80 | (c & 63))};
            else if (c < 0x10000) made += {char(0xE0 | c >> 12), char(0x80 | (c >> 6 & 63)), char(0x80 | (c & 63))};
            else made += {char(0xF0 | c >> 18), char(0x80 | (c >> 12 & 63)), char(0x80 | (c >> 6 & 63)), char(0x80 | (c & 63))};
        }
        return must('"');
    }
    bool one(Type type)
    {
        is(' ');  // Goes to the next letter that is no space.
        const std::size_t from = at;
        while (at < text.size() && std::string_view("+-.0123456789eE").find(text[at]) != std::string_view::npos) ++at;
        const std::string digits(text.substr(from, at - from));
        if (digits.empty()) return fail("there must be a number");
        char* end = nullptr;
        if (type == Type::F32) {
            const float value = std::strtof(digits.c_str(), &end);
            if (*end != 0) return fail("this is no number");
            add(std::bit_cast<uint32_t>(value), 4);
            return true;
        }
        errno                  = 0;
        const long long value  = std::strtoll(digits.c_str(), &end, 10);
        const bool below       = type == Type::I16 || type == Type::I32 || type == Type::Row;
        const int bits         = int(8 * size_of(type));
        const long long least  = below ? -(1LL << (bits - 1)) : 0, most = (1LL << (below ? bits - 1 : bits)) - 1;
        if (*end != 0 || errno != 0 || value < least || value > most) return fail("this is no whole number that fits");
        add(uint32_t(value), size_of(type));
        return true;
    }

    // Several things with commas between them, up to the end of the brackets.
    template <typename One>
    bool all(char open, char close, const One& one)
    {
        if (!must(open)) return false;
        if (is(close)) return true;
        do {
            if (!one()) return false;
        } while (is(','));
        return must(close);
    }

    // The fields may stand in any order in the text. In the bytes they go up by their numbers.
    bool value(const Values& table)
    {
        std::vector<std::vector<uint8_t>> made(table.fields.size());
        std::vector<uint8_t> before;
        std::swap(before, bytes);
        const bool done = all('{', '}', [&] {
            std::string name;
            if (!quoted(name) || !must(':')) return false;
            std::size_t which = 0;
            while (which < table.fields.size() && table.fields[which].name != name) ++which;
            if (which == table.fields.size()) return fail(std::string(table.name) + " has no field " + name);
            if (!made[which].empty()) return fail(std::string(table.name) + " has the field " + name + " twice");
            if (!field(table.fields[which])) return false;
            std::swap(made[which], bytes);
            bytes.clear();
            return true;
        });
        bytes                   = std::move(before);
        const std::size_t begin = bytes.size();
        uint32_t count          = 0;
        add(0, 4);
        for (const auto& field : made) {
            count += !field.empty();
            bytes.insert(bytes.end(), field.begin(), field.end());
        }
        set(begin, count, 2);
        if ((bytes.size() - begin) / 4 > 0xFFFF) return fail(std::string(table.name) + " is too long");
        set(begin + 2, uint32_t((bytes.size() - begin) / 4), 2);
        return done;
    }
    bool field(const Field& field)
    {
        add(field.number, 2), add(uint32_t(field.type), 1), add(field.count, 1);
        uint32_t count   = 0;
        const auto place = bytes.size();
        if (field.type == Type::Text) {
            std::string made;
            if (!quoted(made)) return false;
            add(uint32_t(made.size()), 4);
            bytes.insert(bytes.end(), made.begin(), made.end());
        } else if (field.count == 1) {
            if (!one(field.type)) return false;
            if (field.type == Type::U8) vocabulary = std::max(vocabulary, words_of(field, bytes[place]));
        } else {
            if (field.count == 0) add(0, 4);
            const bool done = all('[', ']', [&] {
                ++count;
                return field.type == Type::List ? value(*field.of) : one(field.type);
            });
            if (!done) return false;
            if (field.count == 0) set(place, count, 4);
            else if (count != field.count) return fail(std::string(field.name) + " has another number of numbers");
        }
        rest();
        return true;
    }
};

}  // namespace spelling

// A sound pack as JSON.
inline std::string to_json(std::span<const uint8_t> bytes)
{
    spelling::Out out{.bytes = bytes, .text = "{", .at = 20};
    const uint32_t count = out.number(20, 4);
    out.at               = HeadBytes;
    bool first           = true;
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t kind = out.number(out.at, 2), length = out.number(out.at + 4, 4);
        const std::size_t end = out.at + RecordBytes + (length + 3) / 4 * 4;
        for (const Record& record : Records<EyeDesign>) {
            if (record.kind != kind) continue;
            if (!first) out.text += ',';
            first = false;
            out.line(1);
            out.quoted(record.name);
            out.text += ": ";
            out.at += RecordBytes;
            out.value(record.values, 1);
        }
        out.at = end;
    }
    out.text += "\n}\n";
    return out.text;
}

// The bytes of a pack that is written as JSON, or nothing, and why not. Whether it is a sound pack says check().
inline std::optional<std::vector<uint8_t>> from_json(std::string_view text, std::string& wrong)
{
    spelling::In in{.text = text, .at = 0, .bytes = {}, .wrong = {}};
    const auto& known = Records<EyeDesign>;
    std::vector<std::vector<uint8_t>> made(known.size());
    bool done = in.all('{', '}', [&] {
        std::string name;
        if (!in.quoted(name) || !in.must(':')) return false;
        std::size_t which = 0;
        while (which < known.size() && known[which].name != name) ++which;
        if (which == known.size()) return in.fail("a pack has no record " + name);
        if (!made[which].empty()) return in.fail("the record " + name + " is there twice");
        in.bytes.clear();
        in.add(known[which].kind, 2), in.add(known[which].needed ? Needed : 0, 2), in.add(0, 4);
        if (!in.value(known[which].values)) return false;
        in.set(4, uint32_t(in.bytes.size() - RecordBytes), 4);
        std::swap(made[which], in.bytes);
        return true;
    });
    in.is(' ');
    if (done && in.at != text.size()) done = in.fail("there is more behind the pack");
    if (!done) {
        wrong = in.wrong;
        return std::nullopt;
    }
    in.bytes.assign(Mark.begin(), Mark.end());
    in.add(Major, 2), in.add(Minor, 2);
    in.bytes.resize(HeadBytes);
    uint32_t count = 0;
    for (std::size_t i = 0; i < made.size(); ++i) {
        const auto& record = made[i];
        count += !record.empty();
        if (known[i].kind == EffectsKind && !record.empty()) in.set(16, in.vocabulary, 4);
        in.bytes.insert(in.bytes.end(), record.begin(), record.end());
    }
    in.set(8, uint32_t(in.bytes.size()), 4), in.set(20, count, 4);
    in.set(12, checksum(std::span<const uint8_t>(in.bytes).subspan(HeadBytes)), 4);
    return std::move(in.bytes);
}

}  // namespace eyes::pack
