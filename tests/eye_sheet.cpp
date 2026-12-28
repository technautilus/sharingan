/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The sheet of every eye of a pack: what it does and how it looks in this build, and what nobody has chosen for it.
//
//     eye_sheet_pack_<name>                  the sheets of all eyes, and then what was found
//     eye_sheet_pack_<name> tanjiro          the sheet of one eye, and what was found
//     eye_sheet_pack_<name> found            only what was found
//
// Everything here is read from the values of the build, or tried out with the code of the engine: no file is read as
// text. What was found is one line each, and says what is wrong or left out, and what to write instead:
//
//     refused: ...    the pack is not finished. The program ends with 1: python3 tools/check.py sheets asks for this.
//     left out: ...   a number or a list that no file of the pack says, with the line that would say it. The eye has
//                     that of the engine. Or eyes for which the pack names no change that they may have.
//     shared: ...     eyes that behave alike. Whether they are the same person is for the maker to say.
//
// eye_sheet_pack_<name> numbers prints one line for each character, its file, its numbers and its effects: by these
// lines check.py finds two packs that have one character under two names.
//
// eye_sheet_pack_<name> shaken says only which character does not say what it does when the watch is shaken, and ends
// with 1 if there is one. The tests ask this of every pack.
//
// eye_sheet_given_characters idle tries out which numbers count for nothing: see Idle.
//
// The pack is read once before choice.h reads it: only here can be told what a pack leaves out from what it says.
#ifdef EYES_PACK
#define EYES_SHEET_QUOTE(text) #text
// clang-format off: a path has no spaces.
#define EYES_SHEET_PACK(name) EYES_SHEET_QUOTE(apps/app_eyes/packs/name/pack.h)
// clang-format on
#include EYES_SHEET_PACK(EYES_PACK)
#endif
#if defined(EYES_CHARACTER) || defined(EYES_BUILD_CHARACTER) || !defined(EYES_PACK)
#define EYES_SHEET_CHARACTER true
#else
#define EYES_SHEET_CHARACTER false
#endif
#if defined(EYES_STYLE) || defined(EYES_BUILD_STYLE) || !defined(EYES_PACK)
#define EYES_SHEET_STYLE true
#else
#define EYES_SHEET_STYLE false
#endif
#if defined(EYES_KINDS) || !defined(EYES_PACK)
#define EYES_SHEET_KINDS true
#else
#define EYES_SHEET_KINDS false
#endif
#include "eye_habit_ranges.h"
#include "eye_unfit.h"
#include "../main/apps/app_eyes/changes/changes.h"
#include "../main/apps/app_eyes/characters/characters.h"
#include "../main/apps/app_eyes/effects/effects.h"
#include "../main/apps/app_eyes/engine/model/life.h"
#include "../main/apps/app_eyes/styles/styles.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace sheet {

using namespace eyes;

// A number as a file of characters/ or styles/ writes it.
std::string written(float number)
{
    char text[32];
    std::snprintf(text, sizeof(text), "%.7g", double(number));
    std::string said = text;
    if (said.find_first_of(".e") == std::string::npos) said += ".0";
    return said + "f";
}
std::string written(uint32_t number)
{
    return std::to_string(number);
}
std::string written(uint8_t number)
{
    return written(uint32_t(number));
}
std::string written(bool flag)
{
    return flag ? "true" : "false";
}
// A name of engine/kinds/events.h. The other answers are rows of a table: row(), below.
std::string written(Sign sign)
{
    switch (sign) {
        case Sign::None:
            return "Sign::None";
        case Sign::Spiral:
            return "Sign::Spiral";
        case Sign::Cross:
            return "Sign::Cross";
        case Sign::Pinpoint:
            return "Sign::Pinpoint";
    }
    return "?";
}
std::string written(Rgb colour)
{
    return "{" + std::to_string(colour.r) + ", " + std::to_string(colour.g) + ", " + std::to_string(colour.b) + "}";
}

// One number of a character or a style, as it is seen from the namespace of a file.
struct Said {
    const void* place;  // Where it is written: in that file, or in the one that it has it from.
    std::string line;   // The line of C++ that says it.
    std::string text;   // What it is.
    std::string name;
    bool nothing                     = false;  // It is 0, or black.
    std::vector<std::string> names   = {};     // Of a list, of effects, of changes or of what it never does: what stands in it.
};
using All = std::vector<Said>;

template <typename Type>
std::string written_or(const Type& name, const char* own)
{
    if constexpr (requires { written(name); })
        return written(name);
    else
        return own;
}
// `own` is what the engine has for it, as it is written there. A file may write a number in another type than its field
// has, such as an int or a bool for a uint32_t. The place is that of the number in the file: a copy in the type of the
// field would have none.
template <typename Type, typename Number>
Said said(const Number& number, const char* type, const char* name, const char* own, const char* text)
{
    const std::string begins = std::string("inline constexpr ") + type + " " + name + " = ";
    // One of several names, as Does::Fight. The engine's word serves for a name that nobody has written down here.
    if constexpr (std::is_enum_v<Type>)
        return {&number, begins + written_or(Type(number), own) + ";", text, name, false};
    else
        return {&number, begins + written(Type(number)) + ";", text, name,
                written(Type(number)) == written(Type{})};
}

// Its answers: engine/kinds/events.h.
std::string row(On on, const std::string& does, const std::string& effects = "")
{
    return "{On::" + std::string(EventNames[int(on)]) + ", Does::" + does +
           (effects.empty() ? "" : ", {" + effects + "}") + "}";
}
// A list of effects. The first name keeps its place, and the others always come in the same order: two files that say
// the same say it in the same words.
std::string written(std::span<const Listed> list)
{
    std::vector<std::string> all;
    for (const Listed& one : list) {
        std::string text = "{.effect = \"" + std::string(one.effect) + "\"";
        if (one.share != 1) text += ", .share = " + std::to_string(one.share);
        if (one.closes_of != 0) text += ", .closes_of = " + std::to_string(one.closes_of);
        all.push_back(text + "}");
    }
    if (!all.empty()) std::sort(all.begin() + 1, all.end());
    std::string line;
    for (const std::string& one : all) line += (line.empty() ? "" : ", ") + one;
    return line;
}
// The row that says how it answers: one of its own, or of the pack, or that of nobody. `own` and `pack` are the tables
// as they are seen from the namespace of a file, and are the same one if that has none.
const Event& row_of(On on, std::span<const Event> own, std::span<const Event> pack)
{
    for (const std::span<const Event> rows : {own, pack}) {
        if (rows.data() == characters::Events) break;
        for (const Event& one : rows)
            if (one.on == on) return one;
    }
    return Nobody[on];
}
// The numbers and the lists, and with them the other rows of the table: that of the tap is a list, and what it does by
// itself is told by GestureOf.
All with_rows(All all, std::span<const Event> own, std::span<const Event> pack)
{
    static constexpr std::pair<On, const char*> Told[] = {
        {On::Finger, "What it does under a finger if its pattern does not turn"},
        {On::AfterFinger, "What it does when the finger has gone"},
        {On::ShakeLight, "What it does while the watch is shaken"},
        {On::AfterShakeLight, "What it does when the shaking is over"},
        {On::ShakeHard, "What it does from the moment the shaking has been hard for a while, until it is over"},
        {On::AfterShakeHard, "What it does when the shaking is over and has been hard"}};
    for (const auto& [on, text] : Told) {
        const Event& said = row_of(on, own, pack);
        std::vector<std::string> names;
        for (const Listed& one : said.list()) names.emplace_back(one.effect);
        all.push_back({&said, row(on, std::string(AnswerNames[int(said.does)]), written(said.list())), text,
                       std::string(EventNames[int(on)]), on == On::AfterFinger && said.does == Does::Nothing, names});
    }
    // Its own power at rest, if that is another one than at a tap.
    for (const std::span<const Event> rows : {own, pack}) {
        const Event& rest = row_of(On::Rest, rows, rows);
        if (rest.does == Does::Nothing && &rest == &Nobody[On::Rest]) continue;
        for (const Event& one : rows)
            if (one.on == On::Rest && one.does == Does::Power)
                all.push_back({&one, row(On::Rest, "Power", written(one.list())), "Its power by itself: CastEvery", "Rest",
                               false});
        break;
    }
    return all;
}

