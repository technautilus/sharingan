/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// An opening without corners (Round in engine/kinds/style.h): the lids, the line that goes round its ends, the skin and
// the shade there. In the pack tests/packs/round_ends four eyes have one, and the first eye has both of its corners.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include "eye_style_rules.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

using namespace eyes;

namespace {

constexpr int Sub = Lids::Sub;

std::string said(float number)
{
    char text[24];
    std::snprintf(text, sizeof(text), "%.2f", number);
    return text;
}
const Style& style_of(int eye)
{
    return styles::of(designs()[eye]);
}

struct Named {
    std::string name;
    Pose pose;
};
// Lids as the life has them: a whole blink, and the faces, with an eye that looks up and down.
std::vector<Named> poses(int eye)
{
    const Style& style = style_of(eye);
    const float upper = style.upper_rest, lower = style.lower_rest;
    std::vector<Named> all{
        {"wide open", {.white = 1.0f}},
        {"at rest", {.upper = upper, .lower = lower, .white = 1.0f}},
        {"looking down", {.look = {0.1f, 0.2f}, .upper = upper, .lower = lower, .follow = 0.2f, .white = 1.0f}},
        {"in the glare", {.upper = upper, .lower = lower, .glare = 1.0f, .white = 1.0f}},
        {"worried", {.upper = upper, .lower = lower, .white = 1.0f, .slant = -1.0f}},
        {"angry", {.upper = upper, .lower = lower, .white = 1.0f, .slant = 1.0f}},
        {"with a half of a smile", {.upper = upper, .lower = lower, .white = 1.0f, .smile = 0.5f}},
        {"laughing", {.upper = 1.0f, .lower = lower, .white = 1.0f, .smile = 1.0f}}};
    for (const float shut : {0.4f, 0.6f, 0.75f, 0.9f, 0.97f, 1.0f})
        all.push_back({"shut by " + said(shut), {.upper = shut, .lower = lower, .white = 1.0f}});
    return all;
}

struct Point {
    float x, y;
};
float between(Point one, Point other)
{
    return std::hypot(one.x - other.x, one.y - other.y);
}
// How far a point is from a line through many others.
float away(Point from, const std::vector<Point>& line)
{
    float least = 1e9f;
    for (std::size_t i = 0; i + 1 < line.size(); ++i) {
        const Point a = line[i], b = line[i + 1];
        const float x = b.x - a.x, y = b.y - a.y, whole = x * x + y * y;
        const float part =
            whole > 0.0f ? std::clamp(((from.x - a.x) * x + (from.y - a.y) * y) / whole, 0.0f, 1.0f) : 0.0f;
        least = std::min(least, between(from, {a.x + part * x, a.y + part * y}));
    }
    return least;
}

// An eye that is posed, and where its two ends are.
struct Eye : PosedEye {
    const Style& style;
    float iris;     // The radius of its iris in pixels.
    Point ends[2];  // Of the opening, without a face.

