/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The tables of a pack file (engine/pack/fields.h) are whole: they know all that is in the values that the engine draws
// from, each of their lines is sound, and FORMAT.md beside them says the same.
#include "apps/app_eyes/engine/pack/fields.h"
#include "apps/app_eyes/engine/view/eye_figure.h"
#include "apps/app_eyes/engine/view/eye_raster.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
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
        need(field.begins ? !field.text : field.text[0] != 0, which + " has a line of text, here or in the engine");
        need(field.least <= field.greatest, which + " has a range");
        const bool numbers = size_of(field.type) > 0 && field.type != Type::Row;
        need((field.count > 0) == numbers, which + ": numbers are counted by the table, and all else in the file");
        if (numbers && !field.begins) need(field.own >= field.least && field.own <= field.greatest, which + ": its default is in its range");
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
        need(!field.within || (field.type == Type::F32 && field.count == 1), which + ": `sizes` can say its greatest");
        need(!field.place_in || (field.type == Type::U16 && field.count == 1), which + ": a place in a list is one number");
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

// The default of each number is what the value begins with.
template <typename Value>
void begins_alike(const Values& values, const Value& begins)
{
    for (const Field& field : values.fields)
        for (int i = 0; i < field.count; ++i) {
            const char* const at =
                reinterpret_cast<const char*>(&begins) + field.place + std::size_t(i) * size_of(field.type);
            float number;
            if (field.type == Type::F32)
                std::memcpy(&number, at, 4);
            else
                number = float(uint8_t(*at));
            need(number == field.own,
                 std::string(values.name) + "." + field.name + ": left out it is as in a description");
        }
}

void tables_are_whole()
{
    // A new member of one of these stops the compiler here. It needs a line in engine/pack/fields.h, with the number that
    // engine/pack/FORMAT.md has for it, and a name in this list.
    const EyeDesign design{};
    const auto& [name, kind, white, tags, contours, inner, middle, outer, rings, pupil, core_in, core_out, stops,
                 upright, inks, lights] = design;
    whole(AnEye<Eye>, offsetof(Eye, design), design, name, kind, white, tags, contours, inner, middle, outer, rings,
          pupil, core_in, core_out, stops, upright, inks, lights);
    const Contour contour{};
    const auto& [points, radius, angle, repeat, hole, pupil_shape, ink] = contour;
    whole(AContour, 0, contour, points, radius, angle, repeat, hole, pupil_shape, ink);
    const Ink one_ink{};
    const auto& [ink_colour, covers, lit, lit_covers, wave] = one_ink;
    whole(AnInk, 0, one_ink, ink_colour, covers, lit, lit_covers, wave);
    begins_alike(AnInk, one_ink);
    const Ring ring{};
    const auto& [ring_radius, width, strength] = ring;
    whole(ARing, 0, ring, ring_radius, width, strength);
    const Stop stop{};
    const auto& [at, colour] = stop;
    whole(AStop, 0, stop, at, colour);

    // Of an effect. Its tags are bits, and not the letters of its description, which the file never has.
    const play::Key key{};
    const auto& [when, to, pace, pace_per, held, back, curve] = key;
    const auto& [when_times, when_varies, when_per]           = when;
    const auto& [to_times, to_of, like, other_way, to_less]   = to;
    const auto& [back_number, back_named]                     = back;
    whole(AKey, 0, key, when_times, when_varies, when_per, to_times, to_of, like, other_way, to_less, pace, pace_per,
          held, back_number, back_named, curve);
    const play::Out out{};
    const auto& [channel, mix, out_times, out_less] = out;
    whole(AnOut, 0, out, channel, mix, out_times, out_less);
    const TrackSaid track{};
    const auto& [keys, outs, follows, beats, every, cut, cut_pace, gone, after] = track;
    const auto& [every_times, every_varies, every_per]                          = every;
    const auto& [cut_number, cut_named]                                         = cut_pace;
    const auto& [after_held, after_over, after_left, after_gone, after_per]     = after;
    whole(ATrack, 0, track, keys, outs, follows, beats, every_times, every_varies, every_per, cut, cut_number,
          cut_named, gone, after_held, after_over, after_left, after_gone, after_per);
    const EffectSaid effect{};
    const auto& [effect_name, fits, effect_tags, closes_of, joins, tracks, moves] = effect;
    const auto& [shapes, white_or_not, letters]                                   = fits;
    const auto& [motion, comes, stays, leaves]                                    = moves;
    need(letters[0] == 0, "nobody writes the letters of the tags");
    whole(AnEffect<Eye>, 0, effect, effect_name, shapes, white_or_not, effect_tags, closes_of, joins, tracks, motion,
          comes, stays, leaves);
    // The player has these two in the same place, with one member for each member of a file.
    const play::Track played{};
    const auto& [p1, p2, p3, p4, p5, p6, p7, p8, p9] = played;
    const play::Effect described{};
    const auto& [q1, q2, q3, q4, q5, q6] = described;
    static_cast<void>(std::tie(p1, p2, p3, p4, p5, p6, p7, p8, p9, q1, q2, q3, q4, q5, q6));
    // Of a change.
    const OwnChange change{};
    const auto& [change_name, how, asked]                                                   = change;
    const auto& [turn, spin_pace, bounce, pull, flare, morph, shutter, smear, all_rings, dissolve, swell, swollen,
                 guests, swing, colours, spread, in_place, sink, dark, darkened, old_pupil] = how;
    whole(AChange, 0, change, change_name, turn, spin_pace, bounce, pull, flare, morph, shutter, smear, all_rings,
          dissolve, swell, swollen, guests, swing, colours, spread, in_place, sink, dark, darkened, old_pupil, asked);
    need(!limits::wrong(how) && !limits::too_long(how), "a change that a file only names can be drawn");
    // What a file leaves out is what a description leaves out.
    begins_alike(AKey, key), begins_alike(AnOut, out), begins_alike(ATrack, track), begins_alike(AnEffect<Eye>, effect);

    // A default is what the engine takes for a value that says nothing, where it has one.
    for (const Field& field : EyeFields) {
        if (std::string_view(field.name) == "upright") need(field.own == upright, "an eye stands as the engine says");
    }
    static_assert(pack::MostShapes == EyeFigure::MaxShapes);
    static_assert(pack::EdgeRows == EyeRaster::HalfRows);
    for (const float iris : {styles::PackSizeLeast, 0.42f, styles::PackSizeMost})
        need(int(pack::edges_for(iris)) == EyeRaster::links_at(iris), "the drawing has so much room for edges");
}

