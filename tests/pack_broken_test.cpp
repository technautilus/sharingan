/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Packs that are not as they should be (engine/pack/check.h). What an engine need not know is skipped, and the eyes are
// the same. What is broken is refused, with the record and the field named, and nothing beyond the end of the file is
// read: this test is built with the address sanitizer.
#include "apps/app_eyes/engine/pack/reader.h"
#include "tools/eyes_pack/compiled.h"
#include "pack_tree.h"
#include <cmath>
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
        need(again.what == fault.what && again.at == fault.at, "the reader says what the check says");
        need(check<EyeDesign>(bytes).what == fault.what, "and the engine says the same as a tool");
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
    for (const int kind : {6, 9, 40000}) {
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
        {13, tree::U8, 5, {1, 2, 3, 4, 5}, {}},   {14, tree::I16, 3, Bytes(6, 7), {}}, {15, tree::F32, 1, {0, 0, 192, 127}, {}},
        {20, tree::Text, 0, {'n', 'e', 'w'}, {}}, {21, tree::Row, 0, Bytes(10, 1), {}},
        {22, tree::List, 0, {}, {{{{1, tree::U32, 2, Bytes(8, 1), {}}}}, {}, {{{9, tree::List, 0, {}, {{}, {}}}}}}},
        {60000, tree::I32, 1, Bytes(4, 255), {}}};
    for (const tree::Field& field : news) {
        File file(sound());
        const std::function<void(tree::Value&)> into = [&](tree::Value& value) {
            for (tree::Field& one : value.fields)
                for (tree::Value& inner : one.values) into(inner);
            value.insert(field);
        };
        for (tree::Record& record : file.records) into(record.value);
        need(eyes_of(file.bytes()) == eyes, "a field that is not known is skipped, in every value");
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
        if (eye.at(17).data[0] == 1) eye.drop(17);
        for (const int list : {6, 7, 8})
            if (eye.at(list).values.empty()) eye.drop(list);
    }
    need(eyes_of(file.bytes()) == eyes, "what is left out has its default");
    file = File(sound());
    file.records.erase(file.records.begin());
    need(eyes_of(file.bytes()) == eyes, "a pack need not say who made it");
    // Without the words of the pack no eye has a kind, and the default of a kind is none.
    file = File(sound());
    file.records.erase(file.records.begin() + 2);
    for (tree::Value& eye : file.at(5).at(2).values) eye.drop(3), eye.drop(4);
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
    refused("a later major version", with(4, 2, 2), Wrong::Version);
    refused("an earlier major version", with(4, 0, 2), Wrong::Version);
    need(eyes_of(with(6, 7, 2)) == eyes_of(sound()), "a later minor version is read");
    refused("a length beyond the file", with(8, uint32_t(sound().size()) + 4, 4), Wrong::Length);
    refused("the greatest length", with(8, ~0u, 4), Wrong::Length);
    refused("a length that is no multiple of 4", with(8, uint32_t(sound().size()) - 1, 4), Wrong::Length);
    refused("another checksum", with(12, 1, 4), Wrong::Checksum);
    refused("another byte", with(100, 0xEE, 1), Wrong::Checksum);
    refused("words that this engine does not have", with(16, 1, 4), Wrong::Vocabulary);
    refused("more records than there are", with(20, 6, 4), Wrong::Length);
    refused("fewer records than there are", with(20, 4, 4), Wrong::Missing, 5);
    // The points of the outlines are read where they lie.
    std::vector<uint32_t> words(sound().size() / 4 + 1);
    auto* const odd = reinterpret_cast<uint8_t*>(words.data()) + 2;
    std::copy(sound().begin(), sound().end(), odd);
    need(check({odd, sound().size()}).what == Wrong::Address, "a file at no multiple of 4 is refused");
}

void parts()
{
    const auto f32 = [](int eye, int field, float value, std::size_t which = 0) {
        return [=](File& file) { file.eye(eye).at(field).f32(value, which); };
    };
    constexpr float NaN = std::numeric_limits<float>::quiet_NaN(), Inf = std::numeric_limits<float>::infinity();
    refused("a pack without sizes", [](File& f) { f.records.erase(f.records.begin() + 1); }, Wrong::Missing, 2);
    refused("a pack without eyes", [](File& f) { f.records.pop_back(); }, Wrong::Missing, 5);
    refused("eyes without outlines", [](File& f) { f.records.erase(f.records.begin() + 3); }, Wrong::Outline, 5, "outline");
    refused("records in another order", [](File& f) { std::swap(f.records[0], f.records[1]); }, Wrong::Order, 1);
    refused("a record that is there twice", [](File& f) { f.records.push_back(f.records[4]); }, Wrong::Order, 5);
    refused("an empty list of eyes", [](File& f) { f.at(5).at(2).values.clear(); }, Wrong::Range, 5, "eyes");
    refused("no list of eyes", [](File& f) { f.at(5).drop(2); }, Wrong::Missing, 5, "eyes");
    refused("a first eye that is not there", [](File& f) { f.at(5).at(1).data[0] = 100; }, Wrong::Rule, 5);

    refused("more eyes than sizes says", [](File& f) { f.at(2).at(1).data[0] -= 1; }, Wrong::Sizes, 5, "eyes");
    refused("more outlines than sizes says", [](File& f) { f.at(2).at(2).data[0] -= 1; }, Wrong::Sizes, 4, "points");
    refused("more contours than sizes says", [](File& f) { f.at(2).at(3).data[0] = 1; }, Wrong::Sizes, 5, "contours");
    refused("more rings than sizes says", [](File& f) { f.at(2).at(4).data[0] = 0; }, Wrong::Sizes, 5, "rings");
    refused("more stops than sizes says", [](File& f) { f.at(2).at(5).data[0] = 0; }, Wrong::Sizes, 5, "stops");
    refused("more shapes than sizes says", [](File& f) { f.at(2).at(6).data[0] = 1; }, Wrong::Sizes, 5);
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
    for (int i = 0; i < 5; ++i) {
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
    File file(sound());
    // The last eye of the last record has something of every type at its end, most of it unknown to the engine.
    tree::Value& last = file.at(5).at(2).values.back();
    last.insert({30, tree::Row, 0, Bytes(12, 1), {}});
    last.insert({31, tree::Text, 0, Bytes(9, 'a'), {}});
    last.insert({32, tree::List, 0, {}, {{{{1, tree::U32, 2, Bytes(8, 1), {}}}}, {{{1, tree::U8, 4, Bytes(4, 1), {}}}}}});
    last.insert({33, tree::F32, 3, Bytes(12, 1), {}});
    const Bytes all = file.bytes();
    need(eyes_of(all) == eyes_of(sound()), "it is a sound pack as a whole");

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
    const Bytes to_skip = file.bytes(), &to_read = sound();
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
    file = File(sound());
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
    lengths();
    ends();
    std::printf("%d packs refused, each with its reason\n", refusals);
    dice();
}
