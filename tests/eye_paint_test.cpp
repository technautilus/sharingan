/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The shade around the line of the lids and the fold above the upper one (engine/view/paint.h), for every style of the
// build that has them: tests/eye_painted.h, the pack tests/packs/painted, and the packs of the app that use them. An
// eye is drawn twice, with its paint and without: what is between the two pictures is the paint, and the numbers of the
// style say where it has to be.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <map>
#include <string>
#include <vector>

using namespace eyes;

namespace {

constexpr int Sub = Lids::Sub;

std::string at(int column, int row)
{
    return " (column " + std::to_string(column) + ", row " + std::to_string(row) + ")";
}
float away(int column, int row)
{
    return std::hypot(column + 0.5f - Radius, row + 0.5f - Radius);
}
std::array<int, 3> levels(uint16_t swapped)
{
    const int c = __builtin_bswap16(swapped);
    return {c >> 11, c >> 5 & 63, c & 31};
}
std::array<int, 3> levels(const Rgb& colour)
{
    return {colour.r >> 3, colour.g >> 2, colour.b >> 3};
}

struct Named {
    const char* name;
    Pose pose;
};
std::vector<Named> poses(const Style& style)
{
    const float upper = style.upper_rest, lower = style.lower_rest;
    return {{"wide open", {.white = 1.0f}},
            {"at rest", {.upper = upper, .lower = lower, .white = 1.0f}},
            {"in the glare", {.upper = upper, .lower = lower, .glare = 1.0f, .white = 1.0f}},
            {"angry", {.upper = upper, .lower = lower, .white = 1.0f, .slant = 1.0f}},
            {"worried", {.upper = upper, .lower = lower, .white = 1.0f, .slant = -1.0f}},
            {"half shut", {.upper = 0.6f, .lower = lower, .white = 1.0f}},
            {"nearly shut", {.upper = 0.97f, .lower = lower, .white = 1.0f}},
            {"laughing", {.upper = 1.0f, .lower = lower, .white = 1.0f, .smile = 1.0f}},
            {"shut", {.upper = 1.0f, .lower = lower, .white = 1.0f}}};
}

// Three widths, and between them no more than the widest.
float width(float in, float middle, float out, float part)
{
    const float side = 2.0f * part - 1.0f;
    return middle + ((side < 0.0f ? in : out) - middle) * side * side;
}

// Where the paint has to be, as the style says it, in each column between the corners.
void where(int which)
{
    PosedEye eye(which), without(which);
    without.unpainted  = true;
    const Style& style = eye.iris->style();
    const float radius = styles::iris_radius(style);
    const float inner = Radius + style.shape.inner_x * radius, outer = Radius + style.shape.outer_x * radius;
    const float fold_from = inner + style.fold_in * radius, fold_to = outer - style.fold_out * radius;
    const auto shade = levels(style.lid_shade), line = levels(style.lid_line), skin = levels(style.skin);
    // Between two places that are asked an edge goes straight, and a row is a pixel.
    constexpr float Near = 2.5f;
    Picture picture, plain;
    for (const auto& [name, pose] : poses(style)) {
        eye.draw(pose, picture);
        without.draw(pose, plain);
        const std::string where = std::string(", ") + name;
        int above = 0, below = 0, folded = 0, expected = 0, clear = 0, mixed = 0;
        for (int x = 0; x < ScreenSize; ++x) {
            const float across       = x + 0.5f;
            const LidLine::Edges rim = eye.lids->rim(x);
            const bool open          = rim.lower > rim.upper;
            const float middle       = 0.5f * float(rim.upper + rim.lower) / Sub;
            const float upper = open ? float(rim.upper) / Sub : middle, lower = open ? float(rim.lower) / Sub : middle;
            const float part  = (across - inner) / (outer - inner);
            const float up    = width(style.upper_shade_in, style.upper_shade, style.upper_shade_out, part) * radius,
                        down  = width(style.lower_shade_in, style.lower_shade, style.lower_shade_out, part) * radius;
            const float fold  = upper - style.fold_away * radius;
            const float side  = 2.0f * (across - fold_from) / (fold_to - fold_from) - 1.0f;
            const float thick = styles::has_fold(style) && std::fabs(side) < 1.0f
                                    ? style.fold * radius * (1.0f - side * side * side * side)
                                    : 0.0f;
            // Wide open a lid may take its fold beyond the rim of the screen.
            expected += thick > 5.0f && std::hypot(across - Radius, fold - Radius) < Radius - thick;
            const bool between = across > inner + 5.0f && across < outer - 5.0f;
            const int edge_up = SoftRows[std::max(rim.up, 1)], edge_down = SoftRows[std::max(rim.down, 1)];
            // Beyond a corner without a reach there is none of it.
            const bool beyond =
                (across < inner - 5.0f - style.shade_in * radius) || (across > outer + 5.0f + style.shade_out * radius);
            for (int y = 0; y < ScreenSize; ++y) {
                if (away(x, y) > Radius - 1.0f) {
                    need(away(x, y) < Radius + 1.0f || picture[y * ScreenSize + x] == 0,
                         "beyond the round screen it is dark" + where + at(x, y));
                    continue;
                }
                const int i       = y * ScreenSize + x;
                const float down_ = y + 0.5f;
                const auto here = levels(picture[i]), before = levels(plain[i]);
                for (int c = 0; c < 3; ++c)
                    need(here[c] <= before[c], "paint takes light away, and gives none" + where + at(x, y));
                if (open && down_ > upper + edge_up + 1.5f && down_ < lower - edge_down - 1.5f) {
                    need(here == before, "the eye and its line stay as they are" + where + at(x, y));
                    continue;
                }
                // Above, from the line up: the shade, the skin, the fold, and the skin.
                const bool pure = down_ < upper - edge_up - 1.0f || down_ > lower + edge_down + 1.0f;
                // At its ends it goes on to the next place that is asked, and where the lid is steep so is the fold.
                const bool near_fold = styles::has_fold(style) && across > fold_from - 5.0f &&
                                       across < fold_to + 5.0f &&
                                       std::fabs(down_ - fold) < 0.5f * thick + Near + edge_up;
                if (thick > 5.0f && std::fabs(down_ - fold) < 0.5f * thick - 1.6f && pure &&
                    upper - down_ > up + Near) {
                    need(here == line,
                         "the fold lies above the upper lid in the colour of the line" + where + at(x, y));
                    ++folded;
                }
                if (near_fold) continue;
                if (beyond) {
                    need(here == before, "the shade ends beyond the corners where the style says" + where + at(x, y));
                    ++clear;
                }
                if (!between || !pure) continue;
                const bool top   = down_ < middle;
                const float from = top ? upper - down_ : down_ - lower, reach = top ? up : down;
                // Between two places the lid may be steep, and the shade is measured up and down.
                const float slack = Near + (top ? edge_up : edge_down) - 1.0f;
                mixed += here != shade && here != skin;
                if (styles::has_shade(style) && from < reach - slack) {
                    need(here == shade,
                         "beside the line there is its shade, as wide as the style says" + where + at(x, y));
                    ++(top ? above : below);
                } else if (from > reach + slack) {
                    need(before == skin && here == skin,
                         "beyond the shade there is the skin as it is" + where + at(x, y));
                    ++clear;
                }
            }
        }
        need(!styles::has_shade(style) || mixed > 200,
             "the edge of the shade is soft: its pixels have a part of it" + where);
        need(clear > 1000, "most of the skin has no paint" + where);
        const auto wide = [&](float in, float middle, float out) {
            return std::max({in, middle, out}) * radius > 14.0f;
        };
        if (wide(style.upper_shade_in, style.upper_shade, style.upper_shade_out))
            need(above > 100, "there is a shade above the eye" + where);
        if (wide(style.lower_shade_in, style.lower_shade, style.lower_shade_out))
            need(below > 100, "and one below it" + where);
        if (expected > 20) need(folded > expected, "there is a fold above the upper lid" + where);
        if (styles::has_fold(style)) {
            // Also a fine one is seen in every column of its middle, at its distance from the line of the lid.
            for (int x = int(0.5f * (fold_from + fold_to)) - 12; x < int(0.5f * (fold_from + fold_to)) + 12; ++x) {
                const LidLine::Edges rim = eye.lids->rim(x);
                const float upper        = float(rim.lower > rim.upper ? rim.upper : (rim.upper + rim.lower) / 2) / Sub;
                const int row            = int(upper - style.fold_away * radius);
                if (row < 4 || away(x, row - 3) > Radius - 2.0f) continue;
                int darkest = row - 3;
                for (int y = row - 3; y <= row + 3; ++y)
                    if (brightness(picture[y * ScreenSize + x]) < brightness(picture[darkest * ScreenSize + x]))
                        darkest = y;
                need(brightness(picture[darkest * ScreenSize + x]) * 2 < brightness(plain[darkest * ScreenSize + x]),
                     "the fold is seen over the middle of its way" + where + at(x, row));
            }
        }
    }
}

// The edge of the shade lies where the style says to a part of a pixel, and beside the line there is no light seam: the
// skin that a pixel there has is as dark as the shade.
void fine_edges(int which)
{
    PosedEye eye(which), without(which);
    without.unpainted  = true;
    const Style& style = eye.iris->style();
    if (!styles::has_shade(style)) return;
    const float radius = styles::iris_radius(style);
    const float inner = Radius + style.shape.inner_x * radius, outer = Radius + style.shape.outer_x * radius;
    const auto shade = levels(style.lid_shade), line = levels(style.lid_line), skin = levels(style.skin);
    const int most = skin[1] - shade[1];
    Picture picture, plain;
    int edges = 0, seams = 0;
    for (const auto& [name, pose] : poses(style)) {
        eye.draw(pose, picture), without.draw(pose, plain);
        for (int x = std::max(int(inner) + 9, 0); x < std::min(int(outer) - 9, ScreenSize); ++x) {
            const LidLine::Edges rim = eye.lids->rim(x);
            if (rim.lower <= rim.upper || rim.up < 40 || rim.down < 40) continue;
            const float part = (x + 0.5f - inner) / (outer - inner);
            for (const bool below : {false, true}) {
                const float edge = float(below ? rim.lower : rim.upper) / Sub;
                const float far =
                    radius * (below ? width(style.lower_shade_in, style.lower_shade, style.lower_shade_out, part)
                                    : width(style.upper_shade_in, style.upper_shade, style.upper_shade_out, part));
                const int way = below ? 1 : -1, first = int(edge) + 3 * way;
                // From a row beside the line outwards, over the edge, as far as the fold does not lie there.
                const int last  = int(edge + way * (far + 4.0f));
                const float gap = style.fold_away * radius - 0.5f * style.fold * radius - far;
                if (far < 8.0f || std::min(first, last) < 0 || std::max(first, last) >= ScreenSize) continue;
                if (away(x, last) > Radius - 2.0f || (!below && styles::has_fold(style) && gap < 8.0f)) continue;
                if (levels(plain[last * ScreenSize + x]) != skin) continue;
                float has = 0.0f;
                for (int y = first; y != last + way; y += way)
                    has += float(skin[1] - levels(picture[y * ScreenSize + x])[1]) / most;
                const float expected = below ? edge + far - first : first + 1 - (edge - far);
                need(std::fabs(has - expected) < 0.45f,
                     "the edge of the shade lies where the style says, and is soft: " + std::to_string(has) +
                         " rows instead of " + std::to_string(expected) + ", " + name + at(x, first));
                ++edges;
                for (int y = int(edge) - 3; y <= int(edge) + 3; ++y) {
                    const auto here = levels(picture[y * ScreenSize + x]), before = levels(plain[y * ScreenSize + x]);
                    if (std::fabs(y + 0.5f - edge) > 0.5f || before[1] <= line[1] + most / 6) continue;
                    need(here[1] <= before[1] * shade[1] / skin[1] + 1, "no light seam beside the line" + at(x, y));
                    ++seams;
                }
            }
        }
    }
    const float widest = std::max({style.upper_shade_in, style.upper_shade, style.upper_shade_out, style.lower_shade_in,
                                   style.lower_shade, style.lower_shade_out});
    if (widest * radius > 14.0f) need(edges > 300 && seams > 300, "the edges are looked at");
}

// The area is filled, and not asked pixel by pixel. That is the same to the bit, and it is one and the same whether
// something else may lie on the skin.
void filled(int which)
{
    if constexpr (styles::Painted) {
        PosedEye eye(which), without(which);
        without.unpainted = true;
        Picture picture, plain;
        std::vector<Named> all = poses(eye.iris->style());
        // On its way the skin has tones between two colours of the panel, in a pattern.
        for (const float white : {0.13f, 0.38f, 0.63f, 0.88f})
            all.push_back({"while the skin comes", all[1].pose}), all.back().pose.white = white;
        for (const auto& [name, pose] : all) {
            for (int i = 0; i < 2; ++i) eye.draw(pose, picture), without.draw(pose, plain);
            for (int top = 0; top < ScreenSize; top += EyeRaster::HalfRows)
                eye.paint->draw(*eye.lids, *eye.skin.get(), true, top, std::min(EyeRaster::HalfRows, ScreenSize - top),
                                0, ScreenSize, &plain[top * ScreenSize]);
            need(picture == plain, std::string("the filled area has the colours of its pixels, ") + name);
        }
    }
}

// While the lids stand still, a strip of skin and paint says that it is the one that was sent. When they move, or
// something else comes into it, it does not.
void kept(int which)
{
    PosedEye eye(which);
    const std::vector<Named> all = poses(eye.iris->style());
    Picture last, picture;
    std::array<Ground, EyeRaster::Strips> said{};
    const auto look = [&](const Pose& pose, bool same) {
        eye.draw(pose, picture);
        int painted = 0, stays = 0;
        for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
            const int top = strip * EyeRaster::StripRows, rows = std::min(EyeRaster::StripRows, ScreenSize - top);
            const Ground now = eye.ground(strip);
            if (now != Ground::None && now == said[strip])
                need(std::equal(&picture[top * ScreenSize], &picture[top * ScreenSize] + rows * ScreenSize,
                                &last[top * ScreenSize]),
                     "a strip that stays is the same: strip " + std::to_string(strip));
            if (eye.paint->in(top, rows) && eye.lids->covers(top, rows) && !eye.lids->lineIn(top, rows))
                ++painted, stays += now != Ground::None && now == said[strip];
            said[strip] = now;
        }
        if (same) need(stays == painted, "a strip with paint stays while the lids do");
        last = picture;
        return painted;
    };
    int painted = 0;
    for (const auto& [name, pose] : all) {
        look(pose, false), painted += look(pose, true);
        Pose moved = pose;
        moved.upper += pose.upper > 0.5f ? -0.02f : 0.02f;
        look(moved, false);
        for (const float white : {0.9f, 0.6f, 0.3f, 1.0f}) moved.white = white, look(moved, false);
        moved.glow = 1.0f, look(moved, false), moved.glow = 0.5f, look(moved, false);
    }
    need(painted > 0, "there are strips with nothing but skin and paint");
}

