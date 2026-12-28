/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../kinds/change_limits.h"
#include "../kinds/habit_limits.h"
#include "../kinds/habits.h"
#include "../kinds/own_change.h"
#include "../kinds/style.h"
#include "../model/eye_design.h"
#include "../play/track.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <new>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>

/**
 * The tables of a pack file, which FORMAT.md beside this file describes. For each kind of value in it, a table says
 * what its fields are: the number, the name and the type of each, its unit, what it is when a file leaves it out, the
 * least and the greatest that it may be, where it lies in the value that the engine draws from, and a line of text.
 *
 * What reads a pack, checks it, writes it, or spells it as JSON is a loop over these tables, and has no line for a
 * single field. So a new field is a new line here, in FORMAT.md, and in the drawings that say it, and nothing else. The
 * fields of a look and of a character are not even here: their tables are made of those in engine/kinds/style.h and
 * engine/kinds/habits.h, and a new number there is a new field of the file.
 * tests/pack_fields_test.cpp fails if a value has something in it that no table knows.
 *
 * A number is never used for something else, also not when its field is gone: FORMAT.md keeps the list of them.
 */
namespace eyes::pack {

// As the numbers in the file say it: FORMAT.md, "A value".
enum class Type : uint8_t { U8 = 1, I16, U16, I32, U32, F32, Text, List, Row };

// How many bytes one number of a type has: 0 for those that are no numbers. A row is made of numbers of 16 bits.
constexpr std::size_t size_of(Type type)
{
    switch (type) {
        case Type::U8: return 1;
        case Type::I16:
        case Type::U16:
        case Type::Row: return 2;
        case Type::I32:
        case Type::U32:
        case Type::F32: return 4;
        default: return 0;
    }
}

enum class Unit : uint8_t {
    None,
    Length,   // Of an eye: 1/233 of the radius of its iris.
    Radii,    // Parts of the radius of the iris.
    Radians,  // Clockwise from the right.
    Part,     // Parts of one.
    Colour,   // 0 to 255 for each of red, green and blue.
    Point,    // 1/64 of a length of an eye.
    Screen,   // Parts of the radius of the screen.
    Times,    // So many times something else.
    Seconds,
    Pace,     // Per second.
    Hundred,  // Of a hundred times, so many.
    OneOf,    // One time in so many.
};

// How a field lies in the value of the engine.
enum class Held : uint8_t {
    Same,    // As in the file: so many numbers, one after the other.
    Word,    // The place of a word in a list of the pack, in a byte. NoWord is none of them.
    Words,   // A text with words of a list of the pack, as a bit for each of them that it has.
    Copied,  // A text with an end mark, which the file does not have: so it is copied.
    Seen,    // A text or a row that stays in the file, as its place and its length.
    Points,  // The place of an outline in the file, as a pointer to its points.
    List,    // Values of another table, as their place and how many they are.
};

/**
 * @brief How much a pack has of everything: its record `sizes`. Whoever reads a pack looks here first.
 */
struct Sizes {
    uint16_t eyes     = 0;
    uint16_t outlines = 0;
    uint16_t contours = 0;  // Of one eye, at most: this one and all below.
    uint16_t rings    = 0;
    uint16_t stops    = 0;
    uint16_t shapes   = 0;  // Its contours, each as often as it is repeated.
    uint16_t looks    = 0;  // Of the pack.
    uint16_t characters = 0;
    float iris        = 0.0f;  // The largest of the looks. The tables of the drawing are made for it.
    uint16_t listed     = 0,
             never      = 0;  // Of one character, at most: what is on one of its lists, and what it never does.
    uint16_t effects    = 0;  // Of the pack.
    uint16_t tracks     = 0;  // Of one effect, at most,
    uint16_t keys       = 0,  // and of one of its tracks.
        outs            = 0;
    uint16_t changes    = 0;  // Of the pack.
    uint16_t inks       = 0;  // Of one eye, at most,
    uint16_t lights     = 0;  // and as many of its lights.
};

/**
 * @brief The words of a pack: its record `kinds`. The engine knows none of them. For it a kind is a place in the first
 * list, and a tag is a bit. Each list is one text, with one space between two words, and stays in the file.
 */
struct Words {
    std::string_view kinds;  // From the least to the greatest.
    std::string_view tags;
};
inline constexpr int NoWord = 0xff;  // As NoKind in engine/model/words.h, which is about the pack of the build.

struct Values;

struct Field {
    uint16_t number;
    const char* name;
    Type type;
    uint8_t count;  // How many numbers it has. 0 for a text, a list and a row, which say it themselves.
    Held held;
    Unit unit;
    float own;              // What each of its numbers is when a file leaves the field out. A text and a list are empty.
    float least, greatest;  // Of each number. Of a text its length in bytes, and of a list and a row how many it has.
    uint16_t place;         // In the value of the engine, in bytes.
    const char* text;       // Nothing for a field of a look or of a character: style.h and habits.h have it.

    // Of a list and a row.
    const Values* of             = nullptr;  // What the values of the list are.
    uint16_t each                = 1;        // So many numbers of a row belong together.
    uint16_t Sizes::* most       = nullptr;  // What `sizes` says of how many there may be,
    uint16_t Sizes::* most_in_all = nullptr;  // and of how many they may be when each counts as Values::counts says.
    // Of a word and of words: which list they are of.
    std::string_view Words::* words = nullptr;
    // Where a file leaves it out it stays what the value begins with, Style{} or Habits{}, and `own` says nothing.
    bool begins = false;
    // What `sizes` says that it is at most,
    float Sizes::* within = nullptr;
    // and of a place in a list of the pack, how long that list is. Where there is no list, 0 is a place.
    uint16_t Sizes::* place_in = nullptr;
    // Of a list with a second row (Values::beside_size): where that lies, in the value that has the list.
    uint16_t beside = 0;
    // Only read: a file of before has it, and the writer writes something else in its place.
    bool before = false;
};

/**
 * @brief One kind of value: its table, and what no range of a single field can say.
 */
struct Values {
    const char* name;
    std::span<const Field> fields;
    // What must hold in a value (of its lists only their length can be asked), and in a list of them from one to the
    // next: from nothing to the first, and from the last to nothing. The text says what it is, for whoever has to
    // change a pack that was refused.
    bool (*holds)(const void* value)                      = nullptr;
    bool (*follows)(const void* before, const void* next) = nullptr;
    const char* rule                                      = nullptr;
    // What a value has that its fields say together. Asked when its lists lie in the memory, before `against`.
    void (*settle)(void* value) = nullptr;
    // What must hold in a value of a list by its place there and by what `sizes` says: what is wrong, or nothing.
    const char* (*against)(const void* value, uint32_t place, const Sizes& sizes) = nullptr;
    // Of a shape: how many edges the drawing has for it, more or less, in an iris of the size that `sizes` says. All in
    // a list together have the room of edges_for().
    float (*edges)(const void* value, const Sizes& sizes) = nullptr;
    // How many of `most_in_all` a value of a list is.
    int (*counts)(const void* value)                      = nullptr;

