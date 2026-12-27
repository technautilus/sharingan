/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack file taken apart by the rules of engine/pack/FORMAT.md alone, without the tables of the engine: so a test can
// change any part of it and put it together again.
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>

namespace tree {

using Bytes = std::vector<uint8_t>;

inline uint32_t number(const Bytes& from, std::size_t at, int bytes)
{
    uint32_t made = 0;
    for (int i = 0; i < bytes; ++i) made |= uint32_t(from.at(at + std::size_t(i))) << 8 * i;
    return made;
}
inline void add(Bytes& to, uint32_t value, int bytes)
{
    for (int i = 0; i < bytes; ++i) to.push_back(uint8_t(value >> 8 * i));
}
inline void set(Bytes& to, std::size_t at, uint32_t value, int bytes)
{
    for (int i = 0; i < bytes; ++i) to.at(at + std::size_t(i)) = uint8_t(value >> 8 * i);
}

enum { U8 = 1, I16, U16, I32, U32, F32, Text, List, Row };

struct Value;
struct Field {
    int number = 0, type = 0, count = 0;
    Bytes data;                 // Of numbers, a text or a row.
    std::vector<Value> values;  // Of a list.

    void f32(float value, std::size_t which = 0)
    {
        std::memcpy(data.data() + 4 * which, &value, 4);
    }
};
struct Value {
    std::vector<Field> fields;

    Field& at(int number)
    {
        for (Field& field : fields)
            if (field.number == number) return field;
        std::printf("the test finds no field %d\n", number);
        std::exit(1);
    }
    void drop(int number)
    {
        std::erase_if(fields, [&](const Field& field) { return field.number == number; });
    }
    // Where it belongs by its number.
    void insert(const Field& field)
    {
        auto at = fields.begin();
        while (at != fields.end() && at->number < field.number) ++at;
        fields.insert(at, field);
    }
};
struct Record {
    int kind = 0, marks = 0;
    Value value;
};

inline Value take(const Bytes& from, std::size_t& at)
{
    Value value;
    const uint32_t count = number(from, at, 2);
    at += 4;
    for (uint32_t i = 0; i < count; ++i) {
        Field field{int(number(from, at, 2)), int(number(from, at + 2, 1)), int(number(from, at + 3, 1)), {}, {}};
        at += 4;
        static constexpr int Each[] = {0, 1, 2, 2, 4, 4, 4, 1, 0, 2};
        uint32_t length = uint32_t(field.count);
        if (field.type >= Text) length = number(from, at, 4), at += 4;
        if (field.type == List) {
            for (uint32_t k = 0; k < length; ++k) field.values.push_back(take(from, at));
        } else {
            length *= uint32_t(Each[field.type]);
            field.data.assign(from.begin() + long(at), from.begin() + long(at + length));
            at = (at + length + 3) / 4 * 4;
        }
        value.fields.push_back(field);
    }
    return value;
}
inline void put(Bytes& to, const Value& value)
{
    const std::size_t begin = to.size();
    add(to, uint32_t(value.fields.size()), 2);
    add(to, 0, 2);
    for (const Field& field : value.fields) {
        add(to, uint32_t(field.number), 2), add(to, uint32_t(field.type), 1), add(to, uint32_t(field.count), 1);
        if (field.type == List) add(to, uint32_t(field.values.size()), 4);
        if (field.type == Text) add(to, uint32_t(field.data.size()), 4);
        if (field.type == Row) add(to, uint32_t(field.data.size() / 2), 4);
        for (const Value& one : field.values) put(to, one);
        to.insert(to.end(), field.data.begin(), field.data.end());
        while (to.size() % 4) to.push_back(0);
    }
    set(to, begin + 2, uint32_t((to.size() - begin) / 4), 2);
}

// The checksum, a bit at a time.
inline uint32_t checksum(const Bytes& all)
{
    uint32_t sum = ~0u;
    for (std::size_t i = 24; i < all.size(); ++i) {
        sum ^= all[i];
        for (int bit = 0; bit < 8; ++bit) sum = sum >> 1 ^ (sum & 1 ? 0xEDB88320u : 0u);
    }
    return ~sum;
}
// The length and the checksum of a file that was changed.
inline void seal(Bytes& all)
{
    set(all, 8, uint32_t(all.size()), 4);
    set(all, 12, checksum(all), 4);
}

struct File {
    Bytes head;
    std::vector<Record> records;

    explicit File(const Bytes& from) : head(from.begin(), from.begin() + 24)
    {
        std::size_t at = 24;
        for (uint32_t i = 0; i < number(from, 20, 4); ++i) {
            Record record{int(number(from, at, 2)), int(number(from, at + 2, 2)), {}};
            at += 8;
            record.value = take(from, at);
            records.push_back(record);
        }
    }
    Value& at(int kind)
    {
        for (Record& record : records)
            if (record.kind == kind) return record.value;
        std::printf("the test finds no record %d\n", kind);
        std::exit(1);
    }
    Value& eye(int which)
    {
        return at(5).at(2).values.at(std::size_t(which));
    }
    Bytes bytes() const
    {
        Bytes all = head;
        for (const Record& record : records) {
            const std::size_t begin = all.size();
            add(all, uint32_t(record.kind), 2), add(all, uint32_t(record.marks), 2), add(all, 0, 4);
            put(all, record.value);
            set(all, begin + 4, uint32_t(all.size() - begin - 8), 4);
        }
        set(all, 20, uint32_t(records.size()), 4);
        seal(all);
        return all;
    }
};

}  // namespace tree