// The tables of a look and of a character are made of those of the engine: every line of them is there, with the numbers of
// the same bytes. Those know every member, as the members of both values are made of the same lines.
template <typename Value, typename One>
void made_of(const Values& values, std::span<const One> lines)
{
    // A character has its lists besides, and what a file of version 1 has, among the numbers of the engine: the numbers
    // go up.
    const std::size_t more = std::is_same_v<Value, Character> ? CharacterLists.size() + BeforeFields.size() : 0;
    need(values.size == sizeof(Value) && values.fields.size() == lines.size() + more,
         std::string("as many fields of the value ") + values.name);
    std::vector<Field> fields;
    std::copy_if(values.fields.begin(), values.fields.end(), std::back_inserter(fields),
                 [](const Field& field) { return field.begins; });
    need(fields.size() == lines.size(), "and the lists");
    const Value own{};
    for (std::size_t i = 0; i < lines.size(); ++i) {
        const Field& field      = fields[i];
        const std::string which = std::string(values.name) + "." + field.name;
        need(field.number == lines[i].number && std::string_view(field.name) == lines[i].name && field.place == lines[i].place &&
                 int(bytes(field)) == lines[i].size() && field.begins, which + " is the line of the engine");
        need(field.least == lines[i].least && field.greatest == lines[i].greatest, which + " has its range");
        if constexpr (std::is_same_v<One, HabitField>)
            need((field.type == Type::F32) == (lines[i].type == HabitField::Type::Number), which + ": what is counted is whole in the file");
        for (int k = 0; k < field.count; ++k) {
            const char* const at = reinterpret_cast<const char*>(&own) + field.place + std::size_t(k) * size_of(field.type);
            float number;
            uint32_t whole;
            if (field.type == Type::F32) std::memcpy(&number, at, 4);
            else if (field.type == Type::U32) std::memcpy(&whole, at, 4), number = float(whole);
            else number = float(uint8_t(*at));
            need(number >= field.least && number <= field.greatest, which + ": what the value begins with is in its range");
        }
    }
}

std::string type_in_words(const Field& field)
{
    static const std::map<Type, std::string> Names = {
        {Type::U8, "u8"},   {Type::I16, "i16"},   {Type::U16, "u16"},   {Type::I32, "i32"}, {Type::U32, "u32"},
        {Type::F32, "f32"}, {Type::Text, "text"}, {Type::List, "list"}, {Type::Row, "row"}};
    return Names.at(field.type) + (field.count > 1 ? " × " + std::to_string(field.count) : "");
}

// The tables of FORMAT.md that begin with "| Field | Name | Type |": those of about, sizes, kinds, outlines, eyes, an
// eye, a stop, a contour, an ink, a ring, looks, characters, effects and changes with all that is in them, in this
// order. Each line is as this engine has it, or its type is *kept* or *gone*: no field of this engine may have the
// number of such a line. The page has no table of a look and of a character: it names the files that have them.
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
    // Of a character the page has the lists and what version 1 had, as the numbers are in the file of the engine.
    static constexpr Values TheLists     = values<Character>("character", CharacterLists);
    static constexpr Values TheBefore    = values<Character>("character", BeforeFields);
    const std::vector<const Values*> all = {&records[0].values,
                                            &records[1].values,
                                            &records[2].values,
                                            &records[3].values,
                                            &records[4].values,
                                            &AnEye<Eye>,
                                            &AStop,
                                            &AContour,
                                            &AnInk,
                                            &ARing,
                                            &records[5].values,
                                            &records[6].values,
                                            &TheLists,
                                            &ARow,
                                            &AListed,
                                            &ANever,
                                            &ANamed,
                                            &TheBefore,
                                            &AGesture,
                                            &records[7].values,
                                            &AnEffect<Eye>,
                                            &ATrack,
                                            &AKey,
                                            &AnOut,
                                            &records[8].values,
                                            &AChange};
    need(tables.size() == all.size(), "FORMAT.md has a table for each value");
    for (std::size_t i = 0; i < all.size(); ++i) {
        std::size_t there = 0;
        for (const auto& [number, said] : tables[i]) there += said.second != "*kept*" && said.second != "*gone*";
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
    made_of<Style>(ALook, std::span<const StyleField>(StyleFields));
    made_of<Character>(ACharacter, std::span<const HabitField>(HabitFields));
    page_says_the_same(PACK_PAGE);
    fields += int(EyeFields.size() + StopFields.size() + ContourFields.size() + InkFields.size() + RingFields.size() +
                  LookFields.size() + CharacterFields.size() + RowFields.size() + ListedFields.size() + NeverFields.size() +
                  GestureFields.size() + NamedFields.size() + EffectFields.size() + TrackFields.size() +
                  KeyFields.size() + OutFields.size() + ChangeFields.size());
    std::printf("%zu records, %d fields\n", Records<Eye>.size(), fields);
}
