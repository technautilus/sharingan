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
#include "own_character.h"
#include "own_eyes.h"
#include "own_style.h"
#include "engine/pack/reader.h"
#include "engine/pack/writer.h"
#include <algorithm>
#include <cstdio>
#include <deque>
#include <map>
#include <string>
#include <tuple>
#include <vector>

namespace {

using namespace eyes;
using pack::Fault;
using pack::Wrong;

std::vector<uint32_t> room;    // Of numbers of 32 bits: a file lies at a multiple of 4.
std::vector<pack::Eye> table;  // Of a type that lies as the table must.
pack::Pack<pack::Eye> open_pack;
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
    int place = -1;  // Of the eye of the shown file that it takes the place of.
};
std::deque<Written> written;

// The place of a style among these. Two styles are the same if a file would say the same of them; a new one goes to the end.
uint16_t place_of(const Style& style, std::vector<Style>& looks)
{
    const auto same = [&](const Style& look) { return own::numbers(look) == own::numbers(style); };
    const auto look = std::find_if(looks.begin(), looks.end(), same);
    if (look != looks.end()) return uint16_t(look - looks.begin());
    looks.push_back(style);
    return uint16_t(looks.size() - 1);
}

// The place of the character that an eye has by what was said of it here: like the one at `its`, but for what may turn
// it, for the numbers and the answers that are others, for what a tap shows, and for its own change into the next eye. A new one goes
// to the end, and there is one for all eyes that have the same.
class Behaviours {
public:
    std::vector<pack::Character> all;

    // Of an eye of a file, which has the character at `its` there.
    uint16_t of(uint16_t its, const own::Made& made, std::string_view change)
    {
        if (its >= all.size()) return its;
        const bool stays = made.stays && all[its].habits.turns != 0;
        if (!stays && made.numbers.empty() && made.answers.empty() && !made.tap && change.empty()) return its;
        return add(its, all[its], made, change);
    }
    // Of an eye that was made: `base` is the character of its guest, with the list of what a tap shows.
    uint16_t of(const pack::Character& base, const own::Made& made, std::string_view change)
    {
        return add(made.like, base, made, change);
    }

private:
    uint16_t add(int which, const pack::Character& base, const own::Made& made, std::string_view change)
    {
        const bool stays = made.stays && base.habits.turns != 0;
        const Said said{which, stays, made.numbers, made.answers, made.tap, std::string(change)};
        const auto [at, fresh] = _made.try_emplace(said, uint16_t(all.size()));
        if (!fresh) return at->second;
        pack::Character its = base;
        its.habits          = made.applied(base.habits);
        // What the character never does was said of the character as it was.
        if (!made.numbers.empty() || !made.answers.empty() || made.tap) its.never = {};
        // Its rows are written anew, of its answers and its lists.
        if (!made.answers.empty() || made.tap) its.events = {};
        // In a file a tap shows what the file says, or nothing: the effects of a guest are not in it.
        if (made.tap && !own::guest(*made.tap)) its.effects = {};
        if (!change.empty()) its.changes = {&_names.emplace_back(Named{change}), 1};
        all.push_back(its);
        return at->second;
    }

    using Said = std::tuple<int, bool, std::vector<std::pair<int, double>>, std::map<On, Does>, std::optional<int>,
                            std::string>;
    std::map<Said, uint16_t> _made;
    std::deque<Named> _names;
};

// The changes that a file will have: those that it has, and those that eyes have got here. One that is there already is
// not written again, and one with other numbers gets another name.
class Changes {
public:
    std::vector<OwnChange> all;

    std::string_view add(const OwnChange& change)
    {
        std::string name(change.name);
        for (int i = 2;; ++i) {
            const auto its =
                std::find_if(all.begin(), all.end(), [&](const OwnChange& one) { return one.name == name; });
            if (its == all.end()) break;
            if (same(*its, change)) return its->name;
            name = std::string(change.name) + " " + std::to_string(i);
        }
        all.push_back({_names.emplace_back(name), change.how});
        return all.back().name;
    }

private:
    // By the numbers that a file has of them.
    static bool same(const OwnChange& one, const OwnChange& other)
    {
        const auto at = [](const OwnChange& change, int place) {
            return reinterpret_cast<const std::byte*>(&change) + place;
        };
        return std::all_of(pack::ChangeFields.begin(), pack::ChangeFields.end(), [&](const pack::Field& field) {
            if (field.held != pack::Held::Same || field.place == offsetof(OwnChange, asked)) return true;
            const std::size_t size = field.count * (field.type == pack::Type::F32 ? sizeof(float) : sizeof(uint8_t));
            return std::equal(at(one, field.place), at(one, field.place) + size, at(other, field.place));
        });
    }
    std::deque<std::string> _names;
};

