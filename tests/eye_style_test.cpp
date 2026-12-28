/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include "eye_style_rules.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <map>
#include <string>
#include <utility>
#include <vector>

using namespace eyes;

namespace {

constexpr float IrisRadius = Radius * feel::Size;

// What the drawing relies on, whatever the style is: eye_style_rules.h.
void shape()
{
    for (const Style& style : styles::All) style_in_ranges(style, need);
    style_well_shaped(styles::All[0], need);
    std::puts("the corners are on the screen, the open lids are clear of the iris, and shut they leave no light");
}

// Wherever the eye looks, all of its iris is seen that the lids and the shadow leave free: nothing else cuts it off.
void aside()
{
    PosedEye eye(eye_of(kinds::Mangekyo));
    const auto lids = std::make_unique<Lids>();  // The same lids, over the whole screen.
    Eyeball seen;
    Picture picture, ball;
    // Without its lids an eye is the pattern alone, and round. A tall iris is compared with a ball of its height.
    const float taller = styles::taller(styles::of(eye_of(kinds::Mangekyo)));
    eye.taller_alone   = taller;
    for (const float near : {0.0f, feel::StareNear}) {
        for (const float x : {-1.0f, -0.5f, 0.0f, 0.5f, 1.0f}) {
            for (const float y : {-feel::FightUp, 0.0f, feel::FightDown}) {
                const Pose pose{.look   = {x * feel::LookWide, y},
                                .upper  = feel::UpperAlert,
                                .lower  = feel::LowerAlert,
                                .follow = y,
                                .white  = 1.0f,
                                .near   = near};
                eye.draw(pose, ball, false);
                eye.draw(pose, picture);
                lids->set({pose.upper, pose.lower, 0.0f, pose.follow});
                Eyeball::Pose looks{pose.look.x, pose.look.y, pose.near};
                heighten(looks, taller);  // With all of its white the eye has all of its height.
                seen.set(looks);
                int cut = 0;
                for (int column = 0; column < ScreenSize; ++column) {
                    const Rows at = rows(*lids, column);
                    for (int row = std::max(int(at.shade) + 3, 0); row < std::min(int(at.lower) - 2, ScreenSize);
                         ++row) {
                        const int here = row * ScreenSize + column;
                        // At the rim itself there may be a black line, or light that fades.
                        if (seen.seen((column + 0.5f - Radius) / IrisRadius, (row + 0.5f - Radius) / IrisRadius) > 0.9f)
                            continue;
                        cut += brightness(ball[here]) >= 20 && picture[here] == 0;
                    }
                }
                need(cut == 0, "the iris is seen as a whole between the lids when the eye looks to " +
                                   said(pose.look.x) + ", " + said(pose.look.y) + ": " + std::to_string(cut) +
                                   " of its pixels are dark.");
            }
        }
    }
    std::puts("nothing but the lids cuts the iris off, wherever the eye looks");
}

// However wide the lids open, light ends at the rim of the round screen.
void round_screen()
{
    PosedEye eye(eye_of(kinds::Mangekyo));
    Picture picture;
    for (const float y : {-feel::FightUp, 0.0f, feel::FightDown}) {
        eye.draw({.look = {0.0f, y}, .follow = y, .white = 1.0f}, picture);
        for (int i = 0; i < ScreenSize * ScreenSize; ++i) {
            const int column = i % ScreenSize, row = i / ScreenSize;
            if (picture[i] == 0 || std::hypot(column + 0.5f - Radius, row + 0.5f - Radius) <= Radius + 1.0f) continue;
            need(false, "wide open, light between the lids ends at the rim of the round screen: column " +
                            std::to_string(column) + ", row " + std::to_string(row) + " is lit when the eye looks to " +
                            said(y) + ".");
        }
    }
    std::puts("wide open, the light ends at the rim of the round screen");
}

// The lids come before an eye that rests and looks straight ahead, and go again: each time it is drawn as an eye is
// that was never drawn another way. Its ball does not move then, and still the drawing changes: between the lids
// the part of its shapes that stays red is looked for where it is seen on the ball.
void lids_come()
{
    const Pose pose{.upper = feel::UpperAlert, .lower = feel::LowerAlert, .white = 1.0f};
    int red = 0;
    for (const EyeDesign& design : designs()) {
        PosedEye eye(design);
        Picture picture, first;
        for (const bool lidded : {false, true, false, true}) {
            eye.draw(pose, picture, lidded);
            PosedEye(design).draw(pose, first, lidded);
            int other = 0;
            for (size_t i = 0; i < picture.size(); ++i) other += picture[i] != first[i];
            need(other == 0, std::string(design.name) + (lidded ? " with its lids" : " without its lids") + " is not " +
                                 "drawn as in a first picture when only the lids have come or gone: " +
                                 std::to_string(other) + " pixels are others. EyeRaster::begin() keeps the " +
                                 "outlines of a resting eye, and must not keep them over such a change.");
        }
        red += design.core_out > 0.0f;
    }
    std::printf("the lids come and go before %d resting eyes, %d with a part that stays red: as in a first picture\n",
                int(designs().size()), red);
}

// Of every pixel the lids and their shadow leave just the light that its place says: the rows with nothing but the
// shadow, those with an edge in them, and those that are left as they are. So it is in any piece of a strip.
void lids_take()
{
    std::vector<uint16_t> strip(8 * ScreenSize), lit;
    uint32_t dice = 1;
    long shadow = 0, edges = 0;
    bool shades = false;  // A style may have no shadow under its lids.
    std::vector<const Style*> seen;
    for (const EyeDesign& design : designs()) {
        auto lids = std::make_unique<Lids>();
        lids->wear(design);
        const Style& style = lids->style();
        if (std::find(seen.begin(), seen.end(), &style) != seen.end()) continue;
        seen.push_back(&style);
        shades         = shades || (style.shadow_deep > 0.0f && style.shadow_light < 1.0f);
        const int tone = int(32.0f * style.shadow_light + 0.5f);
        for (int pose = 0; pose < 24; ++pose) {
            lids->set({.upper = (pose % 6) / 5.0f, .lower = (pose % 4) / 3.0f, .glare = pose / 12 * 0.7f,
                       .down = (pose % 3 - 1) * 0.3f});
            const int left = pose % 2 * 40, width = ScreenSize - 2 * left;
            for (int top = 0; top < ScreenSize; top += 8) {
                const int rows = std::min(8, ScreenSize - top);
                if (lids->covers(top, rows)) continue;
                for (int y = 0; y < rows; ++y) {
                    for (int x = 0; x < width; ++x) {
                        dice                 = dice * 1664525u + 1013904223u;
                        const bool light     = x + left >= lids->from(top + y) && x + left < lids->to(top + y);
                        strip[y * width + x] = light ? uint16_t(dice >> 16) : 0;
                    }
                }
                lit = strip;
                lids->draw(top, rows, left, width, strip.data());
                for (int y = 0; y < rows; ++y) {
                    for (int x = 0; x < width; ++x) {
                        const int i = y * width + x, middle = (top + y) * Sub + Sub / 2;
                        if (lit[i] == 0) continue;
                        const Lids::Edges edge = lids->at(x + left);
                        const auto across      = lids->across(x + left);
                        const auto in          = [](int steps) { return std::clamp(steps / Sub + Sub / 2, 0, Sub); };
                        const int open         = std::min(in((middle - edge.upper) * across.upper),
                                                          in((edge.lower - middle) * across.lower)),
                                  dark = in((edge.shade - middle) * across.upper),
                                  part = open / 2 * (32 * Sub - (32 - tone) * dark) >> 11;
                        const int before = __builtin_bswap16(lit[i]), after = __builtin_bswap16(strip[i]);
                        const bool right = after >> 11 == (before >> 11) * part >> 5 &&
                                           (after >> 5 & 63) == (before >> 5 & 63) * part >> 5 &&
                                           (after & 31) == (before & 31) * part >> 5;
                        need(right, "a pixel under a lid has the light that its edges leave: " + std::to_string(part) +
                                        " of 32 parts (column " + std::to_string(x + left) + ", row " +
                                        std::to_string(top + y) + ")");
                        shadow += part == tone, edges += part > 0 && part < tone;
                    }
                }
            }
        }
    }
    need(edges > 1000, "the lids of this style have edges");
    need(shadow > 10000 || !shades, "the lids of this style throw a shadow");
}

// Every kind of eye lives in this style for a while, is shaken and uses its power: nothing is drawn outside the
// round screen, and the screen is never all dark once the eye is open.
void living()
{
    for (const uint8_t kind : {kinds::Tomoe, kinds::Mangekyo, kinds::Eternal, kinds::Rinnegan}) {
        const auto screen = std::make_unique<EyeScreen>(int(&eye_of(kind) - designs().data()));
        Picture picture;
        uint32_t now = 0;
        for (int i = 0; i < 900; ++i) {
            const bool finger = i >= 500 && i < 504;  // A tap.
            screen->shake(i >= 300 && i < 400 ? 0.8f : 0.0f);
            screen->touch(finger, 233, 300, now += 17);
            draw(*screen, picture);
            int lit = 0;
            for (int y = 0; y < ScreenSize; ++y) {
                for (int x = 0; x < ScreenSize; ++x) {
                    const bool on = picture[y * ScreenSize + x] != 0;
                    lit += on;
                    if (on && std::hypot(x + 0.5f - Radius, y + 0.5f - Radius) > Radius + 1.0f)
                        need(false, "light between the lids ends at the rim of the round screen: column " +
                                        std::to_string(x) + ", row " + std::to_string(y) + " is lit.");
                }
            }
            // The first blink shuts the round pattern: the eye is open once its white is there.
            const Pose pose = screen->life().pose();
            if (i > 60 && pose.white > 0.0f && pose.upper < 0.9f)
                need(lit > 1000, std::string("the open eye is never dark: of ") + design_file(screen->current()) +
                                     " only " + std::to_string(lit) + " pixels are lit in picture " +
                                     std::to_string(i) + ". Its lids, or its shadow, leave too little.");
        }
    }
    std::puts("every kind of eye lives in it");
}

// An eye that bleeds, in this style. The blood lies in the night below the lower lid, inside the round screen, there
// is a good deal of it, and the panel shows every picture of it: the strips in which it stands are kept truly.
void bleeding()
{
    if (!feel::WholeEye) {
        std::puts("without anything beside the iris, no eye bleeds in it");
        return;
    }
    const int eye     = eye_named("佐助 · 永恒");
    const auto screen = std::make_unique<EyeScreen>(eye);
    PosedEye posed(eye);
    Picture picture;
    Panel panel;
    uint32_t now = 0;
    // The most pixels of blood in a picture, and the night below the lids in that one: only in the columns in which the
    // blood runs down (engine/view/tears.h, Runs, in radii of the iris). Lids that lie at the rim of the screen, or
    // beyond it, leave it no room there.
    long most = 0, room = 0;
    const auto runs = [](int x) {
        const float at = (x + 0.5f - Radius) / IrisRadius;
        return std::fabs(at + 1.12f) <= 0.13f || std::fabs(at - 1.42f) <= 0.17f;
    };
    bool asked = false;
    for (int i = 0; i < 1500; ++i) {
        if (i >= 500 && !asked) asked = screen->cast(screen->life().effects().named("blood"));
        screen->touch(false, 233, 300, now += 17);
        panel.show(*screen, picture);
        need(panel.wrong(picture).empty(),
             "the panel shows an eye that bleeds as it was drawn: picture " + std::to_string(i));
        const Life::Pose pose = screen->life().pose();
        if (pose.blood.to <= pose.blood.from) continue;
        posed.pose(pose);
        long red = 0, night = 0;
        for (int x = 0; x < ScreenSize; ++x) {
            // The edge of a lid is soft for half a pixel across it, and that is more rows along a column where the lid
            // is steep. Below those rows only blood is lit.
            const int steep = posed.lids->across(x).lower, soft = steep > 0 ? (Sub / 2 + steep - 1) / steep : Sub / 2;
            int edge = posed.lids->at(x).lower;
            // A line along the lids lies below that. In the next column it is as much lower as its edge is soft here.
            if (styles::has_line(posed.lids->style()))
                for (const int beside : {-1, 0, 1})
                    edge = std::max(edge, posed.lids->outer(std::clamp(x + beside, 0, ScreenSize - 1)).lower);
            for (int y = std::max(edge / Sub + soft + 1, 0); y < ScreenSize; ++y) {
                night += runs(x) && std::hypot(x + 0.5f - Radius, y + 0.5f - Radius) <= Radius;
                const int c = __builtin_bswap16(picture[y * ScreenSize + x]);
                if (c == 0) continue;
                // With a skin around the eye the blood runs over that, and all else is skin.
                const bool blood = (c >> 11) <= 15 && (c >> 5 & 63) <= 2 && (c & 31) <= 1;
                if (styles::has_skin(posed.lids->style()) && !blood) continue;
                const std::string where = " (column " + std::to_string(x) + ", row " + std::to_string(y) +
                                          ", picture " + std::to_string(i) + ")";
                need(std::hypot(x + 0.5f - Radius, y + 0.5f - Radius) <= Radius + 1.0f,
                     "blood stays on the round screen" + where);
                need(blood, "below the soft edge of the lower lid, which lies " + std::to_string(soft) +
                                " rows below the row that Lids::at() says, nothing is lit but blood" + where);
                ++red;
            }
        }
        if (red > most) most = red, room = night;
    }
    std::printf("an eye bleeds in it: %ld pixels of blood at most, where %ld have room\n", most, room);
    need(most >= std::min(5000L, room / 2), "there is a good deal of blood: at most " + std::to_string(most) +
                                                " pixels, where " + std::to_string(room) + " have room below the lids");
    assert(asked && panel.seams == 0 && !screen->life().casting());
}

// The blood runs down and runs off, in steps finer than those of any film, under lids that stand in three places. A
// strip that says the same of itself in two pictures has the same blood in both: also where the end of a streak leaves
// the round screen, one column after the other.
void streaks_stand()
{
    if (!feel::WholeEye) return;
    PosedEye posed(eye_named("佐助 · 永恒"));
    long stood = 0;
    for (const float shut : {0.0f, 0.5f, 1.0f}) {
        std::map<std::pair<int, int>, std::vector<uint16_t>> strips;  // By the strip, and by what it says of itself.
        constexpr int Fine = 1500;
        for (int i = 0; i <= 2 * Fine; ++i) {
            Pose pose;
            pose.white = 1.0f;
            pose.upper = feel::UpperRest + (1.0f - feel::UpperRest) * shut;
            pose.lower = feel::LowerRest + (1.0f - feel::LowerRest) * shut;
            pose.blood = {float(std::max(i - Fine, 0)) / Fine, float(std::min(i, Fine)) / Fine};
            posed.pose(pose);
            for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
                const Ground ground = posed.ground(strip);
                if (ground == Ground::None) continue;
                const int top = strip * EyeRaster::StripRows, rows = std::min(EyeRaster::StripRows, ScreenSize - top);
                std::vector<uint16_t> blood(std::size_t(rows) * ScreenSize);
                posed.tears.draw(top, rows, 0, ScreenSize, blood.data());
                const auto [first, fresh] = strips.try_emplace({strip, int(ground)}, blood);
                stood += !fresh;
                need(first->second == blood, "a strip that says the same of itself has the same blood in it: strip " +
                                                 std::to_string(strip) + ", step " + std::to_string(i));
            }
        }
    }
    need(stood > 0, "strips stand while the blood runs");
}