    // The value while it is read, and what is kept of it: not the same for an eye, see `keeps` below.
    std::size_t size, align, kept_size, kept_align;
    void (*begin)(void* value);
    void (*keep)(void* kept, const void* value);
    // A list lies in another value as a std::span of what is kept.
    void (*put)(void* list, const void* first, std::size_t count);
    std::pair<const void*, std::size_t> (*get)(const void* list);
    // What else is kept of each value of a list, in a row of its own: where the row of the values may only have those.
    std::size_t beside_size                                                  = 0;  // In bytes. It may lie anywhere.
    void (*keep_beside)(void* kept, const void* value)                       = nullptr;
    void (*put_beside)(void* list, const void* first, std::size_t count)     = nullptr;
};

// A kind of value of which `Kept` stays in the memory. Its table may know more than the engine draws from.
template <typename Value, typename Kept = Value>
constexpr Values values(const char* name, std::span<const Field> fields)
{
    static_assert(std::is_trivially_copyable_v<Value> && std::is_trivially_destructible_v<Value>);
    Values made{.name = name, .fields = fields, .size = sizeof(Value), .align = alignof(Value),
                .kept_size = sizeof(Kept), .kept_align = alignof(Kept), .begin = nullptr, .keep = nullptr,
                .put = nullptr, .get = nullptr};
    made.begin = [](void* value) { ::new (value) Value{}; };
    made.keep  = [](void* kept, const void* value) {
        if constexpr (std::is_same_v<Value, Kept>) ::new (kept) Kept(*static_cast<const Value*>(value));
        else ::new (kept) Kept(static_cast<const Value*>(value)->kept());
    };
    made.put = [](void* list, const void* first, std::size_t count) {
        *static_cast<std::span<const Kept>*>(list) = {static_cast<const Kept*>(first), count};
    };
    made.get = [](const void* list) {
        const auto& all = *static_cast<const std::span<const Kept>*>(list);
        return std::pair<const void*, std::size_t>(all.data(), all.size());
    };
    return made;
}

// ------------------------------------------------------ An eye ------------------------------------------------------

// What the engine takes. A pack that asks for more is refused.
inline constexpr int MostEyes     = 200;
inline constexpr int MostOutlines = 1000;
inline constexpr int MostShapes   = 36;  // EyeFigure::MaxShapes: it has room for so many.
// So much room there is for the edges of one eye with an iris of this size: EyeRaster::links_at. An edge is there once
// for each EdgeRows of the screen that it crosses. An eye with more would be drawn without its shapes.
constexpr float edges_for(float iris)
{
    return 12000.0f * iris;
}
inline constexpr float EdgeRows   = 8.0f;  // EyeRaster::HalfRows.
inline constexpr int MostRings    = 32;
inline constexpr int MostStops    = 32;
inline constexpr int MostKinds    = NoWord, MostTags = 15;  // As in engine/model/words.h.
inline constexpr int MostLooks = 17, MostCharacters = 33;  // That of the pack, and 16 or 32 for single eyes.
// On each list of a character. It may name more effects than an engine builds: those that this one has not are
// skipped.
inline constexpr int MostListed = 32, MostNever = 32;
inline constexpr float Farthest   = 270.0f;  // Nothing of an eye lies further from its middle, as in bake_eyes.py.

/**
 * @brief An eye as a file has it: what the engine draws from, and what only the pack needs to know of it.
 */
struct Eye {
    EyeDesign design{};
    std::string_view id;     // The name of the file of its drawing.
    uint16_t look      = 0;  // Its place in the looks of the pack, and in the characters.
    uint16_t character = 0;

    const EyeDesign& kept() const
    {
        return design;
    }
};
// What an eye wears, for an engine that keeps only its design: the same two places.
struct Worn {
    uint8_t look = 0, character = 0;
};
static_assert(MostLooks <= 256 && MostCharacters <= 256);

inline constexpr auto StopFields = std::to_array<Field>({
    {1, "at", Type::F32, 1, Held::Same, Unit::Radii, 0.0f, 0.0f, 1.0f, offsetof(Stop, at),
     "How far from the middle"},
    {2, "colour", Type::U8, 3, Held::Same, Unit::Colour, 0.0f, 0.0f, 255.0f, offsetof(Stop, colour),
     "The colour there: evenly from one to the next"},
});

inline constexpr auto RingFields = std::to_array<Field>({
    {1, "radius", Type::F32, 1, Held::Same, Unit::Length, 0.0f, 0.0f, Farthest, offsetof(Ring, radius),
     "How far from the middle its line runs"},
    {2, "width", Type::F32, 1, Held::Same, Unit::Length, 0.0f, 0.0f, Farthest, offsetof(Ring, width),
     "How wide its line is"},
    {3, "strength", Type::F32, 1, Held::Same, Unit::Part, 1.0f, 0.0f, 1.0f, offsetof(Ring, strength),
     "How much of the light it takes"},
});

// 7 and 8 are kept for the share of the turn and a turn of its own. 9 is the last one.
inline constexpr auto ContourFields = std::to_array<Field>({
    {1, "outline", Type::U16, 1, Held::Points, Unit::None, 0.0f, 0.0f, float(MostOutlines - 1),
     offsetof(Contour, points), "Its place in the outlines of the pack"},
    {2, "radius", Type::F32, 1, Held::Same, Unit::Length, 0.0f, 0.0f, Farthest, offsetof(Contour, radius),
     "How far its middle lies from the middle of the eye"},
    {3, "angle", Type::F32, 1, Held::Same, Unit::Radians, 0.0f, -6.2832f, 6.2832f, offsetof(Contour, angle),
     "Where it lies there"},
    {4, "repeat", Type::U8, 1, Held::Same, Unit::None, 1.0f, 1.0f, float(MostShapes), offsetof(Contour, repeat),
     "How often it is repeated around the middle"},
    {5, "hole", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, 1.0f, offsetof(Contour, hole),
     "1: it takes away from the shape around it"},
    {6, "ink", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostInks), offsetof(Contour, ink),
     "Its place in the inks of its eye, counted from 1: 0 is black"},
    {9, "pupil", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, 1.0f, offsetof(Contour, pupil),
     "1: it is the pupil, which an effect may narrow and open"},
});

inline constexpr auto InkFields = std::to_array<Field>({
    {1, "colour", Type::U8, 3, Held::Same, Unit::Colour, 0.0f, 0.0f, 255.0f, offsetof(Ink, colour),
     "The colour of its shapes"},
    {2, "strength", Type::F32, 1, Held::Same, Unit::Part, 1.0f, 0.0f, 1.0f, offsetof(Ink, strength),
     "How much of what lies below they cover: 1 is all of it"},
    {3, "lit_colour", Type::U8, 3, Held::Same, Unit::Colour, 255.0f, 0.0f, 255.0f, offsetof(Ink, lit),
     "Their colour when an effect has lit them"},
    {4, "lit_strength", Type::F32, 1, Held::Same, Unit::Part, 1.0f, 0.0f, 1.0f, offsetof(Ink, lit_strength),
     "How much they cover then"},
    {5, "wave", Type::F32, 1, Held::Same, Unit::Part, 0.0f, 0.0f, 1.0f, offsetof(Ink, wave),
     "0: they light up together. Above it, one after the other"},
});

// Whether all of a contour lies within Farthest of the middle of the eye.
inline bool within_reach(const void* value)
{
    const Contour& contour = *static_cast<const Contour*>(value);
    for (int k = 0; k < PointsEach; ++k) {
        const float x = contour.radius + contour.points[2 * k] * PointUnit, y = contour.points[2 * k + 1] * PointUnit;
        if (x * x + y * y >= Farthest * Farthest) return false;
    }
    return true;
}

// The iris that counts for the edges. A file without a look is drawn with that of whoever shows it: the smallest one
// has the least room.
constexpr float iris_for_edges(const Sizes& sizes)
{
    return sizes.iris > 0.0f ? sizes.iris : styles::PackSizeLeast;
}
// How many edges a contour has with all its repeats, as near as an effect may bring the eye. An edge counts by the rows
// that it goes up or down, and the pattern can stand in any way: so all of them are looked at along eight directions.
// Of three repeats or more not all stand upright at once: together they come no more than a ninth above the mean.
inline float edges_of(const Contour& contour, float iris)
{
    static constexpr float Ways[8][2] = {{1.0f, 0.0f},          {0.92388f, 0.38268f}, {0.70711f, 0.70711f},
                                         {0.38268f, 0.92388f},  {0.0f, 1.0f},         {-0.38268f, 0.92388f},
                                         {-0.70711f, 0.70711f}, {-0.92388f, 0.38268f}};
    float most = 0.0f, sum = 0.0f;
    for (const auto& way : Ways) {
        float along = 0.0f;
        for (int k = 0, before = PointsEach - 1; k < PointsEach; before = k++)
            along += std::fabs(way[0] * float(contour.points[2 * k] - contour.points[2 * before]) +
                               way[1] * float(contour.points[2 * k + 1] - contour.points[2 * before + 1]));
        most = std::max(most, along), sum += along;
    }
    const float each        = contour.repeat < 3 ? most : std::min(most, sum * (1.11f / 8.0f));
    constexpr float Nearest = 1.0f + play::limits(play::Channel::Near).greatest;
    return float(contour.repeat) * (float(PointsEach) + each * PointUnit * iris * Nearest * (1.0f / EdgeRows));
}

inline constexpr Values AStop = [] {
    Values stop  = values<Stop>("stop", StopFields);
    stop.follows = [](const void* before, const void* next) {
        const auto *a = static_cast<const Stop*>(before), *b = static_cast<const Stop*>(next);
        return a && b ? b->at > a->at : a ? a->at == 1.0f : b->at == 0.0f;
    };
    stop.rule = "the stops go from the middle, 0, to the rim, 1, each further out than the last";
    return stop;
}();
inline constexpr Values ARing = [] {
    // The rings of an eye may go on beyond the last one, as far from each other as they are on the average: Iris
    // divides by that.
    Values ring  = values<Ring>("ring", RingFields);
    ring.follows = [](const void* before, const void* next) {
        const auto *a = static_cast<const Ring*>(before), *b = static_cast<const Ring*>(next);
        return !a || !b || b->radius - a->radius >= 1.0f;
    };
    ring.rule = "the rings go outward, each by 1 or more";
    return ring;
}();
inline constexpr Values AContour = [] {
    Values contour = values<Contour>("contour", ContourFields);
    contour.holds  = within_reach;
    contour.rule   = "a contour lies less than 270 from the middle of the eye";
    contour.counts = [](const void* value) { return int(static_cast<const Contour*>(value)->repeat); };
    contour.edges  = [](const void* value, const Sizes& sizes) {
        return edges_of(*static_cast<const Contour*>(value), iris_for_edges(sizes));
    };
    return contour;
}();

