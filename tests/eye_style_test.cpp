/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include "eye_style_ranges.h"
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
constexpr int Sub          = Lids::Sub;

// The rows of the edges in a column, in pixels.
struct Rows {
    float upper, lower, shade;
};
Rows rows(const Lids& lids, int column)
{
    const Lids::Edges edges = lids.at(column);
    return {float(edges.upper) / Sub, float(edges.lower) / Sub, float(edges.shade) / Sub};
}

// A number for the words of a test that fails.
std::string said(float number)
{
    char text[24];
    std::snprintf(text, sizeof(text), "%.2f", number);
    return text;
}

// What the drawing relies on, whatever the style is.
void shape()
{
    // Every number of the style is in the range that the table of its fields gives it (engine/kinds/style.h).
    for (const Style& style : styles::All) need(outside(style).empty(), "a number of the style is outside its range: " + outside(style) + ".");
    const Outline& o = feel::Shape;
    // Both corners lie on the round screen, and the inner one is at the left.
    need(o.inner_x < 0.0f && o.outer_x > 0.0f,
         "the inner corner of Shape lies at the left of the middle, and the outer one at the right.");
    const float inner = std::hypot(o.inner_x, o.inner_y) * feel::Size,
                outer = std::hypot(o.outer_x, o.outer_y) * feel::Size;
    need(inner <= 1.0f && outer <= 1.0f, "both corners of Shape lie on the round screen: now they are at " +
                                             said(inner) + " and " + said(outer) +
                                             " of the way from the middle to its rim.");
    // The white needs no pattern of thresholds: it is a colour of the panel.
    need(feel::White.r % 8 == 0 && feel::White.g % 4 == 0 && feel::White.b % 8 == 0,
         "White is a colour that the panel has: red and blue are multiples of 8, and green is one of 4.");
    need(feel::LidLine.r % 8 == 0 && feel::LidLine.g % 4 == 0 && feel::LidLine.b % 8 == 0,
         "LidLine is a colour that the panel has: red and blue are multiples of 8, and green is one of 4.");
    need(feel::Skin.r % 8 == 0 && feel::Skin.g % 4 == 0 && feel::Skin.b % 8 == 0,
         "Skin is a colour that the panel has: red and blue are multiples of 8, and green is one of 4.");
    need(feel::SkinFull <= feel::SkinEnd, "the skin ends beyond its full tone: SkinEnd is no less than SkinFull.");
    // The iris stays on the screen wherever the eye looks. A row whose rim crosses the edge of the screen is drawn
    // flat, and beside the others that is a band across the picture.
    const float most = feel::LookWide + feel::TinyJump, near = feel::StareNear;
    for (const auto& [x, y] :
         {std::pair{most, 0.0f}, {-most, 0.0f}, {most, feel::FightDown}, {-most, -feel::FightUp}}) {
        Eyeball ball;
        ball.set({x, y, near});
        const float edge = (std::fabs(ball.middleX()) + ball.wide()) * feel::Size;
        need(edge <= 1.0f, "the iris stays on the screen when the eye looks as far as LookWide: now its rim comes to " +
                               said(edge) +
                               " of the way from the middle to the edge. Make IrisSize or LookWide smaller.");
    }

    const auto lids = std::make_unique<Lids>();
    // Wide open, the lids and the shadow stand clear of the iris that rests in the middle: a fast turn is drawn
    // without them.
    lids->set({});
    assert(lids->wide());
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
    const std::pair<const char*, Lids::Pose> open[] = {{"at rest", {feel::UpperRest, feel::LowerRest}},
                                                       {"alert", {feel::UpperAlert, feel::LowerAlert}},
                                                       {"bored", {feel::UpperBored, feel::LowerBored}},
                                                       {"in the glare", {feel::UpperRest, feel::LowerRest, 1.0f}}};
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
        lids->set({step * 0.01f, feel::LowerRest});
        const Rows at    = rows(*lids, middle);
        const float open = at.lower - at.upper;
        need(open <= last + 0.02f, "a lid that closes goes one way only: at " + said(step * 0.01f) +
                                       " of its way the eye opens "
                                       "again. The arc for shut and the arcs for rest need about the same pull.");
        last = open;
    }
    // Shut, no light is left.
    lids->set({1.0f, feel::LowerRest});
    for (int x = 0; x < ScreenSize; ++x)
        need(lids->at(x).lower <= lids->at(x).upper, "shut, no light is left between the lids.");
    for (int y = 0; y < ScreenSize; ++y) assert(lids->from(y) >= lids->to(y));
    std::puts("the corners are on the screen, the open lids are clear of the iris, and shut they leave no light");
}

// Wherever the eye looks, all of its iris is seen that the lids and the shadow leave free: nothing else cuts it off.
void aside()
{
    PosedEye eye(eye_of(kinds::Mangekyo));
    const auto lids = std::make_unique<Lids>();  // The same lids, over the whole screen.
    Eyeball seen;
    Picture picture, ball;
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
                seen.set({pose.look.x, pose.look.y, pose.near});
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
    std::vector<const Style*> seen;
    for (const EyeDesign& design : designs()) {
        auto lids = std::make_unique<Lids>();
        lids->wear(design);
        const Style& style = lids->style();
        if (std::find(seen.begin(), seen.end(), &style) != seen.end()) continue;
        seen.push_back(&style);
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
    need(shadow > 10000 && edges > 1000, "the lids of this style throw a shadow, and have edges");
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
    long most = 0, room = 0;  // The most pixels of blood in a picture, and the night below the lids in that one.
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
                night += std::hypot(x + 0.5f - Radius, y + 0.5f - Radius) <= Radius;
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
    std::printf("an eye bleeds in it: %ld pixels of blood at most\n", most);
    // An eye that fills the screen leaves little night for the blood to run through.
    need(most > std::min(5000L, room / 10), "there is a good deal of blood: at most " + std::to_string(most) +
                                                " pixels, in a night of " + std::to_string(room) + " below the lids");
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

}  // namespace

int main()
{
    shape();
    aside();
    round_screen();
    lids_come();
    lids_take();
    living();
    bleeding();
    streaks_stand();
    std::puts("ok");
}
