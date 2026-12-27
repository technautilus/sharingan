/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// How a pack gives something to single eyes, beside what it has for all of them. Its styles are written so, and each
// such line of a pack has the same form:
//
//     #define EYES_STYLES (cold, one_eye, another), (dark, a_third)      (a file, the eyes that have it), ...
//
// Here is what reads such a line: the macros that take one file out of it, for an #include, and wearers(), which finds
// the eyes of each. What a file says, and what an eye without one has, is a matter of its folder: styles/styles.h.
#include "model/eye_order.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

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
#define EYES_PICK_17(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, ...)                                        q
#define EYES_PICK_18(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, ...) r
#define EYES_PICK_19(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, ...)                                  s
#define EYES_PICK_20(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, ...)                               t
#define EYES_PICK_21(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, ...)                            u
#define EYES_PICK_22(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, ...)                         v
#define EYES_PICK_23(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, ...)                      w
#define EYES_PICK_24(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, ...)                   x
#define EYES_PICK_25(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, ...)                y
#define EYES_PICK_26(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, ...)             z
#define EYES_PICK_27(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, aa, ...)         aa
#define EYES_PICK_28(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, aa, ab, ...)     ab
#define EYES_PICK_29(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, aa, ab, ac, ...) ac
#define EYES_PICK_30(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, aa, ab, ac, ad, \
                     ...)                                                                                          \
    ad
#define EYES_PICK_31(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, aa, ab, ac, ad, ae, \
                     ...)                                                                                              \
    ae
#define EYES_PICK_32(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, aa, ab, ac, ad, ae, \
                     af, ...)                                                                                          \
    af
#define EYES_PICK_34(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, aa, ab, ac, ad, ae, \
                     af, ag, ah, ...)                                                                                  \
    ah
// How many brackets the line has: up to 32, and 33 for more than that. Each line has a limit of its own beside that.
#define EYES_COUNT(...)                                                                                               \
    EYES_PICK_34(__VA_ARGS__, 33, 32, 31, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, \
                 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0)

namespace eyes::beside {

// Which eye has which: for each eye of EYES_ORDER the place of its file in the line, from 1 on, or 0 for an eye that
// the line does not name. The names are read as letters when the code is compiled, as those of the eyes are
// (engine/model/eye_order.h).
inline constexpr int Eyes = names_in(Order);
struct Wearers {
    std::array<uint8_t, Eyes> of{};
    bool unknown = false;  // An eye that the pack does not have,
    bool twice   = false;  // or that has two files.
    bool nobody  = false;  // A file without an eye.
    int files    = 0;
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
        ++found.files;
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
            found.of[eye] = uint8_t(found.files);
        }
    }
    return found;
}

}  // namespace eyes::beside

// What a pack must keep when it writes such a line. `line` is its name and `one` what a file of it is, both as texts:
// EYES_WORN_WELL(Worn_by, 2, "EYES_STYLES", "style").
#define EYES_WORN_WELL(worn, count, line, one)                                                                         \
    static_assert((worn).files == (count), line " is written as (" one ", eye, eye), (" one ", eye): each " one        \
                                                " in brackets with its eyes");                                         \
    static_assert(!(worn).nobody, line " names a " one " without an eye: write (" one ", eye, ...)");                  \
    static_assert(!(worn).unknown, line " gives a " one " to an eye that EYES_ORDER does not have");                   \
    static_assert(!(worn).twice, line " gives two " one "s to one eye")