// The faces of the lids: every style has them, whether it gives their arcs or not.
void faces()
{
    const auto lids  = std::make_unique<Lids>();
    const Outline& o = lids->style().shape;
    const Lids::Pose rest{feel::UpperRest, feel::LowerRest};
    const auto with = [&](float upper, float smile, float slant) {
        Lids::Pose pose = rest;
        pose.upper = upper, pose.smile = smile, pose.slant = slant;
        lids->set(pose);
    };
    const int middle  = ScreenSize / 2;
    const auto beside = [&](float part) {  // A column at a part of the way from the middle to a corner.
        return middle + int(IrisRadius * part * (part < 0.0f ? -o.inner_x : o.outer_x));
    };
    lids->set(rest);
    const Rows at_rest = rows(*lids, middle);
    const float open   = at_rest.lower - at_rest.upper;
    // How much higher the upper lid stands at the left than at the right, as it rests and with a face.
    const auto lean = [&] { return rows(*lids, beside(0.55f)).upper - rows(*lids, beside(-0.55f)).upper; };
    // The same beside a straight line between its corners: so much the lid itself is turned.
    const auto turned = [&](const Outline& corners) {
        return lean() - 0.55f * IrisRadius * (corners.outer_y - corners.inner_y);
    };
    const float level = lean();

    // A smile brings the lower lid up, further the more it is, and takes most of its bend down away, or bends it up.
    // Something stays open.
    const auto bend = [&] {
        return 0.5f * (rows(*lids, beside(-0.8f)).lower + rows(*lids, beside(0.8f)).lower) - rows(*lids, middle).lower;
    };
    const float hangs = bend();
    float last        = at_rest.lower;
    for (int step = 1; step <= 20; ++step) {
        with(rest.upper, step * 0.05f, 0.0f);
        const float now = rows(*lids, middle).lower;
        need(now <= last + 0.02f,
             "the lower lid goes up all the way of a smile: at " + said(step * 0.05f) + " it goes down.");
        last = now;
    }
    const Rows smiles = rows(*lids, middle);
    // A straight lid is a squint: below the iris the lid is a bow from a third of a smile on, only lower than at the
    // whole.
    const auto bow = [&] {
        const int half = int(0.5f * IrisRadius);
        return 0.5f * (rows(*lids, middle - half).lower + rows(*lids, middle + half).lower) - rows(*lids, middle).lower;
    };
    const float bows = bow();
    lids->set(rest);
    const float hung = bow();
    // A lid that rests below the screen has no row there: what it bends by at rest is not known, and nothing to compare
    // with.
    const bool known = at_rest.lower < ScreenSize;
    for (const float smile : {0.33f, 0.5f, 0.67f, 0.85f}) {
        if (!known) break;
        with(rest.upper, smile, 0.0f);
        need(bow() > bows - 0.35f * (bows - hung),
             "the lower lid is a bow in " + said(smile) + " of a smile, as in a whole one: it bends up by " +
                 said(bow()) + " pixels, at the whole by " + said(bows) + " and at rest by " + said(hung) + ".");
    }
    with(rest.upper, 1.0f, 0.0f);
    need(at_rest.lower - smiles.lower > 0.30f * open, "a smile is seen: its lower lid comes up over " +
                                                          said((at_rest.lower - smiles.lower) / open) +
                                                          " of the opening.");
    need(smiles.lower - smiles.upper > 0.10f * open, "an eye that smiles is not shut by it.");
    // Also in a low eye, whose corners sink for it. The upper lid does not go with them.
    need(hangs < 0.0f && bend() > 0.05f * IrisRadius, "in a smile the lower lid bends up: at rest its middle is " +
                                                          said(-hangs) + " pixels below its ends, and in a smile " +
                                                          said(bend()) + " above them.");
    need(std::fabs(smiles.upper - at_rest.upper) < 0.12f * IrisRadius,
         "the upper lid stays above the iris where it is in a smile: it moves by " +
             said(smiles.upper - at_rest.upper) + " pixels.");
    // Shut, both lids meet in the arc of a laugh, and no light is left.
    with(1.0f, 1.0f, 0.0f);
    for (int x = 0; x < ScreenSize; ++x)
        need(lids->at(x).lower <= lids->at(x).upper, "a laugh with shut lids leaves no light.");
    need(bend() > 1.0f, "the arc of a laugh bends up in the middle: by " + said(bend()) + " pixels.");
    // So it is with every part of a smile: shut, both lids are one arc from corner to corner. They come to it without a
    // jump, and so does a smile that comes while they are shut.
    std::vector<Lids::Edges> before(ScreenSize);
    const auto keep = [&] {
        for (int x = 0; x < ScreenSize; ++x) before[x] = lids->at(x);
    };
    const int from = std::max(beside(-1.0f), 0), to = std::min(beside(1.0f), ScreenSize - 1);
    const auto stays = [&](float most, const std::string& what) {
        for (int x = from; x <= to; ++x) {
            const float moved = std::max(std::fabs(float(lids->at(x).upper - before[x].upper)),
                                         std::fabs(float(lids->at(x).lower - before[x].lower))) /
                                Lids::Sub;
            need(moved < most,
                 what + ": a lid jumps by " + said(moved) + " pixels in column " + std::to_string(x) + ".");
        }
    };
    for (int step = 0; step <= 20; ++step) {
        const float smile = step * 0.05f;
        with(0.9999f, smile, 0.0f), keep();
        with(1.0f, smile, 0.0f);
        stays(1.0f, "the lids shut evenly in " + said(smile) + " of a smile");
        const int over = lids->at(middle).upper - lids->at(middle).lower;
        for (int x = from; x <= to; ++x)
            need(std::abs(lids->at(x).upper - lids->at(x).lower - over) <= 2,
                 "shut, both lids are one arc in " + said(smile) + " of a smile, also in column " + std::to_string(x) +
                     ".");
    }
    for (const float upper : {rest.upper, 0.6f, 0.9f, 0.97f, 1.0f}) {
        with(upper, 0.0f, 0.0f), keep();
        with(upper, 0.0001f, 0.0f);
        stays(1.0f, "a smile begins evenly with lids at " + said(upper));
        for (int step = 1; step <= 200; ++step, keep()) {
            with(upper, step * 0.005f, 0.0f);
            stays(3.0f, "a smile comes evenly to lids at " + said(upper) + ", also at " + said(step * 0.005f));
        }
    }

    // Angry, the upper lid goes down towards the inner corner, and leaves the pupil free. Worried, it is the other way.
    // A style that is made with mirrored() has its inner corner at the right.
    const float inner = o.worried_corners.inner > o.worried_corners.outer ? -1.0f : 1.0f;
    with(rest.upper, 0.0f, 1.0f);
    need(inner * (lean() - level) < 0.0f, "the upper lid of an angry eye goes down towards the inner corner: by " +
                                              said(lean() - level) +
                                              " pixels. The arc is made from the lid at rest. If that does not suit "
                                              "this eye, give it one: angry_upper in "
                                              "engine/kinds/outline.h.");
    need(rows(*lids, middle).upper < Radius, "an angry eye sees with its pupil: now the lid is " +
                                                 said((rows(*lids, middle).upper - Radius) / IrisRadius) +
                                                 " radii below the middle.");
    const float angry = turned(o);
    with(rest.upper, 0.0f, -1.0f);
    const float worried = turned(o.moved(o.worried_corners, 1.0f));
    // A lid that lies low on the iris has no room for that, and its corners do it all.
    if (at_rest.upper < Radius - 0.75f * IrisRadius)
        need(inner * (worried - angry) > 3.0f,
             "the upper lid of a worried eye turns nearer to the inner corner than that of an angry one, whatever its "
             "corners do: by " +
                 said(inner * (worried - angry)) + " pixels.");
    need(inner * (lean() - level) > 0.0f,
         "the upper lid of a worried eye goes down towards the outer corner: by " + said(lean() - level) + " pixels.");

    // The corners stay on the screen, wherever a face moves them.
    for (const Outline& face : {o.moved(o.smile_corners, 1.0f), o.moved(o.worried_corners, 1.0f)})
        need(std::max(std::hypot(face.inner_x, face.inner_y), std::hypot(face.outer_x, face.outer_y)) * IrisRadius <
                 Radius,
             "a face leaves the corners of the eye on the screen.");
    // Worried, the corners move as well, and the lids with them: seen at the lower lid, which has no face of its own
    // then.
    const auto low_ends = [&] { return rows(*lids, beside(-0.97f)).lower - rows(*lids, beside(0.97f)).lower; };
    lids->set(rest);
    const float leans = low_ends();
    with(rest.upper, 0.0f, -1.0f);
    need(inner * (low_ends() - leans) < -1.0f, "the inner corner of a worried eye rises, and the outer one sinks.");
    // A little worry is seen: a half of it is two thirds of the way.
    const float whole_way = low_ends() - leans;
    with(rest.upper, 0.0f, -0.5f);
    need(std::fabs((low_ends() - leans) / whole_way - 2.0f / 3.0f) < 0.1f,
         "half a worry is two thirds of the way, not " + said((low_ends() - leans) / whole_way) + ".");

    // A style may give one arc of a face alone: that one stays, and the others are made.
    Outline own    = o;
    own.smile_shut = {0.1f, -2.0f, 0.5f}, own.smile_lower = own.angry_upper = {};
    const Outline made = faced(own);
    need(made.smile_shut.y == -2.0f && made.smile_shut.pull == 0.5f, "an arc that a style gives is not made anew");
    need(made.smile_lower.pull > 0.0f && made.angry_upper.pull > 0.0f, "an arc that a style leaves out is made");
    need(made.worried_upper.y == o.worried_upper.y && made.worried_corners.inner == o.worried_corners.inner,
         "a face that is there stays");

    // An eye without a face has the lids that it had, and one that is told more than there is has the most.
    with(rest.upper, 2.0f, -2.0f);
    const uint32_t most = lids->made();
    with(rest.upper, 1.0f, -1.0f);
    need(lids->made() == most, "a face ends at its whole");
    lids->set(rest);
    need(rows(*lids, middle).lower == at_rest.lower && rows(*lids, middle).upper == at_rest.upper,
         "after a face the lids rest as before");
    std::printf(
        "a smile brings the lower lid up over %.2f of the opening; the upper lid leans by %.0f pixels at rest, and "
        "turns by %.1f from worry to anger\n",
        (at_rest.lower - smiles.lower) / open, level, inner * (worried - angry));
}