    explicit Eye(int which) : PosedEye(which), style(style_of(which)), iris(styles::iris_radius(style))
    {
        const Outline& o = style.shape;
        ends[0]          = {Radius + o.inner_x * iris, Radius + o.inner_y * iris};
        ends[1]          = {Radius + o.outer_x * iris, Radius + o.outer_y * iris};
    }
    // One edge of the opening, from end to end, and the edge of the line around it.
    std::vector<Point> lid(bool below, const Point (&from)[2]) const
    {
        std::vector<Point> line{from[0]};
        for (int x = int(ends[0].x) + 1; x + 1 < ends[1].x; ++x) {
            const Lids::Edges its = lids->at(x);
            const float middle    = 0.5f * float(its.upper + its.lower);
            line.push_back({x + 0.5f, (its.upper >= its.lower ? middle : float(below ? its.lower : its.upper)) / Sub});
        }
        line.push_back(from[1]);
        return line;
    }
    // The ends in this pose: a face moves them up or down.
    void ends_now(const Pose& pose, Point (&now)[2]) const
    {
        now[0] = ends[0], now[1] = ends[1];
        const auto by = [&](const Outline::Corners& corners, float part) {
            now[0].y += corners.inner * part * iris, now[1].y += corners.outer * part * iris;
        };
        if (pose.slant < 0.0f) by(style.shape.worried_corners, 1.0f);
        if (pose.smile > 0.0f) by(style.shape.smile_corners, pose.smile);
    }
};

// Near its ends each lid stands further from the middle between the two than that of an eye with corners, by as much as
// makes a circle of an arc, or by a part of that. Beyond them nothing is open.
void lids(int which)
{
    Style sharp = style_of(which);
    sharp.round = 0.0f;
    Eye eye(which);
    auto corners = std::make_unique<Lids>();
    corners->wear(Dressed{sharp});
    const float middle = 0.5f * (eye.ends[0].x + eye.ends[1].x), half = 0.5f * (eye.ends[1].x - eye.ends[0].x);
    int open = 0;
    for (const auto& [name, pose] : poses(which)) {
        eye.pose(pose);
        // At the end of a blink the lids go a little over each other, and that is not a part of the shape.
        if (pose.upper > 0.65f) continue;
        Lids::Pose same{pose.upper, pose.lower, pose.glare, pose.follow, pose.smile, pose.slant};
        enlarge(same, eye.lids->larger());
        corners->set(same);
        const std::string where = std::string(designs()[which].name) + ", " + name + ", column ";
        for (int x = 0; x < ScreenSize; ++x) {
            const Lids::Edges its = eye.lids->at(x), other = corners->at(x);
            const float side = (x + 0.5f - middle) / half;
            if (std::fabs(side) >= 1.0f + 0.5f / half)
                need(its.lower <= its.upper, "beyond its ends the eye is shut: " + where + std::to_string(x));
            if (std::fabs(side) > 0.97f || other.lower <= other.upper) continue;
            const float more    = 1.0f + eye.style.round * (1.0f / std::sqrt(1.0f - side * side) - 1.0f);
            const float between = 0.5f * float(other.upper + other.lower);
            // The arcs with corners go straight for a few columns, and what that is off gets larger with them.
            const auto stands = [&](int is, int was) {
                return std::fabs(float(is) - between - (float(was) - between) * more) < (0.1f + 0.1f * more) * Sub;
            };
            need(stands(its.upper, other.upper) && stands(its.lower, other.lower),
                 "each lid stands as far from the middle as Round says: " + where + std::to_string(x));
            need(its.shade >= its.upper, "the shadow begins at the lid: " + where + std::to_string(x));
            ++open;
        }
        // One column within each end it is open already, by more than a corner is: the end stands upright.
        if (pose.smile > 0.0f) continue;
        for (const int x : {int(eye.ends[0].x) + 2, int(eye.ends[1].x) - 3}) {
            const float high = float(eye.lids->at(x).lower - eye.lids->at(x).upper) / Sub,
                        was  = float(corners->at(x).lower - corners->at(x).upper) / Sub;
            need(high > 2.5f * was,
                 "the opening ends upright: it is " + said(high) + " pixels high there, " + where + std::to_string(x));
        }
    }
    need(open > 1000, "the lids are open");
}

// The opening of the first of them is a circle at rest: each pixel at its edge has the light that a circle has there.
void circle(int which)
{
    Eye eye(which);
    Picture picture;
    eye.draw({.upper = eye.style.upper_rest, .lower = eye.style.lower_rest, .white = 1.0f}, picture);
    const float radius = 2.0f * eye.iris;
    float most = 0.0f, sum = 0.0f;
    for (int y = 0; y < ScreenSize; ++y) {
        for (int x = 0; x < ScreenSize; ++x) {
            const float far = std::hypot(x + 0.5f - Radius, y + 0.5f - Radius);
            if (far < 1.2f * eye.iris) continue;
            const float is = float(__builtin_bswap16(picture[y * ScreenSize + x]) >> 5 & 63) * 4.0f / eye.style.white.g;
            const float want = std::clamp(radius - far + 0.5f, 0.0f, 1.0f);
            most             = std::max(most, std::fabs(is - want)), sum += is - want;
        }
    }
    std::printf("the circle: a pixel is off by %.2f at most, and all of them by %.0f\n", most, sum);
    need(most < 0.25f, "the opening is a circle: a pixel at its edge is off by " + said(most) + " of its light");
    // A tenth of a pixel along its edge.
    need(std::fabs(sum) < 125.0f, "and as large as one: it is off by " + said(sum) + " pixels");
}

// The line is as wide as the style says straight across the lid, and it goes round both ends, as wide there as the
// wider of the two lines.
void line(int which)
{
    Eye eye(which);
    const Style& s = eye.style;
    for (const auto& [name, pose] : poses(which)) {
        eye.pose(pose);
        const std::string where = std::string(designs()[which].name) + ", " + name;
        const float share = LidLine::share(s, std::max((pose.upper - s.upper_rest) / (1.0f - s.upper_rest), 0.0f));
        const float in    = std::max(s.upper_line_in, s.lower_line_in * share) * eye.iris,
                    out   = std::max(s.upper_line_out, s.lower_line_out * share) * eye.iris;
        Point now[2];
        eye.ends_now(pose, now);
        const std::vector<Point> lid[2] = {eye.lid(false, now), eye.lid(true, now)};
        // Where it begins and ends.
        int from = 0, to = ScreenSize - 1;
        const auto high = [&](int x) { return eye.lids->outer(x).lower - eye.lids->outer(x).upper; };
        while (from < ScreenSize - 1 && high(from) <= 0) ++from;
        while (to > 0 && high(to) <= 0) --to;
        need(std::fabs(float(from) - (now[0].x - in)) < 1.1f && std::fabs(float(to) + 1.0f - (now[1].x + out)) < 1.1f,
             "the line goes round an end as wide as the wider of the two: from " + std::to_string(from) + " to " +
                 std::to_string(to + 1) + ", not from " + said(now[0].x - in) + " to " + said(now[1].x + out) + ", " +
                 where);
        for (int x = from + 1; x < to; ++x) {
            const Lids::Edges outer = eye.lids->outer(x);
            for (const bool below : {false, true}) {
                const Point at{x + 0.5f, float(below ? outer.lower : outer.upper) / Sub};
                const float is = away(at, lid[below]);
                // The width at the nearest place of the lid lies between those a little to both sides of here.
                float least = 1e9f, most = 0.0f;
                for (float beside = -1.0f; beside <= 1.0f; beside += 0.25f) {
                    const float part =
                        std::clamp((at.x + beside * (is + 2.0f) - now[0].x) / (now[1].x - now[0].x), 0.0f, 1.0f);
                    const float side  = 2.0f * part - 1.0f;
                    const float near  = side < 0.0f ? (below ? s.lower_line_in : s.upper_line_in)
                                                    : (below ? s.lower_line_out : s.upper_line_out);
                    const float own   = (below ? s.lower_line : s.upper_line);
                    const float times = (below ? share : 1.0f) * eye.iris;
                    const float wide  = (own + (near - own) * side * side) * times;
                    // At its ends it goes over to the wider one.
                    const float end = side < 0.0f ? in : out, over = std::max((std::fabs(side) - 0.6f) / 0.4f, 0.0f);
                    const float all = wide + (end - near * times) * over * over;
                    least = std::min(least, all), most = std::max(most, all);
                }
                need(is > least - 0.8f && is < most + 0.8f,
                     "the line is " + said(least) + " to " + said(most) + " pixels wide, not " + said(is) + ": " +
                         where + ", column " + std::to_string(x) + (below ? ", below" : ", above"));
            }
        }
    }
}

// Every pixel that is all the line stays the line, whatever is laid around it. And one that is a little away from the
// edges of the line and outside the eye has nothing of the night.
void whole(int which)
{
    Eye eye(which);
    Picture picture, line(ScreenSize * ScreenSize);
    const Rgb& colour  = eye.style.lid_line;
    const uint16_t all = __builtin_bswap16(uint16_t(colour.r >> 3 << 11 | colour.g >> 2 << 5 | colour.b >> 3));
    for (const auto& [name, pose] : poses(which)) {
        eye.draw(pose, picture);
        std::fill(line.begin(), line.end(), uint16_t(0));
        for (int top = 0; top < ScreenSize; top += EyeRaster::HalfRows)
            eye.lids->drawLine(top, std::min(EyeRaster::HalfRows, ScreenSize - top), 0, ScreenSize,
                               &line[top * ScreenSize]);
        int count = 0;
        for (int i = 0; i < ScreenSize * ScreenSize; ++i) {
            if (line[i] != all) continue;
            ++count;
            need(picture[i] == all, "the line is not covered: " + std::string(designs()[which].name) + ", " + name +
                                        ", column " + std::to_string(i % ScreenSize) + ", row " +
                                        std::to_string(i / ScreenSize));
        }
        need(count > 500, "there is a line");
    }
}

// Where the white, the line and the skin have one colour, nothing is seen of the places where they meet.
void seams(int which)
{
    Eye eye(which);
    Picture picture;
    int least = 63, most = 0;
    for (const auto& [name, pose] : poses(which)) {
        eye.draw(pose, picture);
        for (int y = 0; y < ScreenSize; ++y) {
            for (int x = 0; x < ScreenSize; ++x) {
                const float far = std::hypot(x + 0.5f - Radius, y + 0.5f - Radius);
                if (far > Radius - 1.0f || far < 1.45f * eye.iris) continue;
                const int is = __builtin_bswap16(picture[y * ScreenSize + x]) >> 5 & 63;
                least = std::min(least, is), most = std::max(most, is);
                need(std::abs(is - eye.style.white.g / 4) <= 6,  // Two parts of a pixel are rounded, each by itself.
                     "nothing lies between the white, the line and the skin: " + std::to_string(4 * is) + " is not " +
                         std::to_string(eye.style.white.g) + ", " + name + ", column " + std::to_string(x) + ", row " +
                         std::to_string(y));
            }
        }
    }
    std::printf("where three things of one colour meet: %d to %d, of %d\n", least, most, eye.style.white.g / 4);
}

// The shade goes round the ends too: from the line as far as the style says, straight across it, and no further.
void shade(int which)
{
    Eye eye(which), without(which);
    without.unpainted = true;
    const Style& s    = eye.style;
    Picture picture, plain;
    for (const auto& [name, pose] : poses(which)) {
        if (pose.smile > 0.0f) continue;
        eye.draw(pose, picture), without.draw(pose, plain);
        Point now[2];
        eye.ends_now(pose, now);
        const auto painted = [&](float x, float y) {
            const int i = int(y) * ScreenSize + int(x);
            return std::hypot(x - Radius, y - Radius) > Radius - 2.0f ? -1 : int(picture[i] != plain[i]);
        };
        for (const bool outer : {false, true}) {
            const float way = outer ? 1.0f : -1.0f, reach = (outer ? s.shade_out : s.shade_in) * eye.iris;
            const float share = LidLine::share(s, std::max((pose.upper - s.upper_rest) / (1.0f - s.upper_rest), 0.0f));
            const float line  = (outer ? std::max(s.upper_line_out, s.lower_line_out * share)
                                       : std::max(s.upper_line_in, s.lower_line_in * share)) *
                                eye.iris;
            const std::string where =
                std::string(designs()[which].name) + ", " + name + (outer ? ", at the right" : ", at the left");
            const Point end = now[outer];
            need(painted(end.x + way * (line + 1.5f), end.y) != 0 && painted(end.x + way * (reach - 3.0f), end.y) != 0,
                 "the shade reaches beyond the end: " + where);
            // Paint is kept at the first column of each piece, and thins out within one.
            need(painted(end.x + way * (reach + 1.5f + LidLine::Piece), end.y) <= 0, "and no further than it says: " + where);
            // Beside the end it is as wide as the style says straight across the line, and has no notch.
            for (const bool below : {false, true}) {
                for (const float beside : {0.02f, 0.05f, 0.10f, 0.15f}) {
                    if (pose.upper > 0.65f) continue;
                    const float from = now[0].x - (outer ? 0.0f : line), to = now[1].x + (outer ? line : 0.0f);
                    const int x     = int(outer ? to - beside * (to - from) : from + beside * (to - from));
                    const auto edge = [&](int x) {
                        return float(below ? eye.lids->outer(x).lower : eye.lids->outer(x).upper) / Sub;
                    };
                    const float slope  = 0.5f * (edge(x + 1) - edge(x - 1)),
                                length = (below ? 1.0f : -1.0f) / std::hypot(1.0f, slope);
                    const float right = -slope * length, down = length;
                    const float corner = below ? (outer ? s.lower_shade_out : s.lower_shade_in)
                                               : (outer ? s.upper_shade_out : s.upper_shade_in),
                                middle = below ? s.lower_shade : s.upper_shade;
                    const float side = 1.0f - 2.0f * beside, over = std::max(1.0f - beside / 0.2f, 0.0f);
                    const float wide = (middle + (corner - middle) * side * side) * eye.iris +
                                       (reach - line - corner * eye.iris) * over * over;
                    const auto at = [&](float away) { return painted(x + 0.5f + right * away, edge(x) + down * away); };
                    const std::string place = where + (below ? ", below" : ", above") + ", column " + std::to_string(x);
                    need(at(wide - 2.5f) != 0, "the shade is " + said(wide) + " pixels wide beside the end: " + place);
                    need(at(wide + 3.0f) <= 0, "and no wider than " + said(wide) + ": " + place);
                }
            }
            // Around the end of a shut lid it is a round one.
            if (pose.upper < 1.0f) continue;
            for (const float turn : {-1.2f, -0.8f, -0.4f, 0.4f, 0.8f, 1.2f}) {
                const float x = way * std::cos(turn), y = std::sin(turn);
                need(painted(end.x + x * (reach - 4.0f), end.y + y * (reach - 4.0f)) != 0 || reach - 4.0f < line,
                     "the shade goes round the end: " + where + ", turned by " + said(turn));
            }
        }
    }
}

// What the lids were before is not seen: neither the pose, however little it differs, nor the style.
void again(int which)
{
    Eye eye(which), other(0);
    const auto same = [&](const Lids& is, const Lids& want, const std::string& when) {
        for (int x = 0; x < ScreenSize; ++x) {
            const Lids::Edges a = is.at(x), b = want.at(x), c = is.outer(x), d = want.outer(x);
            need(a.upper == b.upper && a.lower == b.lower && a.shade == b.shade && c.upper == d.upper &&
                     c.lower == d.lower,
                 "the lids are those of their pose, " + when + ", column " + std::to_string(x));
        }
    };
    const Style& style = eye.style;
    const auto put     = [](Lids& lids, const Style& style, Lids::Pose pose) {
        lids.wear(Dressed{style});
        enlarge(pose, styles::larger(style));
        lids.light(1.0f);
        lids.set(pose);
    };
    auto lids = std::make_unique<Lids>();
    for (int i = 0; i <= 60; ++i) {
        const Lids::Pose pose{0.3f + 0.0002f * i, style.lower_rest};
        auto fresh = std::make_unique<Lids>();
        put(*lids, style, pose), put(*fresh, style, pose);
        same(*lids, *fresh, "after a small step");
    }
    for (const int next : {0, which, 0}) {
        const Style& its = style_of(next);
        auto fresh       = std::make_unique<Lids>();
        put(*lids, its, {0.3f, its.lower_rest}), put(*fresh, its, {0.3f, its.lower_rest});
        same(*lids, *fresh, "after another style");
    }
}

}  // namespace

int main()
{
    need(designs().size() == 5 && !styles::is_round(style_of(0)), "the first eye has corners");
    for (int eye = 1; eye < 5; ++eye) {
        need(styles::is_round(style_of(eye)), "the others have none");
        lids(eye), again(eye);
        if (styles::has_line(style_of(eye))) line(eye), whole(eye);
        if (styles::has_shade(style_of(eye))) shade(eye);
    }
    circle(1), seams(4);
}