// The effects that a file will have: those on the lists of the characters in it, each once. The same name is the same
// effect in every pack: a file of effects/.
class Powers {
public:
    std::vector<pack::EffectSaid> all;

    explicit Powers(std::string_view tags) : _tags(tags)
    {
    }
    // The character of an eye that was made for the file: that of its guest, or nobody's, with the list of what a tap
    // shows.
    pack::Character of(const own::Made& made)
    {
        const own::Guest* const like = own::guest(made.like);
        const own::Guest* const tap  = made.tap ? own::guest(*made.tap) : like;
        pack::Character its;
        if (like) its = like->character(), its.habits = like->habits;
        its.effects  = tap ? list(*tap, tap->character().effects) : std::span<const Listed>();
        its.events   = {};  // The writer makes them of the lists and the answers.
        its.gestures = like ? list(*like, like->character().gestures) : std::span<const Listed>();
        return its;
    }

private:
    // One list of a guest, as far as the file can have it. Its effects are in the file then.
    std::span<const Listed> list(const own::Guest& guest, std::span<const Listed> said)
    {
        const auto& effects = guest.said.effects.effects;
        const auto tags_of  = [&](const pack::EffectSaid& one) {
            return own::tags_there(one.tags, guest.said.words.tags, _tags);
        };
        std::vector<Listed>& kept = _lists.emplace_back();
        for (const Listed& listed : said) {
            for (const pack::EffectSaid& one : effects) {
                // An effect for eyes with a tag that this file does not know is for none of its eyes.
                if (listed.effect != one.name || tags_of(one) & NoTag) continue;
                kept.push_back(listed);
                const auto there = [&](const pack::EffectSaid& other) { return listed.effect == other.name; };
                if (std::any_of(all.begin(), all.end(), there)) continue;
                all.push_back(one);
                all.back().tags = tags_of(one);
            }
        }
        return kept;
    }

    std::string_view _tags;
    std::deque<std::vector<Listed>> _lists;
};

// The file that is shown, as the writer wants it. It reads the bytes that the visitor has.
std::vector<pack::Eye> shown_table;
pack::Pack<pack::Eye> shown;

// Writes it into file_room(), and reads it there as if somebody had opened it.
const char* sent(pack::Pack<pack::Eye>& whole)
{
    whole.about     = {texts[0], texts[1], texts[2], texts[3], texts[4]};
    const auto pool = pack::outlines_of(whole.eyes.eyes);
    whole.outlines  = {pool};
    whole.sizes     = pack::sizes_of(whole);
    const std::vector<uint8_t> bytes = pack::write(whole);
    std::copy(bytes.begin(), bytes.end(), file_room(int(bytes.size())));
    return file_open(int(bytes.size()));
}

}  // namespace

uint8_t* file_room(int size)
{
    room.resize(std::max<std::size_t>(room.size(), std::size_t(size) / 4 + 1));
    return reinterpret_cast<uint8_t*>(room.data());
}

const char* file_open(int size)
{
    file   = {reinterpret_cast<const uint8_t*>(room.data()), std::size_t(size)};
    open_pack = {};
    std::size_t needs = 0;
    Fault fault = pack::check<pack::Eye>(file, &needs);
    if (!fault) {
        table.resize(needs / sizeof(pack::Eye) + 1);
        fault = pack::read(file, std::as_writable_bytes(std::span(table)), open_pack);
    }
    if (fault) return open_pack = {}, (answer = told(fault)).c_str();

    const auto& [about, sizes, words, outlines, eyes, looks, characters, effects, changes] = open_pack;
    // Without a look the eyes have that of the engine.
    static constexpr Style Own{};
    const std::span<const Style> all = looks.looks.empty() ? std::span(&Own, 1) : looks.looks;
    std::string against;
    for (const Style& look : all)
        if (against.empty()) against = own::wrong(look, true, all[0]);
    char iris[32];
    std::snprintf(iris, sizeof iris, "%.9g", double(all[0].iris_size));
    std::string its;
    for (const pack::Eye& eye : eyes.eyes)
        its += (its.empty() ? "{\"id\": " : ", {\"id\": ") + quoted(eye.id) + line("name", quoted(eye.design.name)) +
               line("look", std::to_string(eye.look)) + line("character", std::to_string(eye.character)) + "}";
    answer = "{\"size\": " + std::to_string(size) + line("title", quoted(about.title)) +
             line("author", quoted(about.author)) + line("licence", quoted(about.licence)) +
             line("credits", quoted(about.credits)) + line("tool", quoted(about.tool)) +
             line("kinds", quoted(words.kinds)) + line("tags", quoted(words.tags)) + line("iris", iris) +
             line("looks", std::to_string(looks.looks.size())) +
             line("characters", std::to_string(characters.characters.size())) +
             line("effects", effects.given ? std::to_string(effects.effects.size()) : "null") +
             line("changes", changes.said() ? std::to_string(changes.changes.size()) : "null") +
             line("style", quoted(against)) + line("first", std::to_string(eyes.first)) +
             line("eyes", "[" + its + "]") + "}";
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
    for (const pack::Eye& eye : open_pack.eyes.eyes) visitor->ids.emplace_back(eye.id);
    const auto place = [&](std::size_t size) {
        visitor->room.resize(size / sizeof(pack::Eye) + 1);
        return reinterpret_cast<std::byte*>(visitor->room.data());
    };
    const std::span<const uint8_t> bytes{reinterpret_cast<const uint8_t*>(visitor->bytes.data()), 4 * visitor->bytes.size()};
    if (visitor->table.fill(bytes, place)) return;
    std::vector<pack::Eye> kept(table.size());
    if (pack::read(bytes, std::as_writable_bytes(std::span(kept)), shown)) return;
    shown_table = std::move(kept);
    eye_close();
    own::visit(std::move(visitor));
}
void file_hide()
{
    shown = {};
    eye_close();
    own::visit(nullptr);
}

