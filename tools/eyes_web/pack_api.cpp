/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The file of a pack in the page: one that a visitor opens, and one that is written of the eyes that they made. Both are
// the work of engine/pack/, as on the watch and in the tools. A file may come from anybody, so nothing of it is used
// before the check of the engine has gone through all of it, and its texts go to the page as texts of JSON.
#include "eye_api.h"
#include "engine.h"
#include "own_eyes.h"
#include "own_style.h"
#include "engine/pack/reader.h"
#include "engine/pack/writer.h"
#include <algorithm>
#include <cstdio>
#include <deque>
#include <string>
#include <vector>

namespace {

using namespace eyes;
using pack::Fault;
using pack::Wrong;

std::vector<uint32_t> room;    // Of numbers of 32 bits: a file lies at a multiple of 4.
std::vector<pack::Eye> table;  // Of a type that lies as the table must.
pack::Pack<pack::Eye> opened;
std::span<const uint8_t> file;
std::string answer;

std::string quoted(std::string_view text)
{
    std::string all = "\"";
    for (const char letter : text) {
        char code[8] = {letter};
        if (uint8_t(letter) < 0x20 || letter == '"' || letter == '\\')
            std::snprintf(code, sizeof code, "\\u%04x", unsigned(letter));
        all += code;
    }
    return all + "\"";
}
std::string line(const char* name, const std::string& value)
{
    return std::string(", \"") + name + "\": " + value;
}

// What is wrong, without where: as tell() says it of a fault at no place.
std::string reason(const Fault& fault)
{
    char text[300];
    pack::tell({.what = fault.what, .rule = fault.rule}, text, sizeof text);
    const std::string all = text;
    return all.substr(all.find(": ") + 2);
}
std::string told(const Fault& fault)
{
    std::string record = std::to_string(fault.record);
    for (const pack::Record& one : pack::Records<EyeDesign>)
        if (one.kind == fault.record) record = one.name;
    const std::string field = fault.field    ? std::string(fault.value) + "." + fault.field
                              : fault.number ? std::string(fault.value ? fault.value : "") + "." + std::to_string(fault.number)
                                             : "";
    return "{\"fault\": {\"reason\": " + quoted(reason(fault)) + line("record", quoted(fault.record ? record : "")) +
           line("one", std::to_string(fault.one)) + line("field", quoted(field)) + line("at", std::to_string(fault.at)) + "}}";
}

// The rules of a table and of all tables in it.
void rules(const pack::Values& values, std::vector<std::string>& all)
{
    if (values.rule && std::find(all.begin(), all.end(), values.rule) == all.end()) all.push_back(values.rule);
    for (const pack::Field& field : values.fields)
        if (field.of) rules(*field.of, all);
}

// What file_write() writes.
std::string texts[7];
struct Written {
    own::Made made;
    std::string id, name;
};
std::deque<Written> written;

}  // namespace

uint8_t* file_room(int size)
{
    room.resize(std::max<std::size_t>(room.size(), std::size_t(size) / 4 + 1));
    return reinterpret_cast<uint8_t*>(room.data());
}

const char* file_open(int size)
{
    file   = {reinterpret_cast<const uint8_t*>(room.data()), std::size_t(size)};
    opened = {};
    std::size_t needs = 0;
    Fault fault = pack::check<pack::Eye>(file, &needs);
    if (!fault) {
        table.resize(needs / sizeof(pack::Eye) + 1);
        fault = pack::read(file, std::as_writable_bytes(std::span(table)), opened);
    }
    if (fault) return opened = {}, (answer = told(fault)).c_str();

    const auto& [about, sizes, words, outlines, eyes, looks, characters] = opened;
    // Without a look the eyes have that of the engine.
    static constexpr Style Own{};
    const std::span<const Style> all = looks.looks.empty() ? std::span(&Own, 1) : looks.looks;
    std::string against;
    for (const Style& look : all)
        if (against.empty()) against = own::wrong(look, true);
    char iris[32];
    std::snprintf(iris, sizeof iris, "%.9g", double(all[0].iris_size));
    std::string its;
    for (const pack::Eye& eye : eyes.eyes)
        its += (its.empty() ? "{\"id\": " : ", {\"id\": ") + quoted(eye.id) + line("name", quoted(eye.design.name)) +
               line("look", std::to_string(eye.look)) + line("character", std::to_string(eye.character)) + "}";
    answer = "{\"size\": " + std::to_string(size) + line("title", quoted(about.title)) + line("author", quoted(about.author)) +
             line("licence", quoted(about.licence)) + line("credits", quoted(about.credits)) + line("tool", quoted(about.tool)) +
             line("kinds", quoted(words.kinds)) + line("tags", quoted(words.tags)) + line("iris", iris) +
             line("looks", std::to_string(looks.looks.size())) + line("characters", std::to_string(characters.characters.size())) +
             line("style", quoted(against)) + line("first", std::to_string(eyes.first)) + line("eyes", "[" + its + "]") + "}";
    return answer.c_str();
}

