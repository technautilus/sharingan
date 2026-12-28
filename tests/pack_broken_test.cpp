/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Packs that are not as they should be (engine/pack/check.h). What an engine need not know is skipped, and the eyes are
// the same. What is broken is refused, with the record and the field named, and nothing beyond the end of the file is
// read: this test is built with the address sanitizer.
#include "apps/app_eyes/engine/pack/table.h"
#include "tools/eyes_pack/compiled.h"
#include "pack_tree.h"
#include <cmath>
#include <cstring>
#include <functional>
#include <limits>
#include <map>
#include <memory>

using namespace eyes;
using namespace eyes::pack;
using tree::File;
using Bytes = tree::Bytes;

namespace {

void need(bool kept, const std::string& what)
{
    if (kept) return;
    std::printf("Not kept: %s\n", what.c_str());
    std::exit(1);
}

std::string said(const Fault& fault)
{
    char text[300];
    tell(fault, text, sizeof text);
    return text;
}

// A pack in a piece of memory that ends where it ends, and what was read from it.
struct Tried {
    std::unique_ptr<uint32_t[]> words;
    std::unique_ptr<std::byte[]> room;
    std::span<const uint8_t> bytes;
    std::size_t needs = 0;
    Pack<Eye> pack;
    Fault fault;

    explicit Tried(const Bytes& from)
    {
        const std::size_t whole = (from.size() + 3) / 4;
        words                   = std::make_unique<uint32_t[]>(whole);
        auto* const first       = reinterpret_cast<uint8_t*>(words.get());
        std::copy(from.begin(), from.end(), first);
        bytes = {first, from.size()};
        fault = check<Eye>(bytes, &needs);
        room  = std::make_unique<std::byte[]>(needs);
        const Fault again = read(bytes, {room.get(), needs}, pack);
        // Which inks the shapes of an eye have, what the rows of a character show, what an effect is as a whole, and what the changes are among
        // themselves, is only asked where they lie in the room.
        if (!fault && (again.record == EyesKind || again.record >= 7) && again.what == Wrong::Rule)
            fault = again;
        need(again.what == fault.what && again.at == fault.at, "the reader says what the check says");
        std::unique_ptr<std::byte[]> place;
        Table table;
        const Fault engine = table.fill(bytes, [&](std::size_t size) {
            place = std::make_unique<std::byte[]>(size);
            return place.get();
        });
        need(engine.what == fault.what && engine.at == fault.at && engine.record == fault.record,
             "and the engine says the same as a tool");
    }
};

const Bytes& sound()
{
    static const Compiled from({.title = "t", .author = "a", .licence = "l", .credits = "c", .tool = "tests"});
    static const Bytes bytes = write(from.pack);
    return bytes;
}
std::string eyes_of(const Bytes& bytes)
{
    const Tried tried(bytes);
    need(!tried.fault, "it is read: " + said(tried.fault));
    // As bytes again, without what only the file has: they are the same if the eyes are the same.
    Pack<Eye> pack = tried.pack;
    pack.about     = {};
    const Bytes made = write(pack);
    return {made.begin(), made.end()};
}

// The sound pack without looks and characters: its eyes are the last of it.
File eyes_last()
{
    File file(sound());
    file.records.resize(5);
    file.at(2).at(7).data = {0, 0}, file.at(2).at(8).data = {0, 0};
    file.at(2).at(9).f32(0.0f);
    return file;
}

// The row of this event in the table of a character.
tree::Value& row(tree::Value& character, On on)
{
    return character.at(154).values.at(std::size_t(on));
}
void answer(tree::Value& character, On on, Does does, const std::vector<tree::Value>& list = {})
{
    row(character, on).at(2).data   = {uint8_t(does)};
    row(character, on).at(3).values = list;
}

int refusals = 0;

void refused(const std::string& name, const Bytes& bytes, Wrong what, int record = 0, const char* field = nullptr)
{
    const Tried tried(bytes);
    const Fault& fault = tried.fault;
    need(bool(fault), name + " is refused");
    const std::string has = name + ": it is refused with the right reason, and not with: " + said(fault);
    need(fault.what == what && fault.record == record, has);
    need(field ? fault.field && std::string_view(fault.field) == field : !fault.field, has);
    ++refusals;
}
// The sound pack with one thing changed.
void refused(const std::string& name, const std::function<void(File&)>& change, Wrong what, int record, const char* field = nullptr)
{
    File file(sound());
    change(file);
    refused(name, file.bytes(), what, record, field);
}

void what_is_new_is_skipped()
{
    const std::string eyes = eyes_of(sound());
    need(File(sound()).bytes() == sound(), "the test puts a pack together as the writer does");

    // A record of a later version.
    for (const int kind : {10, 11, 40000}) {
        File file(sound());
        tree::Record record{kind, 0, {{{1, tree::U8, 3, {1, 2, 3}, {}}}}};
        auto at = file.records.begin();
        while (at != file.records.end() && at->kind < kind) ++at;
        at = file.records.insert(at, record);
        need(eyes_of(file.bytes()) == eyes, "a record that is not known is skipped");
        at->marks = 6;
        need(eyes_of(file.bytes()) == eyes, "marks that are not known are ignored");
        at->marks = 1;
        refused("a record that is needed and not known", file.bytes(), Wrong::Unknown, kind);
        need(said(Tried(file.bytes()).fault).find(std::to_string(kind)) != std::string::npos, "the reason names the record");
    }
    // Fields of every type, in every value of the file.
    const std::vector<tree::Field> news = {
        {19, tree::U8, 5, {1, 2, 3, 4, 5}, {}},
        {22, tree::I16, 3, Bytes(6, 7), {}},
        {15, tree::F32, 1, {0, 0, 192, 127}, {}},
        {20, tree::Text, 0, {'n', 'e', 'w'}, {}},
        {21, tree::Row, 0, Bytes(10, 1), {}},
        {22, tree::List, 0, {}, {{{{1, tree::U32, 2, Bytes(8, 1), {}}}}, {}, {{{9, tree::List, 0, {}, {{}, {}}}}}}},
        {60000, tree::I32, 1, Bytes(4, 255), {}}};
    for (const tree::Field& field : news) {
        File file(sound());
        const std::function<void(tree::Value&, int)> into = [&](tree::Value& value, int from) {
            for (tree::Field& one : value.fields)
                for (tree::Value& inner : one.values) into(inner, from);
            tree::Field here = field;
            here.number      = std::min(field.number + from, 60000);
            value.insert(here);
        };
        // A look, a character and an effect know more numbers than an eye, and `sizes` has its own up to 16.
        for (tree::Record& record : file.records) into(record.value, record.kind == 2 || record.kind > 5 ? 200 : 0);
        need(eyes_of(file.bytes()) == eyes, "a field that is not known is skipped, in every value");
    }
    // Field 17 of an eye once said whether its power may turn it. Its number is nobody's now, whatever stands there.
    for (const uint8_t was : {0, 1, 7}) {
        File old(sound());
        for (tree::Value& eye : old.at(5).at(2).values) eye.insert({17, tree::U8, 1, {was}, {}});
        need(eyes_of(old.bytes()) == eyes, "an old file with field 17 has the same eyes");
    }
    // A field that is left out has its default.
    File file(sound());
    for (tree::Value& eye : file.at(5).at(2).values) {
        for (tree::Value& contour : eye.at(7).values) {
            if (contour.at(4).data[0] == 1) contour.drop(4);
            if (contour.at(5).data[0] == 0) contour.drop(5);
        }
        eye.drop(11), eye.drop(12);
        if (eye.at(4).data.empty()) eye.drop(4);
        if (eye.at(18).data[0] == 1) eye.drop(18);
        if (eye.at(16).data[0] == 0) eye.drop(16);
        for (const int list : {6, 7, 8})
            if (eye.at(list).values.empty()) eye.drop(list);
    }
    need(eyes_of(file.bytes()) == eyes, "what is left out has its default");
    // A look or a character that says nothing is that of the engine.
    file = File(sound());
    file.at(6).at(1).values[0].fields.clear(), file.at(7).at(1).values[0].fields.clear();
    const Tried empty(file.bytes());
    need(!empty.fault, "a look that says nothing is one: " + said(empty.fault));
    const Style style{};
    const Habits habits{};
    const auto in = [](const Values& table, const void* a, const void* b) {
        for (const Field& field : table.fields)
            if (field.begins &&
                std::memcmp(static_cast<const char*>(a) + field.place, static_cast<const char*>(b) + field.place,
                            size_of(field.type) * field.count) != 0)
                return false;
        return true;
    };
    need(in(ALook, &empty.pack.looks.looks[0], &style) &&
             in(ACharacter, &empty.pack.characters.characters[0], &habits) &&
             empty.pack.characters.characters[0].list(On::Tap, Does::Power).empty() && empty.pack.characters.characters[0].never.empty(),
         "a number that a look or a character leaves out is that of the engine");
    // Both records may be missing: then all eyes have what the engine has.
    const Tried without(eyes_last().bytes());
    need(!without.fault && without.pack.looks.looks.empty() && without.pack.characters.characters.empty(),
         "a pack need not have looks and characters: " + said(without.fault));
    file = File(sound());
    file.records.erase(file.records.begin());
    need(eyes_of(file.bytes()) == eyes, "a pack need not say who made it");
    // Without the words of the pack no eye has a kind, and the default of a kind is none.
    file = File(sound());
    file.records.erase(file.records.begin() + 2);
    for (tree::Value& eye : file.at(5).at(2).values) eye.drop(3), eye.drop(4);
    for (tree::Value& effect : file.at(8).at(2).values) effect.at(4).data.clear();
    const Tried plain(file.bytes());
    need(!plain.fault, "a pack need not have words: " + said(plain.fault));
    for (const Eye& eye : plain.pack.eyes.eyes) need(eye.design.kind == NoWord && eye.design.tags == 0, "an eye without words");
    // A place that is larger than the file, as a partition is.
    Bytes more = sound();
    more.resize(more.size() + 400, 0xFF);
    need(eyes_of(more) == eyes, "what lies behind the file is not of it");
}

void heads()
{
    const auto with = [](std::size_t at, uint32_t value, int bytes) {
        Bytes all = sound();
        tree::set(all, at, value, bytes);
        return all;
    };
    refused("no file", Bytes{}, Wrong::Length);
    refused("half a head", Bytes(sound().begin(), sound().begin() + 23), Wrong::Length);
    refused("another mark", with(3, 'Q', 1), Wrong::Mark);
    refused("a later major version", with(4, 3, 2), Wrong::Version);
    refused("an earlier major version", with(4, 0, 2), Wrong::Version);
    need(eyes_of(with(6, 7, 2)) == eyes_of(sound()), "a later minor version is read");
    refused("a length beyond the file", with(8, uint32_t(sound().size()) + 4, 4), Wrong::Length);
    refused("the greatest length", with(8, ~0u, 4), Wrong::Length);
    refused("a length that is no multiple of 4", with(8, uint32_t(sound().size()) - 1, 4), Wrong::Length);
    refused("another checksum", with(12, 1, 4), Wrong::Checksum);
    refused("another byte", with(100, 0xEE, 1), Wrong::Checksum);
    refused("words that this engine does not have", with(16, play::Vocabulary + 1, 4), Wrong::Vocabulary);
    refused("effects, and a head that asks for no words", with(16, 0, 4), Wrong::Vocabulary);
    refused("more records than there are", with(20, uint32_t(Records<Eye>.size()) + 1, 4), Wrong::Length);
    refused("fewer records than there are", with(20, 4, 4), Wrong::Missing, 5);
    // The points of the outlines are read where they lie.
    std::vector<uint32_t> words(sound().size() / 4 + 1);
    auto* const odd = reinterpret_cast<uint8_t*>(words.data()) + 2;
    std::copy(sound().begin(), sound().end(), odd);
    need(check({odd, sound().size()}).what == Wrong::Address, "a file at no multiple of 4 is refused");
}

// The first eye with one ink and with a light: its first shape once more, so many times around and with this ink.
tree::Value& with_light(File& f, uint8_t ink, uint8_t repeat)
{
    f.at(2).at(17).data[0] = f.at(2).at(18).data[0] = 1;
    tree::Value one;
    one.insert({1, tree::U8, 3, {255, 255, 255}, {}});
    f.eye(0).at(13).values.push_back(one);
    tree::Value& light  = f.eye(0).at(14).values.emplace_back(f.eye(0).at(7).values[0]);
    light.at(4).data[0] = repeat, light.at(6).data[0] = ink;
    return light;
}

void parts()
{
    const auto f32 = [](int eye, int field, float value, std::size_t which = 0) {
        return [=](File& file) { file.eye(eye).at(field).f32(value, which); };
    };
    constexpr float NaN = std::numeric_limits<float>::quiet_NaN(), Inf = std::numeric_limits<float>::infinity();
    refused("a pack without sizes", [](File& f) { f.records.erase(f.records.begin() + 1); }, Wrong::Missing, 2);
    refused("a pack without eyes", [](File& f) { f.records.erase(f.records.begin() + 4); }, Wrong::Missing, 5);
    refused("eyes without outlines", [](File& f) { f.records.erase(f.records.begin() + 3); }, Wrong::Outline, 5, "outline");
    refused("records in another order", [](File& f) { std::swap(f.records[0], f.records[1]); }, Wrong::Order, 1);
    refused("a record that is there twice", [](File& f) { f.records.insert(f.records.begin() + 5, f.records[4]); }, Wrong::Order, 5);
    refused("an empty list of eyes", [](File& f) { f.at(5).at(2).values.clear(); }, Wrong::Range, 5, "eyes");
    refused("no list of eyes", [](File& f) { f.at(5).drop(2); }, Wrong::Missing, 5, "eyes");
    refused("a first eye that is not there", [](File& f) { f.at(5).at(1).data[0] = 100; }, Wrong::Rule, 5);

    refused("more eyes than sizes says", [](File& f) { f.at(2).at(1).data[0] -= 1; }, Wrong::Sizes, 5, "eyes");
    refused("more outlines than sizes says", [](File& f) { f.at(2).at(2).data[0] -= 1; }, Wrong::Sizes, 4, "points");
    refused("more contours than sizes says", [](File& f) { f.at(2).at(3).data[0] = 1; }, Wrong::Sizes, 5, "contours");
    refused("more rings than sizes says", [](File& f) { f.at(2).at(4).data[0] = 0; }, Wrong::Sizes, 5, "rings");
    refused("more stops than sizes says", [](File& f) { f.at(2).at(5).data[0] = 0; }, Wrong::Sizes, 5, "stops");
    refused("more shapes than sizes says", [](File& f) { f.at(2).at(6).data[0] = 1; }, Wrong::Sizes, 5);
    refused(
        "more inks than sizes says", [](File& f) { f.eye(0).at(13).values.push_back(f.eye(0).at(7).values[0]); },
        Wrong::Sizes, 5, "inks");
    refused("more inks than an eye can have", [](File& f) { f.at(2).at(17).data[0] = 5; }, Wrong::Range, 2, "inks");
    refused(
        "a shape with an ink that its eye does not have", [](File& f) { f.eye(0).at(7).values[0].at(6).data[0] = 1; },
        Wrong::Rule, 5);
    refused(
        "a shape with an ink that no eye can have", [](File& f) { f.eye(0).at(7).values[0].at(6).data[0] = 5; },
        Wrong::Range, 5, "ink");
    {
        File whole(sound());
        with_light(whole, 1, 1);
        const Fault fault = Tried(whole.bytes()).fault;
        need(!fault, "an eye may have a light: " + said(fault));
    }
    refused("a light without an ink", [&](File& f) { with_light(f, 0, 1); }, Wrong::Rule, 5);
    refused("a light with an ink that its eye does not have", [&](File& f) { with_light(f, 2, 1); }, Wrong::Rule, 5);
    refused("a light that is the pupil", [&](File& f) { with_light(f, 1, 1).at(9).data[0] = 1; }, Wrong::Rule, 5);
    refused(
        "more shapes with the lights than an eye has room for", [&](File& f) { with_light(f, 1, 36); }, Wrong::Rule, 5);
    refused(
        "more lights than sizes says", [&](File& f) { with_light(f, 1, 1), f.at(2).at(18).data[0] = 0; }, Wrong::Sizes,
        5, "lights");
    refused(
        "more lights than an eye can have", [](File& f) { f.at(2).at(18).data[0] = 37; }, Wrong::Range, 2, "lights");
    refused("more eyes than the engine takes", [](File& f) { f.at(2).at(1).data = {0xFF, 0xFF}; }, Wrong::Range, 2, "eyes");
    refused("more shapes than the engine takes", [](File& f) { f.at(2).at(6).data[0] = 37; }, Wrong::Range, 2, "shapes");

    refused("an outline that is not there", [](File& f) { f.eye(0).at(7).values[0].at(1).data = {200, 0}; }, Wrong::Outline, 5, "outline");
    refused("half an outline", [](File& f) { f.at(4).at(1).data.resize(f.at(4).at(1).data.size() - 4); }, Wrong::Range, 4, "points");
    refused("an outline that reaches too far", [](File& f) { f.at(4).at(1).data[1] = 0x7F; }, Wrong::Rule, 5);
    refused("a radius that is no number", [&](File& f) { f.eye(0).at(7).values[0].at(2).f32(NaN); }, Wrong::Finite, 5, "radius");
    refused("a pupil without an end", f32(0, 9, Inf), Wrong::Finite, 5, "pupil");
    refused("a pupil below zero", f32(0, 9, -1.0f), Wrong::Range, 5, "pupil");
    refused("a core that is no number", f32(0, 10, NaN, 1), Wrong::Finite, 5, "core");
    refused("a core from the larger to the smaller", f32(0, 10, 200.0f), Wrong::Rule, 5);
    refused("a contour that is repeated no time", [](File& f) { f.eye(0).at(7).values[0].at(4).data[0] = 0; }, Wrong::Range, 5, "repeat");
    refused("a kind that the pack does not list", [](File& f) { f.eye(1).at(3).data[0] = 4; }, Wrong::Word, 5, "kind");
    refused("eyes with a kind, and no kinds", [](File& f) { f.records.erase(f.records.begin() + 2); }, Wrong::Word, 5, "kind");
    refused("a kind that is one again in one byte", [](File& f) { f.eye(1).at(3).data[1] = 1; }, Wrong::Range, 5, "kind");
    const auto tags = [](const char* text) {
        return [=](File& f) { f.eye(1).at(4).data = Bytes(text, text + std::strlen(text)); };
    };
    for (const char* text : {"glows", "bleed", "bleeds glows", "bleeds bleeds", " bleeds", "bleeds ", "bleeds  kamui", " ", "bleeds,kamui"})
        refused(std::string("the tags '") + text + "'", tags(text), Wrong::Word, 5, "tags");
    for (const char* text : {"", "kamui", "kamui bleeds"}) {
        File file(sound());
        tags(text)(file);
        const Tried tried(file.bytes());
        need(!tried.fault && tried.pack.eyes.eyes[1].design.tags == (text[0] == 0 ? 0 : std::strlen(text) > 5 ? 3 : 2),
             std::string("the tags '") + text + "' are read as bits");
    }
    for (const int list : {1, 2})
        for (const std::string text : {"a  b", " a", "a ", "a b a", "a B", "a,b", " "})
            refused("the words '" + text + "'", [&](File& f) { f.at(3).at(list).data = Bytes(text.begin(), text.end()); }, Wrong::Rule, 3);
    std::string many = "t0";
    for (int i = 1; i < 15; ++i) many += " t" + std::to_string(i);
    const auto more = [&](int list, std::string text) {
        File file(sound());
        file.at(3).at(list).data = Bytes(text.begin(), text.end());
        for (tree::Value& eye : file.at(5).at(2).values) eye.at(4).data.clear();
        for (tree::Value& effect : file.at(8).at(2).values) effect.at(4).data.clear();
        return file.bytes();
    };
    need(!Tried(more(2, many)).fault, "a pack may have fifteen tags");
    refused("sixteen tags", more(2, many + " t15"), Wrong::Rule, 3);
    for (int i = 15; i < 255; ++i) many += " t" + std::to_string(i);
    need(!Tried(more(1, many)).fault, "a pack may have 255 kinds");
    refused("256 kinds", more(1, many + " t255"), Wrong::Rule, 3);
    refused("more positions than twelve", [](File& f) { f.eye(1).at(16).data[0] = 13; }, Wrong::Range, 5, "upright");
    refused("rings that go inward", [](File& f) { std::swap(f.eye(1).at(8).values[0], f.eye(1).at(8).values[1]); }, Wrong::Rule, 5);
    refused("rings on each other", [](File& f) { f.eye(1).at(8).values[1] = f.eye(1).at(8).values[0]; }, Wrong::Rule, 5);
    refused("stops that go inward", [](File& f) { std::swap(f.eye(2).at(6).values[1], f.eye(2).at(6).values[2]); }, Wrong::Rule, 5);
    refused("stops that begin too late", [](File& f) { f.eye(2).at(6).values.erase(f.eye(2).at(6).values.begin()); }, Wrong::Rule, 5);
    refused("stops that end too soon", [](File& f) { f.eye(2).at(6).values.pop_back(); }, Wrong::Rule, 5);

    refused("an eye without a name", [](File& f) { f.eye(0).drop(2); }, Wrong::Missing, 5, "name");
    refused("an eye with an empty name", [](File& f) { f.eye(0).at(2).data.clear(); }, Wrong::Range, 5, "name");
    refused("a name that is too long", [](File& f) { f.eye(0).at(2).data.resize(101, 'a'); }, Wrong::Range, 5, "name");
    const std::vector<std::pair<const char*, Bytes>> texts = {
        {"a text with a zero in it", {'a', 0, 'b'}},     {"a letter that ends too soon", {'a', 0xE5, 0xAE}},
        {"a letter without its head", {0x80, 'a'}},      {"a letter that is longer than it need be", {0xC0, 0x80}},
        {"half of a pair", {0xED, 0xA0, 0x80}},          {"a letter beyond the last one", {0xF4, 0x90, 0x80, 0x80}},
        {"a head that goes on with a letter", {0xE5, 'a', 'b'}}, {"no head at all", {0xFF}}, {"another long one", {0xE0, 0x80, 0x80}}};
    for (const auto& [name, text] : texts)
        refused(name, [&](File& f) { f.eye(0).at(2).data = text; }, Wrong::Text, 5, "name");
    refused("an id with a letter that no file has", [](File& f) { f.eye(0).at(1).data[0] = 'I'; }, Wrong::Rule, 5);

    refused("a field of another type", [](File& f) { f.eye(0).at(9).type = tree::U32; }, Wrong::Type, 5, "pupil");
    refused("a field with fewer numbers", [](File& f) { f.eye(0).at(5) = {5, tree::U8, 8, Bytes(8), {}}; }, Wrong::Type, 5, "colours");
    refused("a new field of a type that is none", [](File& f) { f.eye(0).insert({30, 10, 0, {}, {}}); }, Wrong::Type, 5);
    refused("fields in another order", [](File& f) { std::swap(f.eye(0).fields[0], f.eye(0).fields[1]); }, Wrong::Missing, 5, "id");
    refused("a field that is there twice", [](File& f) { f.eye(0).insert(f.eye(0).at(7)); }, Wrong::Order, 5);
    refused("the number 0", [](File& f) { f.eye(0).fields[0].number = 0; }, Wrong::Order, 5);
}

// The lists of a character: its effects, what it never does, its gestures, and its own changes.
void lists()
{
    const auto text = [](int number, const std::string& said) {
        return tree::Field{number, tree::Text, 0, Bytes(said.begin(), said.end()), {}};
    };
    const auto small = [](int number, int value) {
        return tree::Field{number, tree::U16, 1, {uint8_t(value), uint8_t(value >> 8)}, {}};
    };
    // The first character with this list of effects, and with one word for what it never does.
    const auto with = [&](std::vector<tree::Value> effects) {
        return [=](File& f) {
            tree::Value& its    = f.at(7).at(1).values[0];
            f.at(2).at(10).data = {EventCount, 0}, f.at(2).at(11).data     = {1, 0};
            answer(its, On::Tap, Does::Power, effects), its.at(151).values = {{{text(1, "looks away")}}};
        };
    };
    const tree::Value glow{{text(1, "Glow"), small(2, 3)}}, last{{text(1, "Negative"), small(3, 5)}},
        every{{text(1, "every")}}, none{{text(1, "none")}};
    File file(sound());
    with({glow, last})(file);
    const Tried tried(file.bytes());
    need(!tried.fault, "a character with two lists is sound: " + said(tried.fault));
    const Character& its = tried.pack.characters.characters[0];
    const auto shown = its.list(On::Tap, Does::Power);
    need(shown.size() == 2 && shown[0].effect == "Glow" && shown[0].share == 3 &&
             shown[0].closes_of == 0 && shown[1].effect == "Negative" && shown[1].share == 1 &&
             shown[1].closes_of == 5 && its.never.size() == 1 && its.never[0].word == "looks away",
         "and has what they say, and what an effect leaves out is 1 and 0");
    // What the engine makes of it. An effect that it does not have is not shown, and without a list there is none.
    const auto shares = shares_in<SharesOf<2>>(shown, "Turn, Glow");
    need(shares.share[0] == 0 && shares.share[1] == 3 && !shares.every, "an effect has its place in the build");
    const auto nothing = shares_in<SharesOf<2>>({}, "Turn, Glow");
    need(!nothing.every && nothing.share[0] == 0 && nothing.share[1] == 0, "without a list a character has no effect");
    for (const tree::Value& alone : {every, none}) {
        with({alone})(file = File(sound()));
        need(!Tried(file.bytes()).fault, "every and none are lists");
        refused("one of them in front of an effect", with({alone, glow}), Wrong::Rule, 7);
        refused("one of them behind an effect", with({glow, last, alone}), Wrong::Rule, 7);
    }
    refused("an effect without a name", with({{{small(2, 3)}}}), Wrong::Missing, 7, "effect");
    refused("an effect with an empty name", with({{{text(1, "")}}}), Wrong::Range, 7, "effect");
    refused("an effect that never comes", with({{{text(1, "Glow"), small(2, 0)}}}), Wrong::Range, 7, "share");
    refused("an effect that comes too often", with({{{text(1, "Glow"), small(2, 101)}}}), Wrong::Range, 7, "share");
    refused("an effect that closes too seldom", with({{{text(1, "Glow"), small(3, 256)}}}), Wrong::Range, 7,
            "closes_of");
    refused("more effects than sizes says", with(std::vector<tree::Value>(EventCount + 1, glow)), Wrong::Sizes, 7,
            "effects");
    refused(
        "more words than sizes says", [&](File& f) { with({glow})(f), f.at(2).at(11).data[0] = 0; }, Wrong::Sizes, 7,
        "never");
    // Its gestures are such a list too, but nothing on it closes the power, and it is never every effect.
    const auto moving = [&](std::vector<tree::Value> gestures) {
        return [=](File& f) {
            with({glow})(f);
            answer(f.at(7).at(1).values[0], On::Rest, Does::Gesture, gestures);
        };
    };
    const tree::Value nod{{text(1, "NodOff"), small(2, 4)}}, light{{text(1, "Glow")}};
    moving({nod, light})(file = File(sound()));
    const Tried moves(file.bytes());
    need(!moves.fault, "a character with gestures is sound: " + said(moves.fault));
    const Character& mover = moves.pack.characters.characters[0];
    need(mover.gestures.size() == 2 && mover.gestures[0].effect == "NodOff" && mover.gestures[0].share == 4 &&
             mover.gestures[1].effect == "Glow" && mover.gestures[1].share == 1 && mover.effects.size() == 1,
         "and has them beside its effects");
    moving({none})(file = File(sound()));
    need(!Tried(file.bytes()).fault, "none is a list of gestures");
    refused("every effect as a gesture", moving({every}), Wrong::Rule, 7);
    refused("every behind a gesture", moving({nod, every}), Wrong::Rule, 7);
    refused("none in front of a gesture", moving({none, nod}), Wrong::Rule, 7);
    refused("none behind a gesture", moving({nod, none}), Wrong::Rule, 7);
    refused("a gesture that never comes", moving({{{text(1, "Glow"), small(2, 0)}}}), Wrong::Range, 7, "share");
    refused("more gestures than sizes says", moving(std::vector<tree::Value>(EventCount + 1, nod)), Wrong::Sizes, 7,
            "effects");
    refused("a gesture that closes the power", moving({last}), Wrong::Rule, 7);
    // And the changes that it names for itself.
    const auto turning = [&](std::vector<tree::Value> changes) {
        return [=](File& f) {
            with({glow})(f);
            f.at(7).at(1).values[0].at(153).values = changes;
        };
    };
    const tree::Value kindle{{text(1, "Kindle")}}, bloom{{text(1, "Bloom")}};
    turning({kindle, bloom})(file = File(sound()));
    const Tried turns(file.bytes());
    need(!turns.fault, "a character with changes of its own is sound: " + said(turns.fault));
    const Character& turner = turns.pack.characters.characters[0];
    need(turner.changes.size() == 2 && turner.changes[0].change == "Kindle" && turner.changes[1].change == "Bloom",
         "and has them in their order");
    // What the engine makes of it: a change that it does not have is passed over, and without a list there is none.
    using Two = PlacesOf<2>;
    need(places_in<Two>(turner.changes, "Tomoe, Bloom").at == std::array<int8_t, 2>{1, Two::None} &&
             places_in<Two>(turner.changes, "Bloom, Kindle").at == std::array<int8_t, 2>{1, 0} &&
             places_in<Two>({}, "Bloom, Kindle").at[0] == Two::None,
         "a change has its place in the build");
    // A file may name one more than once. It is asked once, and there is room for the others.
    turning({bloom, bloom, bloom, kindle})(file = File(sound()));
    const Tried often(file.bytes());
    need(!often.fault, "a change that is named more than once is no fault: " + said(often.fault));
    need(places_in<Two>(often.pack.characters.characters[0].changes, "Bloom, Kindle").at == std::array<int8_t, 2>{0, 1},
         "and the others keep their places");
    turning({none})(file = File(sound()));
    need(!Tried(file.bytes()).fault, "none is a list of changes");
    refused("none in front of a change", turning({none, kindle}), Wrong::Rule, 7);
    refused("none behind a change", turning({kindle, none}), Wrong::Rule, 7);
    refused("a change without a name", turning({{{small(2, 3)}}}), Wrong::Missing, 7, "change");
    refused("a change with an empty name", turning({{{text(1, "")}}}), Wrong::Range, 7, "change");
    refused("more changes than sizes says", turning(std::vector<tree::Value>(EventCount + 1, kindle)), Wrong::Sizes, 7,
            "changes");
    refused("a sizes with too many of them", [](File& f) { f.at(2).at(10).data[0] = 33; }, Wrong::Range, 2, "listed");
}

// The table of a character that says what it does at each event.
void events()
{
    const auto of     = [](File& f) -> tree::Value& { return f.at(7).at(1).values[0]; };
    const auto listed = [](const std::string& name) {
        return tree::Value{{{1, tree::Text, 0, Bytes(name.begin(), name.end()), {}}}};
    };
    const auto read = [](File& f) { return Tried(f.bytes()); };
    File file(sound());
    answer(of(file), On::ShakeLight, Does::Shut), answer(of(file), On::AfterFinger, Does::Blink);
    answer(of(file), On::Tap, Does::Look);
    const Tried some = read(file);
    need(!some.fault, "a character with other answers is sound: " + said(some.fault));
    const Character& its = some.pack.characters.characters[0];
    need(its.habits[On::ShakeLight] == Does::Shut && its.habits[On::AfterFinger] == Does::Blink &&
             its.habits[On::Tap] == Does::Look && its.list(On::Tap, Does::Power).empty() && its.events.size() == std::size_t(EventCount),
         "and has them, and no power");
    // An event that is left out is answered as by nobody.
    file = File(sound());
    of(file).at(154).values.erase(of(file).at(154).values.begin() + int(On::ShakeLight));
    const Tried less = read(file);
    need(!less.fault && less.pack.characters.characters[0].habits[On::ShakeLight] == Nobody[On::ShakeLight].does,
         "an event without a row: " + said(less.fault));

    refused("an event twice", [&](File& f) { row(of(f), On::Finger).at(1).data = {uint8_t(On::Tap)}; }, Wrong::Rule, 7);
    refused(
        "events that do not go up", [&](File& f) { std::swap(of(f).at(154).values[2], of(f).at(154).values[3]); },
        Wrong::Rule, 7);
    refused(
        "an event that is none", [&](File& f) { row(of(f), On::AfterShakeHard).at(1).data = {EventCount}; },
        Wrong::Range, 7, "on");
    refused(
        "an answer that is none", [&](File& f) { row(of(f), On::Tap).at(2).data = {uint8_t(std::size(EveryAnswer))}; },
        Wrong::Range, 7, "does");
    // Every answer at every event: what the engine does not know is refused.
    for (int on = 0; on < EventCount; ++on)
        for (const Possible& one : EveryAnswer) {
            file = File(sound());
            answer(of(file), On(on), one.does, {listed("Glow")});
            of(file).at(121).data[0] = 1;  // A sign for one that is knocked out.
            const bool shows         = one.takes == Takes::Effects;
            const Tried tried        = read(file);
            const std::string which  = std::string(AnswerNames[int(one.does)]) + " at " + std::string(EventNames[on]);
            need(!tried.fault == (possible(On(on), one.does) && shows), which + ", with a list: " + said(tried.fault));
            row(of(file), On(on)).at(3).values.clear();
            const Tried without = read(file);
            need(!without.fault == possible(On(on), one.does), which + ": " + said(without.fault));
        }
}

// A file of version 1 says the same in nine other fields.
void version_one()
{
    const auto whole = [](int number, uint32_t value) {
        return tree::Field{number, tree::U32, 1, {uint8_t(value), 0, 0, 0}, {}};
    };
    const auto old = [&](const std::vector<tree::Field>& fields) {
        File file(sound());
        for (tree::Value& one : file.at(7).at(1).values) one.drop(154);
        for (const tree::Field& field : fields) file.at(7).at(1).values[0].insert(field);
        Bytes bytes = file.bytes();
        tree::set(bytes, 4, 1, 2);
        return bytes;
    };
    const auto habits = [&](const std::vector<tree::Field>& fields) {
        const Tried tried(old(fields));
        need(!tried.fault, "a file of version 1 is read: " + said(tried.fault));
        return tried.pack.characters.characters[0].habits;
    };
    need(habits({}).does == Nobody.does(), "a character that says nothing of it does what nobody does");
    using enum Does;
    // Each number that these fields could have, in its order.
    const std::tuple<int, On, std::vector<Does>> all[] = {
        {110, On::ShakeLight, {Disturbed, Fight, Unmoved, Rocked, Shut, AsLight, Dizzy, KnockedOut, Gesture}},
        {111, On::ShakeHard, {Disturbed, Fight, Unmoved, Rocked, Shut, AsLight, Dizzy, KnockedOut, Gesture}},
        {112, On::AfterShakeLight, {Blink, Glare, SlowBlink, Gaze, Sleep, AsLight, Gesture, Power}},
        {124, On::AfterShakeHard, {Blink, Glare, SlowBlink, Gaze, Sleep, AsLight, Gesture, Power}},
        {161, On::Finger, {Look, Push, Nothing}},
        {166, On::AfterFinger, {Nothing, Blink}},
        {167, On::AfterFinger, {Nothing, Power}}};
    for (const auto& [number, on, answers] : all) {
        for (uint32_t i = 0; i < answers.size(); ++i) {
            const std::string which = "the field " + std::to_string(number) + " with " + std::to_string(i);
            if (!possible(on, answers[i]))
                refused(which, old({whole(number, i)}), Wrong::Rule, 7);
            else
                need(habits({whole(number, i)})[on] == answers[i],
                     which + " is " + std::string(AnswerNames[int(answers[i])]));
        }
        refused("a number too much", old({whole(number, uint32_t(answers.size()))}), Wrong::Range, 7,
                std::find_if(BeforeFields.begin(), BeforeFields.end(), [&](const Field& one) {
                    return one.number == number;
                })->name);
    }
    // Its lists, and what the writer makes of all that: version 2, and the same character.
    const auto list = [](int number, const std::vector<std::string>& names) {
        tree::Field field{number, tree::List, 0, {}, {}};
        for (const std::string& name : names)
            field.values.push_back({{{1, tree::Text, 0, Bytes(name.begin(), name.end()), {}}}});
        return field;
    };
    const Bytes bytes = old({whole(112, 7), whole(124, 6), list(150, {"Glow", "Negative"}), list(152, {"Turn"})});
    const Tried first(bytes);
    need(!first.fault, "with both lists: " + said(first.fault));
    const Bytes made = write(first.pack);
    need(made[4] == 2, "the writer writes version 2");
    need(File(made).at(7).at(1).values[0].at(154).values.size() == std::size_t(EventCount), "with the table");
    for (const Tried& one : {Tried(bytes), Tried(made)}) {
        need(!one.fault, "the same character: " + said(one.fault));
        const Character& its = one.pack.characters.characters[0];
        need(its.habits[On::Tap] == Power && its.habits[On::AfterShakeLight] == Power &&
                 its.habits[On::AfterShakeHard] == Gesture && its.list(On::Tap, Power).size() == 2 &&
                 its.list(On::Tap, Power)[1].effect == "Negative" && its.list(On::AfterShakeLight, Power).size() == 1 &&
                 its.list(On::AfterShakeHard, Gesture).size() == 1 &&
                 its.list(On::AfterShakeHard, Gesture)[0].effect == "Turn",
             "its answers and its lists");
    }
    auto after = File(made).at(7).at(1).values[0].at(154).values[std::size_t(On::AfterShakeLight)].at(3).values;
    need(after.size() == 1 && after[0].at(1).data == Bytes({'G', 'l', 'o', 'w'}), "after shaking comes the first one");
}

// The records of the looks and of the characters.
void looks_and_characters()
{
    constexpr float NaN = std::numeric_limits<float>::quiet_NaN();
    const auto two = [](File& f) {
        for (const int kind : {6, 7}) {
            auto& all = f.at(kind).at(1).values;
            all.push_back(all[0]);
            f.at(2).at(kind + 1).data[0] = 2;
        }
    };
    const auto look = [](int field, float value, std::size_t which = 0) {
        return [=](File& f) { f.at(6).at(1).values[0].at(field).f32(value, which); };
    };
    const auto character = [](int field, float value) {
        return [=](File& f) { f.at(7).at(1).values[0].at(field).f32(value); };
    };
    File file(sound());
    two(file);
    file.at(6).at(1).values[1].at(11).f32(0.25f), file.at(7).at(1).values[1].at(21).f32(0.5f);
    file.eye(1).at(11).data[0] = 1, file.eye(2).at(12).data[0] = 1;
    const Tried tried(file.bytes());
    need(!tried.fault, "a pack with two looks and two characters is sound: " + said(tried.fault));
    need(tried.pack.looks.looks[1].upper_rest == 0.25f && tried.pack.characters.characters[1].habits.lid_shut == 0.5f &&
             tried.pack.eyes.eyes[1].look == 1 && tried.pack.eyes.eyes[2].character == 1 &&
             tried.pack.eyes.eyes[0].look == 0,
         "and each eye has its own");

    // The table that an engine draws from says the same, for its own eyes only.
    std::unique_ptr<std::byte[]> room;
    const auto place = [&](std::size_t size) {
        room = std::make_unique<std::byte[]>(size);
        return room.get();
    };
    const auto filled = [&](const Tried& from) {
        Table table;
        need(!table.fill(from.bytes, place), "a table is filled");
        return table;
    };
    const Table table = filled(tried);
    const auto eyes   = table.eyes();
    need(table.looks().size() == 2 && table.characters().size() == 2, "a table has all looks and characters");
    for (std::size_t i = 0; i < eyes.size(); ++i)
        need(table.look(eyes[i]) == &table.looks()[i == 1] && table.character(eyes[i]) == &table.characters()[i == 2],
             "and knows what each eye wears");
    need(table.look(eyes[1])->upper_rest == 0.25f && table.character(eyes[2])->habits.lid_shut == 0.5f,
         "with its numbers");
    need(table.iris() == table.looks()[0].iris_size && table.about().title == "t" && table.about().licence == "l" &&
             table.about().tool == "tests", "a table says what the file is, and how large its iris is");
    const EyeDesign copy = eyes[0];
    need(!table.look(copy) && !table.look(eyes.data()[eyes.size()]) && !table.look(eyes.data()[-1]) && !table.character(copy),
         "an eye that is not of the table wears nothing of it");
    const Table bare = filled(Tried(eyes_last().bytes()));
    need(bare.looks().empty() && bare.iris() == 0.0f && !bare.look(bare.eyes()[1]) && !bare.character(bare.eyes()[1]),
         "without looks and characters no eye has one");

    refused("a look that the pack does not have", [](File& f) { f.eye(1).at(11).data[0] = 1; }, Wrong::Place, 5, "look");
    refused("a character that the pack does not have", [](File& f) { f.eye(1).at(12).data[0] = 1; }, Wrong::Place, 5, "character");
    refused("a third look of two", [&](File& f) { two(f), f.eye(1).at(11).data[0] = 2; }, Wrong::Place, 5, "look");
    refused("a look, and no looks", [] { File f = eyes_last(); f.eye(1).at(11).data[0] = 1; return f.bytes(); }(), Wrong::Place, 5, "look");
    refused("a look more than an engine takes", [](File& f) { f.eye(1).at(11).data[0] = 17; }, Wrong::Range, 5, "look");
    refused("more looks than sizes says", [&](File& f) { two(f), f.at(2).at(7).data[0] = 1; }, Wrong::Sizes, 6, "looks");
    refused("fewer looks than sizes says", [](File& f) { f.at(2).at(7).data[0] = 2; }, Wrong::Sizes, 6);
    refused("no looks, and sizes says one", [](File& f) { f.records.erase(f.records.begin() + 5); }, Wrong::Sizes, 6);
    refused("more characters than sizes says", [&](File& f) { two(f), f.at(2).at(8).data[0] = 1; }, Wrong::Sizes, 7, "characters");
    refused("fewer characters than sizes says", [](File& f) { f.at(2).at(8).data[0] = 2; }, Wrong::Sizes, 7);
    refused(
        "no characters, and sizes says one", [](File& f) { f.records.erase(f.records.begin() + 6); }, Wrong::Sizes, 7);
    refused("an empty list of looks", [](File& f) { f.at(6).at(1).values.clear(); }, Wrong::Range, 6, "looks");
    refused("no list of characters", [](File& f) { f.at(7).drop(1); }, Wrong::Missing, 7, "characters");
    refused("eighteen looks", [](File& f) { f.at(2).at(7).data[0] = 18; }, Wrong::Range, 2, "looks");

    refused("an iris that is larger than sizes says", [&](File& f) { look(10, 0.6f)(f); }, Wrong::Sizes, 6, "iris_size");
    refused("an iris that no engine draws", [&](File& f) { look(10, 0.77f)(f), f.at(2).at(9).f32(0.76f); }, Wrong::Range, 6, "iris_size");
    refused("a sizes with such an iris", [](File& f) { f.at(2).at(9).f32(0.77f); }, Wrong::Range, 2, "iris");
    file = File(sound());
    look(10, 0.76f)(file), file.at(2).at(9).f32(0.76f);
    need(!Tried(file.bytes()).fault, "an iris may be 0.76 of the screen");
    // The first look with an iris, sizes as it says, and a second look with another one.
    const auto irises = [&](float first, float second, bool whole = true) {
        return [=](File& f) {
            two(f);
            auto& looks = f.at(6).at(1).values;
            looks[0].at(10).f32(first), f.at(2).at(9).f32(first), looks[1].at(10).f32(second);
            looks[1].at(30).data[0] = whole;
        };
    };
    const auto sound_with = [&](float first, float second, bool whole = true) {
        File f(sound());
        irises(first, second, whole)(f);
        return !Tried(f.bytes()).fault;
    };
    need(sound_with(0.27f, 0.27f), "the iris of the pack may be 0.27 of the screen");
    need(sound_with(0.6f, 0.36f), "that of a single eye may be 0.6 of it");
    need(sound_with(0.42f, 0.42f, false), "and without the whole eye as large as that of the pack");
    refused("a pack with too small an iris", irises(0.26f, 0.26f), Wrong::Rule, 6);
    refused("an eye with less than 0.6 of the iris", irises(0.6f, 0.359f), Wrong::Rule, 6);
    refused("a smaller iris without the whole eye", irises(0.6f, 0.5f, false), Wrong::Rule, 6);
    refused("an eye with a larger iris than that of the pack", irises(0.4f, 0.5f), Wrong::Sizes, 6, "iris_size");
    refused("such an eye, and sizes knows it", [&](File& f) { irises(0.4f, 0.5f)(f), f.at(2).at(9).f32(0.5f); }, Wrong::Rule, 6);
    refused("a sizes with a larger iris than there is", [](File& f) { f.at(2).at(9).f32(0.7f); }, Wrong::Rule, 6);
    lists();
    events();
    version_one();
    // The halo of a look ends before the tables of its colours do, which are made for the iris of the first look.
    const auto halos = [&](float iris, float reach) {
        return [=](File& f) { irises(iris, iris)(f), f.at(6).at(1).values[1].at(82).f32(reach); };
    };
    const auto fits = [](const std::function<void(File&)>& change) {
        File f(sound());
        change(f);
        return !Tried(f.bytes()).fault;
    };
    need(fits(halos(0.76f, 0.85f)) && fits(halos(0.5f, 1.8f)), "a halo may reach as far as the tables of the iris");
    refused("a halo that goes on beyond them", halos(0.76f, 0.86f), Wrong::Rule, 6);
    refused("the same with a smaller iris", halos(0.5f, 1.82f), Wrong::Rule, 6);
    refused("a halo without a way", halos(0.5f, 0.0f), Wrong::Range, 6, "halo_reach");
    // Streaks of blood, each 0.3 wide: so many, from one place to another.
    const auto blood = [&](int streaks, float left, float right) {
        return [=](File& f) {
            look(86, left)(f), look(87, 0.3f)(f), look(88, right)(f), look(89, 0.3f)(f);
            f.at(6).at(1).values[0].at(85).data[0] = uint8_t(streaks);
        };
    };
    need(fits(blood(2, -0.3f, 0.3f)) && fits(blood(4, -0.9f, 0.9f)) && fits(blood(1, 0.5f, -0.5f)),
         "there are 0.3 radii between two streaks of blood, and a single one stands where it likes");
    refused("two streaks that are too near", blood(2, -0.28f, 0.3f), Wrong::Rule, 6);
    refused("four streaks where three have room", blood(4, -0.8f, 0.8f), Wrong::Rule, 6);
    refused("a left streak at the right", blood(2, 1.0f, -1.0f), Wrong::Rule, 6);
    refused("five streaks", blood(5, -3.0f, 3.0f), Wrong::Range, 6, "blood_streaks");
    refused("no streak", blood(0, -3.0f, 3.0f), Wrong::Range, 6, "blood_streaks");
    // An opening that ends round, and a line with a tip beyond a corner that is not there.
    const auto round = [&](float round, int tip, float far) {
        return [=](File& f) { look(90, round)(f), look(tip, far)(f); };
    };
    need(fits(round(1.0f, 47, 0.0f)) && fits(round(0.0f, 47, 0.5f)), "an opening ends round, or its line has tips");
    refused("a round opening with a tip at the left", round(1.0f, 47, 0.1f), Wrong::Rule, 6);
    refused("one with a tip at the right", round(0.1f, 48, 0.1f), Wrong::Rule, 6);
    refused("one with a tip that drops", round(0.1f, 49, -0.1f), Wrong::Rule, 6);
    refused("an opening that is rounder than round", round(1.1f, 47, 0.0f), Wrong::Range, 6, "round");
    refused("a breath that takes no time", look(75, 0.0f), Wrong::Range, 6, "breath_time");
    refused("a glow that never comes", character(181, 0.0f), Wrong::Range, 7, "glow_in");
    refused("a corner that is no number", look(1, NaN, 1), Wrong::Finite, 6, "inner");
    refused("a corner that is far away", look(2, 4.5f), Wrong::Range, 6, "outer");
    refused("an arc that nothing pulls", look(9, 0.0f, 2), Wrong::Rule, 6);
    refused("an arc that is pulled too hard", look(3, 9.0f, 2), Wrong::Rule, 6);
    // The two of a smile, the worried one and the angry one: the drawing divides by this number of each.
    for (const int arc : {55, 56, 57, 58})
        for (const float pull : {0.0f, 0.04f, 9.0f})
            refused("such an arc of a face", look(arc, pull, 2), Wrong::Rule, 6);
    refused("a lid beyond its way", look(11, 1.0f), Wrong::Range, 6, "upper_rest");
    refused("a flag that is two", [](File& f) { f.at(6).at(1).values[0].at(30).data[0] = 2; }, Wrong::Range, 6, "whole_eye");
    refused("a colour with one number", [](File& f) { f.at(6).at(1).values[0].at(29) = {29, tree::U8, 1, {9}, {}}; }, Wrong::Type, 6, "white");
    refused("a time that is no number", character(21, NaN), Wrong::Finite, 7, "lid_shut");
    refused("a time below zero", character(22, -1.0f), Wrong::Range, 7, "lid_held");
    refused("more than ninety of a hundred", [](File& f) { f.at(7).at(1).values[0].at(17).data[0] = 91; }, Wrong::Range, 7, "glance_of");
    refused("a count of four bytes", [](File& f) { f.at(7).at(1).values[0].at(17).data[3] = 1; }, Wrong::Range, 7, "glance_of");
    refused("a power without a pace", character(3, 0.0f), Wrong::Range, 7, "power_1_pace");
}

// The numbers of a character are each in its range, and do not go together: engine/kinds/habit_limits.h.
void characters_that_break_a_rule()
{
    struct Number {
        const char* name;
        float to;
    };
    const auto put = [](tree::Value& character, const std::vector<Number>& numbers) {
        for (const Number& one : numbers) {
            const auto field = std::find_if(HabitFields.begin(), HabitFields.end(), [&](const HabitField& known) {
                return std::string_view(known.name) == one.name;
            });
            need(field != HabitFields.end() && one.to >= field->least && one.to <= field->greatest,
                 std::string("a character may have such a number: ") + one.name);
            tree::Field& there = character.at(field->number);
            if (there.type == tree::F32) {
                there.f32(one.to);
            } else {
                for (std::size_t byte = 0; byte < there.data.size(); ++byte)
                    there.data[byte] = uint8_t(uint32_t(one.to) >> 8 * byte);
            }
        }
    };
    const std::pair<const char*, std::vector<Number>> rules[] = {
        // Without the rule this eye never comes to its next picture: Life::update() lays out steps of no time for ever.
        {"HoldFrom and HoldTo are",
         {{"hold_from", 0},
          {"hold_to", 0},
          {"blink_of", 0},
          {"brief_of", 0},
          {"long_of", 0},
          {"glance_of", 0},
          {"stare_of", 0}}},
        {"HoldFrom and HoldTo are", {{"hold_from", 0.09f}}},
        {"HoldFrom and HoldTo are", {{"hold_to", 0.09f}}},
        {"AwayMost is more", {{"away_of", 10}, {"away_most", 10}}},
        {"GlanceOf, AwayOf or AwayMost", {{"glance_of", 80}, {"away_of", 0}, {"away_most", 11}}},
        {"QuickOf, SlowOf", {{"quick_of", 60}, {"slow_of", 41}}},
        {"BriefOf and LongOf", {{"brief_of", 60}, {"long_of", 41}}},
        {"OpenOf and StillOf", {{"open_of", 60}, {"still_of", 41}}},
        {"the shortest blink", {{"lid_held", 0}}},
        {"FightUntil is less", {{"fight_from", 0.5f}, {"fight_until", 0.5f}}},
        {"TapWaitFrom is", {{"tap_wait_from", 0.5f}, {"tap_wait_to", 0.4f}}},
        {"an eye that lets you wait", {{"tap_wait_from", 0.1f}, {"tap_wait_to", 0.4f}, {"finger_tight", 0}}},
        {"BlinkEvery is more", {{"blink_every", 1}, {"blink_spread", 0.5f}}},
        {"BlinkBefore and AsideBefore", {{"blink_before", 3}, {"aside_before", 2}}},
        {"AfterFrom is", {{"after_from", 2}, {"after_to", 1}}},
        {"lids that slant below 0", {{"rest_slant", -0.5f}, {"worry_most", 0}}},
        {"lids that slant above 0", {{"rest_slant", 0.5f}, {"anger_most", 0}}},
        {"RestSmile is a part", {{"rest_smile", 0.5f}, {"smile_most", 0}}},
    };
    refused(
        "an eye that is knocked out, without a sign",
        [&](File& f) {
            tree::Value& character = f.at(7).at(1).values[0];
            answer(character, On::ShakeHard, Does::KnockedOut), put(character, {{"knock_out", 0}});
        },
        Wrong::Rule, 7);
    for (const auto& [why, numbers] : rules) {
        File file(sound());
        put(file.at(7).at(1).values[0], numbers);
        refused(why, file.bytes(), Wrong::Rule, 7);
        const Fault fault = Tried(file.bytes()).fault;
        need(fault.rule && std::string_view(fault.rule).starts_with(why) && fault.one == 0,
             std::string(why) + ": it says which character and why, and not: " + said(fault));
    }
    File file(sound());
    put(file.at(7).at(1).values[0], {{"hold_from", LeastHold}, {"hold_to", LeastHold}});
    need(!Tried(file.bytes()).fault, "an eye may rest for a tenth of a second");
}

// Shapes with so many edges that the drawing would have no room for them, and leave all of them out.
void too_many_edges()
{
    // Up and down, 200 to each side of the middle: 6 times around, and 36 times.
    const auto jagged = [](File& f, int high, uint8_t repeat, std::size_t contours) {
        Bytes& points = f.at(4).at(1).data;
        for (int k = 0; k < PointsEach; ++k) {
            const int16_t x = int16_t(4 * (k - 32)), y = int16_t((k % 2 ? 64 : -64) * high);
            std::memcpy(&points[std::size_t(4 * k)], &x, 2), std::memcpy(&points[std::size_t(4 * k + 2)], &y, 2);
        }
        tree::Value& eye = f.eye(0);
        eye.at(7).values.resize(1);
        tree::Value& contour = eye.at(7).values[0];
        contour.at(1).data = {0, 0}, contour.at(2).f32(0.0f), contour.at(4).data[0] = repeat;
        const tree::Value one = contour;
        eye.at(7).values.assign(contours, one);
        f.at(2).at(3).data = {36, 0}, f.at(2).at(6).data = {36, 0};
    };
    const auto fault = [&](int high, uint8_t repeat, std::size_t contours = 1) {
        File f(sound());
        jagged(f, high, repeat, contours);
        return Tried(f.bytes()).fault;
    };
    // Two shapes that an eye may have, and one of them is a light: with it there are three.
    const auto lit = [&](std::size_t contours) {
        File f(sound());
        jagged(f, 200, 1, contours);
        with_light(f, 1, 1);
        return Tried(f.bytes()).fault;
    };
    need(!fault(200, 1) && !fault(200, 1, 2) && !fault(5, 36), "an eye may have a jagged shape, and 36 small ones");
    need(!lit(1), "and a jagged light");
    for (const Fault& wrong : {fault(200, 6), fault(60, 36), fault(200, 1, 3), lit(2)})
        need(wrong.what == Wrong::Rule && wrong.record == 5 && wrong.one == 0 && wrong.rule &&
                 std::string_view(wrong.rule).find("more edges") != std::string_view::npos,
             "an eye with too many edges is refused, and it says why: " + said(wrong));
}

// The record of the effects. The pack has Turn, which goes with RingPush, Afterimage, RingPush, Glow, Negative and
// Blood.
void effects_of_the_power()
{
    const auto number = [](const char* name) {
        File whole(sound());
        for (std::size_t i = 0; i < 6; ++i) {
            const auto& text = whole.at(8).at(2).values[i].at(1).data;
            if (std::string(text.begin(), text.end()) == name) return i;
        }
        std::printf("the test finds no effect %s\n", name);
        std::exit(1);
    };
    const std::size_t turn = number("Turn"), push = number("RingPush"), glow = number("Glow"),
                      negative = number("Negative"), afterimage = number("Afterimage");
    const auto of    = [](File& f, std::size_t which) -> tree::Value& { return f.at(8).at(2).values[which]; };
    const auto track = [&](File& f) -> tree::Value& { return of(f, glow).at(7).values[0]; };
    const auto key   = [&](File& f, std::size_t which) -> tree::Value& { return track(f).at(1).values[which]; };
    const auto out   = [&](File& f) -> tree::Value& { return track(f).at(2).values[0]; };
    const auto text  = [](const std::string& said) { return Bytes(said.begin(), said.end()); };

    const Tried whole(sound());
    need(whole.pack.effects.given && whole.pack.effects.effects.size() == 6, "the pack has its effects");
    const EffectSaid& its = whole.pack.effects.effects[turn];
    need(std::string_view(its.name) == "Turn" && std::string_view(its.joins) == "RingPush",
         "they are called as the lists call them");
    need(whole.pack.sizes.effects == 6 && whole.pack.sizes.tracks > 0 && whole.pack.sizes.keys > 1 &&
             whole.pack.sizes.outs > 0,
         "sizes counts them");

    // What is left out is what a description leaves out, and a file without the record says nothing of either.
    File file(sound());
    file.at(8).drop(2);
    const Tried none(file.bytes());
    need(!none.fault && none.pack.effects.given && none.pack.effects.effects.empty(),
         "a pack may have no effect: " + said(none.fault));
    file = File(sound());
    file.records.erase(file.records.end() - 2);
    const Tried before(file.bytes());
    need(!before.fault && !before.pack.effects.given, "a pack need not have the record: " + said(before.fault));
    File old(write(before.pack));
    need(old.records.size() == 8 && old.head[16] == 0, "and is written without it, and asks for no words");
    file = File(sound());
    of(file, turn).at(6).data.clear();
    need(!Tried(file.bytes()).fault, "an effect may go with none");
    file                      = File(sound());
    of(file, glow).at(4).data = text("kamui bleeds");
    const Tried tagged(file.bytes());
    need(!tagged.fault && tagged.pack.effects.effects[glow].tags == 3,
         "the tags of an effect are bits: " + said(tagged.fault));

    // What a single number says.
    refused("an effect without a name", [&](File& f) { of(f, glow).drop(1); }, Wrong::Missing, 8, "name");
    refused("an effect with an empty name", [&](File& f) { of(f, glow).at(1).data.clear(); }, Wrong::Range, 8, "name");
    refused("a name of 41 letters", [&](File& f) { of(f, glow).at(1).data = Bytes(41, 'a'); }, Wrong::Range, 8, "name");
    refused(
        "a tag that the pack does not list", [&](File& f) { of(f, glow).at(4).data = text("sings"); }, Wrong::Word, 8,
        "tags");
    refused(
        "a motion that no engine has", [&](File& f) { of(f, negative).at(8).data[0] = 3; }, Wrong::Range, 8, "motion");
    refused(
        "a channel that no pose has", [&](File& f) { out(f).at(1).data[0] = uint8_t(play::Channels.size()); },
        Wrong::Range, 8, "channel");
    refused("a mix that is none", [&](File& f) { out(f).at(2).data[0] = 3; }, Wrong::Range, 8, "mix");
    refused("a curve that is none", [&](File& f) { key(f, 0).at(14).data[0] = 2; }, Wrong::Range, 8, "curve");
    refused(
        "a name of the character that is none", [&](File& f) { key(f, 0).at(8).data[0] = 4; }, Wrong::Range, 8, "less");
    refused("a cut that is none", [&](File& f) { track(f).at(8).data[0] = 2; }, Wrong::Range, 8, "cut");
    refused(
        "a time that is counted in nothing", [&](File& f) { track(f).at(13).data[0] = 3; }, Wrong::Range, 8,
        "after_per");
    refused(
        "a pace that is no number", [&](File& f) { key(f, 0).at(9).f32(std::numeric_limits<float>::quiet_NaN()); },
        Wrong::Finite, 8, "pace");
    refused("a pace of 201", [&](File& f) { key(f, 0).at(9).f32(201.0f); }, Wrong::Range, 8, "pace");
    refused("a key after 31 seconds", [&](File& f) { key(f, 1).at(1).f32(31.0f); }, Wrong::Range, 8, "at");
    refused(
        "a target without an end", [&](File& f) { key(f, 0).at(4).f32(std::numeric_limits<float>::infinity()); },
        Wrong::Finite, 8, "to");
    refused("nine beats", [&](File& f) { track(f).at(4).data = {1, 9}; }, Wrong::Range, 8, "beats");
    refused("a track without a key", [&](File& f) { track(f).at(1).values.clear(); }, Wrong::Range, 8, "keys");
    refused("a track that says none", [&](File& f) { track(f).drop(1); }, Wrong::Missing, 8, "keys");
    refused("a track without an out", [&](File& f) { track(f).drop(2); }, Wrong::Missing, 8, "outs");

    // How many there may be.
    refused("more effects than sizes says", [](File& f) { f.at(2).at(12).data[0] = 5; }, Wrong::Sizes, 8, "effects");
    refused("more tracks than sizes says", [](File& f) { f.at(2).at(13).data[0] = 0; }, Wrong::Sizes, 8, "tracks");
    refused("more keys than sizes says", [](File& f) { f.at(2).at(14).data[0] = 1; }, Wrong::Sizes, 8, "keys");
    refused("more outs than sizes says", [](File& f) { f.at(2).at(15).data[0] = 0; }, Wrong::Sizes, 8, "outs");
    refused("33 effects", [](File& f) { f.at(2).at(12).data[0] = 33; }, Wrong::Range, 2, "effects");
    refused("five tracks", [](File& f) { f.at(2).at(13).data[0] = 5; }, Wrong::Range, 2, "tracks");
    refused("nine keys", [](File& f) { f.at(2).at(14).data[0] = 9; }, Wrong::Range, 2, "keys");
    refused("five outs", [](File& f) { f.at(2).at(15).data[0] = 5; }, Wrong::Range, 2, "outs");
    const auto many = [&](int count) {
        return [=](File& f) {
            auto& all             = f.at(8).at(2).values;
            const tree::Value one = all[glow];
            all.clear();
            for (int i = 0; i < count; ++i)
                all.push_back(one), all.back().at(1).data = {'e', uint8_t('0' + i / 10), uint8_t('0' + i % 10)};
            f.at(2).at(12).data[0] = 32;
        };
    };
    many(32)(file = File(sound()));
    need(!Tried(file.bytes()).fault, "a pack may have 32 effects");
    refused("33 effects, and sizes says 32", many(33), Wrong::Range, 8, "effects");

    // And what only the whole of an effect says. The engine of a build asks the compiler for the same.
    const auto rule = [&](const std::string& what, const std::function<void(File&)>& change, const std::string& why,
                          std::size_t which) {
        refused(what, change, Wrong::Rule, 8);
        File broken(sound());
        change(broken);
        const Fault fault = Tried(broken.bytes()).fault;
        need(fault.rule && fault.rule == why && fault.one == int(which) && fault.value == std::string_view("effect"),
             what + ": it says which effect and why, and not: " + said(fault));
    };
    rule(
        "a like that is no place", [&](File& f) { key(f, 1).at(6).data[0] = 200; },
        "a key is like an earlier one of its track", glow);
    // Beyond all the keys that a track can have: who works with it before it is refused reads what is not there.
    rule(
        "a like that lies beyond every track", [&](File& f) { key(f, 1).at(6).data[0] = 100; },
        "a key is like an earlier one of its track", glow);
    rule(
        "a key that is like itself", [&](File& f) { key(f, 1).at(6).data[0] = 1; },
        "a key is like an earlier one of its track", glow);
    rule(
        "a white that is neither", [&](File& f) { of(f, glow).at(3).data[0] = 2; },
        "an effect is for eyes with a white, without, or both", glow);
    rule(
        "a track that stays", [&](File& f) { key(f, 1).at(5).f32(0.5f, 1); },
        "a track comes to rest: its last key is held or goes to 0, and each key if a cut lets it finish", glow);
    rule(
        "a light that is too strong", [&](File& f) { out(f).at(3).f32(1.1f); },
        "all tracks together take a number of the pose no further than the drawing is made for", glow);
    rule(
        "tracks and a motion", [&](File& f) { of(f, glow).at(8).data[0] = 1; },
        "an effect has tracks or a motion, and not both", glow);
    rule("neither", [&](File& f) { of(f, glow).at(7).values.clear(); }, "an effect has a track or a motion", glow);
    rule(
        "a motion that never comes", [&](File& f) { of(f, negative).at(9).f32(0.0f); },
        "a motion comes and leaves, each in a time that ends", negative);
    // 30 seconds until nothing of it is left. The glow goes out from its second key on, and that takes a while.
    rule(
        "a glow that waits too long", [&](File& f) { key(f, 1).at(1).f32(16.0f); },
        "an effect is over after 30 seconds at most", glow);
    rule(
        "a light that creeps", [&](File& f) { key(f, 1).at(9).f32(0.1f); },
        "an effect is over after 30 seconds at most", glow);
    rule(
        "a negative that stays", [&](File& f) { of(f, negative).at(10).f32(29.9f, 1); },
        "an effect is over after 30 seconds at most", negative);
    // The same glow, for an eye that does things more slowly.
    const auto slow = [&](File& f, float pace, float varies) {
        tree::Value& its = f.at(7).at(1).values[0];
        for (const int kind : {1, 2, 3, 4}) its.at(4 * kind - 1).f32(pace);
        its.at(79).f32(varies);
    };
    rule(
        "a glow of an eye that is slow", [&](File& f) { slow(f, 0.7f, 0.1f); },
        "an effect is over after 30 seconds at most, also for the slowest eye of the pack", glow);
    file = File(sound());
    slow(file, 0.9f, 0.08f);
    need(!Tried(file.bytes()).fault, "the slowest eye of the watch as it comes may have its glow");
    const auto named = [&](std::size_t which, const std::string& name) {
        return [&, which, name](File& f) { of(f, which).at(1).data = text(name); };
    };
    rule("an effect that is called every", named(glow, "every"), "no effect is called \"every\" or \"none\"", glow);
    rule("an effect that is called none", named(glow, "none"), "no effect is called \"every\" or \"none\"", glow);
    rule("two effects with one name", named(std::max(glow, afterimage), glow > afterimage ? "Afterimage" : "Glow"),
         "no two effects have one name", std::max(glow, afterimage));
    const auto joins = [&](std::size_t which, const std::string& name) {
        return [&, which, name](File& f) { of(f, which).at(6).data = text(name); };
    };
    rule("an effect that goes with nobody", joins(turn, "RingPull"), "an effect goes with one that the pack has", turn);
    rule("an effect that goes with itself", joins(turn, "Turn"), "an effect does not go with itself", turn);
    rule("an effect that goes with the end", joins(turn, "Negative"),
         "an effect goes with one that goes with no other and does not close the power", turn);
    rule("two that wait for each other", joins(push, "Turn"),
         "an effect goes with one that goes with no other and does not close the power", std::min(turn, push));
    rule("a third that waits for a second", joins(afterimage, "Turn"),
         "an effect goes with one that goes with no other and does not close the power", afterimage);
}

// The record of the changes. The pack has Ripples, Waves, Tomoe, Awakening, Eternal and Rings.
void changes_of_the_pack()
{
    enum { Ripples, Waves, Tomoe, Awakening, Eternal, Rings, Count };
    const auto of   = [](File& f, std::size_t which) -> tree::Value& { return f.at(9).at(2).values[which]; };
    const auto text = [](const std::string& said) { return Bytes(said.begin(), said.end()); };
    const auto set  = [&](std::size_t which, int field, float value, std::size_t part = 0) {
        return [=](File& f) { of(f, which).at(field).f32(value, part); };
    };

    const Tried whole(sound());
    const OwnChanges& own = whole.pack.changes;
    need(own.common == "Rings" && own.changes.size() == Count && whole.pack.sizes.changes == Count,
         "the pack has its changes, and the last one for all");
    need(own.changes[Tomoe].name == "Tomoe" && own.changes[Tomoe].asked, "they are called as the lists call them");

    // What is left out is what a change of the build leaves out, and no turn.
    File file(sound());
    const auto nameit      = of(file, Tomoe).at(1);
    of(file, Tomoe).fields = {nameit};
    const Tried bare(file.bytes());
    need(!bare.fault, "a change that has only a name is one: " + said(bare.fault));
    const OwnChange& its = bare.pack.changes.changes[Tomoe];
    const Change plain{.turn = 0.0f, .pace = 7.0f, .bounce = 0.0f, .shutter = feel::Shutter};
    for (const Field& field : ChangeFields)
        if (field.number > 1 && field.number < 23)
            need(std::memcmp(reinterpret_cast<const char*>(&its) + field.place,
                             reinterpret_cast<const char*>(&plain) + field.place - offsetof(OwnChange, how),
                             size_of(field.type) * field.count) == 0,
                 std::string("a change that does not say its ") + field.name + " has the usual one");
    need(its.how.morph.to == 1.0f && !its.asked,
         "its shapes have the whole way, and only an eye that names it gets it");
    file = File(sound());
    file.at(9).at(1).data.clear();
    need(!Tried(file.bytes()).fault, "a pack need not say which one is for all");
    file.at(9).at(2).values.clear();
    const Tried none(file.bytes());
    need(!none.fault && none.pack.changes.changes.empty(), "a pack may have no change: " + said(none.fault));
    file = File(sound());
    file.records.pop_back();
    const Tried before(file.bytes());
    need(!before.fault && !before.pack.changes.said(), "a pack need not have the record: " + said(before.fault));
    need(File(write(before.pack)).records.size() == 8, "and is written without it");
    file                  = File(sound());
    file.at(9).at(1).data = text("Waves");
    need(Tried(file.bytes()).pack.changes.common == "Waves", "another one may be for all");

    // What a single number says.
    const float no_number = std::numeric_limits<float>::quiet_NaN();
    refused("a change without a name", [&](File& f) { of(f, Tomoe).drop(1); }, Wrong::Missing, 9, "name");
    refused("a change with an empty name", [&](File& f) { of(f, Tomoe).at(1).data.clear(); }, Wrong::Range, 9, "name");
    refused(
        "a name of 41 letters", [&](File& f) { of(f, Tomoe).at(1).data = Bytes(41, 'a'); }, Wrong::Range, 9, "name");
    refused("more than two whole turns", set(Tomoe, 2, 12.6f), Wrong::Range, 9, "turn");
    refused("a turn the other way", set(Tomoe, 2, -1.0f), Wrong::Range, 9, "turn");
    refused("a turn that is no number", set(Tomoe, 2, no_number), Wrong::Finite, 9, "turn");
    refused("a pace of 0.9", set(Tomoe, 3, 0.9f), Wrong::Range, 9, "pace");
    refused("a pace of 250", set(Tomoe, 3, 250.0f), Wrong::Range, 9, "pace");
    refused("a bounce of more than a half", set(Tomoe, 4, 0.6f), Wrong::Range, 9, "bounce");
    refused("a light of more than twice", set(Tomoe, 6, 1.1f), Wrong::Range, 9, "flare");
    refused("a piece that begins before the way", set(Tomoe, 7, -0.1f), Wrong::Range, 9, "morph");
    refused("a piece that ends after the way", set(Tomoe, 17, 1.1f, 1), Wrong::Range, 9, "spread");
    refused("a pupil beyond the rim", set(Tomoe, 22, 237.0f), Wrong::Range, 9, "pupil");
    refused("darker than black", set(Tomoe, 20, 1.1f), Wrong::Range, 9, "dark");
    refused(
        "colours that come in no way", [&](File& f) { of(f, Tomoe).at(16).data[0] = 2; }, Wrong::Range, 9, "colours");
    refused(
        "a shape that is in its place twice", [&](File& f) { of(f, Tomoe).at(18).data[0] = 2; }, Wrong::Range, 9,
        "in_place");
    refused("a rule that is none", [&](File& f) { of(f, Tomoe).at(23).data[0] = 2; }, Wrong::Range, 9, "asked");

    // How many there may be.
    refused("more changes than sizes says", [](File& f) { f.at(2).at(16).data[0] = 5; }, Wrong::Sizes, 9, "changes");
    refused("17 changes", [](File& f) { f.at(2).at(16).data[0] = 17; }, Wrong::Range, 2, "changes");
    const auto many = [&](int count) {
        return [=](File& f) {
            auto& all             = f.at(9).at(2).values;
            const tree::Value one = all[Rings];
            while (int(all.size()) < count)
                all.push_back(one), all.back().at(1).data = {'c', uint8_t('a' + all.size())};
            f.at(2).at(16).data[0] = 16;
        };
    };
    many(16)(file = File(sound()));
    need(!Tried(file.bytes()).fault, "a pack may have 16 changes");
    refused("17 changes, and sizes says 16", many(17), Wrong::Range, 9, "changes");

    // What the numbers of one change must keep among themselves: what limits::wrong() says is said here.
    const auto rule = [&](const std::string& what, const std::function<void(File&)>& change, const std::string& why,
                          int which) {
        refused(what, change, Wrong::Rule, 9);
        File broken(sound());
        change(broken);
        const Fault fault = Tried(broken.bytes()).fault;
        need(fault.rule && std::string_view(fault.rule).find(why) != std::string_view::npos && fault.one == which,
             what + ": it says which change and why, and not: " + said(fault));
    };
    rule(
        "a piece that ends before it begins", [&](File& f) { set(Tomoe, 17, 0.9f)(f), set(Tomoe, 17, 0.1f, 1)(f); },
        "a piece of the way", Tomoe);
    rule("a bounce of a half", set(Tomoe, 4, 0.5f), "its bounce", Tomoe);
    rule(
        "shapes that go wherever they like", [&](File& f) { of(f, Ripples).at(18).data[0] = 1; },
        "its shapes can do only one of these", Ripples);
    rule(
        "a change that takes a minute",
        [&](File& f) { set(Tomoe, 3, 1.0f)(f), set(Tomoe, 4, 0.49f)(f), set(Tomoe, 2, 6.0f)(f); },
        "a change is at rest after 4 seconds at most", Tomoe);
    // And what they must keep among one another.
    const auto named = [&](int which, const std::string& name) {
        return [&, which, name](File& f) { of(f, std::size_t(which)).at(1).data = text(name); };
    };
    const auto common = [&](const std::string& name) {
        return [&, name](File& f) { f.at(9).at(1).data = text(name); };
    };
    rule("a change that is called none", named(Tomoe, "none"), "no change is called \"none\"", Tomoe);
    rule("two changes with one name", named(Eternal, "Tomoe"), "no two changes have one name", Eternal);
    rule("a change for all that the pack does not have", common("Bloom"),
         "the change for every two eyes is one that the pack has", -1);
    rule("a change for all with ripples", common("Ripples"), "has no ripples and no guests", -1);
    rule("a change for all with guests", common("Eternal"), "has no ripples and no guests", -1);
}

// Where a length of the file is: every one of them, one too short and one too long, and as long as can be.
void lengths()
{
    struct At {
        std::size_t place;
        int bytes;
    };
    std::vector<At> all;
    const std::function<void(std::size_t&)> value = [&](std::size_t& at) {
        all.push_back({at, 2}), all.push_back({at + 2, 2});
        const uint32_t count = tree::number(sound(), at, 2);
        at += 4;
        for (uint32_t i = 0; i < count; ++i) {
            const int type = sound()[at + 2];
            uint32_t length = sound()[at + 3];
            all.push_back({at + 3, 1});
            at += 4;
            if (type >= tree::Text) all.push_back({at, 4}), length = tree::number(sound(), at, 4), at += 4;
            if (type == tree::List)
                for (uint32_t k = 0; k < length; ++k) value(at);
            else at = (at + length * (type == tree::U8 || type == tree::Text ? 1 : type == tree::U16 || type == tree::Row ? 2 : 4) + 3) / 4 * 4;
        }
    };
    std::size_t at = 24;
    for (std::size_t i = 0; i < Records<Eye>.size(); ++i) {
        all.push_back({at + 4, 4});
        at += 8;
        value(at);
    }
    need(at == sound().size(), "the test goes through the whole pack");
    int skipped = 0;
    for (const At& one : all) {
        const uint32_t is = tree::number(sound(), one.place, one.bytes), most = one.bytes == 4 ? ~0u : (1u << 8 * one.bytes) - 1;
        for (const uint32_t other : {is - 1, is + 1, most, most / 2 + 1, most / 4}) {
            if ((other & most) == is) continue;
            Bytes bytes = sound();
            tree::set(bytes, one.place, other, one.bytes);
            tree::seal(bytes);
            const Tried tried(bytes);
            // A text that is a letter shorter is another text, where what is left is a zero.
            if (!tried.fault) ++skipped;
            else ++refusals;
        }
    }
    need(skipped == 0, "a length that is not what is there is refused, and " + std::to_string(skipped) + " were not");
}

// The file ends anywhere in its last record, and all lengths around that place say so. So only what is being read there
// can find it, and the first byte beyond is not the file's any more.
void ends()
{
    File file = eyes_last();
    // The last eye of the last record has something of every type at its end, most of it unknown to the engine.
    tree::Value& last = file.at(5).at(2).values.back();
    last.insert({30, tree::Row, 0, Bytes(12, 1), {}});
    last.insert({31, tree::Text, 0, Bytes(9, 'a'), {}});
    last.insert({32, tree::List, 0, {}, {{{{1, tree::U32, 2, Bytes(8, 1), {}}}}, {{{1, tree::U8, 4, Bytes(4, 1), {}}}}}});
    last.insert({33, tree::F32, 3, Bytes(12, 1), {}});
    const Bytes all = file.bytes();
    need(eyes_of(all) == eyes_of(eyes_last().bytes()), "it is a sound pack as a whole");

    struct Around {
        std::size_t begin, end;
    };
    std::vector<Around> values;
    const std::function<void(std::size_t)> value = [&](std::size_t at) {
        values.push_back({at, at + 4 * tree::number(all, at + 2, 2)});
        const uint32_t count = tree::number(all, at, 2);
        at += 4;
        for (uint32_t i = 0; i < count; ++i) {
            const int type  = all[at + 2];
            uint32_t length = all[at + 3];
            at += 4;
            if (type >= tree::Text) length = tree::number(all, at, 4), at += 4;
            if (type == tree::List) {
                for (uint32_t k = 0; k < length; ++k) value(at), at += 4 * tree::number(all, at + 2, 2);
            } else {
                at = (at + length * (type == tree::U8 || type == tree::Text ? 1 : type == tree::U16 || type == tree::Row ? 2 : 4) + 3) / 4 * 4;
            }
        }
    };
    std::size_t record = 24;
    for (int i = 0; i < 4; ++i) record += 8 + tree::number(all, record + 4, 4);
    value(record + 8);
    for (std::size_t end = record + 12; end < all.size(); end += 4) {
        Bytes cut(all.begin(), all.begin() + long(end));
        tree::set(cut, record + 4, uint32_t(end - record - 8), 4);
        for (const Around& one : values)
            if (one.begin + 4 <= end && one.end > end) tree::set(cut, one.begin + 2, uint32_t((end - one.begin) / 4), 2);
        tree::seal(cut);
        const Tried tried(cut);
        need(tried.fault.what == Wrong::Length, "a file that ends at byte " + std::to_string(end) + " is too short, and not: " + said(tried.fault));
        ++refusals;
    }
    // The last values of the file, one that the engine knows and one that it skips, are as long as can be or have no
    // length, and one more thing is in them than there is.
    file.at(5).at(2).values.back().fields.pop_back();  // Then the unknown list is the last thing of all.
    const Bytes to_skip = file.bytes(), to_read = eyes_last().bytes();
    const std::size_t skipped_last = to_skip.size() - 12;  // The second value of that list: its head, and one field.
    const std::size_t eye = [&] {
        std::size_t at = record + 8 + 4 + 8 + 4 + 4;  // The head of the record's value, its field 1, and the head of field 2.
        for (int i = 0; i < 5; ++i) at += 4 * tree::number(to_read, at + 2, 2);
        return at;
    }();
    for (const uint32_t words : {0u, 0xFFFFu}) {
        Bytes one = to_skip;
        tree::set(one, skipped_last + 2, words, 2);
        tree::set(one, skipped_last - 20, 0xFFFFFFFF, 4);  // As many values as can be counted.
        tree::seal(one);
        refused("a list to skip whose last value has a wrong length", one, Wrong::Length, 5);
        one = to_read;
        tree::set(one, eye, tree::number(one, eye, 2) + 1, 2);
        tree::set(one, eye + 2, words, 2);
        tree::seal(one);
        refused("a last eye with a wrong length", one, Wrong::Length, 5);
    }
    // A record that nobody counted.
    file = eyes_last();
    file.records.push_back({9, 0, {}});
    Bytes more = file.bytes();
    tree::set(more, 20, 5, 4);
    refused("a record more than there should be", more, Wrong::Length);

    // A text by itself: a letter that is not whole at its end.
    for (const Bytes& text : {Bytes{0xC3}, Bytes{'a', 0xE5, 0xAE}, Bytes{0xF0, 0x9F, 0x91}, Bytes{0xE5}}) {
        const std::unique_ptr<uint8_t[]> exact(new uint8_t[text.size()]);
        std::copy(text.begin(), text.end(), exact.get());
        need(!is_text({exact.get(), text.size()}), "a text that ends in a letter is none");
    }
    const std::string_view good = "aé宇👁\n";
    need(is_text({reinterpret_cast<const uint8_t*>(good.data()), good.size()}), "a text of letters of every length is one");
}

struct Random {
    uint32_t state = 20261227;
    uint32_t next(uint32_t below)
    {
        state ^= state << 13, state ^= state >> 17, state ^= state << 5;
        return state % below;
    }
};

void dice()
{
    Random dice;
    std::map<Wrong, int> why;
    int still_sound = 0;
    const auto tried = [&](const Bytes& bytes) {
        const Tried one(bytes);
        ++why[one.fault.what];
        still_sound += !one.fault;
        return !one.fault;
    };
    for (int i = 0; i < 1000; ++i) {
        // Cut short, as it comes and as somebody would make it on purpose.
        Bytes bytes = sound();
        bytes.resize(dice.next(uint32_t(bytes.size())));
        need(!tried(bytes), "a pack that is cut short is refused");
        bytes.resize(bytes.size() / 4 * 4);
        if (bytes.size() >= 24) tree::seal(bytes);
        need(!tried(bytes), "a pack that is cut short is refused, also with a checksum that is right");
        // And changed, in the same two ways.
        bytes = sound();
        for (uint32_t k = dice.next(4) + 1; k > 0; --k) {
            const uint32_t place = dice.next(uint32_t(bytes.size()));
            const uint32_t to    = dice.next(4);
            bytes[place] = to == 0 ? 0 : to == 1 ? 255 : to == 2 ? uint8_t(bytes[place] ^ 1u << dice.next(8)) : uint8_t(dice.next(256));
        }
        if (bytes != sound()) need(!tried(bytes), "a pack that is changed is refused");
        for (uint32_t part = 0; part < 4; ++part) {
            tree::seal(bytes);
            tried(bytes);
            // Most of the bytes are points: here the head of a value or of a field is hit, and what is no point.
            bytes = sound();
            const uint32_t from = part % 2 ? 24u : uint32_t(bytes.size()) * 2 / 3;
            for (uint32_t k = dice.next(3) + 1; k > 0; --k)
                bytes[(from + dice.next(part % 2 ? 600u : uint32_t(bytes.size()) - from))] = uint8_t(dice.next(part < 2 ? 256 : 5));
        }
    }
    std::printf("dice: %zu ways to be wrong, and %d packs that were changed and are sound\n", why.size() - 1, still_sound);
    need(still_sound > 100 && why.size() > 9, "the dice find many ways, and some packs that are only other eyes");
}

}  // namespace

int main()
{
    what_is_new_is_skipped();
    heads();
    parts();
    looks_and_characters();
    characters_that_break_a_rule();
    too_many_edges();
    effects_of_the_power();
    changes_of_the_pack();
    lengths();
    ends();
    std::printf("%d packs refused, each with its reason\n", refusals);
    dice();
}