inline constexpr Values AnInk = values<Ink>("ink", InkFields);

// 15 is for the second outline of its pupil: FORMAT.md.
inline constexpr auto EyeFields = std::to_array<Field>({
    {1, "id", Type::Text, 0, Held::Seen, Unit::None, 0.0f, 1.0f, 31.0f, offsetof(Eye, id),
     "What it is known by: the name of the file of its drawing"},
    {2, "name", Type::Text, 0, Held::Copied, Unit::None, 0.0f, 1.0f, 100.0f, offsetof(Eye, design.name),
     "Its name for people"},
    {3, "kind", Type::U16, 1, Held::Word, Unit::None, float(NoWord), 0.0f, float(NoWord), offsetof(Eye, design.kind),
     "Its place in the kinds of the pack, or 255 without a kind", nullptr, 1, nullptr, nullptr, &Words::kinds},
    {4, "tags", Type::Text, 0, Held::Words, Unit::None, 0.0f, 0.0f, 500.0f, offsetof(Eye, design.tags),
     "What it carries: words of the tags of the pack, with one space between them", nullptr, 1, nullptr, nullptr,
     &Words::tags},
    {5, "colours", Type::U8, 9, Held::Same, Unit::Colour, 0.0f, 0.0f, 255.0f, offsetof(Eye, design.inner),
     "The iris at its middle, between, and at its rim"},
    {6, "stops", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostStops), offsetof(Eye, design.stops),
     "The colours of an iris that has more than three, or has them elsewhere", &AStop, 1, &Sizes::stops},
    {7, "contours", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostShapes),
     offsetof(Eye, design.contours), "Its shapes", &AContour, 1, &Sizes::contours, &Sizes::shapes},
    {8, "rings", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostRings), offsetof(Eye, design.rings),
     "Its dark rings", &ARing, 1, &Sizes::rings},
    {9, "pupil", Type::F32, 1, Held::Same, Unit::Length, 0.0f, 0.0f, Farthest, offsetof(Eye, design.pupil),
     "The radius of the black middle, 0 without one"},
    {10, "core", Type::F32, 2, Held::Same, Unit::Length, 0.0f, 0.0f, Farthest, offsetof(Eye, design.core_in),
     "The ring that keeps its colour above the shapes: from, and to"},
    {11, "look", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostLooks - 1), offsetof(Eye, look),
     "Its place in the looks of the pack: 0 is that of the pack", nullptr, 1, nullptr, nullptr, nullptr, false, nullptr,
     &Sizes::looks},
    {12, "character", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostCharacters - 1),
     offsetof(Eye, character), "Its place in the characters of the pack: 0 is that of the pack", nullptr, 1, nullptr,
     nullptr, nullptr, false, nullptr, &Sizes::characters},
    {13, "inks", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostInks), offsetof(Eye, design.inks),
     "The colours of those of its shapes that are not black", &AnInk, 1, &Sizes::inks},
    {14, "lights", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostShapes), offsetof(Eye, design.lights),
     "Its shapes that do not turn with the pattern: each has an ink", &AContour, 1, &Sizes::lights},
    {16, "upright", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, 12.0f, offsetof(Eye, design.upright),
     "In how many positions its pattern stands as it should: 0 is in every one"},
    // 17 was once whether its power may turn it. A file may still have it, and it is skipped: the character says it.
    {18, "white", Type::U8, 1, Held::Same, Unit::None, 1.0f, 0.0f, 1.0f, offsetof(Eye, design.white),
     "0: it has no white, and two rings or more go on to the corners of the eye"},
});

// The table takes two rows of members as one field each.
static_assert(offsetof(EyeDesign, middle) == offsetof(EyeDesign, inner) + 3 &&
              offsetof(EyeDesign, outer) == offsetof(EyeDesign, inner) + 6 && sizeof(Rgb) == 3);
static_assert(offsetof(EyeDesign, core_out) == offsetof(EyeDesign, core_in) + sizeof(float));

// An eye of which the engine keeps its design, or all of it (Kept = Eye), as a tool needs it.
template <typename Kept>
inline constexpr Values AnEye = [] {
    Values eye = values<Eye, Kept>("eye", EyeFields);
    eye.holds  = [](const void* value) {
        const Eye& eye = *static_cast<const Eye*>(value);
        for (const char letter : eye.id)
            if (!(letter >= 'a' && letter <= 'z') && !(letter >= '0' && letter <= '9') && letter != '_') return false;
        return eye.design.core_in <= eye.design.core_out;
    };
    eye.rule = "the id of an eye has small letters, digits and _, and its core goes from the smaller to the larger";
    if constexpr (!std::is_same_v<Kept, Eye>) {
        eye.beside_size = sizeof(Worn);
        eye.keep_beside = [](void* kept, const void* value) {
            const Eye& eye = *static_cast<const Eye*>(value);
            ::new (kept) Worn{uint8_t(eye.look), uint8_t(eye.character)};
        };
        eye.put_beside = [](void* list, const void* first, std::size_t count) {
            *static_cast<std::span<const Worn>*>(list) = {static_cast<const Worn*>(first), count};
        };
    }
    return eye;
}();

// ----------------------------------------------- A look and a character -----------------------------------------------

constexpr Unit unit_of(StyleField::Unit unit)
{
    switch (unit) {
        case StyleField::Unit::Iris: return Unit::Radii;
        case StyleField::Unit::Screen: return Unit::Screen;
        case StyleField::Unit::Part: return Unit::Part;
        case StyleField::Unit::Times: return Unit::Times;
        case StyleField::Unit::Colour: return Unit::Colour;
        case StyleField::Unit::Seconds:
            return Unit::Seconds;
        default: return Unit::None;
    }
}
constexpr Unit unit_of(HabitField::Unit unit)
{
    switch (unit) {
        case HabitField::Unit::Seconds: return Unit::Seconds;
        case HabitField::Unit::Pace: return Unit::Pace;
        case HabitField::Unit::Hundred: return Unit::Hundred;
        case HabitField::Unit::OneOf: return Unit::OneOf;
        case HabitField::Unit::Part: return Unit::Part;
        case HabitField::Unit::Times: return Unit::Times;
        case HabitField::Unit::Iris: return Unit::Radii;
        default: return Unit::None;
    }
}

// A line of the table of a style as one of a file. A point is two numbers and an arc three, a colour is three bytes and
// a flag one. Its line of text stays there: the watch reads these tables too, and would carry all of them for nobody.
constexpr Field field_of(const StyleField& one)
{
    return {.number   = one.number,
            .name     = one.name,
            .type     = one.bytes() ? Type::U8 : Type::F32,
            .count    = uint8_t(one.numbers()),
            .held     = Held::Same,
            .unit     = unit_of(one.unit),
            .own      = 0.0f,
            .least    = one.least,
            .greatest = one.greatest,
            .place    = one.place,
            .text     = nullptr,
            .begins   = true,
            .within   = one.place == offsetof(Style, iris_size) ? &Sizes::iris : nullptr};
}
// Each kind of number by its name: so the compiler warns when the engine gets a new one.
constexpr Type type_of(HabitField::Type type)
{
    switch (type) {
        case HabitField::Type::Number: return Type::F32;
        case HabitField::Type::Flag: return Type::U8;
        case HabitField::Type::Count:
        case HabitField::Type::Choice:
            return Type::U32;  // Of a name its number in engine/kinds/events.h.
    }
    return Type::U32;
}
constexpr Field field_of(const HabitField& one)
{
    return {.number = one.number, .name = one.name, .type = type_of(one.type), .count = 1, .held = Held::Same, .unit = unit_of(one.unit),
            .own = 0.0f, .least = one.least, .greatest = one.greatest, .place = one.place, .text = nullptr, .begins = true};
}
template <typename One, std::size_t count>
constexpr std::array<Field, count> fields_of(const std::array<One, count>& table)
{
    std::array<Field, count> all{};
    for (std::size_t i = 0; i < count; ++i) all[i] = field_of(table[i]);
    return all;
}
inline constexpr auto LookFields = fields_of(StyleFields);

