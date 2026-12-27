/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The styles of a build, as its pack names them (choice.h): one for all its eyes, and beside it those that single
// eyes have.
//
//     #define EYES_STYLE round                               the style of the pack: a file of this folder
//     #define EYES_STYLES (cold, itachi, shisui), (dark, madara)
//                                                             and beside it: (a file, the eyes that have it), ...
//
// An eye that the second line does not name has the style of the pack. A file says what it changes: what it leaves
// out is as in the style of the pack, and what that leaves out is the engine's own number (style.h). Each file is read
// once, and from then on the build holds complete values and nothing else: styles::All, and for each eye its place
// there. The parts that draw the eye and the life each wear one of them (EYES_WEARS_A_STYLE, below).
#include "../choice.h"
#include "../engine/model/eye_design.h"
#include "../engine/model/eye_order.h"
#include "../engine/kinds/mirror.h"
#include "../engine/kinds/outline.h"
#include "../engine/kinds/style.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <utility>

// What the preprocessor needs to take one name out of a line of a pack.
#define EYES_JOIN_TWO(a, b) a##b
#define EYES_JOIN(a, b) EYES_JOIN_TWO(a, b)
#define EYES_APPLY(macro, list) macro list
#define EYES_HEAD(first, ...) first
// 1 for a name in brackets, 0 for one without.
#define EYES_SECOND(a, b, ...) b
#define EYES_BRACKETS(...) ~, 1
#define EYES_IN_BRACKETS(name) EYES_APPLY(EYES_SECOND, (EYES_BRACKETS name, 0))
#define EYES_PICK_1(a, ...) a
#define EYES_PICK_2(a, b, ...) b
#define EYES_PICK_3(a, b, c, ...) c
#define EYES_PICK_4(a, b, c, d, ...) d
#define EYES_PICK_5(a, b, c, d, e, ...) e
#define EYES_PICK_6(a, b, c, d, e, f, ...) f
#define EYES_PICK_7(a, b, c, d, e, f, g, ...) g
#define EYES_PICK_8(a, b, c, d, e, f, g, h, ...) h
#define EYES_PICK_9(a, b, c, d, e, f, g, h, i, ...) i
#define EYES_PICK_10(a, b, c, d, e, f, g, h, i, j, ...) j
#define EYES_PICK_11(a, b, c, d, e, f, g, h, i, j, k, ...) k
#define EYES_PICK_12(a, b, c, d, e, f, g, h, i, j, k, l, ...) l
#define EYES_PICK_13(a, b, c, d, e, f, g, h, i, j, k, l, m, ...) m
#define EYES_PICK_14(a, b, c, d, e, f, g, h, i, j, k, l, m, n, ...) n
#define EYES_PICK_15(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, ...) o
#define EYES_PICK_16(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, ...) p
#define EYES_PICK_18(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, ...) r
// How many styles the line names: up to 16, and 17 for more than that.
#define EYES_COUNT(...) EYES_PICK_18(__VA_ARGS__, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0)
#ifdef EYES_STYLES
#define EYES_SLOTS EYES_COUNT(EYES_STYLES)
#else
#define EYES_SLOTS 0
#endif
#if EYES_SLOTS > 16
#error "EYES_STYLES names more than 16 styles: a pack has room for so many beside its own."
#endif

// Where each number is written that is seen from a namespace: by this a style tells what a file says of its own.
#define EYES_STYLE_PLACE(number, type, name, Name, own, read, unit, least, greatest, text) &Name,
#define EYES_STYLE_PLACES (::eyes::styles::Written{&Shape, EYES_STYLE_NUMBERS(EYES_STYLE_PLACE)})

namespace eyes::styles {
#define EYES_ONE(number, type, name, Name, own, read, unit, least, greatest, text) +1
using Written = std::array<const void*, 1 EYES_STYLE_NUMBERS(EYES_ONE)>;
#undef EYES_ONE
// Whether two files say the same of their own. Place by place: not every compiler compares two such tables as a whole
// while it compiles.
constexpr bool same_places(const Written& one, const Written& other)
{
    for (std::size_t i = 0; i < one.size(); ++i) {
        if (one[i] != other[i]) return false;
    }
    return true;
}
}  // namespace eyes::styles

// The style of the pack. Its file is written in the namespace eyes::feel, as every part of the shelf is, and is read
// here into one of its own that lies inside that of the engine's numbers.
#define feel styles::pack
#include EYES_FILE(., EYES_STYLE)
#undef feel
#undef EYES_RIGHT_EYE