// Beyond the outer corner the shade goes on, narrows, and has no gap.
void round_end(int which)
{
    PosedEye eye(which), without(which);
    without.unpainted  = true;
    const Style& style = eye.iris->style();
    if (style.shade_out <= 0.0f || std::max(style.upper_shade_out, style.lower_shade_out) <= 0.0f) return;
    const float radius = styles::iris_radius(style);
    const float outer = Radius + style.shape.outer_x * radius, far = style.shade_out * radius;
    Picture picture, plain;
    const Pose pose = poses(style)[1].pose;
    eye.draw(pose, picture), without.draw(pose, plain);
    int last = ScreenSize;
    for (int x = int(outer) + 1; x < ScreenSize; ++x) {
        int rows = 0, first = -1, end = 0;
        for (int y = 0; y < ScreenSize; ++y) {
            if (away(x, y) > Radius - 1.0f || picture[y * ScreenSize + x] == plain[y * ScreenSize + x]) continue;
            if (y < ScreenSize / 2 &&
                std::fabs(y - Radius) > radius * (std::fabs(style.shape.outer_y) + style.fold_away - 0.1f) &&
                styles::has_fold(style) && x < outer - style.fold_out * radius)
                continue;
            ++rows, first = first < 0 ? y : first, end = y + 1;
        }
        if (x > outer + far + 5.0f)
            need(rows == 0, "the shade ends as far beyond the corner as the style says" + at(x, first));
        if (x < outer + 0.5f * far && away(x, ScreenSize / 2) < Radius - 12.0f)
            need(rows > 4, "it goes on beyond the corner" + at(x, first));
        // The point of the line lies in it, and is no part of it.
        if (x > outer + 0.5f * far)
            need(end - first <= last + 1, "it narrows to its end" + at(x, first)), last = end - first;
    }
}

