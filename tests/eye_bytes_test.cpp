/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eyes, the looks, the characters, the effects and the changes of a pack as bytes and back (engine/pack/): they are
// the same, to the last bit. For every pack. With a file behind its name it also asks whether that file, the pack.bin
// of the pack, holds those of this build.
#include "apps/app_eyes/engine/pack/json.h"
#include "apps/app_eyes/engine/pack/table.h"
#include "eye_pictures.h"
#include "tools/eyes_pack/compiled.h"
#include <fstream>
#include <iterator>
#include <memory>

using namespace eyes;
using namespace eyes::pack;

namespace {

bool same(float a, float b)
{
    return std::memcmp(&a, &b, sizeof a) == 0;
}
bool same(const Rgb& a, const Rgb& b)
{
    return a.r == b.r && a.g == b.g && a.b == b.b;
}

// By its members, and not by the tables that it was written and read with.
void same_eye(const EyeDesign& a, const EyeDesign& b, const std::string& which)
{
    need(std::string_view(a.name) == b.name, which + ": its name");
    need(a.kind == b.kind && a.white == b.white && a.tags == b.tags, which + ": its kind, its white and its tags");
    need(same(a.inner, b.inner) && same(a.middle, b.middle) && same(a.outer, b.outer), which + ": its colours");
    need(same(a.pupil, b.pupil) && same(a.core_in, b.core_in) && same(a.core_out, b.core_out), which + ": its pupil and its core");
    need(a.upright == b.upright, which + ": how it stands");
    need(a.contours.size() == b.contours.size() && a.lights.size() == b.lights.size() &&
             a.rings.size() == b.rings.size() && a.stops.size() == b.stops.size(),
         which + ": as many shapes, lights, rings and stops");
    for (const auto shapes : {&EyeDesign::contours, &EyeDesign::lights})
        for (std::size_t i = 0; i < (a.*shapes).size(); ++i) {
            const Contour &one = (a.*shapes)[i], &other = (b.*shapes)[i];
            need(same(one.radius, other.radius) && same(one.angle, other.angle) && one.repeat == other.repeat &&
                     one.hole == other.hole && one.pupil == other.pupil && one.ink == other.ink &&
                     std::equal(one.points, one.points + 2 * PointsEach, other.points),
                 which + (shapes == &EyeDesign::lights ? ": its light " : ": its contour ") + std::to_string(i));
        }
    need(a.inks.size() == b.inks.size(), which + ": as many inks");
    for (std::size_t i = 0; i < a.inks.size(); ++i)
        need(same(a.inks[i].colour, b.inks[i].colour) && same(a.inks[i].strength, b.inks[i].strength) &&
                 same(a.inks[i].lit, b.inks[i].lit) && same(a.inks[i].lit_strength, b.inks[i].lit_strength) &&
                 same(a.inks[i].wave, b.inks[i].wave),
             which + ": its ink " + std::to_string(i));
    for (std::size_t i = 0; i < a.rings.size(); ++i)
        need(same(a.rings[i].radius, b.rings[i].radius) && same(a.rings[i].width, b.rings[i].width) &&
                 same(a.rings[i].strength, b.rings[i].strength), which + ": its ring " + std::to_string(i));
    for (std::size_t i = 0; i < a.stops.size(); ++i)
        need(same(a.stops[i].at, b.stops[i].at) && same(a.stops[i].colour, b.stops[i].colour),
             which + ": its stop " + std::to_string(i));
}

bool same(bool a, bool b)
{
    return a == b;
}
bool same(uint8_t a, uint8_t b)
{
    return a == b;
}
bool same(uint32_t a, uint32_t b)
{
    return a == b;
}
// A name of engine/kinds/events.h.
template <typename Name>
    requires std::is_enum_v<Name>
bool same(Name a, Name b)
{
    return a == b;
}
bool same(const Arc& a, const Arc& b)
{
    return same(a.x, b.x) && same(a.y, b.y) && same(a.pull, b.pull);
}
void same_look(const Style& a, const Style& b, const std::string& which)
{
    const Outline &one = a.shape, &other = b.shape;
    need(same(one.inner_x, other.inner_x) && same(one.inner_y, other.inner_y) && same(one.outer_x, other.outer_x) &&
             same(one.outer_y, other.outer_y), which + ": its corners");
    need(same(one.wide_upper, other.wide_upper) && same(one.wide_lower, other.wide_lower) &&
             same(one.rest_upper, other.rest_upper) && same(one.rest_lower, other.rest_lower) &&
             same(one.glare_upper, other.glare_upper) && same(one.glare_lower, other.glare_lower) &&
             same(one.shut, other.shut), which + ": its arcs");
#define EYES_ONE(number, type, name, ...) need(same(a.name, b.name), which + ": " #name);
    EYES_STYLE_NUMBERS(EYES_ONE)
#undef EYES_ONE
}
void same_character(const Character& its, const Habits& b, const characters::Lists& lists, const std::string& which)
{
    const Habits& a = its.habits;
    const auto same_list = [](std::span<const Listed> one, std::span<const Listed> other) {
        return std::equal(one.begin(), one.end(), other.begin(), other.end(), [](const Listed& a, const Listed& b) {
            return a.effect == b.effect && a.share == b.share && a.closes_of == b.closes_of;
        });
    };
    need(std::equal(its.events.begin(), its.events.end(), lists.events.begin(), lists.events.end(),
                    [&](const Row& one, const Row& other) {
                        return one.on == other.on && one.does == other.does && same_list(one.effects, other.effects);
                    }),
         which + ": its table of events");
    // What the life reads of it, and the lists from which the effects are taken. Without a power there is none.
    need(a.does == b.does, which + ": its answers");
    const bool shows = b[On::Tap] == Does::Power;
    need(same_list(its.effects, shows ? lists.effects : std::span<const Listed>{}), which + ": its list of effects");
    need(same_list(its.gestures, lists.gestures), which + ": its list of gestures");
    need(std::equal(its.changes.begin(), its.changes.end(), lists.changes.begin(), lists.changes.end(),
                    [](const Named& a, const Named& b) { return a.change == b.change; }),
         which + ": the changes that it names for itself");
    std::vector<std::string_view> never;
    for (const std::string_view word : lists.never)
        if (!word.empty()) never.push_back(word);
    need(std::equal(its.never.begin(), its.never.end(), never.begin(), never.end(),
                    [](const Character::Word& one, std::string_view other) { return one.word == other; }),
         which + ": what it never does");
    for (std::size_t i = 0; i < a.powers.size(); ++i) {
        const Power &one = a.powers[i], &other = b.powers[i];
        need(same(one.open, other.open) && same(one.strain, other.strain) && same(one.pace, other.pace) && one.tires == other.tires,
             which + ": what the power costs the kind " + std::to_string(i));
    }
#define EYES_ONE(number, type, name, ...) need(same(a.name, b.name), which + ": " #name);
    EYES_HABITS(EYES_ONE)
#undef EYES_ONE
}
// Those of the build, as the engine wears them.
template <typename Kept>
void same_parts(const Pack<Kept>& pack)
{
    const auto &looks = pack.looks.looks;
    const auto &characters = pack.characters.characters;
    need(looks.size() == styles::All.size() && characters.size() == characters::All.size(), "all looks and characters are there");
    for (std::size_t i = 0; i < looks.size(); ++i) same_look(looks[i], styles::All[i], "the look " + std::to_string(i));
    for (std::size_t i = 0; i < characters.size(); ++i)
        same_character(characters[i], characters::All[i], characters::AllLists[i],
                       "the character " + std::to_string(i));
    need(pack.sizes.looks == looks.size() && pack.sizes.characters == characters.size() &&
             same(pack.sizes.iris, std::max_element(looks.begin(), looks.end(), [](const Style& a, const Style& b) {
                                       return a.iris_size < b.iris_size;
                                   })->iris_size), "sizes says how many they are, and how large the largest iris is");
    if constexpr (std::is_same_v<Kept, Eye>) {
        // The eye of the build and that of the file have the same one.
        const auto eyes = pack.eyes.eyes;
        for (std::size_t i = 0; i < eyes.size(); ++i) {
            same_look(looks[eyes[i].look], styles::of(designs()[i]), std::string(eyes[i].id) + ", its look");
            same_character(characters[eyes[i].character], characters::built(designs()[i]),
                           characters::AllLists[characters::place_of(designs()[i])],
                           std::string(eyes[i].id) + ", its character");
        }
    }
}

bool same(const play::Range& a, const play::Range& b)
{
    return same(a.from, b.from) && same(a.to, b.to);
}
bool same(const play::Time& a, const play::Time& b)
{
    return same(a.times, b.times) && same(a.varies, b.varies) && a.per == b.per;
}
bool same(const play::Pace& a, const play::Pace& b)
{
    return same(a.number, b.number) && a.named == b.named;
}
// Without an effect in the pack nobody asks for this and for the two below.
[[maybe_unused]] void same_effect(const play::Effect& a, const play::Effect& b, const std::string& which)
{
    need(a.fits.shapes == b.fits.shapes && a.fits.white == b.fits.white && a.closes_of == b.closes_of,
         which + ": which eyes show it, and when");
    need(a.moves.motion == b.moves.motion && same(a.moves.out, b.moves.out) && same(a.moves.held, b.moves.held) &&
             same(a.moves.back, b.moves.back),
         which + ": its motion");
    need(a.tracks.count == b.tracks.count, which + ": as many tracks");
    for (int t = 0; t < a.tracks.count; ++t) {
        const play::Track &one = a.tracks[t], &other = b.tracks[t];
        const std::string its = which + ", its track " + std::to_string(t);
        need(one.follows == other.follows && one.beats.from == other.beats.from && one.beats.to == other.beats.to &&
                 same(one.every, other.every) && one.cut == other.cut && same(one.cut_pace, other.cut_pace) &&
                 same(one.gone, other.gone),
             its);
        need(same(one.after.held, other.after.held) && same(one.after.over, other.after.over) &&
                 same(one.after.left, other.after.left) && same(one.after.left_gone, other.after.left_gone) &&
                 one.after.per == other.after.per,
             its + ": what comes after it");
        need(one.keys.count == other.keys.count && one.outs.count == other.outs.count, its + ": as many keys and outs");
        for (int k = 0; k < one.keys.count; ++k) {
            const play::Key &key = one.keys[k], &meant = other.keys[k];
            need(same(key.at, meant.at) && same(key.to.times, meant.to.times) && same(key.to.of, meant.to.of) &&
                     key.to.like == meant.to.like && key.to.other_way == meant.to.other_way &&
                     key.to.less == meant.to.less && same(key.pace, meant.pace) && key.pace_per == meant.pace_per &&
                     same(key.held, meant.held) && same(key.back, meant.back) && key.curve == meant.curve,
                 its + ": its key " + std::to_string(k));
        }
        for (int o = 0; o < one.outs.count; ++o) {
            const play::Out &out = one.outs[o], &meant = other.outs[o];
            need(out.channel == meant.channel && out.mix == meant.mix && same(out.times, meant.times) &&
                     out.less == meant.less,
                 its + ": its out " + std::to_string(o));
        }
    }
}
[[maybe_unused]] const OwnEffect& kept(const OwnEffect& one)
{
    return one;
}
[[maybe_unused]] OwnEffect kept(const EffectSaid& one)
{
    return one.kept();
}
// The effects of the build, in its order, by the names that the pack has for them. All but those that no eye of the
// pack can show, because it does not list what they ask for.
template <typename Kept>
void same_effects(const Pack<Kept>& pack)
{
    need(pack.effects.given, "the file has effects of its own");
    std::size_t next = 0;
    int place        = 0;
    const auto look  = [&]<typename Kind>(const Kind*) {
        const std::string name(name_in(EYES_TEXT(EYES_EFFECTS), place++));
        if constexpr (requires { Kind::Description; }) {
            const play::Effect& meant = Kind::Description;
            if (asked_in(TagWords, meant.fits.tags) & NoTag) return;
            need(next < pack.effects.effects.size(), "the file has the effect " + name);
            const OwnEffect its = kept(pack.effects.effects[next++]);
            need(name == its.effect.name, "the effect " + name + " is in its place");
            need(its.tags == asked_in(TagWords, meant.fits.tags), name + ": the tags that it asks for");
            // It goes with the same one, if the pack has that.
            const int with = meant.joins ? Effects().named(meant.joins) : Effects::None;
            need(with < 0 ? its.effect.joins == nullptr
                          : its.effect.joins && name_in(EYES_TEXT(EYES_EFFECTS), with) == its.effect.joins,
                 name + ": what it goes with");
            same_effect(its.effect, meant, name);
            need(!play::broken(its.effect), name + " can be played");
        }
    };
    [&]<typename... Kinds>(const std::tuple<Kinds...>*) {
        (look(static_cast<const Kinds*>(nullptr)), ...);
    }(static_cast<const Effects::Roster*>(nullptr));
    need(next == pack.effects.effects.size() && next == pack.sizes.effects, "and no other effect");
}

// The changes of the build, in its order, by the names of its list.
void same_changes(const OwnChanges& own, const Sizes& sizes)
{
    using changes::Roster;
    need(own.changes.size() == std::size_t(Roster::Count) && sizes.changes == Roster::Count,
         "the file has the changes of the pack, at the pace of their cost");
    need(own.common == name_in(EYES_TEXT(EYES_CHANGES), Roster::Count - 1),
         "the last one of the list is for every two eyes");
    for (int i = 0; i < Roster::Count; ++i) {
        const OwnChange& its = own.changes[std::size_t(i)];
        const std::string which(its.name);
        need(which == name_in(EYES_TEXT(EYES_CHANGES), i), "the change " + which + " is in its place");
        need(its.asked, which + ": the engine knows which eyes it is for");
        const Change &a = its.how, &b = *Roster::All[std::size_t(i)];
        const auto piece = [](Span one, Span other) { return same(one.from, other.from) && same(one.to, other.to); };
        need(same(a.turn, b.turn) && same(a.pace, b.pace) && same(a.bounce, b.bounce) && same(a.pull, b.pull) &&
                 same(a.flare, b.flare) && same(a.shutter, b.shutter) && same(a.smear, b.smear) &&
                 same(a.dissolve, b.dissolve) && same(a.swell, b.swell) && same(a.swing, b.swing) &&
                 same(a.dark, b.dark) && same(a.pupil, b.pupil) && a.colours == b.colours && a.in_place == b.in_place,
             which + ": its numbers");
        need(piece(a.morph, b.morph) && piece(a.rings, b.rings) && piece(a.swollen, b.swollen) &&
                 piece(a.guests, b.guests) && piece(a.spread, b.spread) && piece(a.sink, b.sink) &&
                 piece(a.darkened, b.darkened),
             which + ": its pieces of the way");
        need(needs_of(a) == Roster::at(i, Way::Forward, true).needs,
             which + ": what it needs follows from its numbers");
    }
}

// The engine finds out by the place of the points whether one eye has the outline of another.
std::vector<int> shared(const std::vector<const EyeDesign*>& eyes)
{
    std::vector<const int16_t*> seen;
    std::vector<int> found;
    for (const EyeDesign* eye : eyes)
        for (const auto& shapes : {eye->contours, eye->lights})
            for (const Contour& contour : shapes) {
                const auto at = std::find(seen.begin(), seen.end(), contour.points);
                found.push_back(int(at - seen.begin()));
                if (at == seen.end()) seen.push_back(contour.points);
            }
    return found;
}

// A room as an app gives it, and not a byte more: so the address sanitizer sees whoever writes beyond it.
struct Room {
    std::unique_ptr<std::byte[]> all;
    std::size_t size = 0;

