/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The tables of a pack file (engine/pack/fields.h) are whole: they know all that is in the values that the engine draws
// from, each of their lines is sound, and FORMAT.md beside them says the same.
#include "apps/app_eyes/engine/pack/fields.h"
#include "apps/app_eyes/engine/view/eye_figure.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace eyes;
using namespace eyes::pack;

namespace {

void need(bool kept, const std::string& what)
{
    if (kept) return;
    std::printf("Not kept: %s\n", what.c_str());
    std::exit(1);
}

// How many bytes of the value a field is.
std::size_t bytes(const Field& field)
{
    switch (field.held) {
        case Held::Same: return size_of(field.type) * field.count;
        case Held::Word: return 1;
        case Held::Words: return sizeof(uint16_t);
        case Held::Copied:
        case Held::Points: return sizeof(void*);
        case Held::Seen: return field.type == Type::Text ? sizeof(std::string_view) : sizeof(std::span<const int16_t>);
        case Held::List: return sizeof(std::span<const Stop>);
    }
    return 0;
}

void sound(const Values& values)
{
    int last = 0;
    std::set<std::string_view> names;
    std::vector<int> used(values.size);
    for (const Field& field : values.fields) {
        const std::string which = std::string(values.name) + "." + field.name;
        need(field.number > last, which + ": the numbers go up, and none is there twice");
        last = field.number;
        need(names.insert(field.name).second, which + ": no two fields have one name");
        need(field.text[0] != 0, which + " has a line of text");
        need(field.least <= field.greatest, which + " has a range");
        const bool numbers = size_of(field.type) > 0 && field.type != Type::Row;
        need((field.count > 0) == numbers, which + ": numbers are counted by the table, and all else in the file");
        if (numbers) need(field.own >= field.least && field.own <= field.greatest, which + ": its default is in its range");
        const bool fits = field.held == Held::Same     ? numbers
                          : field.held == Held::Word   ? numbers && field.count == 1 && field.greatest <= 255
                          : field.held == Held::Words  ? field.type == Type::Text
                          : field.held == Held::Copied ? field.type == Type::Text
                          : field.held == Held::Seen   ? field.type == Type::Text || field.type == Type::Row
                          : field.held == Held::Points ? field.type == Type::U16 && field.count == 1
                                                       : field.type == Type::List;
        need(fits, which + " is held as its type can be");
        need((field.of != nullptr) == (field.type == Type::List), which + ": a list says of what it is, and nothing else does");
        need((field.most != nullptr) == (field.type == Type::List || field.type == Type::Row),
             which + ": `sizes` says how many there may be of a list and of a row");
        need((field.words != nullptr) == (field.held == Held::Word || field.held == Held::Words),
             which + ": a word says of which list it is, and nothing else does");
        need(!field.most_in_all || field.of->counts, which + ": what is counted in all says for how many it counts");
        need(field.place + bytes(field) <= values.size, which + " lies in its value");
        for (std::size_t i = 0; i < bytes(field); ++i)
            need(used[field.place + i]++ == 0, which + " has its place for itself");
        if (field.of) sound(*field.of);
    }
    need((values.holds || values.follows) == (values.rule != nullptr), std::string(values.name) + ": a rule has its text");
}

// That a table knows every member of a value. The members are named by a structured binding, which does not compile if
// there is one more of them.
template <typename Value, typename... Members>
void whole(const Values& values, std::size_t inside, const Value& value, const Members&... members)
{
    int number = 0;
    const auto known = [&](const auto& member) {
        ++number;
        const std::size_t place = inside + (reinterpret_cast<const char*>(&member) - reinterpret_cast<const char*>(&value));
        for (std::size_t i = 0; i < sizeof member; ++i) {
            bool found = false;
            for (const Field& field : values.fields) found |= place + i >= field.place && place + i < field.place + bytes(field);
            need(found, "member " + std::to_string(number) + " of the value " + values.name + " is in its table");
        }
    };
    (known(members), ...);
}

void tables_are_whole()
{
    // A new member of one of these stops the compiler here. It needs a line in engine/pack/fields.h, with the number that
    // engine/pack/FORMAT.md has for it, and a name in this list.
    const EyeDesign design{};
    const auto& [name, kind, white, tags, contours, inner, middle, outer, rings, pupil, core_in, core_out, stops, upright, turns] = design;
    whole(AnEye<Eye>, offsetof(Eye, design), design, name, kind, white, tags, contours, inner, middle, outer, rings, pupil,
          core_in, core_out, stops, upright, turns);
    const Contour contour{};
    const auto& [points, radius, angle, repeat, hole] = contour;
    whole(AContour, 0, contour, points, radius, angle, repeat, hole);
    const Ring ring{};
    const auto& [ring_radius, width, strength] = ring;
    whole(ARing, 0, ring, ring_radius, width, strength);
    const Stop stop{};
    const auto& [at, colour] = stop;
    whole(AStop, 0, stop, at, colour);

    // A default is what the engine takes for a value that says nothing, where it has one.
    for (const Field& field : EyeFields) {
        if (std::string_view(field.name) == "upright") need(field.own == upright, "an eye stands as the engine says");
        if (std::string_view(field.name) == "turns") need(field.own == turns, "an eye turns as the engine says");
    }
    static_assert(pack::MostShapes == EyeFigure::MaxShapes);
}

std::string type_in_words(const Field& field)
{
    static const std::map<Type, std::string> Names = {
        {Type::U8, "u8"},   {Type::I16, "i16"},   {Type::U16, "u16"},   {Type::I32, "i32"}, {Type::U32, "u32"},
        {Type::F32, "f32"}, {Type::Text, "text"}, {Type::List, "list"}, {Type::Row, "row"}};
    return Names.at(field.type) + (field.count > 1 ? " × " + std::to_string(field.count) : "");
}

// The tables of FORMAT.md that begin with "| Field | Name | Type |": those of about, sizes, kinds, outlines, eyes, an eye, a
// stop, a contour and a ring, in this order. Each line is as this engine has it, or its type is *kept*.
void page_says_the_same(const char* file)
{
    std::ifstream page(file);
    need(page.good(), std::string("there is a page ") + file);
    std::vector<std::map<int, std::pair<std::string, std::string>>> tables;
    bool inside = false;
    for (std::string line; std::getline(page, line);) {
        if (line.rfind("| Field | Name | Type |", 0) == 0) {
            tables.emplace_back();
            inside = true;
        } else if (line.empty() || line[0] != '|') {
            inside = false;
        } else if (inside && line.rfind("|---", 0) != 0) {
            std::vector<std::string> cells;
            std::stringstream rest(line);
            for (std::string cell; std::getline(rest, cell, '|');)
                cells.push_back(cell.size() < 2 ? cell : cell.substr(1, cell.size() - 2));
            const bool added = tables.back().insert({std::stoi(cells.at(1)), {cells.at(2), cells.at(3)}}).second;
            need(added, "FORMAT.md gives a number once in a table: " + line);
        }
    }
    const auto& records = Records<Eye>;
    const std::vector<const Values*> all = {&records[0].values, &records[1].values, &records[2].values, &records[3].values,
                                            &records[4].values, &AnEye<Eye>,        &AStop,             &AContour, &ARing};
    need(tables.size() == all.size(), "FORMAT.md has a table for each value");
    for (std::size_t i = 0; i < all.size(); ++i) {
        std::size_t there = 0;
        for (const auto& [number, said] : tables[i]) there += said.second != "*kept*";
        need(there == all[i]->fields.size(), std::string("FORMAT.md has as many fields of the value ") + all[i]->name);
        for (const Field& field : all[i]->fields) {
            const auto found = tables[i].find(field.number);
            need(found != tables[i].end() && found->second == std::pair(std::string(field.name), type_in_words(field)),
                 std::string("FORMAT.md has the line | ") + std::to_string(field.number) + " | " + field.name + " | " +
                     type_in_words(field) + " | for the value " + all[i]->name);
        }
    }
}

}  // namespace

int main()
{
    int last = 0, fields = 0;
    for (const Record& record : Records<Eye>) {
        need(record.kind > last, "the kinds of the records go up");
        last = record.kind;
        need(record.place + record.values.size <= sizeof(Pack<Eye>), "a record lies in the pack");
        sound(record.values);
        fields += int(record.values.fields.size());
    }
    for (std::size_t i = 0; i < Records<Eye>.size(); ++i)
        need(Records<Eye>[i].kind == Records<EyeDesign>[i].kind, "the engine and the tools read the same records");
    tables_are_whole();
    page_says_the_same(PACK_PAGE);
    fields += int(EyeFields.size() + StopFields.size() + ContourFields.size() + RingFields.size());
    std::printf("%zu records, %d fields\n", Records<Eye>.size(), fields);
}