// What a file writes for it: the name of a number, or the event of a row.
std::string shown(const Said& one)
{
    return one.line.starts_with("{On::") ? one.line.substr(1, one.line.find(',') - 1) : one.name;
}

// The row of the tap. The first name of a power is the signature of the eye.
Said said_power(std::span<const Event> own, std::span<const Event> pack)
{
    const Event& tap                   = row_of(On::Tap, own, pack);
    static constexpr Listed None[]     = {{NoEffect}};
    const std::span<const Listed> list = tap.does == Does::Power ? tap.list() : std::span<const Listed>(None);
    std::vector<std::string> names;
    for (const Listed& one : list) names.emplace_back(one.effect);
    return {&tap,
            row(On::Tap, std::string(AnswerNames[int(tap.does)]), written(tap.list())),
            "What its power shows, and how often: \"every\" is every effect of the pack, each as often as the others",
            "Effects",
            false,
            names};
}

// The changes that it names for itself, in their order: that is the one in which they are asked.
template <std::size_t count>
Said said(const Named (&list)[count])
{
    std::vector<std::string> names;
    std::string line;
    for (const Named& one : list) {
        line += (line.empty() ? "{\"" : ", {\"") + std::string(one.change) + "\"}";
        names.emplace_back(one.change);
    }
    return {&list,
            "inline constexpr Named Changes[] = {" + line + "};",
            "Its own change into the next eye, by the names of EYES_CHANGES: \"none\" is what the pack says of two "
            "such eyes",
            "Changes",
            count == 1 && list[0].change == NoChange,
            names};
}

// The list of what it never does.
template <typename Word, std::size_t count>
Said said_never(const Word (&list)[count])
{
    Said all{&list, "", "", "Never"};
    for (const std::string_view word : list)
        if (!word.empty()) all.names.emplace_back(word);
    return all;
}