namespace {
std::vector<uint8_t> packed;
}
int character_pack(int eye)
{
    packed = own::packed_character(eye);
    return int(packed.size());
}
int power_pack(int effect)
{
    packed = own::packed_power(name_in(EYES_TEXT(EYES_EFFECTS), effect));
    return int(packed.size());
}
const uint8_t* character_bytes()
{
    return packed.data();
}
int guest_take(int size)
{
    return own::take_guest({reinterpret_cast<const uint8_t*>(room.data()), std::size_t(size)});
}

int file_again()
{
    const std::vector<uint8_t> again = pack::write(open_pack);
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
    // As tools/eyes_pack/compiled.h does it for a pack of the repository, whose style comes first. The characters are
    // those of the eyes: one for all that have the same.
    std::vector<Style> looks{styles::All[0]};
    // An eye whose iris does not fit beside that style: then the pack has the style of the eye with the largest one.
    const auto fits = [](const Written& one) {
        return styles::size_of(styles::All[0], one.made.style) == styles::SizeOf::Fine;
    };
    if (!std::ranges::all_of(written, fits))
        looks[0] =
            std::ranges::max(written, {}, [](const Written& one) { return one.made.style.iris_size; }).made.style;
    const std::string kinds = own::with_spaces(KindWords), tags = own::with_spaces(TagWords);
    Behaviours behave;
    Changes changes;
    Powers powers(tags);
    std::vector<pack::Eye> eyes;
    for (const Written& one : written) {
        pack::Eye eye;
        eye.design      = one.made.design;
        eye.design.name = one.name.c_str();
        eye.id          = one.id;
        eye.look        = place_of(one.made.style, looks);
        // Its changes are for the eyes of its pack: an eye that was made here names its own, or has the quiet one.
        eye.character = behave.of(powers.of(one.made), one.made, one.made.change ? changes.add(*one.made.change) : "");
        eyes.push_back(eye);
    }
    pack::Pack<pack::Eye> whole;
    whole.words           = {kinds, tags};
    whole.eyes            = {uint16_t(first), eyes};
    whole.looks           = {looks};
    whole.characters      = {behave.all};
    whole.changes.changes = changes.all;
    whole.effects         = {powers.all, true};
    return sent(whole);
}

void file_change(int place)
{
    written.push_back({own::finished(), "", texts[6], place});
}

const char* file_save()
{
    pack::Pack<pack::Eye> whole = shown;
    std::vector<pack::Eye> eyes(shown.eyes.eyes.begin(), shown.eyes.eyes.end());
    std::vector<Style> looks(shown.looks.looks.begin(), shown.looks.looks.end());
    // A file without styles has that of the engine, and says so only if one of its eyes needs another beside it.
    const bool none = looks.empty();
    if (none) looks.push_back(own::pack_style());
    Behaviours behave;
    behave.all.assign(shown.characters.characters.begin(), shown.characters.characters.end());
    Changes changes;
    changes.all.assign(shown.changes.changes.begin(), shown.changes.changes.end());
    for (const Written& one : written) {
        pack::Eye& eye  = eyes[one.place];
        eye.design      = one.made.design;
        eye.design.name = one.name.c_str();
        eye.look        = place_of(one.made.style, looks);
        eye.character   = behave.of(eye.character, one.made, one.made.change ? changes.add(*one.made.change) : "");
    }
    if (none && looks.size() == 1) looks.clear();
    whole.eyes  = {shown.eyes.first, eyes};
    whole.looks = {looks};
    whole.characters      = {behave.all};
    whole.changes.changes = changes.all;
    return sent(whole);
}