// The skin comes and goes in steps, and its paint with it. In the night there is nothing.
void with_the_skin(int which)
{
    PosedEye eye(which), without(which);
    without.unpainted = true;
    Picture picture, plain;
    Pose pose = poses(eye.iris->style())[1].pose;
    for (const float white : {0.0f, 0.13f, 0.38f, 0.63f, 1.0f, 0.5f, 0.0f}) {
        pose.white = white;
        for (int i = 0; i < 2; ++i) eye.draw(pose, picture), without.draw(pose, plain);
        int painted = 0;
        for (int i = 0; i < ScreenSize * ScreenSize; ++i) painted += picture[i] != plain[i];
        if constexpr (styles::Skinned)
            need((painted > 0) == (eye.skin->step() > 0), "there is paint where there is a skin, and only there");
    }
}

// A halo is seen through the paint: a painted pixel gets lighter with it, and stays darker than the skin beside it.
void with_a_halo(int which)
{
    PosedEye eye(which), without(which);
    without.unpainted = true;
    Pose pose         = poses(eye.iris->style())[1].pose;
    Picture dark, bare, picture, plain;
    eye.draw(pose, dark), without.draw(pose, bare);
    pose.glow = 1.0f;
    eye.draw(pose, picture), without.draw(pose, plain);
    const bool ends = std::max({eye.iris->style().upper_shade, eye.iris->style().lower_shade,
                                eye.iris->style().upper_shade_out}) > 0.1f;
    int lighter     = 0;
    for (int i = 0; i < ScreenSize * ScreenSize; ++i) {
        if (picture[i] == plain[i]) continue;
        const auto here = levels(picture[i]), before = levels(plain[i]);
        for (int c = 0; c < 3; ++c)
            need(here[c] <= before[c], "paint takes the light of the halo as it takes that of the skin");
        lighter += brightness(picture[i]) > brightness(dark[i]);
        // Every colour of the halo of which the paint leaves two levels is there, where all of a pixel is painted.
        const auto alone = levels(bare[i]), paint = levels(dark[i]);
        if (alone != levels(eye.iris->style().skin) || paint != levels(eye.iris->style().lid_shade)) continue;
        for (int c = 0; c < 3; ++c)
            need((before[c] - alone[c]) * paint[c] < 2 * alone[c] || here[c] > paint[c],
                 "and lets the halo through wherever it lies on the skin" + at(i % ScreenSize, i / ScreenSize));
    }
    need(!ends || lighter > 100, "a halo is seen on the shade");
}