inline constexpr Values ALook = [] {
    Values look = values<Style>("look", LookFields);
    // The third number of an arc has a range of its own.
    look.holds = [](const void* value) {
        const Outline& shape = static_cast<const Style*>(value)->shape;
        for (const Arc& arc : {shape.wide_upper, shape.wide_lower, shape.rest_upper, shape.rest_lower,
                               shape.glare_upper, shape.glare_lower, shape.shut, shape.smile_lower, shape.smile_shut,
                               shape.worried_upper, shape.angry_upper})
            if (!(arc.pull >= PullLeast && arc.pull <= PullMost)) return false;
        return true;
    };
    look.rule = "the third number of an arc says how hard it is pulled: 0.05 to 8";
    // The pattern has the size of the first look, and a single eye may be smaller than it. The rules are those of a
    // build (engine/kinds/style.h), asked with a look of the size that the record `sizes` says.
    look.against = [](const void* value, uint32_t place, const Sizes& sizes) -> const char* {
        const Style& one = *static_cast<const Style*>(value);
        if (place == 0) {
            if (!styles::pack_size_fits(one)) return "the iris of the first look is 0.27 to 0.76 of the screen";
            if (one.iris_size != sizes.iris) return "the first look has the largest iris, and sizes says how large";
        }
        Style first     = one;
        first.iris_size = sizes.iris;
        switch (styles::size_of(first, one)) {
            case styles::SizeOf::NoWhite:
                return "only a look with the whole eye has an iris of another size than the first look";
            case styles::SizeOf::Larger:
                return "no iris is larger than that of the first look";
            case styles::SizeOf::Small:
                return "an iris is at least 0.6 of that of the first look";
            default:
                break;
        }
        if (!styles::halo_fits(sizes.iris, one))
            return "the iris of the first look, times 1 + the reach of the halo, is 1.406 at most";
        if (!styles::blood_fits(one)) return "there are 0.3 radii of the iris between two streaks of blood";
        if (!styles::ends_fit(one)) return "a line around a round opening has no tips";
        return nullptr;
    };
    return look;
}();

/**
 * @brief A character as a file has it: its numbers, and the lists that are beside them (engine/kinds/listed.h,
 * habits.h). An empty list of effects is no effect, one of gestures no gesture, and one of changes no change of its
 * own.
 */
struct Character {
    Habits habits{};
    struct Word {
        std::string_view word;
    };
    std::span<const Word> never;  // Words for people and for a check. The engine does not read them.
    std::span<const Named> changes;
    // What it does at each event. Habits::does is made of it.
    std::span<const Row> events;
    // What a file of version 1 says in the place of that, by the numbers that the answers had then: one list for every
    // power and one for every gesture.
    struct Before {
        std::span<const Listed> effects, gestures;
        uint32_t on_shake, on_shake_hard, after_shake, after_shake_hard, on_finger, finger_blinks, finger_casts;
    } before{};

    void settle();
    // What it shows then: list_in() of its rows.
    std::span<const Listed> list(On on, Does does) const;
};

// The answers of version 1 in the order of their numbers.
inline constexpr Does ShakenBefore[] = {Does::Disturbed, Does::Fight, Does::Unmoved,    Does::Rocked, Does::Shut,
                                        Does::AsLight,   Does::Dizzy, Does::KnockedOut, Does::Gesture};
inline constexpr Does OverBefore[]   = {Does::Blink, Does::Glare,   Does::SlowBlink, Does::Gaze,
                                        Does::Sleep, Does::AsLight, Does::Gesture,   Does::Power};
inline constexpr Does FingerBefore[] = {Does::Look, Does::Push, Does::Nothing};

// An event without a row is answered as by nobody.
inline void Character::settle()
{
    if (events.empty()) {
        const auto& effects         = before.effects;
        habits[On::Rest]            = habits.gesture_of > 0 && !before.gestures.empty() ? Does::Gesture : Does::Nothing;
        habits[On::Tap]             = effects.empty() || effects[0].effect == NoEffect ? Does::Look : Does::Power;
        habits[On::Finger]          = FingerBefore[before.on_finger];
        habits[On::AfterFinger]     = before.finger_casts    ? Does::Power
                                      : before.finger_blinks ? Does::Blink
                                                             : Does::Nothing;
        habits[On::ShakeLight]      = ShakenBefore[before.on_shake];
        habits[On::ShakeHard]       = ShakenBefore[before.on_shake_hard];
        habits[On::AfterShakeLight] = OverBefore[before.after_shake];
        habits[On::AfterShakeHard]  = OverBefore[before.after_shake_hard];
        return;
    }
    habits = answering(habits, events);
}
inline std::span<const Listed> Character::list(On on, Does does) const
{
    if (!events.empty()) return list_in(events, on, does);
    // At that time a gesture was one of the one list, whatever it answered to. After shaking its power was the first
    // name on the list of the tap, and nothing if that was "every".
    if (does == Does::Gesture) return before.gestures;
    if (on == On::Rest || on == On::Tap || on == On::AfterFinger) return before.effects;
    return before.effects.empty() || before.effects[0].effect == EveryEffect ? std::span<const Listed>{}
                                                                             : before.effects.first(1);
}

inline constexpr auto ListedFields = std::to_array<Field>({
    {1, "effect", Type::Text, 0, Held::Seen, Unit::None, 0.0f, 1.0f, 40.0f, offsetof(Listed, effect),
     "The name of an effect, or alone on its list \"every\" or \"none\""},
    {2, "share", Type::U16, 1, Held::Same, Unit::None, 1.0f, 1.0f, float(MostShare), offsetof(Listed, share),
     "It comes so many times as often as an effect with 1"},
    {3, "closes_of", Type::U16, 1, Held::Same, Unit::OneOf, 0.0f, 0.0f, float(MostClosesOf),
     offsetof(Listed, closes_of),
     "Of an effect that closes the power: one time in so many it comes, 0 as it says itself"},
});
// A gesture closes nothing: it has the first two of these fields.
inline constexpr auto GestureFields = [] {
    std::array<Field, 2> all{ListedFields[0], ListedFields[1]};
    all[0].text = "The name of an effect, or alone on its list \"none\"";
    return all;
}();
inline constexpr auto NeverFields  = std::to_array<Field>({
    {1, "word", Type::Text, 0, Held::Seen, Unit::None, 0.0f, 1.0f, 40.0f, offsetof(Character::Word, word),
     "What the eye never does: a word of the guide, or the name of an effect or of a change"},
});
inline constexpr Values AListed    = [] {
    Values listed  = values<Listed>("listed", ListedFields);
    listed.follows = [](const void* before, const void* next) {
        const auto alone = [](const void* one) {
            const std::string_view effect = static_cast<const Listed*>(one)->effect;
            return effect == EveryEffect || effect == NoEffect;
        };
        return !before || !next || (!alone(before) && !alone(next));
    };
    listed.rule = "\"every\" and \"none\" stand alone on a list of effects";
    return listed;
}();
inline constexpr Values AGesture = [] {
    Values gesture  = values<Listed>("gesture", GestureFields);
    gesture.follows = [](const void* before, const void* next) {
        const auto is = [](const void* one, std::string_view name) {
            return one && static_cast<const Listed*>(one)->effect == name;
        };
        if (is(next, EveryEffect)) return false;
        return !before || !next || (!is(before, NoEffect) && !is(next, NoEffect));
    };
    gesture.rule = "\"none\" stands alone on a list of gestures, and \"every\" on no such list";
    return gesture;
}();
inline constexpr Values ANever = values<Character::Word>("never", NeverFields);
inline constexpr auto NamedFields = std::to_array<Field>({
    {1, "change", Type::Text, 0, Held::Seen, Unit::None, 0.0f, 1.0f, 40.0f, offsetof(Named, change),
     "The name of a change, or alone on its list \"none\""},
});
inline constexpr Values ANamed    = [] {
    Values named  = values<Named>("named", NamedFields);
    named.follows = [](const void* before, const void* next) {
        const auto none = [](const void* one) { return static_cast<const Named*>(one)->change == NoChange; };
        return !before || !next || (!none(before) && !none(next));
    };
    named.rule = "\"none\" stands alone on a list of changes";
    return named;
}();

inline constexpr auto RowFields = std::to_array<Field>({
    {1, "on", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(EventCount - 1), offsetof(Row, on),
     "The event, by its number in engine/kinds/events.h"},
    {2, "does", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(std::size(EveryAnswer) - 1), offsetof(Row, does),
     "The answer, by its number there"},
    {3, "effects", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostListed), offsetof(Row, effects),
     "What it shows, and how often each: of a power or of gestures", &AListed, 1, &Sizes::listed},
});
inline constexpr Values ARow    = [] {
    Values row  = values<Row>("event", RowFields);
    row.follows = [](const void* before, const void* next) {
        return !before || !next || in_order(*static_cast<const Row*>(before), *static_cast<const Row*>(next));
    };
    row.rule    = "each event is there once, in the order of their numbers, and only rest with a gesture and then a power";
    row.against = [](const void* value, uint32_t, const Sizes&) -> const char* {
        const Row& one     = *static_cast<const Row*>(value);
        const bool gesture = one.does == Does::Gesture;
        if (!one.effects.empty() && !gesture && one.does != Does::Power)
            return "only a power and gestures have a list of effects";
        if (!gesture || !one.effects.data()) return nullptr;  // The list is not in the memory yet.
        for (const Listed& each : one.effects)
            if (each.effect == EveryEffect || each.closes_of > 0)
                return "a gesture is an effect by its name, and not \"every\", and closes nothing";
        return nullptr;
    };
    return row;
}();