const char* file_reasons()
{
    std::vector<std::string> all;
    for (int what = 1; what <= int(Wrong::Room); ++what) all.push_back(reason({.what = Wrong(what)}));
    for (const pack::Record& record : pack::Records<EyeDesign>) rules(record.values, all);
    answer.clear();
    for (const std::string& one : all) answer += (answer.empty() ? "" : ", ") + quoted(one);
    return (answer = "[" + answer + "]").c_str();
}

void file_show()
{
    auto visitor   = std::make_unique<own::Visitor>();
    visitor->bytes = {room.begin(), room.begin() + long(file.size() / 4)};
    for (const pack::Eye& eye : opened.eyes.eyes) visitor->ids.emplace_back(eye.id);
    const auto place = [&](std::size_t size) {
        visitor->room.resize(size / sizeof(pack::Eye) + 1);
        return reinterpret_cast<std::byte*>(visitor->room.data());
    };
    if (visitor->table.fill({reinterpret_cast<const uint8_t*>(visitor->bytes.data()), 4 * visitor->bytes.size()}, place)) return;
    eye_close();
    own::visit(std::move(visitor));
}
void file_hide()
{
    eye_close();
    own::visit(nullptr);
}

int file_again()
{
    const std::vector<uint8_t> again = pack::write(opened);
    return std::equal(again.begin(), again.end(), file.begin(), file.end());
}

void file_begin()
{
    for (std::string& text : texts) text.clear();
    written.clear();
}
void file_text(int which, int size)
{
    texts[which].assign(reinterpret_cast<const char*>(room.data()), std::size_t(size));
}
void file_eye()
{
    written.push_back({own::finished(), texts[5], texts[6]});
}

const char* file_write(int first)
{
    // As tools/eyes_pack/compiled.h does it for a pack of the repository, whose style and character come first.
    std::vector<Style> looks{styles::All[0]};
    std::vector<pack::Eye> eyes;
    for (const Written& one : written) {
        pack::Eye eye;
        eye.design      = one.made.design;
        eye.design.name = one.name.c_str();
        eye.id          = one.id;
        // Two styles are the same if a file would say the same of them.
        const auto same = [&](const Style& look) { return own::numbers(look) == own::numbers(one.made.style); };
        auto look       = std::find_if(looks.begin(), looks.end(), same);
        if (look == looks.end()) look = looks.insert(looks.end(), one.made.style);
        eye.look = uint16_t(look - looks.begin());
        eyes.push_back(eye);
    }
    const auto list = [](std::string_view words) {
        std::string all;
        for (int i = 0; i < names_in(words); ++i) all += (i > 0 ? " " : "") + std::string(name_in(words, i));
        return all;
    };
    const std::string kinds = list(KindWords), tags = list(TagWords);
    const std::vector<int16_t> points = pack::outlines_of(eyes);
    pack::Pack<pack::Eye> whole;
    whole.about      = {texts[0], texts[1], texts[2], texts[3], texts[4]};
    whole.words      = {kinds, tags};
    whole.outlines   = {points};
    whole.eyes       = {uint16_t(first), eyes};
    whole.looks      = {looks};
    whole.characters = {std::span(characters::All).first(1)};
    whole.sizes      = pack::sizes_of(whole);
    const std::vector<uint8_t> bytes = pack::write(whole);
    std::copy(bytes.begin(), bytes.end(), file_room(int(bytes.size())));
    return file_open(int(bytes.size()));
}
