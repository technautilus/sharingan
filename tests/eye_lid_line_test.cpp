/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The line along the lids (engine/view/lid_line.h), for every eye of the build whose style has one: tests/eye_lined.h, and the
// pack tests/packs/two_lines. Beside it, what an eye without a line has of all this: nothing.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <string>

using namespace eyes;

namespace {

constexpr int Sub = Lids::Sub;

std::string said(float number)
{
    char text[24];
    std::snprintf(text, sizeof(text), "%.2f", number);
    return text;
}
std::string at(int column, int row)
{
    return " (column " + std::to_string(column) + ", row " + std::to_string(row) + ")";
}
bool on_screen(int column, int row, float beyond = 0.0f)
{
    return std::hypot(column + 0.5f - Radius, row + 0.5f - Radius) <= Radius + beyond;
}

// An eye in its own style, as the screen puts it on its iris.
struct Eye : PosedEye {
    explicit Eye(int which) : PosedEye(which)
    {
        iris->wear(designs()[which]);
        pose({});
    }
};

struct Named {
    const char* name;
    Pose pose;
};
// Lids as the life has them, from wide open to shut, with an eye that looks up and down.
std::vector<Named> poses(const Style& style)
{
    const float upper = style.upper_rest, lower = style.lower_rest;
    return {{"wide open", {.white = 1.0f}},
            {"at rest", {.upper = upper, .lower = lower, .white = 1.0f}},
            {"looking down", {.look = {0.2f, 0.2f}, .upper = upper, .lower = lower, .follow = 0.2f, .white = 1.0f}},
            {"in the glare", {.upper = upper, .lower = lower, .glare = 1.0f, .white = 1.0f}},
            {"half shut", {.upper = 0.6f, .lower = lower, .white = 1.0f}},
            {"nearly shut", {.upper = 0.97f, .lower = lower, .white = 1.0f}},
            {"worried", {.upper = upper, .lower = lower, .white = 1.0f, .slant = -1.0f}},
            {"angry", {.upper = upper, .lower = lower, .white = 1.0f, .slant = 1.0f}},
            {"with a third of a smile", {.upper = upper, .lower = lower, .white = 1.0f, .smile = 0.33f}},
            {"with most of a smile", {.upper = upper, .lower = lower, .white = 1.0f, .smile = 0.8f}},
            {"with a smile", {.upper = upper, .lower = lower, .white = 1.0f, .smile = 1.0f}},
            {"laughing, nearly shut", {.upper = 0.97f, .lower = lower, .white = 1.0f, .smile = 1.0f}},
            {"laughing", {.upper = 1.0f, .lower = lower, .white = 1.0f, .smile = 1.0f}},
            {"shut, with a little of a smile", {.upper = 1.0f, .lower = lower, .white = 1.0f, .smile = 0.15f}},
            {"shut, with a half of a smile", {.upper = 1.0f, .lower = lower, .white = 1.0f, .smile = 0.5f}},
            {"shut", {.upper = 1.0f, .lower = lower, .white = 1.0f}}};
}

// How much of a pixel the lids leave to the eye, 0..1, whether it lies in their shadow or not.
float open_part(const Lids& lids, int column, int row)
{
    const Lids::Edges edges   = lids.at(column);
    const Lids::Across across = lids.across(column);
    const float middle        = (row + 0.5f) * Sub;
    const auto part = [](float off, int across) { return std::clamp(off * across / (Sub * Sub) + 0.5f, 0.0f, 1.0f); };
    return edges.lower <= edges.upper
               ? 0.0f
               : std::min(part(middle - edges.upper, across.upper), part(edges.lower - middle, across.lower));
}
// The line alone, before the night.
Picture line_of(const Lids& lids)
{
    Picture picture(ScreenSize * ScreenSize, 0);
    for (int top = 0; top < ScreenSize; top += EyeRaster::HalfRows)
        lids.drawLine(top, std::min(EyeRaster::HalfRows, ScreenSize - top), 0, ScreenSize, &picture[top * ScreenSize]);
    return picture;
}
// How much of a pixel is the line, 0..1: its colour is the only thing in such a picture.
float part_of(uint16_t swapped, const Rgb& colour)
{
    const int c = __builtin_bswap16(swapped);
    return float((c >> 11) * 8 + (c >> 5 & 63) * 4 + (c & 31) * 8) / float(colour.r + colour.g + colour.b);
}

// The line fills what lies between its outer edge and the lid, and nothing else: the eye keeps every pixel that it had,
// at the edge of the lid what the lid takes from the eye is the line, and beyond the outer edge is the night. And it
// ends at the rim of the round screen.
void around(int which)
{
    Eye eye(which), without(which);
    without.unlined    = true;
    const Style& style = eye.lids->style();
    Picture picture, plain;
    for (const auto& [name, pose] : poses(style)) {
        eye.draw(pose, picture);
        without.draw(pose, plain);
        const Picture line      = line_of(*eye.lids);
        const std::string where = std::string(", ") + name;
        int lines               = 0;
        for (int x = 0; x < ScreenSize; ++x) {
            const Lids::Edges outer = eye.lids->outer(x);
            for (int y = 0; y < ScreenSize; ++y) {
                const int i      = y * ScreenSize + x;
                const float part = part_of(line[i], style.lid_line);
                lines += part > 0.0f;
                if (!on_screen(x, y, -1.0f)) {
                    need(on_screen(x, y, 1.0f) || line[i] == 0,
                         "the line ends at the rim of the round screen" + where + at(x, y));
                    continue;
                }
                const float left = open_part(*eye.lids, x, y);
                if (left == 1.0f || part == 0.0f)
                    need(picture[i] == plain[i], "the line leaves the eye as it is" + where + at(x, y));
                // Inside the outer edges, away from their own soft rows, there is no gap and nothing twice.
                const int soft = Sub * 5 / 2, middle = y * Sub + Sub / 2;
                const auto level  = [&](int column) { return eye.lids->outer(std::clamp(column, 0, ScreenSize - 1)); };
                const int up      = std::max({outer.upper, level(x - 4).upper, level(x + 4).upper}),
                          down    = std::min({outer.lower, level(x - 4).lower, level(x + 4).lower});
                const bool inside = middle > up + soft && middle < down - soft;
                if (inside)
                    need(std::fabs(part + left - 1.0f) < 0.05f,
                         "what the lids take from the eye is the line, and there is no gap between the two: " +
                             said(part) + " of the pixel is the line and " + said(left) + " the eye" + where +
                             at(x, y));
                need(part + left < 1.05f, "the line does not lie over the eye" + where + at(x, y));
                const int high = std::min({outer.upper, level(x - 4).upper, level(x + 4).upper}),
                          low  = std::max({outer.lower, level(x - 4).lower, level(x + 4).lower});
                if (middle < high - soft || middle > low + soft)
                    need(part == 0.0f, "beyond its outer edge there is no line" + where + at(x, y));
            }
        }
        need(lines > 1000, "there is a line" + where);
    }
}

// The line is as wide as the style says, measured across the lid: at both corners and in the middle.
// What is left of the width of the lower line, by the way of the upper lid from its rest to shut: up to the half of it
// all, and then it falls evenly, flat at both ends.
float left_of(const Style& style, float upper)
{
    const float way = (upper - style.upper_rest) / (1.0f - style.upper_rest), part = std::clamp(2.0f * way - 1.0f, 0.0f, 1.0f);
    return 1.0f - (1.0f - style.lower_line_shut) * part * part * (3.0f - 2.0f * part);
}

void widths(int which)
{
    Eye eye(which);
    const Style& style = eye.lids->style();
    const float iris   = Radius * feel::Size;
    for (const auto& [name, pose] : poses(style)) {
        if (pose.upper > 0.9f) continue;
        eye.pose(pose);
        const float inner = Radius + style.shape.inner_x * iris, outer = Radius + style.shape.outer_x * iris;
        const auto check = [&](bool upper, float part, float corner, float half_way) {
            // Between the places where the style says it, the width goes in one curve.
            const float whole = half_way + (corner - half_way) * (2.0f * part - 1.0f) * (2.0f * part - 1.0f);
            const float want  = upper ? whole : whole * left_of(style, pose.upper);
            // From a point of the lid to the nearest one of the outer edge.
            const int x      = int(inner + (outer - inner) * part);
            const auto row   = [&](const Lids::Edges& edges) { return float(upper ? edges.upper : edges.lower) / Sub; };
            const float from = row(eye.lids->at(x));
            if (upper ? from < 2.0f * want * iris : from > ScreenSize - 2.0f * want * iris) return;  // Off the screen.
            float least = 1e9f;
            for (int i = 0; i < ScreenSize; ++i)
                least = std::min(least, std::hypot(float(i - x), row(eye.lids->outer(i)) - from));
            need(std::fabs(least - want * iris) < 1.0f + 0.1f * want * iris,
                 std::string("the line of the ") + (upper ? "upper" : "lower") + " lid is " + said(want * iris) +
                     " pixels wide at " + said(part) + " of its way, not " + said(least) + ", " + name);
        };
        check(true, 0.10f, style.upper_line_in, style.upper_line);
        check(false, 0.10f, style.lower_line_in, style.lower_line);
        check(true, 0.50f, 0.0f, style.upper_line), check(false, 0.50f, 0.0f, style.lower_line);
        check(true, 0.90f, style.upper_line_out, style.upper_line);
        check(false, 0.90f, style.lower_line_out, style.lower_line);
    }
}

// Beyond both corners it runs out to a point, as far as the style says, and gets narrower all the way there.
void tips(int which)
{
    Eye eye(which);
    const Style& style = eye.lids->style();
    const float iris   = Radius * feel::Size;
    eye.pose(poses(style)[1].pose);
    const auto high  = [&](int x) { return (eye.lids->outer(x).lower - eye.lids->outer(x).upper) / float(Sub); };
    const auto check = [&](float corner, int side, float tip, float widest) {
        int x = int(corner) + 5 * side;
        for (float last = 1e9f; x > 0 && x < ScreenSize - 1 && high(x) > 0.0f; x += side) {
            need(high(x) <= last + 0.1f, "the line gets narrower towards its tip" + at(x, 0));
            last = high(x);
        }
        const float far = (x - corner) * side / iris, want = std::max(tip, widest);
        need(far > want - 0.12f && far < want + 0.25f,
             "the line runs out to a point " + said(want) + " radii beyond the corner, not " + said(far));
        return (eye.lids->outer(x - side).upper / float(Sub) - Radius) / iris;
    };
    check(Radius + style.shape.inner_x * iris, -1, style.tip_in, std::max(style.upper_line_in, style.lower_line_in));
    if (style.tip_out == 0.0f) return;
    const float row = check(Radius + style.shape.outer_x * iris, 1, style.tip_out, 0.0f);
    // Beside a point of its own, the line of this eye ends about in the row of the corner.
    need(std::fabs(row - style.shape.outer_y - style.tip_out_drop) < 0.10f,
         "TipOutDrop moves the outer point: it lies " + said(row - style.shape.outer_y) + " radii below the corner");
}

// A face moves the corners and turns the upper lid near one of them: the points of the line go with the corners, and
// the line turns there without a horn. Its upper edge goes up to one top, and down from there.
void faces(int which)
{
    Eye eye(which);
    const Style& style = eye.lids->style();
    const float iris   = Radius * feel::Size;
    for (const auto& [name, pose] : poses(style)) {
        if (pose.smile == 0.0f && pose.slant == 0.0f) continue;
        eye.pose(pose);
        const std::string where = std::string(", ") + name;
        const auto middle = [&](int x) { return (eye.lids->outer(x).lower + eye.lids->outer(x).upper) / (2.0f * Sub); };
        const int from = int(Radius + style.shape.inner_x * iris), to = int(Radius + style.shape.outer_x * iris);
        for (const int x : {from, to})
            need(std::fabs(middle(x - 1) - middle(x + 1)) < 5.0f,
                 "a point of the line begins where the line ends: it is " + said(middle(x + 1) - middle(x - 1)) +
                     " rows off" + where + at(x, 0));
        if (pose.upper == 1.0f && pose.smile < 1.0f) continue;  // A shut lid may still hang then: it has no top.
        const auto row = [&](int x) { return eye.lids->outer(x).upper / float(Sub); };
        int top        = from + 1;
        for (int x = from + 1; x < to; ++x) top = row(x) < row(top) ? x : top;
        for (const int side : {-1, 1}) {
            float low = row(top);
            for (int x = top; x > from && x < to; x += side) {
                need(row(x) > low - 1.0f, "the line turns at a corner without a horn: it rises again by " +
                                              said(low - row(x)) + " rows" + where + at(x, 0));
                low = std::max(low, row(x));
            }
        }
    }
}

// Shut, the two lines are one: no light of the eye, one piece in every column, and as wide as both together.
// As the eye shuts, the lower line gives way to what its style leaves of it, and nothing else of the line does. It goes
// by the upper lid alone, and no picture of a blink shows a step of it.
void gives_way(int which)
{
    Eye eye(which);
    const Style& style = eye.lids->style();
    const float iris   = Radius * feel::Size;
    const int middle   = int(Radius);
    const auto wide    = [&](const Eye& of, int x) {
        // Across the lid, where it goes nearly straight.
        const float slope = (of.lids->at(x + 8).lower - of.lids->at(x - 8).lower) / (16.0f * Sub);
        return (of.lids->outer(x).lower - of.lids->at(x).lower) / (Sub * std::hypot(1.0f, slope));
    };
    float last = 0.0f;
    for (int i = 0; i <= 200; ++i) {
        const float way = i / 200.0f;
        Pose pose{.upper = style.upper_rest + (1.0f - style.upper_rest) * way, .lower = style.lower_rest, .white = 1.0f};
        eye.pose(pose);
        if (way > 0.90f) break;  // From here on the lids meet, and the line lies around the middle of both.
        const float now = wide(eye, middle), want = style.lower_line * left_of(style, pose.upper) * iris;
        need(std::fabs(now - want) < 0.5f, "the lower line is " + said(want) + " pixels wide at " + said(way) +
                                               " of the way to shut, not " + said(now));
        need(i == 0 || std::fabs(now - last) < 0.5f, "the lower line gives way without a step");
        last = now;
    }
    // In the glare the lids are as near to each other, and both lines are whole.
    eye.pose({.upper = style.upper_rest, .lower = style.lower_rest, .glare = 1.0f, .white = 1.0f});
    need(std::fabs(wide(eye, middle) - style.lower_line * iris) < 0.5f, "in the glare the lower line is whole");
    // Shut, the line is as wide just beyond a corner as just before it.
    eye.pose(poses(style).back().pose);
    const auto high = [&](int x) { return (eye.lids->outer(x).lower - eye.lids->outer(x).upper) / float(Sub); };
    for (const float corner : {style.shape.inner_x, style.shape.outer_x}) {
        const int x = int(Radius + corner * iris);
        need(std::fabs(high(x - 1) - high(x + 1)) < 3.0f, "a point of a shut eye begins as wide as its line ends" + at(x, 0));
    }
}
void shut(int which)
{
    Eye eye(which);
    const Style& style = eye.lids->style();
    const float iris   = Radius * feel::Size;
    Picture picture;
    eye.draw(poses(style).back().pose, picture);
    int columns = 0;
    for (int x = 0; x < ScreenSize; ++x) {
        int pieces = 0;
        float all  = 0.0f;
        for (int y = 0; y < ScreenSize; ++y) {
            const uint16_t here = picture[y * ScreenSize + x], above = y > 0 ? picture[(y - 1) * ScreenSize + x] : 0;
            pieces += here != 0 && above == 0;
            all += part_of(here, style.lid_line);
            const int c = __builtin_bswap16(here);
            need((style.lid_line.r > 0 || c >> 11 == 0) && (style.lid_line.g > 0 || (c >> 5 & 63) == 0) &&
                     (style.lid_line.b > 0 || (c & 31) == 0),
                 "shut, nothing is seen but the line" + at(x, y));
        }
        need(pieces <= 1, "shut, the line is one line: column " + std::to_string(x) + " has " + std::to_string(pieces));
        columns += pieces;
        if (x != int(Radius)) continue;
        const Lids::Edges before = eye.lids->at(x - 8), after = eye.lids->at(x + 8);
        const float slope = (after.lower - before.lower) / (16.0f * Sub),
                    want  = (style.upper_line + style.lower_line * style.lower_line_shut) * iris * std::hypot(1.0f, slope);
        need(std::fabs(all - want) < 1.5f,
             "shut, the line is as wide as both together: " + said(want) + " rows in the middle, not " + said(all));
    }
    const float length = (style.shape.outer_x - style.shape.inner_x) * iris;
    need(columns > length, "shut, the line goes from corner to corner");
}

// It is lit with the white: none without it, and half of it with half of the white.
void light(int which)
{
    Eye eye(which);
    const Style& style = eye.lids->style();
    Pose pose          = poses(style)[1].pose;
    float full         = 0.0f;
    for (const float white : {1.0f, 0.5f, 0.0f}) {
        pose.white = white;
        eye.pose(pose);
        float all = 0.0f;
        for (const uint16_t pixel : line_of(*eye.lids)) all += part_of(pixel, style.lid_line);
        if (white == 1.0f) full = all;
        need(std::fabs(all / full - white) < 0.03f,
             "with " + said(white) + " of the white there is " + said(all / full) + " of the light of the line");
    }
}

// What lies in the night beyond the eye lies beyond the line: the halo begins at its outer edge, and the blood hangs
// under it.
void beside_the_lids(int which)
{
    Eye eye(which);
    const Style& style = eye.lids->style();
    Pose pose          = poses(style)[1].pose;
    Picture alone, picture;
    eye.draw(pose, alone);
    const Picture line = line_of(*eye.lids);
    const auto keeps   = [&](const char* what) {
        eye.draw(pose, picture);
        int more = 0;
        for (int x = 0; x < ScreenSize; ++x) {
            const Lids::Edges outer = eye.lids->outer(x);
            for (int y = 0; y < ScreenSize; ++y) {
                const int i = y * ScreenSize + x;
                more += alone[i] == 0 && picture[i] != 0;
                if ((y - 3) * Sub > outer.upper && (y + 3) * Sub < outer.lower)
                    need(part_of(line[i], style.lid_line) < 0.99f || picture[i] == line[i],
                         std::string("the ") + what + " leaves the line as it is" + at(x, y));
            }
        }
        need(more > 1000, std::string("there is ") + what + " beyond the line: " + std::to_string(more) + " pixels");
        for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
            if (eye.ground(strip) != Ground::Night) continue;
            Panel::each_row(strip, [&](int y, int left, int width, int) {
                need(std::all_of(&picture[y * ScreenSize + left], &picture[y * ScreenSize + left] + width,
                                 [](uint16_t pixel) { return pixel == 0; }),
                     std::string("a strip that is called night is dark, with ") + what + at(left, y));
            });
        }
    };
    pose.glow = 1.0f;
    keeps("halo");
    pose.glow = 0.0f, pose.blood = {0.0f, 1.0f};
    keeps("blood");
}