// Between the iris and the white lies the line of the style, and without a line nothing: no pixel there is darker than
// both of them, at rest, looking aside and glowing.
void rim()
{
    int with = 0, without = 0;
    for (int i = 0; i < int(designs().size()); ++i) {
        const Style& style = styles::of(designs()[i]);
        if (!designs()[i].white || !style.whole_eye) continue;
        PosedEye eye(designs()[i]);
        eye.bare         = true;
        EyeDesign design = designs()[i];  // The same eye, light from the middle to the rim.
        design.inner = design.middle = design.outer = {240, 240, 240};
        design.contours = {}, design.rings = {}, design.stops = {};
        design.pupil = design.core_in = design.core_out = 0.0f;
        eye.figure.put(design, 0.0f);
        eye.iris->show(design);
        const float radius = styles::iris_radius(style);
        for (const Pose& pose : {Pose{.white = 1.0f}, Pose{.look = {0.4f, 0.0f}, .white = 1.0f}, Pose{.white = 1.0f, .glow = 0.8f}}) {
            Picture picture;
            eye.draw(pose, picture);
            // From the white at the left of the iris to its middle.
            const uint16_t* const row = &picture[ScreenSize / 2 * ScreenSize];
            const int from = int(Radius - 1.15f * radius), to = ScreenSize / 2;
            const int white = brightness(row[from]), iris = brightness(row[to]);
            int darkest = white;
            for (int x = from; x < to; ++x) darkest = std::min(darkest, brightness(row[x]));
            const bool dark = darkest < std::min(iris, white) * 9 / 10;
            need(dark == (style.rim_line > 0.0f),
                 std::string(designs()[i].name) + (dark ? ": the style has no line, and something dark lies between the iris and the white"
                                                        : ": the line around the iris is not seen"));
        }
        ++(style.rim_line > 0.0f ? with : without);
    }
    std::printf("%d irises have the line of their style, and %d meet the white without one\n", with, without);
}

}  // namespace

int main()
{
    shape();
    rim();
    faces();
    aside();
    round_screen();
    lids_come();
    lids_take();
    living();
    bleeding();
    streaks_stand();
    std::puts("ok");
}