namespace eyes::styles {
namespace pack {
// For a name that is asked with its namespace, as feel::UpperRest is: what the file leaves out is the engine's.
using namespace eyes::styles;
inline constexpr Style Whole    = EYES_STYLE_HERE;
inline constexpr Written Places = EYES_STYLE_PLACES;
}  // namespace pack
// The style at a place of the line EYES_STYLES, from 1 on. slot.h says what it is for each place that the line has.
template <int place>
inline constexpr Style Slot = pack::Whole;
}  // namespace eyes::styles

#define EYES_SLOT 1
#include "slot.h"
#define EYES_SLOT 2
#include "slot.h"
#define EYES_SLOT 3
#include "slot.h"
#define EYES_SLOT 4
#include "slot.h"
#define EYES_SLOT 5
#include "slot.h"
#define EYES_SLOT 6
#include "slot.h"
#define EYES_SLOT 7
#include "slot.h"
#define EYES_SLOT 8
#include "slot.h"
#define EYES_SLOT 9
#include "slot.h"
#define EYES_SLOT 10
#include "slot.h"
#define EYES_SLOT 11
#include "slot.h"
#define EYES_SLOT 12
#include "slot.h"
#define EYES_SLOT 13
#include "slot.h"
#define EYES_SLOT 14
#include "slot.h"
#define EYES_SLOT 15
#include "slot.h"
#define EYES_SLOT 16
#include "slot.h"

namespace eyes {

namespace styles {

inline constexpr int Beside = EYES_SLOTS;  // Styles that the pack names beside its own.
// All of them, complete: that of the pack first.
template <std::size_t... place>
constexpr std::array<Style, sizeof...(place)> all(std::index_sequence<place...>)
{
    return {{Slot<int(place)>...}};
}
inline constexpr std::array<Style, 1 + Beside> All = all(std::make_index_sequence<1 + Beside>{});

// Which eye has which: for each eye of EYES_ORDER the place of its style in All. The names are read as letters when
// the code is compiled, as those of the eyes are (engine/model/eye_order.h).
inline constexpr int Eyes = names_in(Order);
struct Wearers {
    std::array<uint8_t, Eyes> of{};
    bool unknown = false;  // An eye that the pack does not have,
    bool twice   = false;  // or that has two styles.
    bool nobody  = false;  // A style without an eye.
    int styles   = 0;
};
constexpr Wearers wearers(std::string_view named, std::string_view order)
{
    Wearers found;
    std::array<bool, Eyes> has{};
    while (true) {
        const std::size_t from = named.find('(');
        if (from == std::string_view::npos) break;
        const std::size_t to       = named.find(')', from);
        const std::string_view all = named.substr(from + 1, to - from - 1);
        named                      = to == std::string_view::npos ? std::string_view{} : named.substr(to + 1);
        ++found.styles;
        // The first name is the file, and the others are the eyes.
        if (names_in(all) < 2) found.nobody = true;
        for (int i = 1; i < names_in(all); ++i) {
            const int eye = place_in(order, name_in(all, i));
            if (eye < 0) {
                found.unknown = true;
                continue;
            }
            found.twice   = found.twice || has[eye];
            has[eye]      = true;
            found.of[eye] = uint8_t(found.styles);
        }
    }
    return found;
}
#ifdef EYES_STYLES
inline constexpr Wearers Worn_by = wearers(EYES_TEXT(EYES_STYLES), Order);
#else
inline constexpr Wearers Worn_by{};
#endif
static_assert(Worn_by.styles == Beside, "EYES_STYLES is written as (style, eye, eye), (style, eye): each style in brackets with its eyes");
static_assert(!Worn_by.nobody, "EYES_STYLES names a style without an eye: write (style, eye, ...)");
static_assert(!Worn_by.unknown, "EYES_STYLES gives a style to an eye that EYES_ORDER does not have");
static_assert(!Worn_by.twice, "EYES_STYLES gives two styles to one eye");
// The tables of the iris are made for one size of it. Until the engine can change that from eye to eye, a pack has
// one size: a style of a single eye leaves the line IrisSize out, and has that of the pack.
static_assert(std::all_of(All.begin(), All.end(), [](const Style& one) { return one.iris_size == All[0].iris_size; }),
              "A style of EYES_STYLES has another IrisSize than the style of the pack. The size of the iris cannot "
              "change from eye to eye yet: leave the line out of that style.");

// The style of an eye of the build. An eye that is not one of designs() has that of the pack.
inline const Style& of(const EyeDesign& eye)
{
    const auto eyes = designs();
    const auto at = std::uintptr_t(&eye), first = std::uintptr_t(eyes.data());
    const std::size_t place = (at - first) / sizeof(EyeDesign);
    return All[at >= first && place < eyes.size() && place < Worn_by.of.size() ? Worn_by.of[place] : 0];
}

}  // namespace styles

}  // namespace eyes