// An eye lives and becomes another one, with paint or without. The panel shows every picture as it was drawn, and a
// strip that says the same of itself in two pictures has the same pixels in both.
void living(const std::vector<int>& all)
{
    const auto screen = std::make_unique<EyeScreen>(all.front());
    Panel panel;
    Picture picture;
    uint32_t now = 0;
    std::map<const Style*, std::map<std::pair<int, int>, std::vector<uint16_t>>> said;
    int again = 0, asked = 0;
    const int count = int(designs().size());
    for (int i = 0; i < 2000; ++i) {
        if (i % 330 == 329)
            screen->step(all.size() < 2 ? 1 : (all[++asked % all.size()] - screen->current() + count) % count);
        const bool finger = i % 500 >= 250 && i % 500 < 254;
        screen->touch(finger, 233, 300, now += 17);
        panel.show(*screen, picture);
        need(panel.wrong(picture).empty() && panel.seams == 0,
             "the panel shows the picture as it was drawn: picture " + std::to_string(i));
        const Style* style = nullptr;
        screen->parts([&](const char*, auto* part) {
            using Part = std::remove_cv_t<std::remove_pointer_t<decltype(part)>>;
            if constexpr (std::is_same_v<Part, Lids>) style = &part->style();
        });
        for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
            const int number = int(screen->ground(strip));
            if (number == int(Ground::None)) continue;
            // With paint the number is only good from one picture to the next: kept() looks at those.
            if constexpr (styles::Skinned)
                if (number > int(Skin::Numbers)) continue;
            const int top = strip * EyeRaster::StripRows, rows = std::min(EyeRaster::StripRows, ScreenSize - top);
            const std::vector<uint16_t> pixels(&picture[top * ScreenSize],
                                               &picture[top * ScreenSize] + rows * ScreenSize);
            const auto [place, fresh] = said[style].try_emplace({strip, number}, pixels);
            need(place->second == pixels, "a strip with the same number has the same pixels: strip " +
                                              std::to_string(strip) + ", number " + std::to_string(number) +
                                              ", picture " + std::to_string(i));
            again += !fresh;
        }
    }
    need(again > 100, "strips with nothing but skin are kept");
}

