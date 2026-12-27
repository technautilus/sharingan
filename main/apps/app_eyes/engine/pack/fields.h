/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include <array>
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
 * single field. So a new field is a new line here, in FORMAT.md, and in the drawings that say it, and nothing else.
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
};

// How a field lies in the value of the engine.
enum class Held : uint8_t {
    Same,    // As in the file: so many numbers, one after the other.
    Byte,    // One number, in a byte.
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
};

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
    const char* text;

    // Of a list and a row.
    const Values* of             = nullptr;  // What the values of the list are.
    uint16_t each                = 1;        // So many numbers of a row belong together.
    uint16_t Sizes::* most       = nullptr;  // What `sizes` says of how many there may be,
    uint16_t Sizes::* most_in_all = nullptr;  // and of how many they may be when each counts as Values::counts says.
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
    // How many of `most_in_all` a value of a list is.
    int (*counts)(const void* value)                      = nullptr;

    // The value while it is read, and what is kept of it: not the same for an eye, see `keeps` below.
    std::size_t size, align, kept_size, kept_align;
    void (*begin)(void* value);
    void (*keep)(void* kept, const void* value);
    // A list lies in another value as a std::span of what is kept.
    void (*put)(void* list, const void* first, std::size_t count);
    std::pair<const void*, std::size_t> (*get)(const void* list);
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
inline constexpr int MostRings    = 32;
inline constexpr int MostStops    = 32;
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

// 6 is the ink. 7 and 8 are kept for the share of the turn and a turn of its own.
inline constexpr auto ContourFields = std::to_array<Field>({
    {1, "outline", Type::U16, 1, Held::Points, Unit::None, 0.0f, 0.0f, float(MostOutlines - 1), offsetof(Contour, points),
     "Its place in the outlines of the pack"},
    {2, "radius", Type::F32, 1, Held::Same, Unit::Length, 0.0f, 0.0f, Farthest, offsetof(Contour, radius),
     "How far its middle lies from the middle of the eye"},
    {3, "angle", Type::F32, 1, Held::Same, Unit::Radians, 0.0f, -6.2832f, 6.2832f, offsetof(Contour, angle),
     "Where it lies there"},
    {4, "repeat", Type::U8, 1, Held::Same, Unit::None, 1.0f, 1.0f, float(MostShapes), offsetof(Contour, repeat),
     "How often it is repeated around the middle"},
    {5, "hole", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, 1.0f, offsetof(Contour, hole),
     "1: it takes away from the shape around it"},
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
    return contour;
}();

// 4 is for its tags, 13 for its inks, 14 for its lights and 15 for the second outline of its pupil: FORMAT.md.
inline constexpr auto EyeFields = std::to_array<Field>({
    {1, "id", Type::Text, 0, Held::Seen, Unit::None, 0.0f, 1.0f, 31.0f, offsetof(Eye, id),
     "What it is known by: the name of the file of its drawing"},
    {2, "name", Type::Text, 0, Held::Copied, Unit::None, 0.0f, 1.0f, 100.0f, offsetof(Eye, design.name),
     "Its name for people"},
    {3, "kind", Type::U16, 1, Held::Byte, Unit::None, 0.0f, 0.0f, float(Level::Rinnegan), offsetof(Eye, design.level),
     "Its place in the kinds of the pack, from the least to the greatest"},
    {5, "colours", Type::U8, 9, Held::Same, Unit::Colour, 0.0f, 0.0f, 255.0f, offsetof(Eye, design.inner),
     "The iris at its middle, between, and at its rim"},
    {6, "stops", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostStops), offsetof(Eye, design.stops),
     "The colours of an iris that has more than three, or has them elsewhere", &AStop, 1, &Sizes::stops},
    {7, "contours", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostShapes), offsetof(Eye, design.contours),
     "Its black shapes", &AContour, 1, &Sizes::contours, &Sizes::shapes},
    {8, "rings", Type::List, 0, Held::List, Unit::None, 0.0f, 0.0f, float(MostRings), offsetof(Eye, design.rings),
     "Its dark rings", &ARing, 1, &Sizes::rings},
    {9, "pupil", Type::F32, 1, Held::Same, Unit::Length, 0.0f, 0.0f, Farthest, offsetof(Eye, design.pupil),
     "The radius of the black middle, 0 without one"},
    {10, "core", Type::F32, 2, Held::Same, Unit::Length, 0.0f, 0.0f, Farthest, offsetof(Eye, design.core_in),
     "The ring that keeps its colour above the shapes: from, and to"},
    {11, "look", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, 255.0f, offsetof(Eye, look),
     "Its place in the looks of the pack: 0 is that of the pack"},
    {12, "character", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, 255.0f, offsetof(Eye, character),
     "Its place in the characters of the pack: 0 is that of the pack"},
    {16, "upright", Type::U8, 1, Held::Same, Unit::None, 0.0f, 0.0f, 12.0f, offsetof(Eye, design.upright),
     "In how many positions its pattern stands as it should: 0 is in every one"},
    {17, "turns", Type::U8, 1, Held::Same, Unit::None, 1.0f, 0.0f, 1.0f, offsetof(Eye, design.turns),
     "1: its power may turn it"},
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
    return eye;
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

inline constexpr auto SizesFields = std::to_array<Field>({
    {1, "eyes", Type::U16, 1, Held::Same, Unit::None, 0.0f, 0.0f, float(MostEyes), offsetof(Sizes, eyes), "How many eyes"},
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
     "The eyes, in the order in which the right key goes through them", &AnEye<Kept>, 1, &Sizes::eyes},
});

/**
 * @brief All of a pack that this engine knows: one member for each record.
 */
template <typename Kept>
struct Pack {
    About about;
    Sizes sizes;
    Outlines outlines;
    Eyes<Kept> eyes;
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

// In the order in which they stand in a file. 3 is for the kinds of eyes and their tags.
template <typename Kept>
inline constexpr auto Records = std::to_array<Record>({
    {1, "about", false, false, offsetof(Pack<Kept>, about), values<About>("about", AboutFields)},
    {2, "sizes", true, true, offsetof(Pack<Kept>, sizes), values<Sizes>("sizes", SizesFields)},
    {4, "outlines", true, false, offsetof(Pack<Kept>, outlines), values<Outlines>("outlines", OutlinesFields)},
    {5, "eyes", true, true, offsetof(Pack<Kept>, eyes), TheEyes<Kept>},
});

}  // namespace eyes::pack