// What a file of version 1 has in the place of the table: numbers of the answers of that time.
inline constexpr auto BeforeFields = [] {
    constexpr auto place = [](std::size_t one) { return uint16_t(offsetof(Character, before) + one); };
    using Before         = Character::Before;
    auto all             = std::to_array<Field>({
        {110, "on_shake", Type::U32, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(std::size(ShakenBefore) - 1),
                     place(offsetof(Before, on_shake)), "While it is shaken"},
        {111, "on_shake_hard", Type::U32, 1, Held::Same, Unit::None, 5.0f, 0.0f, float(std::size(ShakenBefore) - 1),
                     place(offsetof(Before, on_shake_hard)), "While it is shaken hard"},
        {112, "after_shake", Type::U32, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(std::size(OverBefore) - 1),
                     place(offsetof(Before, after_shake)), "When that is over"},
        {124, "after_shake_hard", Type::U32, 1, Held::Same, Unit::None, 5.0f, 0.0f, float(std::size(OverBefore) - 1),
                     place(offsetof(Before, after_shake_hard)), "When that is over, and was hard"},
        {150, "effects", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostListed),
                     place(offsetof(Before, effects)), "What its power shows, and how often each", &AListed, 1, &Sizes::listed},
        {152, "gestures", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostListed),
                     place(offsetof(Before, gestures)), "What it does by itself, and how often each", &AGesture, 1, &Sizes::listed},
        {161, "on_finger", Type::U32, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(std::size(FingerBefore) - 1),
                     place(offsetof(Before, on_finger)), "Under a finger, if its pattern does not turn"},
        {166, "finger_blinks", Type::U32, 1, Held::Same, Unit::None, 0.0f, 0.0f, 1.0f,
                     place(offsetof(Before, finger_blinks)), "It blinks when the finger has gone"},
        {167, "finger_casts", Type::U32, 1, Held::Same, Unit::None, 0.0f, 0.0f, 1.0f,
                     place(offsetof(Before, finger_casts)), "It uses its power when the finger has gone"},
    });
    for (Field& field : all) field.before = true;
    return all;
}();
inline constexpr auto CharacterLists = std::to_array<Field>({
    {151, "never", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostNever), offsetof(Character, never),
     "What its eye never does", &ANever, 1, &Sizes::never},
    {153, "changes", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostListed), offsetof(Character, changes),
     "Its own changes into the next eye, in the order in which they are asked", &ANamed, 1, &Sizes::listed},
    {154, "events", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(EventCount + 1), offsetof(Character, events),
     "What it does at each event: without one what nobody does", &ARow, 1, &Sizes::listed},
});

// Its numbers are those of the engine, and the lists are among them: a file has its fields in the order of their
// numbers.
inline constexpr auto CharacterFields = [] {
    constexpr auto numbers = fields_of(HabitFields);
    std::array<Field, numbers.size() + CharacterLists.size() + BeforeFields.size()> all{};
    auto end = std::copy(numbers.begin(), numbers.end(), all.begin());
    static_assert(offsetof(Character, habits) == 0);
    end = std::copy(CharacterLists.begin(), CharacterLists.end(), end);
    std::copy(BeforeFields.begin(), BeforeFields.end(), end);
    std::sort(all.begin(), all.end(), [](const Field& one, const Field& next) { return one.number < next.number; });
    return all;
}();
inline constexpr Values ACharacter = [] {
    Values character  = values<Character>("character", CharacterFields);
    character.settle  = [](void* value) { static_cast<Character*>(value)->settle(); };
    character.against = [](const void* value, uint32_t, const Sizes&) {
        return broken(static_cast<const Character*>(value)->habits);
    };
    return character;
}();

// ----------------------------------------------------- An effect -----------------------------------------------------

// The description of an effect is that of engine/play/track.h, which says what each number does. Its words are said by
// their numbers. What must hold between the numbers is said there, too: broken(). The reader asks it when it has a
// whole effect, and here are only the ranges of the single numbers. They are wide, but no product of them is infinite.
inline constexpr float MostSeconds  = 30.0f;   // Of any time, and of a whole effect: play::longest().
inline constexpr float MostPace     = 200.0f;  // Per second.
inline constexpr float MostTimes    = 30.0f;

// A track and an effect as a file has them: what they have a few of lies elsewhere.
struct TrackSaid {
    std::span<const play::Key> keys;
    std::span<const play::Out> outs;
    bool follows = false;
    play::Beats beats;
    play::Time every;
    play::Cut cut       = play::Cut::Rest;
    play::Pace cut_pace = 0.0f;
    float gone          = 0.0f;
    play::After after;

    play::Track kept() const
    {
        play::Track track;
        track.follows = follows, track.beats = beats, track.every = every, track.cut = cut, track.cut_pace = cut_pace;
        track.gone = gone, track.after = after;
        for (const play::Key& key : keys) track.keys.items[track.keys.count++] = key;
        for (const play::Out& out : outs) track.outs.items[track.outs.count++] = out;
        return track;
    }
};
// An effect that the engine can play.
using play::OwnEffect;
struct EffectSaid {
    const char* name = "";
    play::Fits fits;
    uint16_t tags     = 0;
    uint8_t closes_of = 0;
    const char* joins = "";  // Empty: with none.
    std::span<const TrackSaid> tracks;
    play::Moves moves;

    OwnEffect kept() const
    {
        OwnEffect own;
        own.effect.name = name, own.effect.fits = fits, own.effect.closes_of = closes_of, own.effect.moves = moves;
        own.effect.joins = joins[0] ? joins : nullptr;
        own.tags         = tags;
        for (const TrackSaid& track : tracks) own.effect.tracks.items[own.effect.tracks.count++] = track.kept();
        // The reader refuses an effect that is not sound after this. Nobody may work with its numbers before: a key may
        // name another one that is not there.
        if (!play::broken(own.effect)) own.glows = play::glows(own.effect), own.turns = play::turns(own.effect);
        return own;
    }
};

inline constexpr float LastNamed = float(play::Character::SettlePace), LastPer = float(play::Per::Key);

inline constexpr auto KeyFields = std::to_array<Field>({
    {1, "at", Type::F32, 1, Held::Same, Unit::Seconds, 0.0f, 0.0f, MostSeconds, offsetof(play::Key, at.times),
     "So long after the beginning of its beat it comes: so many times what the dice give"},
    {2, "at_varies", Type::F32, 2, Held::Same, Unit::Times, 1.0f, 0.0f, MostTimes, offsetof(play::Key, at.varies),
     "What the dice give for that: from, and to"},
    {3, "at_per", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, LastPer, offsetof(play::Key, at.per),
     "What that is counted in: 0 seconds, 1 the pace of the eye"},
    {4, "to", Type::F32, 1, Held::Same, Unit::Times, 1.0f, -MostTimes, MostTimes, offsetof(play::Key, to.times),
     "Where the value goes: so many times what the dice give"},
    {5, "to_varies", Type::F32, 2, Held::Same, Unit::Times, 1.0f, -MostTimes, MostTimes, offsetof(play::Key, to.of),
     "What the dice give for that: from, and to"},
    {6, "like", Type::U8, 1, Held::Same, Unit::None, 255.0f, 0.0f, 255.0f, offsetof(play::Key, to.like),
     "The place of an earlier key, whose target it takes in place of the dice, or 255"},
    {7, "other_way", Type::U8, 1, Held::Same, Unit::OneOf, 0.0f, 0.0f, 255.0f, offsetof(play::Key, to.other_way),
     "One time in so many it goes to the other side of rest, 0 never"},
    {8, "less", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, LastNamed, offsetof(play::Key, to.less),
     "What the stare has done already and is taken off: a name of the character by its number"},
    {9, "pace", Type::F32, 1, Held::Same, Unit::Pace, 1.0f, 0.0f, MostPace, offsetof(play::Key, pace),
     "How fast it goes there"},
    {10, "pace_per", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, LastPer, offsetof(play::Key, pace_per),
     "What the pace is counted in: 0 per second, 1 paces of the eye"},
    {11, "held", Type::F32, 1, Held::Same, Unit::Seconds, 0.0f, 0.0f, MostSeconds, offsetof(play::Key, held),
     "Above 0: so long after its moment the value goes back to rest"},
    {12, "back", Type::F32, 1, Held::Same, Unit::Pace, 0.0f, 0.0f, MostPace, offsetof(play::Key, back.number),
     "How fast it goes back"},
    {13, "back_of", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, LastNamed, offsetof(play::Key, back.named),
     "A pace of the character in place of that number, by its number, or 0"},
    {14, "curve", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(play::Curve::Settle),
     offsetof(play::Key, curve), "How it goes there: 0 on a spring, 1 it settles"},
});
inline constexpr auto OutFields = std::to_array<Field>({
    {1, "channel", Type::U8, 1, Held::Same, Unit::None, 1.0f, 0.0f, float(play::Channels.size() - 1),
     offsetof(play::Out, channel), "Which number of the pose gets the value"},
    {2, "mix", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(play::Mix::Step), offsetof(play::Out, mix),
     "How it gets it: 0 on top, 1 the larger of the two, 2 by its steps"},
    {3, "times", Type::F32, 1, Held::Same, Unit::Times, 1.0f, -MostTimes, MostTimes, offsetof(play::Out, times),
     "So many times the value"},
    {4, "less", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, LastNamed, offsetof(play::Out, less),
     "What the stare has done already and is taken off that: a name of the character by its number"},
});
// The vocabulary that a number in a file asks for: only the word of a channel may be newer than the others.
inline uint32_t words_of(const Field& field, uint32_t number)
{
    return &field == OutFields.data() ? play::words_of(play::Channel(number)) : 1;
}
inline constexpr Values AKey = values<play::Key>("key", KeyFields), AnOut = values<play::Out>("out", OutFields);