// From one eye to another, at once: what comes is as in an eye that was never another one.
void after_another(const std::vector<int>& all)
{
    for (const int from : all) {
        for (const int to : all) {
            if (from == to) continue;
            PosedEye eye(from), fresh(to);
            const Pose first = poses(eye.iris->style())[1].pose, second = poses(fresh.iris->style())[1].pose;
            Picture picture, own;
            eye.draw(first, picture);
            eye.iris->wear(designs()[to]);
            for (int i = 0; i < 3; ++i) eye.draw(second, picture), fresh.draw(second, own);
            // The pattern in the middle is still that of the first: only what lies around the eye is looked at.
            for (int x = 0; x < ScreenSize; ++x) {
                const LidLine::Edges rim = fresh.lids->rim(x);
                for (int y = 0; y < ScreenSize; ++y) {
                    if (rim.lower > rim.upper && y * Sub > rim.upper - 40 * Sub / 8 &&
                        y * Sub < rim.lower + 40 * Sub / 8)
                        continue;
                    need(picture[y * ScreenSize + x] == own[y * ScreenSize + x],
                         "the paint of the eye before is gone" + at(x, y));
                }
            }
        }
    }
}

}  // namespace

int main()
{
    std::vector<int> all;
    std::vector<const Style*> seen;
    int painted = 0;
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        const Style* style = &styles::All[styles::Worn_by.of[eye]];
        if (std::find(seen.begin(), seen.end(), style) != seen.end()) continue;
        seen.push_back(style), all.push_back(eye);
        if (!styles::has_shade(*style) && !styles::has_fold(*style)) continue;
        ++painted;
        where(eye), round_end(eye), with_the_skin(eye), with_a_halo(eye);
        fine_edges(eye), filled(eye), kept(eye);
        std::printf("%s has its paint where its style says\n", design_file(eye));
    }
    need(styles::Painted == (painted > 0), "a build has the paint if one of its styles has some, and only then");
    if (!painted) {
        need(std::is_empty_v<decltype(paint_of_the_build())>, "a build without paint holds nothing for it");
        std::puts("No style of this build has paint on its skin.");
        return 0;
    }
    living(all);
    if (all.size() > 1) after_another(all);
}
