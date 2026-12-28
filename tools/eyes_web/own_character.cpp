/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "own_character.h"
#include "../eyes_pack/effects.h"
#include "engine/pack/reader.h"
#include "engine/pack/writer.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <deque>

namespace eyes {
// The table of the repository, which own_eyes.cpp has.
std::span<const EyeDesign> baked_designs();
}  // namespace eyes

namespace eyes::own {

namespace {

// The place of the character of an eye of the build among all of them.
std::size_t place_of(int eye)
{
    return characters::Beside > 0 && std::size_t(eye) < characters::Worn_by.of.size() ? characters::Worn_by.of[eye] : 0;
}
// "every" is each effect that the pack builds, by its name: another build has others.
std::vector<Listed> by_name(std::span<const Listed> list)
{
    std::vector<Listed> all;
    if (list.size() == 1 && list[0].effect == EveryEffect) {
        for (int i = 0; i < names_in(EYES_TEXT(EYES_EFFECTS)); ++i)
            all.push_back({name_in(EYES_TEXT(EYES_EFFECTS), i)});
        return all;
    }
    for (const Listed& one : list)
        if (one.effect != NoEffect && place_in(EYES_TEXT(EYES_EFFECTS), one.effect) >= 0) all.push_back(one);
    return all;
}
// The rows of its table with such lists.
struct ByName {
    std::vector<Row> rows;
    std::vector<std::vector<Listed>> lists;