// The table takes some rows of members as one field each, and a word as one byte.
static_assert(sizeof(play::Range) == 8 && sizeof(play::Beats) == 2 && offsetof(play::After, per) == 16 &&
              offsetof(play::After, left_gone) == 12 && sizeof(play::Channel) == 1 && sizeof(play::Mix) == 1 &&
              sizeof(play::Per) == 1 && sizeof(play::Cut) == 1 && sizeof(play::Curve) == 1 &&
              sizeof(play::Character) == 1 && sizeof(play::Motion) == 1 && sizeof(bool) == 1);

inline constexpr auto TrackFields = std::to_array<Field>({
    {1, "keys", Type::List, 0, Held::List, Unit::None, 0.0f, 1.0f, float(play::MostKeys), offsetof(TrackSaid, keys),
     "Its keys, one after the other", &AKey, 1, &Sizes::keys},
    {2, "outs", Type::List, 0, Held::List, Unit::None, 0.0f, 1.0f, float(play::MostOuts), offsetof(TrackSaid, outs),
     "Which numbers of the pose get its value", &AnOut, 1, &Sizes::outs},
    {3, "follows", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, 1.0f, offsetof(TrackSaid, follows),
     "1: it goes on where the track before it ends"},
    {4, "beats", Type::U8, 2, Held::Same, Unit::None, 1.0f, 1.0f, float(play::MostPlanned), offsetof(TrackSaid, beats),
     "Its keys come so many times: from, and to"},
    {5, "every", Type::F32, 1, Held::Same, Unit::Seconds, 0.0f, 0.0f, MostSeconds, offsetof(TrackSaid, every.times),
     "From one beat to the next: so many times what the dice give"},
    {6, "every_varies", Type::F32, 2, Held::Same, Unit::Times, 1.0f, 0.0f, MostTimes, offsetof(TrackSaid, every.varies),
     "What the dice give for that: from, and to"},
    {7, "every_per", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, LastPer, offsetof(TrackSaid, every.per),
     "What that is counted in, as at_per of a key"},
    {8, "cut", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(play::Cut::Finish), offsetof(TrackSaid, cut),
     "When something cuts the power short: 0 it goes to rest, 1 it finishes what is under way"},
    {9, "cut_pace", Type::F32, 1, Held::Same, Unit::Pace, 0.0f, 0.0f, MostPace, offsetof(TrackSaid, cut_pace.number),
     "How fast it goes to rest then"},
    {10, "cut_pace_of", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, LastNamed, offsetof(TrackSaid, cut_pace.named),
     "A pace of the character in place of that number, by its number, or 0"},
    {11, "gone", Type::F32, 1, Held::Same, Unit::None, 0.0f, 0.0f, 1.0f, offsetof(TrackSaid, gone),
     "At rest again it is over when less than this is left of its value"},
    {12, "after", Type::F32, 4, Held::Same, Unit::Seconds, 0.0f, 0.0f, MostSeconds, offsetof(TrackSaid, after),
     "After its last key: the lids hold, another effect may follow, nothing is seen, and nothing after a cut"},
    {13, "after_per", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, LastPer, offsetof(TrackSaid, after.per),
     "What these are counted in: 0 seconds, 2 the pace of that key"},
});
inline constexpr Values ATrack    = values<TrackSaid>("track", TrackFields);

inline constexpr auto EffectFields = std::to_array<Field>({
    {1, "name", Type::Text, 0, Held::Copied, Unit::None, 0.0f, 1.0f, 40.0f, offsetof(EffectSaid, name),
     "By this the lists of a character name it"},
    {2, "shapes", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, 1.0f, offsetof(EffectSaid, fits.shapes),
     "1: only eyes with shapes in their pattern show it"},
    {3, "white", Type::U8, 1, Held::Same, Unit::None, 255.0f, 0.0f, 255.0f, offsetof(EffectSaid, fits.white),
     "1: only eyes with a white show it, 0: only those without, 255: all"},
    {4, "tags", Type::Text, 0, Held::Words, Unit::None, 0.0f, 0.0f, 500.0f, offsetof(EffectSaid, tags),
     "Only eyes that carry all of these show it: words of the tags of the pack, with one space between them", nullptr,
     1, nullptr, nullptr, &Words::tags},
    {5, "closes_of", Type::U8, 1, Held::Same, Unit::OneOf, 0.0f, 0.0f, 255.0f, offsetof(EffectSaid, closes_of),
     "One time in so many it closes a use of the power, 0 it is none of those"},
    {6, "joins", Type::Text, 0, Held::Copied, Unit::None, 0.0f, 0.0f, 40.0f, offsetof(EffectSaid, joins),
     "The name of an effect that it begins with, in an eye that shows both"},
    {7, "tracks", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(play::MostTracks),
     offsetof(EffectSaid, tracks), "Its tracks, or none if it has a motion", &ATrack, 1, &Sizes::tracks},
    {8, "motion", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(play::Motion::Flow),
     offsetof(EffectSaid, moves.motion), "A motion of the engine: 0 none, 1 a burst, 2 a flow"},
    {9, "out", Type::F32, 1, Held::Same, Unit::Seconds, 0.0f, 0.0f, MostSeconds, offsetof(EffectSaid, moves.out),
     "Until the motion has come"},
    {10, "held", Type::F32, 2, Held::Same, Unit::Seconds, 0.0f, 0.0f, MostSeconds, offsetof(EffectSaid, moves.held),
     "So long it stays, as the dice say: from, and to"},
    {11, "back", Type::F32, 1, Held::Same, Unit::Seconds, 0.0f, 0.0f, MostSeconds, offsetof(EffectSaid, moves.back),
     "Until it has left"},
});
// An engine keeps what the player reads, and a tool what the file has.
template <typename Kept>
using EffectOf = std::conditional_t<std::is_same_v<Kept, Eye>, EffectSaid, OwnEffect>;
template <typename Kept>
inline constexpr Values AnEffect = values<EffectSaid, EffectOf<Kept>>("effect", EffectFields);

// ----------------------------------------------------- A change -----------------------------------------------------

// The numbers of a change are those of engine/kinds/change.h, which says what each of them does. What must hold between
// them is said in change_limits.h, for a change of a build as well. Here are only the ranges of the single numbers.
static_assert(sizeof(Span) == 8 && offsetof(Span, to) == 4 && sizeof(Colours) == 1);