    explicit Room(std::size_t size) : all(new std::byte[size]), size(size) {}
    std::span<std::byte> span()
    {
        return {all.get(), size};
    }
};

template <typename Kept>
void there_and_back(const std::vector<uint8_t>& bytes, const Compiled& from)
{
    std::size_t needs = 0;
    const Fault fault = check<Kept>(bytes, &needs);
    char text[200];
    tell(fault, text, sizeof text);
    need(!fault, std::string("the pack is sound: ") + text);
    Room room(needs), small(needs - 1);
    Pack<Kept> pack;
    need(read(bytes, small.span(), pack).what == Wrong::Room, "a room that is too small is refused");
    need(!read(bytes, room.span(), pack), "the pack is read");

    const auto& eyes = pack.eyes.eyes;
    need(eyes.size() == from.eyes.size() && pack.eyes.first == FirstEye, "all eyes are there, and the first is the first");
    std::vector<const EyeDesign*> before, after;
    for (std::size_t i = 0; i < eyes.size(); ++i) {
        const std::string which(from.eyes[i].id);
        if constexpr (std::is_same_v<Kept, Eye>) {
            need(eyes[i].id == from.eyes[i].id, which + ": what it is known by");
            need(eyes[i].look == from.eyes[i].look && eyes[i].character == from.eyes[i].character,
                 which + ": its style and its character");
            after.push_back(&eyes[i].design);
        } else {
            after.push_back(&eyes[i]);
        }
        before.push_back(&from.eyes[i].design);
        same_eye(*before.back(), *after.back(), which);
    }
    need(shared(before) == shared(after), "eyes that have an outline together have it together in the bytes too");
    same_parts(pack);
    same_effects(pack);
    same_changes(pack.changes, pack.sizes);
    need(pack.about.title == from.pack.about.title && pack.about.credits == from.pack.about.credits &&
             pack.about.author.empty(), "the texts about the pack");
    if constexpr (std::is_same_v<Kept, EyeDesign>)
        std::printf(
            "%zu eyes, %zu outlines, %zu looks, %zu characters, %zu effects: %zu bytes, and a room of %zu bytes here\n",
            eyes.size(), pack.outlines.points.size() / NumbersEach, pack.looks.looks.size(),
            pack.characters.characters.size(), pack.effects.effects.size(), bytes.size(), needs);
    else need(write(pack) == bytes, "what was read is written as the same bytes");
}

void as_text(const std::vector<uint8_t>& bytes, const Compiled& from)
{
    const std::string text = to_json(bytes);
    std::string wrong;
    const auto again = from_json(text, wrong);
    need(again.has_value(), "the JSON of a pack is read: " + wrong);
    need(*again == bytes, "a pack as JSON and back is the same bytes");
    for (const Eye& eye : from.eyes)
        need(text.find('"' + std::string(eye.design.name) + '"') != std::string::npos, "the JSON has the names of the eyes");

    // The same text as somebody else may write it: letters by their numbers, other spaces, and fields in another order.
    std::string other = text;
    const auto change = [&](const std::string& what, const std::string& to) {
        const auto at = other.find(what);
        need(at != std::string::npos, "the JSON has " + what);
        other.replace(at, what.size(), to);
    };
    change("写轮眼", "\\u5199\\u8f6e\\u773C");
    change("\"title\": ", "\t\"title\"\r\n:");
    change("\n    \"author\": \"\",", "");
    change("\n    \"tool\": \"\"", "\n    \"tool\": \"\", \"author\": \"\"");
    need(from_json(other, wrong) == bytes, "a text that is written in another way is the same pack: " + wrong);

    const auto refused = [&](const std::string& what, const std::string& to, const std::string& why) {
        other = text, wrong.clear();
        change(what, to);
        need(!from_json(other, wrong) && wrong.find(why) != std::string::npos, "it says what is wrong: " + why + ", and not " + wrong);
    };
    refused("\"title\"", "\"titel\"", "about has no field titel");
    refused("\"title\"", "\"author\"", "about has the field author twice");
    refused("\"sizes\"", "\"size\"", "a pack has no record size");
    refused("\"first\": ", "\"first\": 7000", "fits");
    refused("\"colours\": [", "\"colours\": [1, ", "colours has another number of numbers");
    refused("\"colours\": [", "\"colours\": [x", "there must be a number");
    refused("\n}\n", "\n}}", "there is more behind the pack");
    // A text that ends anywhere is refused, and nothing beyond its end is read.
    for (std::size_t end = 0; end + 2 < text.size(); end += text.size() / 500 + 1) {
        const std::vector<char> cut(text.begin(), text.begin() + long(end));
        need(!from_json({cut.data(), cut.size()}, wrong), "a text that is cut short is refused");
    }
}

// The eyes of the programs on this computer come from a file (tools/eyes_pack/here.cpp): they are those of the table.
void shown(const Compiled& from)
{
    need(designs().size() == from.eyes.size(), "designs() has all eyes");
    std::vector<const EyeDesign*> compiled, read;
    for (std::size_t i = 0; i < from.eyes.size(); ++i) {
        compiled.push_back(&from.eyes[i].design), read.push_back(&designs()[i]);
        same_eye(*compiled.back(), *read.back(), std::string(from.eyes[i].id) + " in designs()");
        need(from.eyes[i].id == design_file(int(i)), "design_file() has the names of the files");
    }
    need(shared(compiled) == shared(read), "eyes that have an outline together have it together in designs() too");
}

// The file of the pack in the repository is what tools/eyes/write_packs.py makes of the pack as it is now: its eyes, the
// first of them, and all styles and characters. The texts are taken from the file, as only that tool knows them.
void the_file(const char* name)
{
    std::ifstream file(name, std::ios::binary);
    const std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    const std::string again = std::string(name) + ": run tools/eyes/write_packs.py, and commit what it writes";
    need(!bytes.empty(), "there is no " + again);
    std::size_t needs = 0;
    const Fault fault = check<Eye>(bytes, &needs);
    char text[200];
    tell(fault, text, sizeof text);
    need(!fault, std::string(text) + ", in " + again);
    Room room(needs);
    Pack<Eye> pack;
    need(!read(bytes, room.span(), pack), "the file is read");
    same_parts(pack);
    same_effects(pack);
    same_changes(pack.changes, pack.sizes);
    const Compiled now(pack.about);
    need(write(now.pack) == bytes, "the pack is another one than in " + again);
    // And the table that an engine draws from says of each eye what the build says of it.
    std::unique_ptr<Room> kept;
    Table table;
    need(!table.fill(bytes, [&](std::size_t size) {
             kept = std::make_unique<Room>(size);
             return kept->all.get();
         }), "the table is filled");
    need(table.eyes().size() == designs().size() && same(table.iris(), styles::All[0].iris_size),
         "the table has its eyes and the size of its iris");
    for (std::size_t i = 0; i < table.eyes().size(); ++i) {
        const EyeDesign &its = table.eyes()[i], &built = designs()[i];
        const std::string which = "the eye " + std::to_string(i);
        same_look(*table.look(its), styles::of(built), which + ", its look");
        same_character(*table.character(its), characters::of(built), characters::AllLists[characters::place_of(built)],
                       which + ", its character");
    }
    need(!pack.about.title.empty() && !pack.about.tool.empty(), "the file has a title, and says what wrote it");
}

}  // namespace

int main(int count, char** arguments)
{
    if (count > 1) the_file(arguments[1]);
    const Compiled from({.title = "写轮眼 · Ōtsutsuki", .author = {}, .licence = {}, .credits = "somebody\nand somebody else"});
    const std::vector<uint8_t> bytes = write(from.pack);
    // The head asks for no more words than the effects need: an engine that is older than a word reads all other packs.
    uint32_t words = 0;
    std::memcpy(&words, bytes.data() + 16, sizeof words);
    uint32_t needs = 1;
    for (const auto& effect : from.pack.effects.effects)
        for (const auto& track : effect.kept().effect.tracks)
            for (const auto& out : track.outs)
                needs = std::max(needs, play::ink_of(out.channel) > 0 ? 3u : play::widens(out.channel) ? 2u : 1u);
    need(words == needs, "the head says which words the effects need, and not " + std::to_string(words));
    shown(from);
    there_and_back<EyeDesign>(bytes, from);
    there_and_back<Eye>(bytes, from);
    as_text(bytes, from);
}