    explicit ByName(std::span<const Row> table) : rows(table.begin(), table.end()), lists(rows.size())
    {
        for (std::size_t i = 0; i < rows.size(); ++i) lists[i] = by_name(rows[i].effects), rows[i].effects = lists[i];
    }
    ByName(const ByName&) = delete;  // The rows point into it.
};
bool on(std::span<const Listed> list, std::string_view effect)
{
    return std::any_of(list.begin(), list.end(), [&](const Listed& one) { return one.effect == effect; });
}
bool same(std::span<const Listed> one, std::span<const Listed> other)
{
    return std::equal(one.begin(), one.end(), other.begin(), other.end(), [](const Listed& a, const Listed& b) {
        return a.effect == b.effect && a.share == b.share && a.closes_of == b.closes_of;
    });
}
std::string quoted(std::string_view text)
{
    return "\"" + std::string(text) + "\"";
}
// The names on all lists of a table, each once.
void add_names(std::string& all, const ByName& table)
{
    for (const auto& list : table.lists)
        for (const Listed& one : list)
            if (all.find(quoted(one.effect)) == std::string::npos) all += (all.empty() ? "" : ", ") + quoted(one.effect);
}
std::string number(double value)
{
    char text[32];
    std::snprintf(text, sizeof text, "%.7g", value);
    return text;
}
double number_in(const Habits& habits, const HabitField& field)
{
    const auto* const at = reinterpret_cast<const std::byte*>(&habits) + field.place;
    if (field.type == HabitField::Type::Flag) return double(*reinterpret_cast<const bool*>(at));
    if (field.type == HabitField::Type::Number) {
        float value;
        std::memcpy(&value, at, sizeof value);
        return value;
    }
    uint32_t value;
    std::memcpy(&value, at, sizeof value);
    return value;
}
// What a file of characters/ calls the numbers of the table, and their types. The powers of the four kinds are not
// here.
struct InFile {
    int number;
    const char *name, *type;
};
constexpr InFile InFiles[] = {
#define EYES_ONE(number, type, name, Name, own, unit, least, greatest, text) {number, #Name, #type},
    EYES_HABITS(EYES_ONE)
#undef EYES_ONE
};
const InFile* in_file(const HabitField& field)
{
    for (const InFile& one : InFiles)
        if (one.number == field.number) return &one;
    return nullptr;
}

}  // namespace

std::string with_spaces(std::string_view list)
{
    std::string all;
    for (int i = 0; i < names_in(list); ++i) all += (i > 0 ? " " : "") + std::string(name_in(list, i));
    return all;
}

namespace {
// A file with one bare eye of this kind, one character, and those effects of the build that are on its lists.
std::vector<uint8_t> packed_as(const pack::Character& character, uint8_t kind, bool white)
{
    // An effect that goes with one that it does not have goes with none.
    const pack::EffectsOfBuild build;
    std::vector<pack::EffectSaid> effects;
    const auto has = [&](std::string_view name) {
        return std::any_of(character.events.begin(), character.events.end(),
                           [&](const Row& row) { return on(row.effects, name); });
    };
    for (const pack::EffectSaid& one : build.said) {
        if (!has(one.name)) continue;
        effects.push_back(one);
        if (!has(one.joins)) effects.back().joins = "";
    }
    std::vector<pack::Eye> eyes(1);
    eyes[0].design.kind  = kind;
    eyes[0].design.white = white;
    eyes[0].design.name  = "bare";
    eyes[0].id           = "bare";

    const std::vector<Style> looks{styles::All[0]};
    const std::vector<pack::Character> all{character};

    const std::string kinds = with_spaces(KindWords), tags = with_spaces(TagWords);
    pack::Pack<pack::Eye> whole;
    whole.words      = {kinds, tags};
    whole.eyes       = {0, eyes};
    whole.looks      = {looks};
    whole.characters = {all};
    whole.effects    = {effects, true};
    whole.sizes      = pack::sizes_of(whole);
    return pack::write(whole);
}
}  // namespace

std::vector<uint8_t> packed_character(int eye)
{
    const std::size_t place        = place_of(eye);
    const characters::Lists& lists = characters::AllLists[place];
    const ByName events(lists.events);
    std::vector<pack::Character::Word> never;
    for (const std::string_view word : lists.never)
        if (!word.empty()) never.push_back({word});
    const EyeDesign& its = baked_designs()[eye];
    return packed_as({.habits = characters::All[place], .never = never, .events = events.rows}, its.kind, its.white);
}

std::vector<uint8_t> packed_power(std::string_view effect)
{
    const std::vector<Listed> shown = by_name(std::array{Listed{effect}});
    const Row tap[]                 = {{On::Tap, Does::Power, shown}};
    return packed_as({.events = tap}, NoKind, true);
}

std::string told_numbers(const Habits& habits)
{
    std::string all;
    for (const HabitField& field : HabitFields)
        if (in_file(field))
            all += (all.empty() ? "{" : ", ") + quoted(field.name) + ": " + number(number_in(habits, field));
    return all + "}";
}
std::string told_answers(const Habits& habits)
{
    std::string all;
    for (int i = 0; i < EventCount; ++i)
        all += (all.empty() ? "{" : ", ") + quoted(EventNames[i]) + ": " + quoted(AnswerNames[int(habits[On(i)])]);
    return all + "}";
}
void write_number(Habits& habits, int number, double value)
{
    for (const HabitField& field : HabitFields) {
        if (field.number != number) continue;
        const double its = std::clamp(value, double(field.least), double(field.greatest));
        auto* const at   = reinterpret_cast<std::byte*>(&habits) + field.place;
        if (field.type == HabitField::Type::Flag) {
            *reinterpret_cast<bool*>(at) = its != 0.0;
        } else if (field.type == HabitField::Type::Number) {
            const float exact = float(its);
            std::memcpy(at, &exact, sizeof exact);
        } else {
            const uint32_t whole = uint32_t(std::lround(its));
            std::memcpy(at, &whole, sizeof whole);
        }
    }
}

std::string told_character(int eye)
{
    static constexpr Habits Engine{};
    static constexpr characters::Lists Nothing{};
    const std::size_t place        = eye < 0 ? 0 : place_of(eye);
    const Habits& its              = eye < 0 ? Engine : characters::All[place];
    const characters::Lists& lists = eye < 0 ? Nothing : characters::AllLists[place];
    const auto list                = [](std::span<const Listed> all) {
        std::string text;
        for (const Listed& one : by_name(all))
            text += (text.empty() ? "" : ", ") + ("{\"effect\": " + quoted(one.effect)) +
                    ", \"share\": " + std::to_string(one.share) + ", \"closes_of\": " + std::to_string(one.closes_of) +
                    "}";
        return "[" + text + "]";
    };
    std::string never, changes, powers, pack;
    for (const std::string_view word : lists.never)
        if (!word.empty()) never += (never.empty() ? "" : ", ") + quoted(word);
    // The rows of its table that are not those of nobody.
    std::string events;
    const ByName table(lists.events);
    for (const Row& its : table.rows) {
        if (its.does == Nobody[its.on].does) continue;
        // A list that is that of the first row with this answer is left out, as in a file: Answered::first().
        const auto first = [&](On from) {
            return std::find_if(table.rows.begin(), table.rows.end(),
                                [&](const Row& one) { return one.does == its.does && one.on >= from; });
        };
        auto stands = first(On::Rest);
        if (const auto tap = first(On::Tap); its.does == Does::Power && tap != table.rows.end() && tap->on == On::Tap)
            stands = tap;
        const bool said = &*stands == &its || !same(stands->effects, its.effects);
        events += (events.empty() ? "" : ", ") + ("{\"on\": " + quoted(EventNames[int(its.on)])) +
                  ", \"does\": " + quoted(AnswerNames[int(its.does)]) +
                  ", \"list\": " + list(said ? its.effects : std::span<const Listed>{}) + "}";
    }
    const auto row = [](const Power& power) {
        return "[" + number(power.open) + ", " + number(power.strain) + ", " + number(power.pace) + ", " +
               (power.tires ? "true" : "false") + "]";
    };
    for (const Power& power : its.powers) powers += (powers.empty() ? "" : ", ") + row(power);
    // What a pack must build that names this character, beside that of its pack or as that one.
    for (const std::size_t one : {std::size_t(0), place}) {
        if (eye < 0) break;
        const characters::Lists& named = characters::AllLists[one];
        add_names(pack, ByName(named.events));
        for (const Named& change : named.changes)
            if (!change.change.empty() && change.change != NoChange &&
                changes.find(quoted(change.change)) == std::string::npos)
                changes += (changes.empty() ? "" : ", ") + quoted(change.change);
        if (place == 0) break;
    }
    std::string shows;
    add_names(shows, table);
    const std::span<const Listed> tap = list_in(lists.events, On::Tap, Does::Power);
    const bool own =
        std::any_of(lists.changes.begin(), lists.changes.end(), [](const Named& one) { return !one.change.empty(); });
#ifdef EYES_CHARACTERS
    // The list is (file, eye, eye), (file, eye): the name behind the bracket of that place.
    std::string_view named = EYES_TEXT(EYES_CHARACTERS);
    for (std::size_t i = 0; i < place; ++i) named.remove_prefix(named.find('(') + 1);
    named = place > 0 ? named.substr(0, named.find(',')) : std::string_view(EYES_TEXT(EYES_CHARACTER));
#else
    const std::string_view named = EYES_TEXT(EYES_CHARACTER);
#endif
    return "{\"file\": " + quoted(eye < 0 ? "plain" : named) +
           ", \"base\": " + quoted(eye < 0 ? "plain" : EYES_TEXT(EYES_CHARACTER)) +
           ", \"power\": " + row(its.power(eye < 0 ? NoKind : baked_designs()[eye].kind)) + ", \"powers\": [" + powers +
           "], \"events\": [" + events + "], \"effects\": " + list(tap) + ", \"shows\": [" + shows +
           "], \"never\": [" + never + "], \"numbers\": " + told_numbers(its) + ", \"builds\": [" + pack +
           "], \"changes\": [" + changes + "], \"goes\": " + (own ? "true" : "false") + "}";
}

std::string character_fields()
{
    constexpr const char* Units[] = {"none", "seconds", "pace", "hundred", "oneOf", "part", "times", "iris", "choice"};
    static constexpr Habits Nobody{};
    std::string all;
    for (const HabitField& field : HabitFields) {
        const InFile* const file = in_file(field);
        if (!file) continue;
        all += (all.empty() ? "{\"number\": " : ",\n{\"number\": ") + std::to_string(field.number) +
               ", \"name\": " + quoted(field.name) + ", \"file\": " + quoted(file->name) +
               ", \"type\": " + quoted(file->type) + ", \"unit\": " + quoted(Units[int(field.unit)]) +
               ", \"least\": " + number(field.least) + ", \"greatest\": " + number(field.greatest) +
               ", \"usual\": " + number(number_in(Nobody, field)) + ", \"text\": " + quoted(field.text) + "}";
    }
    return "[" + all + "]";
}

std::string character_events()
{
    constexpr const char* Needs[] = {"nothing", "effects", "sign"};
    std::string all;
    for (int i = 0; i < EventCount; ++i) {
        std::string answers;
        for (const Possible& one : EveryAnswer)
            if (possible(On(i), one.does))
                answers += (answers.empty() ? "" : ", ") + ("{\"does\": " + quoted(AnswerNames[int(one.does)])) +
                           ", \"number\": " + std::to_string(int(one.does)) +
                           ", \"needs\": " + quoted(Needs[int(one.takes)]) + "}";
        all += (all.empty() ? "{\"on\": " : ",\n{\"on\": ") + quoted(EventNames[i]) +
               ", \"nobody\": " + quoted(AnswerNames[int(Nobody[On(i)].does)]) + ", \"answers\": [" + answers + "]}";
    }
    return "[" + all + "]";
}

uint16_t tags_there(uint16_t mask, std::string_view from, std::string_view to)
{
    uint16_t all = mask & NoTag;
    for (int i = 0; i < words_in(from); ++i)
        if (mask >> i & 1) all |= tag_in(to, word_in(from, i));
    return all;
}

#ifdef EYES_CHARACTERS_LIVE

namespace {

std::deque<Guest> guests;
// Their effects that the build does not have. They stay where they are: an eye that plays one points to it.
std::array<play::OwnEffect, MostOwnEffects> brought;
int count = 0;

// The place of an effect that is there already, or -1.
int known(std::string_view name)
{
    const int built = place_in(EYES_TEXT(EYES_EFFECTS), name);
    if (built >= 0) return built;
    for (int i = 0; i < count; ++i)
        if (name == brought[i].effect.name) return Effects::Built + i;
    return -1;
}

}  // namespace

int take_guest(std::span<const uint8_t> file)
{
    Guest& its        = guests.emplace_back();
    const auto refuse = [&](int why) {
        guests.pop_back();
        return why;
    };
    its.bytes.resize(file.size() / 4);
    std::memcpy(its.bytes.data(), file.data(), its.bytes.size() * 4);
    const std::span<const uint8_t> bytes{reinterpret_cast<const uint8_t*>(its.bytes.data()), 4 * its.bytes.size()};
    std::size_t needs = 0;
    if (pack::check<pack::Eye>(bytes, &needs)) return refuse(-1);
    its.room.resize(needs / sizeof(pack::Eye) + 1);
    if (pack::read(bytes, std::as_writable_bytes(std::span(its.room)), its.said)) return refuse(-1);
    if (its.said.characters.characters.size() != 1) return refuse(-1);
    const auto& effects = its.said.effects.effects;
    int fresh           = 0;
    for (const pack::EffectSaid& one : effects) fresh += known(one.name) < 0;
    if (count + fresh > MostOwnEffects) return refuse(-2);
    for (const pack::EffectSaid& one : effects) {
        if (known(one.name) >= 0) continue;
        play::OwnEffect& to = brought[count++] = one.kept();
        to.tags                                = tags_there(one.tags, its.said.words.tags, words_taken().tags);
    }
    // An effect asks for the one that it joins by its name. That of the build has another one in its description.
    const Effects built;
    for (int i = 0; i < count; ++i)
        if (const char*& joins = brought[i].effect.joins)
            if (const int with = place_in(EYES_TEXT(EYES_EFFECTS), joins); with >= 0) joins = built[with].name();

    const pack::Character& character = its.character();
    its.habits                       = character.habits;
    // The kinds of another pack are others: what the power costs this eye is what it costs the one that it is like.
    its.habits.powers.fill(character.habits.power(its.said.eyes.eyes[0].design.kind));
    take_effects(std::span(brought).first(count), true);
    return int(guests.size()) - 1;
}
const Guest* guest(int which)
{
    return which >= 0 && which < int(guests.size()) ? &guests[which] : nullptr;
}
void forget_guests()
{
    guests.clear();
    count = 0;
}

#endif

}  // namespace eyes::own