// The panel gets every strip in which the line is or was, and no more of the night than it needs.
void night(int which)
{
    Eye eye(which);
    Picture picture;
    int nights = 0;
    for (const auto& [name, pose] : poses(eye.lids->style())) {
        eye.draw(pose, picture);
        for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
            bool dark = true, near = false;
            Panel::each_row(strip, [&](int y, int left, int width, int) {
                for (int x = left; x < left + width; ++x) dark = dark && picture[y * ScreenSize + x] == 0;
            });
            const bool called = eye.ground(strip) == Ground::Night;
            need(dark || !called,
                 "a strip with the line in it is no night: strip " + std::to_string(strip) + ", " + name);
            near = strip > 0 && eye.ground(strip - 1) != Ground::Night;
            near = near || (strip + 1 < EyeRaster::Strips && eye.ground(strip + 1) != Ground::Night);
            need(called || !dark || near,
                 "a strip far from the line is night: strip " + std::to_string(strip) + ", " + name);
            nights += called;
        }
    }
    need(nights > 0, "an eye with a line has strips of the night");
}

// When the app is left the line goes dark with the eye.
void leaving(int which)
{
    EyeScreen screen(which);
    Picture picture;
    const auto open = [&] { return screen.life().pose().white > 0.99f && screen.life().pose().upper < 0.5f; };
    uint32_t now    = 0;
    for (int i = 0; i < 900 && !open(); ++i) screen.touch(false, 0, 0, now += 17), draw(screen, picture);
    need(open(), "the eye opens");
    // The brightest pixel that is nothing but the line: beyond the iris and the lids.
    const auto brightest = [&] {
        int most = 0;
        screen.parts([&](const char*, auto* part) {
            if constexpr (std::is_same_v<std::remove_cv_t<std::remove_pointer_t<decltype(part)>>, Lids>)
                for (int x = 0; x < ScreenSize; ++x) {
                    const int y = (part->at(x).upper + part->outer(x).upper) / 2 / Sub;
                    if (part->at(x).upper - part->outer(x).upper > 4 * Sub && on_screen(x, y, -2.0f))
                        most = std::max(most, brightness(picture[y * ScreenSize + x]));
                }
        });
        return most;
    };
    draw(screen, picture);
    const int before = brightest();
    screen.leave();
    int last = before;
    while (!screen.closed()) {
        draw(screen, picture);
        const int light = brightest();
        need(light <= last, "the line gets no lighter when the app is left");
        last = light;
    }
    need(before > 40 && last == 0, "the line is gone when the app is left: " + std::to_string(before) +
                                       " before, and " + std::to_string(last) + " at the end");
}

