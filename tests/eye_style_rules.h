/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What every style must keep, whatever it looks like, and what to change in it if it does not. eye_style_test.cpp asks
// it of the style of a build, and the page with the living eye (tools/eyes_web) of a style that somebody makes there.
//
// need(kept, words) is called for each rule: the need() of eye_pictures.h ends the test, and that of the page keeps the
// words.
#pragma once
#include "../main/apps/app_eyes/engine/model/feel.h"
#include "../main/apps/app_eyes/engine/view/eyeball.h"
#include "../main/apps/app_eyes/engine/view/lids.h"
#include "../main/apps/app_eyes/engine/view/paint.h"
#include "eye_style_ranges.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <memory>
#include <string>
#include <utility>

namespace eyes {

inline constexpr int Sub = Lids::Sub;

// The rows of the edges in a column, in pixels.
struct Rows {
    float upper, lower, shade;
};
inline Rows rows(const Lids& lids, int column)
{
    const Lids::Edges edges = lids.at(column);
    return {float(edges.upper) / Sub, float(edges.lower) / Sub, float(edges.shade) / Sub};
}

// A number for the words of a test that fails.
inline std::string said(float number)
{
    char text[24];
    std::snprintf(text, sizeof(text), "%.2f", number);
    return text;
}

// A style as a part puts it on (EYES_WEARS_A_STYLE in styles/styles.h). In a build with one style it has that as
// constants, and nothing is put on.
struct Dressed {
    const Style& its;
    const Style& style() const
    {
        return its;
    }
};

// How far from the middle of the screen the rim of a tall iris comes when an eye of the style looks so far and is so
// near, with all of its height and at its own size: in parts of the way to the edge of the round screen. The pose of a
// ball is a parameter, so that a build without a tall iris does not have to compile this.
template <typename Posed>
float tall_rim(const Style& style, float x, float y, float near)
{
    Posed pose{x, y, near};
    enlarge(pose, styles::larger(style));
    heighten(pose, styles::taller(style));
    Eyeball ball;
    ball.wear(Dressed{style});
    ball.set(pose);
    float furthest = 0.0f;
    for (int i = 0; i < 64; ++i) {
        const float angle       = 2.0f * 3.14159265f * float(i) / 64.0f;
        const Eyeball::Place at = ball.project(std::cos(angle), std::sin(angle));
        furthest                = std::max(furthest, std::hypot(at.x, at.y) * pattern_size());
    }
    return furthest;
}

// Every number of the style is in the range that the table of its fields gives it (engine/kinds/style.h).
template <typename Need>
void style_in_ranges(const Style& style, Need need)
{
    need(outside(style).empty(), "a number of the style is outside its range: " + outside(style) + ".");
}

// What the drawing relies on. A build with one style asks this of that one only: its lids have no other.
template <typename Need>
void style_well_shaped(const Style& style, Need need)
{
    const Outline& o = style.shape;
    // Both corners lie on the round screen, and the inner one is at the left. Lengths count in radii of the iris of the
    // style, which can be smaller than that of the pack.
    const float size = pattern_size() * (1.0f + styles::larger(style));
    need(o.inner_x < 0.0f && o.outer_x > 0.0f,
         "the inner corner of Shape lies at the left of the middle, and the outer one at the right.");
    const float inner = std::hypot(o.inner_x, o.inner_y) * size,
                outer = std::hypot(o.outer_x, o.outer_y) * size;
    need(inner <= 1.0f && outer <= 1.0f, "both corners of Shape lie on the round screen: now they are at " +
                                             said(inner) + " and " + said(outer) +
                                             " of the way from the middle to its rim.");
    // The white needs no pattern of thresholds: it is a colour of the panel.
    need(style.white.r % 8 == 0 && style.white.g % 4 == 0 && style.white.b % 8 == 0,
         "White is a colour that the panel has: red and blue are multiples of 8, and green is one of 4.");
    need(style.lid_line.r % 8 == 0 && style.lid_line.g % 4 == 0 && style.lid_line.b % 8 == 0,
         "LidLine is a colour that the panel has: red and blue are multiples of 8, and green is one of 4.");
    need(style.skin.r % 8 == 0 && style.skin.g % 4 == 0 && style.skin.b % 8 == 0,
         "Skin is a colour that the panel has: red and blue are multiples of 8, and green is one of 4.");
    need(style.lid_shade.r % 8 == 0 && style.lid_shade.g % 4 == 0 && style.lid_shade.b % 8 == 0,
         "LidShade is a colour that the panel has: red and blue are multiples of 8, and green is one of 4.");
    // The shade and the fold are painted on the skin, and paint takes light away. A style for single eyes may leave the
    // skin to its pack: alone it has none, and neither of the two is drawn.
    const auto darker = [&](const Rgb& paint) {
        return paint.r <= style.skin.r && paint.g <= style.skin.g && paint.b <= style.skin.b;
    };
    need(!styles::has_shade(style) || darker(style.lid_shade),
         "LidShade has no more of red, green or blue than the Skin has.");
    need(!styles::has_fold(style) || darker(style.lid_line),
         "the fold has the colour LidLine, which has no more of red, green or blue than the Skin has.");
    need(style.skin_full <= style.skin_end, "the skin ends beyond its full tone: SkinEnd is no less than SkinFull.");
    // The iris stays on the screen wherever the eye looks. A row whose rim crosses the edge of the screen is drawn
    // flat, and beside the others that is a band across the picture.
    const float most = style.look_wide + feel::TinyJump, near = feel::StareNear;
    for (const auto& [x, y] :
         {std::pair{most, 0.0f}, {-most, 0.0f}, {most, style.fight_down}, {-most, -style.fight_up}}) {
        Eyeball ball;
        ball.wear(Dressed{style});
        Eyeball::Pose pose{x, y, near};
        enlarge(pose, styles::larger(style));
        ball.set(pose);
        const float edge = (std::fabs(ball.middleX()) + ball.wide()) * pattern_size();
        need(edge <= 1.0f, "the iris stays on the screen when the eye looks as far as LookWide: now its rim comes to " +
                               said(edge) +
                               " of the way from the middle to the edge. Make IrisSize or LookWide smaller.");
    }
    // A tall iris reaches further up and down than a round one, and the screen is round: all of its rim stays on the
    // screen at those looks and straight up and down, with all of its height. A round one is not asked.
    if constexpr (styles::Tall) {
        for (const auto& [x, y] : {std::pair{most, 0.0f}, {-most, 0.0f}, {most, style.fight_down}, {-most, -style.fight_up},
                                   {0.0f, style.fight_down}, {0.0f, -style.fight_up}}) {
            if (styles::taller(style) == 0.0f) break;
            const float edge = tall_rim<Eyeball::Pose>(style, x, y, near);
            need(edge <= 1.0f, "the tall iris stays on the round screen wherever the eye looks: at a look of " + said(x) +
                                   " aside and " + said(y) + " down its rim comes to " + said(edge) +
                                   " of the way from the middle to the edge. Make IrisTall, IrisSize, FightUp or "
                                   "FightDown smaller.");
        }
    }

    const auto lids = std::make_unique<Lids>();
    lids->wear(Dressed{style});
    // Wide open, the lids and the shadow stand clear of the iris that rests in the middle: a fast turn is drawn
    // without them.
    lids->set({});
    assert(lids->wide());
    const float IrisRadius = Radius * pattern_size();
    for (int x = int(Radius - IrisRadius) + 1; x < int(Radius + IrisRadius); ++x) {
        const float across = x + 0.5f - Radius, high = std::sqrt(IrisRadius * IrisRadius - across * across);
        const Rows at = rows(*lids, x);
        const std::string where = ", at " + said(across / IrisRadius) + " radii beside the middle.";
        need(at.upper <= Radius - high,
             "wide open, the upper lid stands clear of the iris: raise the first arc of Shape" + where);
        need(at.shade <= Radius - high,
             "wide open, the shadow stands clear of the iris: a smaller ShadowDeep, or a higher upper lid" + where);
        need(at.lower >= Radius + high,
             "wide open, the lower lid stands clear of the iris: lower the second arc of Shape" + where);
    }
    // In every pose that the life gives the lids, the pupil is seen between them.
    const int middle = ScreenSize / 2;
    const std::pair<const char*, Lids::Pose> open[] = {{"at rest", {style.upper_rest, style.lower_rest}},
                                                       {"alert", {style.upper_alert, style.lower_alert}},
                                                       {"bored", {style.upper_bored, style.lower_bored}},
                                                       {"in the glare", {style.upper_rest, style.lower_rest, 1.0f}}};
    for (const auto& [name, pose] : open) {
        lids->set(pose);
        const Rows at = rows(*lids, middle);
        need(at.upper < Radius && at.lower > Radius,
             std::string("the middle of the pupil is seen between the lids ") + name + ": now the upper lid is " +
                 said((at.upper - Radius) / IrisRadius) + " radii below it, and the lower one " +
                 said((at.lower - Radius) / IrisRadius) + ".");
        assert(at.shade >= at.upper);
    }
    // The further a lid closes, the less is open, all the way from wide open to shut.
    float last = 1e9f;
    for (int step = 0; step <= 100; ++step) {
        lids->set({step * 0.01f, style.lower_rest});
        const Rows at    = rows(*lids, middle);
        const float open = at.lower - at.upper;
        need(open <= last + 0.02f, "a lid that closes goes one way only: at " + said(step * 0.01f) +
                                       " of its way the eye opens "
                                       "again. The arc for shut and the arcs for rest need about the same pull.");
        last = open;
    }
    // Shut, no light is left.
    lids->set({1.0f, style.lower_rest});
    for (int x = 0; x < ScreenSize; ++x)
        need(lids->at(x).lower <= lids->at(x).upper, "shut, no light is left between the lids.");
    for (int y = 0; y < ScreenSize; ++y) assert(lids->from(y) >= lids->to(y));
}

}  // namespace eyes