inline constexpr auto ChangeFields = std::to_array<Field>({
    {1, "name", Type::Text, 0, Held::Seen, Unit::None, 0.0f, 1.0f, 40.0f, offsetof(OwnChange, name),
     "By this the lists of a character name it"},
    {.number   = 2,
     .name     = "turn",
     .type     = Type::F32,
     .count    = 1,
     .held     = Held::Same,
     .unit     = Unit::Radians,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = limits::MostTurn,
     .place    = offsetof(OwnChange, how.turn),
     .text     = nullptr,
     .begins   = true},
    {.number   = 3,
     .name     = "pace",
     .type     = Type::F32,
     .count    = 1,
     .held     = Held::Same,
     .unit     = Unit::Pace,
     .own      = 0.0f,
     .least    = limits::SlowestPace,
     .greatest = limits::FastestPace,
     .place    = offsetof(OwnChange, how.pace),
     .text     = nullptr,
     .begins   = true},
    {.number   = 4,
     .name     = "bounce",
     .type     = Type::F32,
     .count    = 1,
     .held     = Held::Same,
     .unit     = Unit::Part,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = 0.5f,
     .place    = offsetof(OwnChange, how.bounce),
     .text     = nullptr,
     .begins   = true},
    {.number   = 5,
     .name     = "pull",
     .type     = Type::F32,
     .count    = 1,
     .held     = Held::Same,
     .unit     = Unit::Part,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = 1.0f,
     .place    = offsetof(OwnChange, how.pull),
     .text     = nullptr,
     .begins   = true},
    {.number   = 6,
     .name     = "flare",
     .type     = Type::F32,
     .count    = 1,
     .held     = Held::Same,
     .unit     = Unit::Part,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = 1.0f,
     .place    = offsetof(OwnChange, how.flare),
     .text     = nullptr,
     .begins   = true},
    {.number   = 7,
     .name     = "morph",
     .type     = Type::F32,
     .count    = 2,
     .held     = Held::Same,
     .unit     = Unit::Part,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = 1.0f,
     .place    = offsetof(OwnChange, how.morph),
     .text     = nullptr,
     .begins   = true},
    {.number   = 8,
     .name     = "shutter",
     .type     = Type::F32,
     .count    = 1,
     .held     = Held::Same,
     .unit     = Unit::Part,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = 1.0f,
     .place    = offsetof(OwnChange, how.shutter),
     .text     = nullptr,
     .begins   = true},
    {.number   = 9,
     .name     = "smear",
     .type     = Type::F32,
     .count    = 1,
     .held     = Held::Same,
     .unit     = Unit::Radians,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = limits::FullTurn,
     .place    = offsetof(OwnChange, how.smear),
     .text     = nullptr,
     .begins   = true},
    {.number   = 10,
     .name     = "rings",
     .type     = Type::F32,
     .count    = 2,
     .held     = Held::Same,
     .unit     = Unit::Part,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = 1.0f,
     .place    = offsetof(OwnChange, how.rings),
     .text     = nullptr,
     .begins   = true},
    {.number   = 11,
     .name     = "dissolve",
     .type     = Type::F32,
     .count    = 1,
     .held     = Held::Same,
     .unit     = Unit::Part,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = 1.0f,
     .place    = offsetof(OwnChange, how.dissolve),
     .text     = nullptr,
     .begins   = true},
    {.number   = 12,
     .name     = "swell",
     .type     = Type::F32,
     .count    = 1,
     .held     = Held::Same,
     .unit     = Unit::Length,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = feel::Reach,
     .place    = offsetof(OwnChange, how.swell),
     .text     = nullptr,
     .begins   = true},
    {.number   = 13,
     .name     = "swollen",
     .type     = Type::F32,
     .count    = 2,
     .held     = Held::Same,
     .unit     = Unit::Part,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = 1.0f,
     .place    = offsetof(OwnChange, how.swollen),
     .text     = nullptr,
     .begins   = true},
    {.number   = 14,
     .name     = "guests",
     .type     = Type::F32,
     .count    = 2,
     .held     = Held::Same,
     .unit     = Unit::Part,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = 1.0f,
     .place    = offsetof(OwnChange, how.guests),
     .text     = nullptr,
     .begins   = true},
    {.number   = 15,
     .name     = "swing",
     .type     = Type::F32,
     .count    = 1,
     .held     = Held::Same,
     .unit     = Unit::Radians,
     .own      = 0.0f,
     .least    = -limits::FullTurn,
     .greatest = limits::FullTurn,
     .place    = offsetof(OwnChange, how.swing),
     .text     = nullptr,
     .begins   = true},
    {.number   = 16,
     .name     = "colours",
     .type     = Type::U8,
     .count    = 1,
     .held     = Held::Same,
     .unit     = Unit::None,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = float(Colours::Ripples),
     .place    = offsetof(OwnChange, how.colours),
     .text     = nullptr,
     .begins   = true},
    {.number   = 17,
     .name     = "spread",
     .type     = Type::F32,
     .count    = 2,
     .held     = Held::Same,
     .unit     = Unit::Part,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = 1.0f,
     .place    = offsetof(OwnChange, how.spread),
     .text     = nullptr,
     .begins   = true},
    {.number   = 18,
     .name     = "in_place",
     .type     = Type::U8,
     .count    = 1,
     .held     = Held::Same,
     .unit     = Unit::None,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = 1.0f,
     .place    = offsetof(OwnChange, how.in_place),
     .text     = nullptr,
     .begins   = true},
    {.number   = 19,
     .name     = "sink",
     .type     = Type::F32,
     .count    = 2,
     .held     = Held::Same,
     .unit     = Unit::Part,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = 1.0f,
     .place    = offsetof(OwnChange, how.sink),
     .text     = nullptr,
     .begins   = true},
    {.number   = 20,
     .name     = "dark",
     .type     = Type::F32,
     .count    = 1,
     .held     = Held::Same,
     .unit     = Unit::Part,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = 1.0f,
     .place    = offsetof(OwnChange, how.dark),
     .text     = nullptr,
     .begins   = true},
    {.number   = 21,
     .name     = "darkened",
     .type     = Type::F32,
     .count    = 2,
     .held     = Held::Same,
     .unit     = Unit::Part,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = 1.0f,
     .place    = offsetof(OwnChange, how.darkened),
     .text     = nullptr,
     .begins   = true},
    {.number   = 22,
     .name     = "pupil",
     .type     = Type::F32,
     .count    = 1,
     .held     = Held::Same,
     .unit     = Unit::Length,
     .own      = 0.0f,
     .least    = 0.0f,
     .greatest = feel::Reach,
     .place    = offsetof(OwnChange, how.pupil),
     .text     = nullptr,
     .begins   = true},
    {23, "asked", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, 1.0f, offsetof(OwnChange, asked),
     "1: also eyes get it that the change of the engine by this name is meant for, 0: only eyes that name it"},
});
inline constexpr Values AChange    = [] {
    Values change  = values<OwnChange>("change", ChangeFields);
    change.against = [](const void* value, uint32_t, const Sizes&) -> const char* {
        const OwnChange& one = *static_cast<const OwnChange*>(value);
        if (one.name == NoChange) return "no change is called \"none\"";
        if (const char* const wrong = limits::wrong(one.how)) return wrong;
        // The eye is busy for as long as a change lasts, and one with a bad spring would never end.
        return limits::too_long(one.how) ? "a change is at rest after 4 seconds at most" : nullptr;
    };
    return change;
}();

// ---------------------------------------------------- The records ----------------------------------------------------

struct About {
    std::string_view title, author, licence, credits, tool;
};
struct Outlines {
    std::span<const int16_t> points;
};
template <typename Kept>
struct Eyes {
    uint16_t first = 0;
    std::span<const Kept> eyes;
    std::span<const Worn> worn{};  // One for each eye, but nothing where Kept has it itself.
};
// That of the pack first, and then those that single eyes have.
struct Looks {
    std::span<const Style> looks;
};
struct Characters {
    std::span<const Character> characters;
};
template <typename Kept>
struct OwnEffects {
    std::span<const EffectOf<Kept>> effects;
    bool given = false;  // Whether the file has this record: the reader says it, and it is no field.
};
struct OwnChanges {
    // The name of the change that every two eyes get when nothing says another one. Empty: the quiet one of the engine.
    std::string_view common;
    std::span<const OwnChange> changes;

    // A file without this record is one that says nothing in it.
    bool said() const
    {
        return !common.empty() || !changes.empty();
    }
};

inline constexpr auto AboutFields = std::to_array<Field>({
    {1, "title", Type::Text, 0, Held::Seen, Unit::None, 0.0f, 0.0f, 200.0f, offsetof(About, title),
     "The name of the pack for people"},
    {2, "author", Type::Text, 0, Held::Seen, Unit::None, 0.0f, 0.0f, 200.0f, offsetof(About, author), "Who made it"},
    {3, "licence", Type::Text, 0, Held::Seen, Unit::None, 0.0f, 0.0f, 200.0f, offsetof(About, licence),
     "Its licence, by its SPDX name where there is one"},
    {4, "credits", Type::Text, 0, Held::Seen, Unit::None, 0.0f, 0.0f, 20000.0f, offsetof(About, credits),
     "Whose drawings the eyes come from, and what their licences ask to be passed on"},
    {5, "tool", Type::Text, 0, Held::Seen, Unit::None, 0.0f, 0.0f, 200.0f, offsetof(About, tool),
     "What wrote the file"},
});

inline constexpr auto WordsFields = std::to_array<Field>({
    {1, "kinds", Type::Text, 0, Held::Seen, Unit::None, 0.0f, 0.0f, 8000.0f, offsetof(Words, kinds),
     "What an eye can be, from the least to the greatest: words with one space between them"},
    {2, "tags", Type::Text, 0, Held::Seen, Unit::None, 0.0f, 0.0f, 500.0f, offsetof(Words, tags),
     "What an eye can carry besides, in the same way"},
});