// Lids that go from one eye to another keep nothing of the line that they had, nor of the light in which it was; and
// lids that stand are not made anew for it.
void others()
{
    std::vector<int> eyes;
    for (const char* name : {"itachi", "madara", "sasuke"}) eyes.push_back(eye_named(name));
    Eye eye(eyes[0]);
    Picture picture, fresh;
    for (const int next : {1, 0, 2, 0, 1, 2, 1}) {
        const EyeDesign& design = designs()[eyes[next]];
        eye.figure.show(design, 1, changes::Rings::How);
        for (int i = 0; i < 400; ++i) eye.figure.update(Refresh);
        eye.iris->show(design), eye.iris->wear(design);
        const Pose pose{.upper = 0.2f, .lower = 0.4f, .white = 1.0f};
        eye.draw(pose, picture);
        Eye first(eyes[next]);
        first.draw(pose, fresh);
        need(line_of(*eye.lids) == line_of(*first.lids),
             std::string(design.name) + " has the line of its own style, whichever eye was there before");
        for (int x = 0; x < ScreenSize; ++x) {
            const Lids::Edges mine = eye.lids->outer(x), its = first.lids->outer(x);
            need(mine.upper == its.upper && mine.lower == its.lower,
                 std::string(design.name) + " ends where its own lids or line do, whichever eye was there before" +
                     at(x, 0));
        }
        // The shapes on the iris may lie in another turn. Beside it all is as in a first picture.
        for (int i = 0; i < ScreenSize * ScreenSize; ++i) {
            const int x = i % ScreenSize, y = i / ScreenSize;
            need(picture[i] == fresh[i] ||
                     std::hypot(x + 0.5f - Radius, y + 0.5f - Radius) < 1.05f * Radius * feel::Size,
                 std::string(design.name) + " is drawn as in a first picture, whichever eye was before" + at(x, y));
        }
        const uint32_t made = eye.lids->made();
        eye.pose(pose);
        need(eye.lids->made() == made, "lids that stand are left as they stand");
    }
}