// The two that are no plain number are copied from the file of another part, and not from a line.
#define EYES_HABIT_SAID(number, type, name, Name, own, unit, least, greatest, text) \
    ::sheet::said<type>(Name, #type, #Name, #own, text),
#define EYES_STYLE_SAID(number, type, name, Name, own, read, unit, least, greatest, text) \
    ::sheet::said<type>(Name, #type, #Name, #own, text),
#define EYES_HABITS_SAID()                                                                                   \
    ::sheet::All                                                                                             \
    {                                                                                                        \
        {&Powers, "inline constexpr Power Powers[] = {...};",                                                \
         "What the power costs the lids, a line for each kind of eye: as in characters/uchiha.h", "Powers"}, \
            ::sheet::said_power(Events, ::eyes::characters::pack::Events), ::sheet::said(Changes),           \
            ::sheet::said_never(Never), EYES_HABITS(EYES_HABIT_SAID)                                         \
    }
#define EYES_ANSWERS_SAID() ::sheet::with_rows(EYES_HABITS_SAID(), Events, ::eyes::characters::pack::Events)
#define EYES_STYLES_SAID()                                                                       \
    ::sheet::All                                                                                 \
    {                                                                                            \
        {&Shape, "inline constexpr Outline Shape = {...};",                                      \
         "The outline of the lids, two corners and seven arcs: as in styles/uchiha.h", "Shape"}, \
            EYES_STYLE_NUMBERS(EYES_STYLE_SAID)                                                  \
    }

}  // namespace sheet

// The numbers as each file of the build sees them: the engine, the pack, and the place 1 to 32 of a line for single
// eyes. A place that the pack does not use sees those of the pack. `say` is the name of one of the two macros above.
#define EYES_SHEET_PLACES(say)                                                                                       \
    namespace pack {                                                                                                 \
    inline sheet::All seen()                                                                                         \
    {                                                                                                                \
        return say();                                                                                                \
    }                                                                                                                \
    EYES_SHEET_PLACE(1, say)                                                                                         \
    EYES_SHEET_PLACE(2, say)                                                                                         \
    EYES_SHEET_PLACE(3, say)                                                                                         \
    EYES_SHEET_PLACE(4, say)                                                                                         \
    EYES_SHEET_PLACE(5, say)                                                                                         \
    EYES_SHEET_PLACE(6, say)                                                                                         \
    EYES_SHEET_PLACE(7, say)                                                                                         \
    EYES_SHEET_PLACE(8, say)                                                                                         \
    EYES_SHEET_PLACE(9, say)                                                                                         \
    EYES_SHEET_PLACE(10, say)                                                                                        \
    EYES_SHEET_PLACE(11, say)                                                                                        \
    EYES_SHEET_PLACE(12, say)                                                                                        \
    EYES_SHEET_PLACE(13, say)                                                                                        \
    EYES_SHEET_PLACE(14, say)                                                                                        \
    EYES_SHEET_PLACE(15, say)                                                                                        \
    EYES_SHEET_PLACE(16, say)                                                                                        \
    EYES_SHEET_PLACE(17, say)                                                                                        \
    EYES_SHEET_PLACE(18, say)                                                                                        \
    EYES_SHEET_PLACE(19, say)                                                                                        \
    EYES_SHEET_PLACE(20, say)                                                                                        \
    EYES_SHEET_PLACE(21, say)                                                                                        \
    EYES_SHEET_PLACE(22, say)                                                                                        \
    EYES_SHEET_PLACE(23, say)                                                                                        \
    EYES_SHEET_PLACE(24, say)                                                                                        \
    EYES_SHEET_PLACE(25, say)                                                                                        \
    EYES_SHEET_PLACE(26, say)                                                                                        \
    EYES_SHEET_PLACE(27, say)                                                                                        \
    EYES_SHEET_PLACE(28, say)                                                                                        \
    EYES_SHEET_PLACE(29, say)                                                                                        \
    EYES_SHEET_PLACE(30, say)                                                                                        \
    EYES_SHEET_PLACE(31, say)                                                                                        \
    EYES_SHEET_PLACE(32, say)                                                                                        \
    }                                                                                                                \
    inline sheet::All seen_by_engine()                                                                               \
    {                                                                                                                \
        return say();                                                                                                \
    }                                                                                                                \
    inline constexpr int Places = 33; /* That of the pack, and 32 for single eyes. */                                \
    inline sheet::All seen_by(int place)                                                                             \
    {                                                                                                                \
        using See                         = sheet::All (*)();                                                        \
        static constexpr See See_[Places] = {                                                                        \
            pack::seen,          pack::slot_1::seen,  pack::slot_2::seen,  pack::slot_3::seen,  pack::slot_4::seen,  \
            pack::slot_5::seen,  pack::slot_6::seen,  pack::slot_7::seen,  pack::slot_8::seen,  pack::slot_9::seen,  \
            pack::slot_10::seen, pack::slot_11::seen, pack::slot_12::seen, pack::slot_13::seen, pack::slot_14::seen, \
            pack::slot_15::seen, pack::slot_16::seen, pack::slot_17::seen, pack::slot_18::seen, pack::slot_19::seen, \
            pack::slot_20::seen, pack::slot_21::seen, pack::slot_22::seen, pack::slot_23::seen, pack::slot_24::seen, \
            pack::slot_25::seen, pack::slot_26::seen, pack::slot_27::seen, pack::slot_28::seen, pack::slot_29::seen, \
            pack::slot_30::seen, pack::slot_31::seen, pack::slot_32::seen};                                          \
        return See_[place]();                                                                                        \
    }
#define EYES_SHEET_PLACE(place, say) \
    namespace slot_##place           \
    {                                \
        inline sheet::All seen()     \
        {                            \
            return say();            \
        }                            \
    }

namespace eyes::characters {
EYES_SHEET_PLACES(EYES_ANSWERS_SAID)
}
namespace eyes::styles {
EYES_SHEET_PLACES(EYES_STYLES_SAID)
}

namespace sheet {

// A name of a file, without the folders before it.
std::string tail(std::string_view path)
{
    return std::string(path.substr(path.rfind('/') + 1));
}

// One of the two that an eye has from a file: its character, or its style.
struct Shelf {
    const char *one, *folder;         // "character", "characters/"
    const char *whole, *beside;       // The two lines of a pack that name it.
    std::string_view named, singles;  // What stands in them.
    bool given;                       // Whether the pack has the first of them.
    int count;
    All (*seen_by)(int);
    All (*engine)();

    // The file at a place: 0 is that of the pack.
    std::string file(int place) const
    {
        std::string_view list = singles;
        if (place == 0) return tail(named);
        for (; place > 0; --place) list.remove_prefix(list.find('(') + 1);
        return tail(name_in(list.substr(0, list.find(')')), 0));
    }
    std::string path(int place) const
    {
        return folder + file(place) + ".h";
    }
    // The numbers at a place, and for each of them who has said it.
    enum class Who { Itself, Pack, Nobody };
    std::vector<std::pair<Said, Who>> numbers(int place) const
    {
        const All seen = seen_by(place), pack = seen_by(0), engines = engine();
        std::vector<std::pair<Said, Who>> all;
        for (std::size_t i = 0; i < seen.size(); ++i) {
            if (seen[i].name == "Never") continue;  // An eye may have none.
            const bool packs = seen[i].place == pack[i].place;
            // What a pack has that names none, it has not chosen either.
            const bool nobody = seen[i].place == engines[i].place || (packs && !given);
            all.emplace_back(seen[i], nobody ? Who::Nobody : packs && place > 0 ? Who::Pack : Who::Itself);
        }
        return all;
    }
};

// The part that a pack has which names none.
constexpr bool plain(std::string_view name)
{
    return name == "plain";
}
#ifdef EYES_CHARACTERS
constexpr std::string_view SingleCharacters = EYES_TEXT(EYES_CHARACTERS);
#else
constexpr std::string_view SingleCharacters = "";
#endif
#ifdef EYES_STYLES
constexpr std::string_view SingleStyles = EYES_TEXT(EYES_STYLES);
#else
constexpr std::string_view SingleStyles = "";
#endif
static_assert(characters::All.size() <= characters::Places && styles::All.size() <= styles::Places);
const Shelf Characters = {"character",
                          "characters/",
                          "EYES_CHARACTER",
                          "EYES_CHARACTERS",
                          EYES_TEXT(EYES_CHARACTER),
                          SingleCharacters,
                          EYES_SHEET_CHARACTER && !plain(EYES_TEXT(EYES_CHARACTER)),
                          int(characters::All.size()),
                          characters::seen_by,
                          characters::seen_by_engine};
const Shelf Styles     = {"style",
                          "styles/",
                          "EYES_STYLE",
                          "EYES_STYLES",
                          EYES_TEXT(EYES_STYLE),
                          SingleStyles,
                          EYES_SHEET_STYLE && !plain(EYES_TEXT(EYES_STYLE)),
                          int(styles::All.size()),
                          styles::seen_by,
                          styles::seen_by_engine};

std::string joined(const std::vector<std::string>& names)
{
    std::string list;
    for (const std::string& name : names) list += (list.empty() ? "" : ", ") + name;
    return list;
}
// The names of eyes in a line: a few, and how many more.
std::string eyes_of(const std::vector<std::string>& names)
{
    constexpr std::size_t Told = 6;
    if (names.size() == designs().size() && names.size() > 1) return "all eyes";
    if (names.size() <= Told + 1) return joined(names);
    return joined({names.begin(), names.begin() + Told}) + " and " + std::to_string(names.size() - Told) + " more";
}

// The eyes that have what stands at a place of a line, by the names of their files.
template <typename Wearers>
std::vector<std::string> wearers(const Wearers& worn, int place)
{
    std::vector<std::string> names;
    for (int eye = 0; eye < int(designs().size()); ++eye)
        if (worn.of[eye] == place) names.push_back(design_file(eye));
    return names;
}

void line(const char* what, const std::string& says)
{
    std::printf("  %-12s%s\n", what, says.c_str());
}

std::string part(float number)
{
    char text[32];
    std::snprintf(text, sizeof(text), "%.3g", double(number));
    return text;
}

// One of the lists of a character, as it says it or has it.
Said said_at(int place, std::string_view name)
{
    for (const Said& one : Characters.seen_by(place))
        if (one.name == name) return one;
    return {};
}
const Said never(int eye)
{
    return said_at(characters::Worn_by.of[eye], "Never");
}

// What the uses of its power show. They are thrown with the dice of the engine and not worked out: so a rule that
// the engine gets is in the sheet without a line here.
constexpr int Uses = 20000;
std::array<int, Effects::Count> shown_by(const EyeDesign& eye)
{
    static const Effects all;
    std::array<int, Effects::Count> seen{};
    Dice dice(1);
    int8_t last = Effects::None;
    for (int use = 0; use < Uses; ++use) {
        const Effects::Program program = all.pick(eye, On::Tap, last, dice);
        if (program.count > 0) last = program.parts[0].effect;
        for (int i = 0; i < program.count; ++i) ++seen[program.parts[i].effect];
    }
    return seen;
}
// An effect by the name that a pack has for it.
std::string effect(int which)
{
    return std::string(name_in(EYES_TEXT(EYES_EFFECTS), which));
}
void effects(const EyeDesign& eye)
{
    const std::array<int, Effects::Count> seen = shown_by(eye);
    std::vector<std::string> shown, idle;
    for (int i = 0; i < Effects::Count; ++i) {
        if (seen[i] > 0)
            shown.push_back(effect(i) + " " + std::to_string((seen[i] * 100 + Uses / 2) / Uses));
        else
            idle.push_back(effect(i));
    }
    line("effects", shown.empty() ? "none" : joined(shown) + "  (in so many of 100 uses of its power)");
    if (!idle.empty()) line("", "built, but never seen in this eye: " + joined(idle));
}
// And its gestures, which it makes by itself or as an answer: how often each comes in so many.
std::array<int, Effects::Count> made_at(const EyeDesign& eye, On on)
{
    static const Effects all;
    std::array<int, Effects::Count> seen{};
    if (on == On::Rest && characters::of(eye).gesture_of == 0) return seen;
    Dice dice(1);
    for (int use = 0; use < Uses; ++use)
        if (const int which = all.one(eye, on, Does::Gesture, dice); which != Effects::None) ++seen[which];
    return seen;
}
std::array<int, Effects::Count> made_by(const EyeDesign& eye)
{
    std::array<int, Effects::Count> all{};
    for (int i = 0; i < EventCount; ++i) {
        const auto seen = made_at(eye, On(i));
        for (int k = 0; k < Effects::Count; ++k) all[k] += seen[k];
    }
    return all;
}
void gestures(const EyeDesign& eye)
{
    static const Effects all;
    std::vector<std::pair<std::string, std::string>> told;  // What it makes, and at which events.
    for (int i = 0; i < EventCount; ++i) {
        const auto seen = made_at(eye, On(i));
        std::vector<std::string> made, light;
        for (int k = 0; k < Effects::Count; ++k) {
            if (seen[k] > 0) made.push_back(effect(k) + " " + std::to_string((seen[k] * 100 + Uses / 2) / Uses));
            if (seen[k] > 0 && all[k].glows()) light.push_back(effect(k));
        }
        if (made.empty()) continue;
        const std::string text = joined(made) + "  (in so many of 100)" +
                                 (light.empty() ? "" : "; with light: " + joined(light));
        const auto same = std::find_if(told.begin(), told.end(), [&](const auto& one) { return one.first == text; });
        if (same == told.end())
            told.emplace_back(text, EventNames[i]);
        else
            same->second += ", " + std::string(EventNames[i]);
    }
    for (std::size_t i = 0; i < told.size(); ++i)
        line(i == 0 ? "gestures" : "", (told.size() > 1 ? told[i].second + ": " : "") + told[i].first);
}
// What people know an eye by: the first name on the list of its character, whatever its share is. Nothing if the list
// has no name of its own.
std::string signature(int place)
{
    const std::vector<std::string> names = said_at(place, "Effects").names;
    return names.empty() || names[0] == EveryEffect || names[0] == NoEffect ? "" : names[0];
}

// What an eye that nobody touches does in ten minutes, told from its poses alone.
struct Lived {
    int blinks = 0, glances = 0, away = 0, stares = 0, light = 0, power = 0;
};
Lived lived(const EyeDesign& eye)
{
    constexpr float Refresh = 0.016822f, Minutes = 10.0f;
    const Style& style = styles::of(eye);
    Life life(1);
    life.be(eye);
    Lived seen;
    bool shut = false, stares = false, lit = false, uses = false;
    // A look that wanders is longer on its way than a jump, unless this eye jumps slowly: then no jump takes longer
    // than the one from one side to the other. One that never loses interest has only jumps.
    const Habits& habits = life.habits();
    const float longest  = std::max(0.5f, habits.jump_least + habits.jump_each * 2.0f * style.look_wide);
    float moves          = 0.0f;  // Seconds that its look is on the way.
    // Where it is, and where the last way ended: a tiny jump beside you is no second glance.
    Look look{0.0f, 0.0f}, from{0.0f, 0.0f};
    // Counts the beginning of something, and not every picture of it.
    const auto begins = [](bool& was, bool is) { return !std::exchange(was, is) && is; };
    for (float time = 0.0f; time < Minutes * 60.0f; time += Refresh) {
        life.update(Refresh, true);
        const Pose pose  = life.pose();
        const bool power = life.casting();
        seen.power += begins(uses, power);
        seen.blinks += begins(shut, pose.upper > 0.99f);
        seen.light += begins(lit, pose.glow > 0.0f && !power);
        const bool nearer = pose.near > 0.5f * life.habits().stare_near && life.habits().stare_near > 0.0f;
        const bool wide = life.awake() && style.upper_wide < style.upper_rest && pose.upper < style.upper_wide + 0.02f;
        seen.stares += begins(stares, (nearer || wide) && !power);
        // The tiny jumps with which it holds a point are no way.
        const float way = std::hypot(pose.look.x - look.x, pose.look.y - look.y);
        look            = pose.look;
        if (way > 0.0005f) {
            moves += Refresh;
        } else {
            if (std::max(habits.away_of, habits.away_most) > 0 && moves > longest)
                ++seen.away;
            else if (moves > 0.0f && std::hypot(look.x, look.y) > 0.1f &&
                     std::hypot(look.x - from.x, look.y - from.y) > 0.1f)
                ++seen.glances;
            moves = 0.0f, from = look;
        }
    }
    return seen;
}
// Whether it glows when it has been shaken: after a fight of three seconds, in the ten that follow.
bool glows_after_fight(const EyeDesign& eye)
{
    constexpr float Refresh = 0.016822f;
    Life life(1);
    life.be(eye);
    bool glows = false;
    for (float time = 0.0f; time < 13.0f; time += Refresh) {
        life.update(Refresh, true, time < 3.0f ? 1.0f : 0.0f);
        glows = glows || life.pose().glow > 0.0f;
    }
    return glows;
}

// How far its iris goes, from one end to the other, in pixels of the watch: while nobody touches it, and in a fight. It
// is taken from the poses, as LookWide alone says nothing: it is in parts of the iris, and the character takes a part
// of it.
struct Way {
    float wide = 0.0f, high = 0.0f;
};
Way way(const EyeDesign& eye, float shaken, float seconds)
{
    constexpr float Refresh = 0.016822f;
    Life life(1);
    life.be(eye);
    Look least{0.0f, 0.0f}, most{0.0f, 0.0f};
    for (float time = 0.0f; time < seconds; time += Refresh) {
        life.update(Refresh, true, shaken);
        const Look look = life.pose().look;
        least           = {std::min(least.x, look.x), std::min(least.y, look.y)},
        most            = {std::max(most.x, look.x), std::max(most.y, look.y)};
    }
    const float pixels = styles::of(eye).iris_size * Radius;
    return {(most.x - least.x) * pixels, (most.y - least.y) * pixels};
}
// The way to the sides as a part of the opening, from corner to corner, as far as the screen shows it.
float part_of(const EyeDesign& eye, const Way& way)
{
    const Style& style = styles::of(eye);
    const float pixels = style.iris_size * Radius;
    const float opening =
        std::min(style.shape.outer_x * pixels, Radius) - std::max(style.shape.inner_x * pixels, -Radius);
    return way.wide / opening;
}
std::string far(const EyeDesign& eye, const Way& way)
{
    return std::to_string(int(std::lround(way.wide))) + " of " + std::to_string(ScreenSize) +
           " pixels from side to side, " + std::to_string(int(std::lround(part_of(eye, way) * 100.0f))) +
           " hundredths of the opening; " + std::to_string(int(std::lround(way.high))) + " up and down";
}

std::string times(int count, const char* what)
{
    return std::string(what) + " " + (count == 0 ? "never" : std::to_string(count));
}

std::string change(int from, int to)
{
    const changes::Pick pick = changes::between(designs()[from], designs()[to]);
    const int place          = changes::Roster::place(pick.change);
    const std::string name(place < 0 ? "Dilate" : name_in(EYES_TEXT(EYES_CHANGES), place));
    return name + (characters::both_turn(designs()[from], designs()[to]) ? "" : " without a turn") +
           (place < 0 ? ", as the pack names none for them" : "");
}

// What it does under a finger, as somebody sees it: Touched and Turning in engine/model/life.h.
std::string under_finger(const EyeDesign& eye, const Habits& habits)
{
    if (habits.turns) {
        if (eye.upright == 0) return "turns its pattern, which stays as it is left";
        return "turns its pattern, which swings back upright, in " + std::to_string(eye.upright) +
               (eye.upright == 1 ? " position" : " positions");
    }
    std::string text = "?";
    switch (habits[On::Finger]) {
        case Does::Look:
            text = "looks at it and goes with it";
            break;
        case Does::Push:
            text = "is pushed along by it";
            break;
        default:
            text = "takes no notice of it";
            break;
    }
    if (habits[On::AfterFinger] == Does::Blink) text += ", blinks when it leaves";
    if (habits[On::AfterFinger] == Does::Gesture) text += ", makes a gesture when it leaves and was more than a tap";
    if (habits[On::AfterFinger] == Does::Power) text += ", uses its power when it leaves and was more than a tap";
    return text;
}

// Where the numbers of an eye come from.
std::string source(const Shelf& shelf, int place)
{
    if (place == 0 && !shelf.given) return "none: the pack names none, and nobody has chosen its numbers";
    const auto numbers = shelf.numbers(place);
    const auto by      = [&](Shelf::Who who) {
        return std::count_if(numbers.begin(), numbers.end(), [&](const auto& number) { return number.second == who; });
    };
    std::string text = shelf.path(place) + ": it says " + std::to_string(by(Shelf::Who::Itself)) + " of " +
                       std::to_string(numbers.size()) + " things";
    if (by(Shelf::Who::Pack) > 0) text += ", " + shelf.path(0) + " " + std::to_string(by(Shelf::Who::Pack));
    if (by(Shelf::Who::Nobody) > 0) text += ", nobody " + std::to_string(by(Shelf::Who::Nobody));
    return text;
}

void show(int number)
{
    const EyeDesign& eye = designs()[number];
    const Habits& habits = characters::of(eye);
    const Style& style   = styles::of(eye);
    const int count      = int(designs().size());
    std::printf("\n%s\n", design_file(number));
    line("character", source(Characters, characters::Worn_by.of[number]));
    line("style", source(Styles, styles::Worn_by.of[number]));
    if (eye.kind != NoKind) line("kind", std::string(word_in(KindWords, eye.kind)));
    line("next", "glance " + std::to_string(habits.glance_of) + ", look away " + std::to_string(habits.away_of) +
                     (habits.away_most > 0 ? " to " + std::to_string(habits.away_most) : "") + ", stare " +
                     std::to_string(habits.stare_of) + ", glow " + std::to_string(habits.ember_of) +
                     "  (of 100; else it blinks)");
    line("rests", part(habits.hold_from) + " to " + part(habits.hold_to) + " s before that");
    const Lived seen = lived(eye);
    line("10 minutes", times(seen.blinks, "blinks") + ", " + times(seen.glances, "glances") + ", " +
                           times(seen.away, "looks away") + ", " + times(seen.stares, "stares") + ", " +
                           times(seen.light, "glows") + ", " + times(seen.power, "uses its power"));
    line("iris goes", "in a look " + far(eye, way(eye, 0.0f, 600.0f)));
    line("", "shaken weakly " + far(eye, way(eye, std::max(0.3f, habits.fight_from), 10.0f)));
    line("", "shaken hard " + far(eye, way(eye, 1.0f, 60.0f)));
    const std::string known_by = signature(characters::Worn_by.of[number]);
    const bool silent          = said_at(characters::Worn_by.of[number], "Effects").names[0] == NoEffect;
    line("signature", !known_by.empty() ? known_by + ", the first name on its list"
                      : silent          ? "none: its power shows no effect"
                                        : "nobody has said one: its list is every effect of the pack");
    effects(eye);
    gestures(eye);
    const Power& power = habits.power(eye.kind);
    line("its power", std::string(power.tires ? "tires it" : "does not tire it") + ", opens its lids by " +
                          part(power.open) + ", pace " + part(power.pace));
    line("by itself", "power " +
                          (habits.stare_of == 0
                               ? "never"
                               : (habits.cast_of == 1 ? "after a stare"
                                                      : "after one of " + std::to_string(habits.cast_of) + " stares") +
                                     ", " + part(habits.cast_every) + " s apart or more") +
                          "; light " +
                          (habits.ember_of == 0 ? "never"
                                                : part(habits.ember_from) + " to " + part(habits.ember_to) + ", " +
                                                      part(habits.ember_every) + " s apart or more"));
    const auto answer = [&](const char* name) {
        const Said said        = said_at(characters::Worn_by.of[number], name);
        const std::string row  = said.line.substr(said.line.find("Does::"));
        const std::string does = row.substr(0, row.find_first_of(",}"));
        return (does == "Does::AsLight" ? "the same" : does) + (said.names.empty() ? "" : " of " + joined(said.names));
    };
    line("shaken", "lightly " + answer("ShakeLight") + ", then " + answer("AfterShakeLight") + "; hard " +
                       answer("ShakeHard") + ", then " + answer("AfterShakeHard"));
    line("finger", under_finger(eye, habits));
    line("turning", habits.turns == 0 ? "nothing turns its pattern" : "its power may turn its pattern");
    if (count > 1)
        line("next eye", change(number, (number + 1) % count) + ", into " + design_file((number + 1) % count));
    line("never", never(number).names.empty() ? "nothing is said" : joined(never(number).names));
    line("iris", part(style.iris_size) + " of the screen; lids rest at " + part(style.upper_rest) + " and " +
                     part(style.lower_rest) + "; it looks " + part(style.look_wide) + " aside, " + part(style.look_up) +
                     " up");
}

// Numbers of a character that count for nothing while another one says that the thing never happens: how long a stare
// lasts, in an eye that never stares. Nobody has to choose them, so they are not told. That they really count for
// nothing is tried out: idle_is_idle(), the test eye_sheet_test_idle.
struct Idle {
    bool (*never)(const Habits&);
    void (*stop)(Habits&);     // Makes it never happen.
    std::string_view numbers;  // As a file writes them.
    void (*start)(Habits&) = [](Habits&) {};  // Makes it happen, where the character of the watch does not do it.
};
constexpr float NoJump = 100.0f;  // Further than any look goes.
constexpr bool answers_with(const Habits& habits, Does answer)
{
    return habits[On::ShakeLight] == answer || habits[On::ShakeHard] == answer;
}
constexpr bool ends_with(const Habits& habits, Does end)
{
    return habits[On::AfterShakeLight] == end || habits[On::AfterShakeHard] == end;
}
constexpr void never_fights(Habits& habits)
{
    habits[On::ShakeLight] = Does::Unmoved, habits[On::ShakeHard] = Does::AsLight;
}
constexpr Idle Idles[] = {
    {[](const Habits& h) { return h.quick_of == 0; }, [](Habits& h) { h.quick_of = 0; }, "QuickFrom, QuickTo"},
    {[](const Habits& h) { return h.slow_of == 0; }, [](Habits& h) { h.slow_of = 0; }, "SlowFrom, SlowTo"},
    {[](const Habits& h) { return h.half_of == 0; }, [](Habits& h) { h.half_of = 0; }, "HalfFrom, HalfTo"},
    {[](const Habits& h) { return h.brief_of == 0; }, [](Habits& h) { h.brief_of = 0; }, "BriefFrom"},
    {[](const Habits& h) { return h.long_of == 0; }, [](Habits& h) { h.long_of = 0; }, "LongTo, LongTwiceOf"},
    {[](const Habits& h) { return h.blink_jump >= NoJump; }, [](Habits& h) { h.blink_jump = NoJump; },
     "BlinkDip, DipTime"},
    {[](const Habits& h) { return h.away_most == 0; }, [](Habits& h) { h.away_most = 0; }, "BoredAfter"},
    {[](const Habits& h) { return h.away_of == 0 && h.away_most == 0; }, [](Habits& h) { h.away_of = h.away_most = 0; },
     "AwayFrom, AwayTo, AwayHeldFrom, AwayHeldTo"},
    {[](const Habits& h) { return h.stare_of == 0; }, [](Habits& h) { h.stare_of = 0; },
     "StareFrom, StareTo, StareEvery, CastEvery, CastOf"},
    {[](const Habits& h) { return h.ember_of == 0; }, [](Habits& h) { h.ember_of = 0; },
     "EmberEvery, EmberFrom, EmberTo, EmberHeldFrom, EmberHeldTo, EmberOutFrom, EmberOutTo, EmberNarrow"},
    {[](const Habits& h) { return h.open_of == 0; }, [](Habits& h) { h.open_of = 0; }, "OpenLeast"},
    {[](const Habits& h) { return h.still_of == 0; }, [](Habits& h) { h.still_of = 0; }, "StillMost, StillHold"},
    {[](const Habits& h) { return h.open_of + h.still_of >= 100; }, [](Habits& h) { h.still_of = 100 - h.open_of; },
     "NarrowWeak, NarrowStrong, NarrowLeast"},
    // What shaking brings: engine/kinds/events.h.
    {[](const Habits& h) { return !answers_with(h, Does::Fight); }, never_fights,
     "FightNear, FightReach, FightLids, FightBall, FightHome, FightSlant"},
    {[](const Habits& h) { return !answers_with(h, Does::Dizzy) && !answers_with(h, Does::Disturbed); }, never_fights,
     "ShakenSlant", [](Habits& h) { h[On::ShakeLight] = Does::Disturbed, h.worry_most = h.anger_most = 1.0f; }},
    {[](const Habits& h) { return !answers_with(h, Does::Fight) && h.blow_tight == 0.0f; },
     [](Habits& h) { never_fights(h), h.blow_tight = 0.0f; }, "LockFrom, LockTo"},
    {[](const Habits& h) { return !ends_with(h, Does::Glare); },
     [](Habits& h) { h[On::AfterShakeLight] = Does::Blink, h[On::AfterShakeHard] = Does::AsLight; },
     "GlarePace, GlareFrom, GlareTo, GlareGlow"},
    // After a glare the eye is awake, and after its power if that takes up a lid that hangs.
    {[](const Habits& h) { return !ends_with(h, Does::Glare) && (h.droop == 0.0f || h.lift_at_power == 0.0f); },
     [](Habits& h) {
         h[On::AfterShakeLight] = Does::Blink, h[On::AfterShakeHard] = Does::AsLight;
         h.lift_at_power = 0.0f;
     },
     "AlertTime", [](Habits& h) { h.droop = 0.4f; }},
    // Only a lid that hangs can be taken up.
    {[](const Habits& h) { return h.droop == 0.0f; }, [](Habits& h) { h.droop = 0.0f; },
     "LiftAtTap, LiftAtPower, LiftInFight", [](Habits& h) { h.droop = 0.4f; }},
    {[](const Habits& h) { return !answers_with(h, Does::Fight) && !ends_with(h, Does::Glare); },
     [](Habits& h) {
         never_fights(h);
         h[On::AfterShakeLight] = Does::Blink, h[On::AfterShakeHard] = Does::AsLight;
     },
     "LiftInFight", [](Habits& h) { h.droop = 0.4f; }},
    {[](const Habits& h) { return !ends_with(h, Does::Gaze) && !ends_with(h, Does::Sleep); },
     [](Habits& h) { h[On::AfterShakeLight] = Does::Glare, h[On::AfterShakeHard] = Does::AsLight; },
     "AfterFrom, AfterTo", [](Habits& h) { h[On::AfterShakeLight] = Does::Sleep; }},
    {[](const Habits& h) {
         return h[On::ShakeHard] == Does::AsLight && h[On::AfterShakeHard] == Does::AsLight && h.spring_open == 0.0f &&
                h.blow_tight == 0.0f && h[On::ShakeLight] != Does::Dizzy && h[On::ShakeLight] != Does::Rocked;
     },
     [](Habits& h) {
         h[On::ShakeLight] = Does::Fight, h[On::ShakeHard] = Does::AsLight, h[On::AfterShakeHard] = Does::AsLight;
         h.spring_open = h.blow_tight = 0.0f;
     },
     "HardFrom", [](Habits& h) { h[On::ShakeHard] = Does::Unmoved; }},
    {[](const Habits& h) { return !answers_with(h, Does::Dizzy); }, never_fights, "Daze, SpinPace",
     [](Habits& h) { h[On::ShakeLight] = Does::Dizzy, h.daze = Sign::Spiral; }},
    {[](const Habits& h) { return !answers_with(h, Does::KnockedOut); }, never_fights, "KnockOut, KnockHeld",
     [](Habits& h) { h[On::ShakeHard] = Does::KnockedOut, h.knock_out = Sign::Cross; }},
    {[](const Habits& h) { return h.spring_open == 0.0f; }, [](Habits& h) { h.spring_open = 0.0f; }, "SpringHeld",
     [](Habits& h) { h[On::ShakeLight] = Does::Unmoved, h.spring_open = 1.0f; }},
    {[](const Habits& h) { return h.blow_tight == 0.0f; }, [](Habits& h) { h.blow_tight = 0.0f; }, "BlowGathers",
     [](Habits& h) { h[On::ShakeLight] = Does::Unmoved, h.blow_tight = 0.1f; }},
    {[](const Habits& h) { return h.turns != 0; }, [](Habits& h) { h.turns = 1; },
     "Finger, FingerPace, FingerBack, FingerFar, FingerTight, AfterFinger", [](Habits& h) { h.turns = 0; }},
    {[](const Habits& h) { return h[On::Finger] == Does::Nothing; },
     [](Habits& h) { h.turns = 0, h[On::Finger] = Does::Nothing; }, "FingerPace, FingerFar",
     [](Habits& h) { h.turns = 0; }},
};
bool idle(const EyeDesign& eye, std::string_view name)
{
    // An eye that is free never swings back: engine/model/turntable.h.
    if (name == "UprightPace") return eye.upright == 0;
    // The lower lid has no line that could give way: engine/view/lid_line.cpp.
    const Style& style = styles::of(eye);
    if (name == "LowerLineShut")
        return std::max({style.lower_line_in, style.lower_line, style.lower_line_out}) == 0.0f;
    for (const Idle& one : Idles)
        if (one.never(characters::of(eye)) && place_in(one.numbers, name) >= 0) return true;
    return false;
}
// The field of a number by its name in a file.
const HabitField& field_of(std::string_view name)
{
#define EYES_ONE(number, type, field, Name, own, unit, least, greatest, text) {#Name, #field},
    static constexpr std::pair<std::string_view, std::string_view> Names[] = {EYES_HABITS(EYES_ONE)};
#undef EYES_ONE
    for (const auto& [file, value] : Names)
        for (const HabitField& field : HabitFields)
            if (file == name && value == field.name) return field;
    std::printf("no number is called %s\n", std::string(name).c_str());
    std::exit(2);
}
// Ten minutes of the first eye with this character: left alone, touched now and then by a finger that moves, tapped now
// and then, and shaken now and then.
std::vector<Pose> life_with(const Habits& habits)
{
    constexpr float Refresh = 0.016822f;
    Life life(7);
    life.be(designs().front());
    life.behave_as(habits);
    std::vector<Pose> poses;
    for (int picture = 0; picture < 36000; ++picture) {
        if (picture > 24000 && picture % 700 == 0) life.cast();
        // For two seconds, and after a third of one it is more than a tap.
        const int held = picture > 18000 && picture < 24000 ? picture % 900 : 900;
        life.touch({held < 120, held >= 20 && held < 120, {float(held), 60.0f}});
        life.update(Refresh, true, picture > 30000 && picture % 1500 < 120 ? 1.0f : 0.0f);
        poses.push_back(life.pose());
    }
    return poses;
}
// What is tried with a name: a number at both ends of its range, and every answer that an event may have.
std::vector<std::function<void(Habits&)>> changes_of(std::string_view name)
{
    std::vector<std::function<void(Habits&)>> all;
    for (int on = 0; on < EventCount; ++on)
        for (const Possible& one : EveryAnswer)
            if (name == EventNames[on] && possible(On(on), one.does))
                all.push_back([=](Habits& habits) { habits[On(on)] = one.does; });
    if (!all.empty()) return all;
    const HabitField& field = field_of(name);
    for (const float end : {field.least, field.greatest})
        all.push_back([=](Habits& habits) {
            const auto whole = uint32_t(end);
            std::memcpy(reinterpret_cast<unsigned char*>(&habits) + field.place,
                        field.type == HabitField::Type::Number ? static_cast<const void*>(&end) : &whole, 4);
        });
    return all;
}
int idle_is_idle()
{
    // Where the build has one character, the life has its numbers as constants, and nobody can change them.
    if (characters::Beside == 0) return std::puts("This build has one character: nothing to try"), 2;
    if (!characters::Answers || characters::AllTurn)
        return std::puts("Every eye of this build fights, or turns under a finger: not all can be tried"), 2;
    int tried = 0, wrong = 0, moved = 0;
    for (const Idle& one : Idles) {
        Habits calm = characters::All[0];
        one.stop(calm);
        Habits busy = characters::All[0];
        one.start(busy);
        const std::vector<Pose> usual = life_with(calm), lively = life_with(busy);
        for (int i = 0; i < names_in(one.numbers); ++i) {
            const std::string_view name = name_in(one.numbers, i);
            // Here where it is to count for nothing, and where the thing happens.
            bool counts = false;
            for (const auto& change : changes_of(name)) {
                const auto with = [&](Habits habits) { return change(habits), life_with(habits); };
                ++tried;
                if (with(calm) != usual && ++wrong)
                    std::printf("%s counts, and is called idle\n", std::string(name).c_str());
                counts = counts || with(busy) != lively;
            }
            moved += counts;
            if (!counts)
                std::printf("%s changes nothing in this life, so the test says nothing of it\n",
                            std::string(name).c_str());
        }
    }
    std::printf("%d tried, %d wrong, %d numbers that count where the thing happens\n", tried, wrong, moved);
    return wrong > 0;
}

// What was found, in lines of three sorts: told in this order, whoever has found it first.
std::vector<std::string> refused, left_out, shared;

template <typename Wearers>
void look_through(const Shelf& shelf, const Wearers& worn)
{
    // A pack whose eyes all have one of their own needs none.
    if (const auto bare = wearers(worn, 0); !shelf.given && !bare.empty())
        return refused.push_back(std::string("the pack names no ") + shelf.one + " of its own, and " + eyes_of(bare) +
                                 (bare.size() == 1 ? " has none" : " have none") + ". Write in its pack.h: #define " +
                                 shelf.whole + " <name>, with a file " + shelf.folder + "<name>.h, or give " +
                                 (bare.size() == 1 ? "that eye" : "each of them") + " its own with " + shelf.beside +
                                 ".");
    const std::string whose = shelf.given ? shelf.path(0) : std::string("the ") + shelf.one + " of each eye";
    // What nobody has chosen, the pack has not either: so it is told once, with the eyes that have it so.
    std::vector<std::vector<std::pair<Said, Shelf::Who>>> all;
    for (int place = 0; place < shelf.count; ++place) all.push_back(shelf.numbers(place));
    std::vector<std::string> nothing;
    for (std::size_t i = 0; i < all[0].size(); ++i) {
        const Said& number = all[0][i].first;
        std::vector<std::string> eyes;
        for (int eye = 0; eye < int(designs().size()); ++eye)
            if (all[worn.of[eye]][i].second == Shelf::Who::Nobody && !idle(designs()[eye], number.name))
                eyes.push_back(design_file(eye));
        if (eyes.empty()) continue;
        if (number.nothing) {
            nothing.push_back(shown(number));
            continue;
        }
        left_out.push_back(whose + ", for " + eyes_of(eyes) + ": " + number.line + "  // " + number.text + ".");
    }
    if (!nothing.empty())
        left_out.push_back(whose + ": " + joined(nothing) +
                           ". All of these are 0, and the eyes have nothing of it. Write those that they should have.");
}

void words_are_its_own()
{
    if (EYES_SHEET_KINDS) return;
    std::vector<std::string> words;
    for (int kind = 0; kind < words_in(KindWords); ++kind)
        for (const EyeDesign& eye : designs())
            if (eye.kind == kind) {
                words.emplace_back(word_in(KindWords, kind));
                break;
            }
    if (!words.empty())
        left_out.push_back(
            "the pack has no words for the kinds of its eyes, and they have those of the engine: " + joined(words) +
            ". Write in its pack.h, from the least to the greatest: #define EYES_KINDS <word>, <word>");
}

void lists_are_built(std::string_view list, const char* what, const char* whole, std::string_view built)
{
    for (int place = 0; place < Characters.count; ++place) {
        std::vector<std::string> strangers;
        for (const std::string& name : said_at(place, list).names)
            if (name != EveryEffect && name != NoEffect && place_in(built, name) < 0) strangers.push_back(name);
        // What it has from the character of the pack is told there.
        if (strangers.empty() || (place > 0 && said_at(place, list).place == said_at(0, list).place)) continue;
        refused.push_back(Characters.path(place) + " names " + what +
                          " that the pack does not build, and the eye never shows them: " + joined(strangers) +
                          ". Write them in the line " + whole + " of its pack.h, or take them off the list.");
    }
}

// What an eye does when it is shaken is a trait, and each eye has its own. A character that does not name it loses its
// fight without a word: so it is asked for. A character for single eyes has what it leaves out from that of its pack,
// also the X or the sleep of somebody else: so it is told what it has from there.
constexpr std::string_view Shaking =
    "ShakeLight, ShakeHard, AfterShakeLight, AfterShakeHard, HardFrom, AfterFrom, AfterTo, FightFrom, FightUntil, "
    "LockFrom, "
    "LockTo, FightNear, FightReach, FightLids, FightBall, FightHome, GlarePace, GlareFrom, GlareTo, GlareGlow, "
    "AlertTime, LiftInFight, Daze, SpinPace, KnockOut, KnockHeld, SpringOpen, SpringHeld, BlowTight, BlowGathers";
// A fight that moves the iris no further than this part of the opening is not seen as one: a quarter in the eyes of
// which people said that they do not move at all, and more than a third in the watch as it comes.
constexpr float Seen                = 0.27f;
constexpr std::string_view Answered = "ShakeLight, ShakeHard, AfterShakeLight, AfterShakeHard";
void answers_are_said()
{
    // That is told by look_through().
    if (!Characters.given && !wearers(characters::Worn_by, 0).empty()) return;
    for (int place = 0; place < Characters.count; ++place) {
        const std::vector<std::string> eyes = wearers(characters::Worn_by, place);
        if (eyes.empty()) continue;
        const auto numbers = Characters.numbers(place);
        std::vector<std::string> itself, lines, names;
        for (const auto& [number, who] : numbers) {
            if (who == Shelf::Who::Itself && place_in(Shaking, number.name) >= 0) itself.push_back(shown(number));
            if (who == Shelf::Who::Pack && place_in(Answered, number.name) >= 0) {
                // What is nobody's trait need not be told.
                const All engine = characters::seen_by_engine();
                const auto own   = std::find_if(engine.begin(), engine.end(),
                                                [&](const Said& said) { return said.name == number.name; });
                if (own->line != number.line) lines.push_back(number.line);
            }
            if (who == Shelf::Who::Nobody && number.name == "ShakeLight")
                refused.push_back(
                    Characters.path(place) + ", for " + eyes_of(eyes) +
                    ": nobody has said what it does when the watch is shaken, so its look slips a little and it blinks "
                    "once. Write what this eye does into the table Events of its file: {On::ShakeLight, Does::Fight}, "
                    "for example. All answers are in engine/kinds/events.h");
        }
        // In an eye that is hardly longer than its iris the look has no way to go. It is measured where the eye fights: one
        // that does something else when it is shaken hard fights only below that. A reach below 1 is a small fight on
        // purpose.
        const Habits& habits   = characters::All[place];
        const bool fights_hard = habits[On::ShakeHard] == Does::Fight || habits[On::ShakeHard] == Does::AsLight;
        const float shaken     = fights_hard ? 1.0f : std::max(habits.fight_from, habits.hard_from - 0.01f);
        std::vector<std::string> small;
        for (int eye = 0; eye < int(designs().size()); ++eye)
            if (characters::Worn_by.of[eye] == place && answers_with(habits, Does::Fight) &&
                habits.fight_reach >= 1.0f && part_of(designs()[eye], way(designs()[eye], shaken, 20.0f)) < Seen)
                small.push_back(design_file(eye));
        if (!small.empty())
            left_out.push_back(
                Characters.path(place) + ", for " + eyes_of(small) +
                ": its fight is hardly seen, as the iris goes only a quarter of the opening or less. "
                "Write how much further it goes than its style says: inline constexpr float FightReach = "
                "2.0f; FightNear is how much of that a weak fight has. FightLids and FightBall make each blow larger too.");
        // A file that says nothing of shaking leaves it to its pack on purpose.
        if (!itself.empty() && !lines.empty()) {
            std::string told;
            for (const std::string& line : lines) told += " " + line;
            left_out.push_back(Characters.path(place) + ", for " + eyes_of(eyes) + ": it says " + joined(itself) +
                               ", and has the rest of what it does when it is shaken from " + Characters.path(0) + ":" +
                               told + " Write what is different.");
        }
    }
}

// What the engine knows of all that an eye may do: the words that a list Never may have, beside the names of effects
// and changes. Each is broken for a reason, which says what to write instead, or holds.
std::string broken(std::string_view word, int number)
{
    const EyeDesign& eye = designs()[number];
    const Habits& habits = characters::of(eye);
    const int count      = int(designs().size());
    // A number that allows a thing is enough, and so is the thing in its poses.
    static std::vector<Lived> all(designs().size());
    static std::vector<bool> known(designs().size());
    if (!known[number]) all[number] = lived(eye), known[number] = true;
    const Lived& seen = all[number];
    if (word == "stares" && (habits.stare_of > 0 || seen.stares > 0))
        return "it stares by itself. Write: inline constexpr uint32_t StareOf = 0;";
    if (word == "looks away" && (habits.away_of > 0 || habits.away_most > 0))
        return "it loses interest and looks away. Write 0 for AwayOf and AwayMost.";
    if (word == "power by itself" && ((habits.stare_of > 0 && habits.cast_every < 3600.0f) || seen.power > 0))
        return "a stare may go on to its power. Write: inline constexpr uint32_t StareOf = 0; or, if it is to stare, "
               "inline constexpr float CastEvery = 3600.0f;";
    if (word == "tires" && habits.power(eye.kind).tires)
        return "its lids sink after its power. Write false at the end of the line of its kind in Powers";
    if (word == "turns" && habits.turns != 0)
        return "a finger, its power or a change may turn its pattern. Write: inline constexpr bool Turns = false;";
    if (word == "light") {
        if (habits.ember_of > 0) return "it glows by itself. Write: inline constexpr uint32_t EmberOf = 0;";
        static const Effects effects;
        const auto made = made_by(eye);
        for (int i = 0; i < Effects::Count; ++i)
            if (made[i] > 0 && effects[i].glows())
                return "it makes the gesture " + effect(i) + ", which glows. Take it off that row of Events";
        if (seen.light > 0) return "it glows in ten minutes in which nobody touches it";
        if (glows_after_fight(eye)) return "it glows after a fight. Write: inline constexpr float GlareGlow = 0.0f;";
        const auto shown = shown_by(eye);
        for (int i = 0; i < Effects::Count; ++i)
            if (shown[i] > 0 && effects[i].glows())
                return "its power shows " + effect(i) + ", which glows. Take it off the row of On::Tap";
    }
    if (const int which = place_in(EYES_TEXT(EYES_EFFECTS), word); which >= 0 && shown_by(eye)[which] > 0)
        return "its power shows it. Take it off the row of On::Tap";
    if (place_in(EYES_TEXT(EYES_CHANGES), word) >= 0 && count > 1)
        for (const int other : {(number + 1) % count, (number + count - 1) % count})
            if (change(number, other) == word || change(other, number) == word)
                return std::string("it is the change between this eye and ") + design_file(other) +
                       ". Write another change for the two before it in EYES_CHANGES of the pack";
    return "";
}
constexpr std::string_view NeverWords = "light, stares, looks away, tires, power by itself, turns";
void never_holds()
{
    // One line for all eyes of which the same is wrong.
    std::vector<std::pair<std::string, std::vector<std::string>>> wrong, strange;
    const auto tell = [](auto& lines, const std::string& says, int eye) {
        for (auto& [text, eyes] : lines)
            if (text == says) return eyes.push_back(design_file(eye));
        lines.push_back({says, {design_file(eye)}});
    };
    for (int eye = 0; eye < int(designs().size()); ++eye)
        for (const std::string& word : never(eye).names) {
            const std::string from = Characters.path(characters::Worn_by.of[eye]) + " says never \"" + word + "\"";
            if (place_in(NeverWords, word) < 0 && place_in(EYES_TEXT(EYES_EFFECTS), word) < 0 &&
                place_in(EYES_TEXT(EYES_CHANGES), word) < 0)
                tell(strange,
                     from +
                         ". That is no effect and no change of this pack, and none of the words that can be asked: " +
                         std::string(NeverWords) + ". So it is not checked. Is it written as its file writes it?",
                     eye);
            else if (const std::string reason = broken(word, eye); !reason.empty())
                tell(wrong, from + ", but " + reason + ", or take the word off the list Never.", eye);
        }
    for (const auto& [text, eyes] : wrong) refused.push_back(eyes_of(eyes) + ": " + text);
    for (const auto& [text, eyes] : strange) left_out.push_back(eyes_of(eyes) + ": " + text);
}

// Two files that say the same are one character with two names.
bool alike(int one, int other)
{
    for (const HabitField& field : HabitFields)
        if (number_in(characters::All[one], field) != number_in(characters::All[other], field)) return false;
    return said_at(one, "Effects").line == said_at(other, "Effects").line &&
           said_at(one, "Changes").line == said_at(other, "Changes").line;
}

void characters_differ()
{
    for (int one = 0; one < Characters.count; ++one)
        for (int other = one + 1; other < Characters.count; ++other)
            if (alike(one, other))
                refused.push_back(Characters.path(one) + " and " + Characters.path(other) +
                                  " are the same in every number and have the same effects. Give one of them to " +
                                  eyes_of(wearers(characters::Worn_by, one)) + " and " +
                                  eyes_of(wearers(characters::Worn_by, other)) +
                                  ", or write in the second what that eye does in another way.");
    // Two eyes that people know by the same thing. Those with one character are told below.
    std::vector<std::pair<std::string, std::vector<std::string>>> known_by;
    for (int place = 0; place < Characters.count; ++place) {
        const std::string name = signature(place);
        if (name.empty()) continue;
        auto same = std::find_if(known_by.begin(), known_by.end(), [&](const auto& one) { return one.first == name; });
        if (same == known_by.end()) same = known_by.insert(same, {name, {}});
        same->second.push_back(eyes_of(wearers(characters::Worn_by, place)) + " (" + Characters.path(place) + ")");
    }
    for (const auto& [name, eyes] : known_by)
        if (eyes.size() > 1)
            shared.push_back(
                joined(eyes) + " have one signature, " + name +
                ": the first effect of their row On::Tap. If one of them is known by something else, write "
                "that first, and " +
                name + " behind it.");
    for (int place = 0; place < Characters.count; ++place) {
        const std::vector<std::string> eyes = wearers(characters::Worn_by, place);
        if (eyes.size() < 2) continue;
        shared.push_back(
            eyes_of(eyes) + " have one character, " + Characters.path(place) +
            ". If one of them is somebody else, give that eye its own in pack.h: #define EYES_CHARACTERS (<name>, " +
            eyes.back() + ")");
    }
}

}  // namespace sheet

int main(int count, char** words)
{
    using namespace sheet;
    const std::string_view asked = count > 1 ? words[1] : "";
    bool known                   = asked.empty() || asked == "found";
    if (asked == "numbers") {
        for (int place = 0; place < Characters.count; ++place) {
            std::printf("%s", Characters.path(place).c_str());
            for (const HabitField& field : HabitFields)
                std::printf(" %.9g", double(number_in(characters::All[place], field)));
            std::printf(" %s %s\n", said_at(place, "Effects").line.c_str(), said_at(place, "Changes").line.c_str());
        }
        return 0;
    }
    if (asked == "idle") return idle_is_idle();
    if (asked == "shaken") {
        answers_are_said();
        for (const std::string& says : refused) std::printf("refused: %s\n", says.c_str());
        return refused.empty() ? 0 : 1;
    }
    std::printf("%s: %d eyes\n", PACK, int(designs().size()));
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        if (!asked.empty() && asked != design_file(eye)) continue;
        show(eye);
        known = true;
    }
    if (!known) {
        std::printf("No eye of this pack is called %s. The eyes are: %s\n", words[1], std::string(Order).c_str());
        return 2;
    }
    std::printf("\n");
    look_through(Characters, characters::Worn_by);
    look_through(Styles, styles::Worn_by);
    lists_are_built("Effects", "effects", "EYES_EFFECTS", EYES_TEXT(EYES_EFFECTS));
    lists_are_built("Changes", "changes", "EYES_CHANGES", EYES_TEXT(EYES_CHANGES));
    never_holds();
    answers_are_said();
    characters_differ();
    words_are_its_own();
    if (const std::string says = without_a_change(); !says.empty()) left_out.push_back(says);
    for (const std::string& says : refused) std::printf("refused: %s\n", says.c_str());
    for (const std::string& says : left_out) std::printf("left out: %s\n", says.c_str());
    for (const std::string& says : shared) std::printf("shared: %s\n", says.c_str());
    std::printf("%s: %d refused, %d left out, %d shared\n", PACK, int(refused.size()), int(left_out.size()),
                int(shared.size()));
    return refused.empty() ? 0 : 1;
}