inline constexpr auto SizesFields = std::to_array<Field>({
    {1, "eyes", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostEyes), offsetof(Sizes, eyes),
     "How many eyes"},
    {2, "outlines", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostOutlines), offsetof(Sizes, outlines),
     "How many outlines"},
    {3, "contours", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostShapes), offsetof(Sizes, contours),
     "The most contours of one eye"},
    {4, "rings", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostRings), offsetof(Sizes, rings),
     "The most rings of one eye"},
    {5, "stops", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostStops), offsetof(Sizes, stops),
     "The most stops of one eye"},
    {6, "shapes", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostShapes), offsetof(Sizes, shapes),
     "The most shapes of one eye: its contours, each as often as it is repeated"},
    {7, "looks", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostLooks), offsetof(Sizes, looks),
     "How many looks"},
    {8, "characters", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostCharacters),
     offsetof(Sizes, characters), "How many characters"},
    {9, "iris", Type::F32, 1, Held::Same, Unit::Screen, 0.0f, 0.0f, styles::PackSizeMost, offsetof(Sizes, iris),
     "The iris_size of its first look, which is the largest, 0 without a look"},
    {10, "listed", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostListed), offsetof(Sizes, listed),
     "The most on one list of a character: events, effects of one of them, or changes"},
    {11, "never", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostNever), offsetof(Sizes, never),
     "The most words of one character for what it never does"},
    {12, "effects", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostOwnEffects), offsetof(Sizes, effects),
     "How many effects"},
    {13, "tracks", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(play::MostTracks), offsetof(Sizes, tracks),
     "The most tracks of one effect"},
    {14, "keys", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(play::MostKeys), offsetof(Sizes, keys),
     "The most keys of one track"},
    {15, "outs", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(play::MostOuts), offsetof(Sizes, outs),
     "The most outs of one track"},
    {16, "changes", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostOwnChanges), offsetof(Sizes, changes),
     "How many changes"},
    {17, "inks", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostInks), offsetof(Sizes, inks),
     "The most inks of one eye"},
    {18, "lights", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostShapes), offsetof(Sizes, lights),
     "The most lights of one eye"},
});

inline constexpr int NumbersEach = 2 * PointsEach;  // Of an outline: x and y of each point.

inline constexpr auto OutlinesFields = std::to_array<Field>({
    {1, "points", Type::Row, 0, Held::Seen, Unit::Point, 0.0f, 0.0f, float(MostOutlines * NumbersEach),
     offsetof(Outlines, points), "x and y of 64 points for each outline, from its own middle", nullptr,
     uint16_t(NumbersEach), &Sizes::outlines},
});

template <typename Kept>
inline constexpr auto EyesFields = std::to_array<Field>({
    {1, "first", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostEyes - 1), offsetof(Eyes<Kept>, first),
     "The place of the eye that is shown first"},
    {2, "eyes", Type::List, 0, Held::List, Unit::None, 0.0f, 1.0f, float(MostEyes), offsetof(Eyes<Kept>, eyes),
     "The eyes, in the order in which the right key goes through them", &AnEye<Kept>, 1, &Sizes::eyes,
     nullptr, nullptr, false, nullptr, nullptr, offsetof(Eyes<Kept>, worn)},
});

inline constexpr auto LooksFields = std::to_array<Field>({
    {1, "looks", Type::List, 0, Held::List, Unit::None, 0.0f, 1.0f, float(MostLooks), offsetof(Looks, looks),
     "The look of the pack, and then those that single eyes have", &ALook, 1, &Sizes::looks},
});
inline constexpr auto CharactersFields = std::to_array<Field>({
    {1, "characters", Type::List, 0, Held::List, Unit::None, 0.0f, 1.0f, float(MostCharacters), offsetof(Characters, characters),
     "The character of the pack, and then those that single eyes have", &ACharacter, 1, &Sizes::characters},
});
template <typename Kept>
inline constexpr auto OwnEffectsFields = std::to_array<Field>({
    {2, "effects", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostOwnEffects),
     offsetof(OwnEffects<Kept>, effects), "The effects, in the order in which the dice pick them", &AnEffect<Kept>, 1,
     &Sizes::effects},
});
inline constexpr auto OwnChangesFields = std::to_array<Field>({
    {1, "common", Type::Text, 0, Held::Seen, Unit::None, 0.0f, 0.0f, 40.0f, offsetof(OwnChanges, common),
     "The name of the change that every two eyes get when nothing says another one, or nothing: a quiet one"},
    {2, "changes", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostOwnChanges),
     offsetof(OwnChanges, changes), "The changes, in the order in which they are asked", &AChange, 1, &Sizes::changes},
});

/**
 * @brief All of a pack that this engine knows: one member for each record.
 */
template <typename Kept>
struct Pack {
    About about;
    Sizes sizes;
    Words words;
    Outlines outlines;
    Eyes<Kept> eyes;
    Looks looks;
    Characters characters;
    OwnEffects<Kept> effects;
    OwnChanges changes;
};

struct Record {
    uint16_t kind;
    const char* name;
    bool needed;     // Whether a reader that does not know it must refuse the pack: the mark in the file.
    bool must;       // Whether a pack without it is refused.
    uint16_t place;  // In the pack, in bytes.
    Values values;
};

// The first eye is one of the eyes.
template <typename Kept>
inline constexpr Values TheEyes = [] {
    Values eyes = values<Eyes<Kept>>("eyes", EyesFields<Kept>);
    eyes.holds  = [](const void* value) {
        const auto& all = *static_cast<const Eyes<Kept>*>(value);
        return all.first < all.eyes.size();
    };
    eyes.rule = "the eye that is shown first is one of the eyes";
    return eyes;
}();

// The words of such a text, one after the other: each time what is left of it, without the word.
constexpr std::string_view next_word(std::string_view& text)
{
    const auto end = text.find(' ');
    const std::string_view word = text.substr(0, end);
    text = end == text.npos ? std::string_view{} : text.substr(end + 1);
    return word;
}
constexpr int count_of(std::string_view words)
{
    int count = 0;
    for (; !words.empty(); next_word(words)) ++count;
    return count;
}
// The place of a word in a list, or -1.
constexpr int place_of(std::string_view word, std::string_view words)
{
    for (int place = 0; !words.empty(); ++place)
        if (next_word(words) == word) return place;
    return -1;
}
// Whether a text is such a list: small letters, digits and _, one space between two words, and no word twice.
constexpr bool is_list(std::string_view words, int most)
{
    for (std::size_t i = 0; i < words.size(); ++i) {
        const char letter = words[i];
        if (letter == ' ' ? i == 0 || i + 1 == words.size() || words[i - 1] == ' '
                          : !(letter >= 'a' && letter <= 'z') && !(letter >= '0' && letter <= '9') && letter != '_')
            return false;
    }
    const std::string_view all = words;
    for (int place = 0; !words.empty(); ++place)
        if (place_of(next_word(words), all) != place) return false;
    return count_of(all) <= most;
}

inline constexpr Values TheWords = [] {
    Values words = values<Words>("kinds", WordsFields);
    words.holds  = [](const void* value) {
        const auto& all = *static_cast<const Words*>(value);
        return is_list(all.kinds, MostKinds) && is_list(all.tags, MostTags);
    };
    words.rule = "words have small letters, digits and _, one space between them, none is there twice, and there are "
                 "255 kinds and 15 tags at most";
    return words;
}();

// In the order in which they stand in a file.
template <typename Kept>
inline constexpr auto Records = std::to_array<Record>({
    {1, "about", false, false, offsetof(Pack<Kept>, about), values<About>("about", AboutFields)},
    {2, "sizes", true, true, offsetof(Pack<Kept>, sizes), values<Sizes>("sizes", SizesFields)},
    {3, "kinds", true, false, offsetof(Pack<Kept>, words), TheWords},
    {4, "outlines", true, false, offsetof(Pack<Kept>, outlines), values<Outlines>("outlines", OutlinesFields)},
    {5, "eyes", true, true, offsetof(Pack<Kept>, eyes), TheEyes<Kept>},
    {6, "looks", true, false, offsetof(Pack<Kept>, looks), values<Looks>("looks", LooksFields)},
    {7, "characters", true, false, offsetof(Pack<Kept>, characters),
     values<Characters>("characters", CharactersFields)},
    {8, "effects", true, false, offsetof(Pack<Kept>, effects),
     values<OwnEffects<Kept>>("effects", OwnEffectsFields<Kept>)},
    {9, "changes", true, false, offsetof(Pack<Kept>, changes), values<OwnChanges>("changes", OwnChangesFields)},
});

}  // namespace eyes::pack