// What an eye without a line has of it.
void nothing(int which)
{
    Eye eye(which);
    for (const auto& [name, pose] : poses(eye.lids->style())) {
        eye.pose(pose);
        for (const uint16_t pixel : line_of(*eye.lids)) assert(pixel == 0);
        assert(!eye.lids->lineIn(0, ScreenSize));
        for (int x = 0; x < ScreenSize; ++x) {
            const Lids::Edges lid = eye.lids->at(x), outer = eye.lids->outer(x);
            need(lid.upper == outer.upper && lid.lower == outer.lower, "without a line the lids are its outer edges");
        }
    }
}

}  // namespace

int main()
{
    int lined = 0, plain = 0;
    std::vector<const Style*> seen;
    for (int which = 0; which < int(designs().size()); ++which) {
        Eye eye(which);
        const Style& worn = eye.lids->style();
        if (std::find(seen.begin(), seen.end(), &worn) != seen.end()) continue;
        seen.push_back(&worn);
        if (!styles::has_line(worn)) {
            nothing(which), ++plain;
            continue;
        }
        around(which), widths(which), gives_way(which), tips(which), faces(which), shut(which), light(which),
            beside_the_lids(which), night(which), leaving(which);
        std::printf("%s: the line lies around the eye, as wide as its style says, and shut it is one line\n",
                    design_file(which)),
            ++lined;
    }
    if (lined > 1) others();
    std::printf("%d styles with a line and %d without one\nok\n", lined, plain);
}