/**
 * @brief A part of the eye that has a style: the lids, the ball, the iris, the life. Its class begins with the line
 * EYES_WEARS_A_STYLE. From then on it reads the numbers of its style as _style->upper_rest, and never from a file of
 * styles/; it puts on the style of an eye or of another part with wear(), and tells with style() which one it has.
 *
 * A build with one style has the numbers as constants: the part holds nothing, and every number is folded into its
 * code as if it were written there. A build whose eyes have styles of their own holds a pointer, and the part reads
 * the numbers as variables. This is the only place that knows which of the two a build is. It will be one way for all
 * when the watch as it comes has been measured with variables.
 *
 * It is a line in the class and not a class to inherit from, because of the first kind of build: the compiler of the
 * watch lays out a value that has a base, even an empty one, in another order than a value without, and the code of
 * the watch as it comes would no longer be byte for byte what was measured.
 *
 * What the line gives a part:
 *   wear(eye), wear(part)   puts on the style of an eye, or that of another part. Says whether it is another one.
 *   style(), wears(eye)     the style that it has on, and whether that is the style of this eye.
 *   _style                  the pointer to it, for the part itself.
 *   white()                 the white as a colour that lies somewhere, for a part that takes either it or another.
 *   renewed()               whether another style has been put on since this was asked: then what the part has made
 *                           from the numbers of the old one is to be made again.
 */
#if EYES_SLOTS == 0
#define EYES_WEARS_A_STYLE                                                                                             \
public:                                                                                                                \
    template <typename Whose>                                                                                          \
    static constexpr bool wear(const Whose&)                                                                           \
    {                                                                                                                  \
        return false;                                                                                                  \
    }                                                                                                                  \
    static constexpr const ::eyes::Style& style()                                                                      \
    {                                                                                                                  \
        return *_style;                                                                                                \
    }                                                                                                                  \
    static constexpr bool wears(const ::eyes::EyeDesign&)                                                              \
    {                                                                                                                  \
        return true;                                                                                                   \
    }                                                                                                                  \
                                                                                                                       \
private:                                                                                                               \
    static constexpr const ::eyes::Style* _style = &::eyes::styles::All[0];                                            \
    static constexpr const ::eyes::Rgb& white()                                                                        \
    {                                                                                                                  \
        return ::eyes::styles::pack::White;                                                                            \
    }                                                                                                                  \
    static constexpr bool renewed()                                                                                    \
    {                                                                                                                  \
        return false;                                                                                                  \
    }
#else
#define EYES_WEARS_A_STYLE                                                                                             \
public:                                                                                                                \
    bool wear(const ::eyes::EyeDesign& eye)                                                                            \
    {                                                                                                                  \
        return put(&::eyes::styles::of(eye));                                                                          \
    }                                                                                                                  \
    template <typename Whose>                                                                                          \
    bool wear(const Whose& other)                                                                                      \
    {                                                                                                                  \
        return put(&other.style());                                                                                    \
    }                                                                                                                  \
    const ::eyes::Style& style() const                                                                                 \
    {                                                                                                                  \
        return *_style;                                                                                                \
    }                                                                                                                  \
    bool wears(const ::eyes::EyeDesign& eye) const                                                                     \
    {                                                                                                                  \
        return _style == &::eyes::styles::of(eye);                                                                     \
    }                                                                                                                  \
                                                                                                                       \
private:                                                                                                               \
    const ::eyes::Style* _style = &::eyes::styles::All[0];                                                             \
    bool _renewed               = false;                                                                               \
    const ::eyes::Rgb& white() const                                                                                   \
    {                                                                                                                  \
        return _style->white;                                                                                          \
    }                                                                                                                  \
    bool renewed()                                                                                                     \
    {                                                                                                                  \
        return std::exchange(_renewed, false);                                                                         \
    }                                                                                                                  \
    bool put(const ::eyes::Style* style)                                                                               \
    {                                                                                                                  \
        const bool another = style != _style;                                                                          \
        _style             = style;                                                                                    \
        _renewed           = _renewed || another;                                                                      \
        return another;                                                                                                \
    }
#endif

namespace eyes {

// The numbers of the style of the pack by their names, as the tests and the previews ask for them: feel::UpperRest.
namespace feel {
using namespace styles::pack;
}

}  // namespace eyes
