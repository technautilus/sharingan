/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The skin around the eye (engine/view/skin.h), for every eye of the build whose style has one: tests/eye_skinned.h, which has
// a line along its lids too, tests/eye_all_skin.h, and the pack tests/packs/two_skins.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include "apps/app_eyes/engine/view/panel.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdlib>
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
std::vector<Named> poses(const Style& style)
{
    const float upper = style.upper_rest, lower = style.lower_rest;
    return {{"wide open", {.white = 1.0f}},
            {"at rest", {.upper = upper, .lower = lower, .white = 1.0f}},
            {"in the glare", {.upper = upper, .lower = lower, .glare = 1.0f, .white = 1.0f}},
            {"nearly shut", {.upper = 0.97f, .lower = lower, .white = 1.0f}},
            {"worried", {.upper = upper, .lower = lower, .white = 1.0f, .slant = -1.0f}},
            {"angry", {.upper = upper, .lower = lower, .white = 1.0f, .slant = 1.0f}},
            {"with a third of a smile", {.upper = upper, .lower = lower, .white = 1.0f, .smile = 0.33f}},
            {"with most of a smile", {.upper = upper, .lower = lower, .white = 1.0f, .smile = 0.8f}},
            {"with a smile", {.upper = upper, .lower = lower, .white = 1.0f, .smile = 1.0f}},
            {"laughing, nearly shut", {.upper = 0.97f, .lower = lower, .white = 1.0f, .smile = 1.0f}},
            {"laughing", {.upper = 1.0f, .lower = lower, .white = 1.0f, .smile = 1.0f}},
            {"shut", {.upper = 1.0f, .lower = lower, .white = 1.0f}}};
}

// The light of the skin at a distance from the middle of the screen, 0..1, as the style says it.
float light_at(const Style& style, float distance)
{
    const float iris = Radius * feel::Size, full = style.skin_full * iris, end = style.skin_end * iris;
    if (distance <= full) return 1.0f;
    if (distance >= end) return 0.0f;
    const float part = (distance - full) / (end - full);
    return 1.0f - part * part * (3.0f - 2.0f * part);
}

// How much of a pixel the eye and its line have, in 1/Sub, from all four of their edges.
int taken_by(const Lids& lids, int x, int y)
{
    const auto part = [](int off, int across) { return std::clamp(off * across / Sub + Sub / 2, 0, Sub); };
    const LidLine::Edges rim  = lids.rim(x);
    const Lids::Edges lid     = lids.at(x);
    const Lids::Across across = lids.across(x);
    const int middle          = y * Sub + Sub / 2;
    // Between two lids that nearly meet the eye is as light as the nearer one leaves it.
    const int all  = rim.lower <= rim.upper
                         ? 0
                         : part(middle - rim.upper, rim.up) + part(rim.lower - middle, rim.down) - Sub,
              open = lid.lower <= lid.upper
                         ? 0
                         : std::min(part(middle - lid.upper, across.upper), part(lid.lower - middle, across.lower));
    return std::max({all, open, 0});
}

// The light of two pixels together is that of each colour, and no more than its bits hold.
void sums()
{
    for (uint32_t one = 0; one < 65536; one += 37) {
        for (uint32_t other = 0; other < 65536; other += 41) {
            const auto a = levels(uint16_t(one)), b = levels(uint16_t(other)), both = levels(sum(uint16_t(one), uint16_t(other)));
            for (int c = 0; c < 3; ++c)
                need(both[c] == std::min(a[c] + b[c], c == 1 ? 63 : 31), "each colour is added for itself");
        }
    }
}

// The skin fills what the eye and its line leave of the patch, and nothing else.
void around(int which)
{
    Eye eye(which), without(which);
    without.skinless   = true;
    const Style& style = eye.lids->style();
    const std::array<int, 3> full{style.skin.r >> 3, style.skin.g >> 2, style.skin.b >> 3};
    Picture picture, plain;
    for (const auto& [name, pose] : poses(style)) {
        eye.draw(pose, picture);
        without.draw(pose, plain);
        const std::string where = std::string(", ") + name;
        int pure = 0, exact = 0;
        for (int x = 0; x < ScreenSize; ++x) {
            const LidLine::Edges rim = eye.lids->rim(x);
            const int up = SoftRows[std::max(rim.up, 1)], down = SoftRows[std::max(rim.down, 1)];
            for (int y = 0; y < ScreenSize; ++y) {
                const int i     = y * ScreenSize + x;
                const auto here = levels(picture[i]), before = levels(plain[i]);
                const float distance = away(x, y), light = light_at(style, distance);
                if (distance > std::min(style.skin_end * Radius * feel::Size, Radius) + 1.0f) {
                    need(picture[i] == plain[i], "beyond the patch all is as without it" + where + at(x, y));
                    continue;
                }
                if (distance > Radius - 1.0f) continue;
                const bool beside =
                    rim.lower <= rim.upper || (y + 1) * Sub < rim.upper - up * Sub || y * Sub > rim.lower + down * Sub;
                const bool inside = rim.lower > rim.upper && (y - 1) * Sub > rim.upper + up * Sub &&
                                    (y + 2) * Sub < rim.lower - down * Sub;
                if (inside)
                    need(picture[i] == plain[i], "the skin leaves the eye and its line as they are" + where + at(x, y));
                for (int c = 0; c < 3; ++c) {
                    // Beside the edges there is nothing but the skin, in the tone that the style says there.
                    if (beside)
                        need(std::fabs(here[c] - full[c] * light) < (light == 1.0f ? 0.01f : 1.6f),
                             "around the eye there is its skin, " + std::to_string(full[c] * light) + " and not " +
                                 std::to_string(here[c]) + where + at(x, y));
                    // In every pixel an edge gives the skin what it takes from the eye: no dark seam, and no light one.
                    need(here[c] >= before[c], "the skin takes nothing from the eye" + where + at(x, y));
                }
                pure += beside;
                if (beside || inside) continue;
                const int taken = taken_by(*eye.lids, x, y);
                if (distance < std::min(style.skin_full * Radius * feel::Size, Radius) - 1.0f) {
                    // In the full tone it is that to the last bit, whichever way the watch finds it.
                    const uint16_t tone = pack(style.skin.r << 8, style.skin.g << 8, style.skin.b << 8,
                                               Thresholds[2 * (y & 1) + (x & 1)]);
                    need(picture[i] == sum(plain[i], dimmed(tone, uint32_t(Sub - taken) >> 1)),
                         "at an edge the skin has just what the eye leaves" + where + at(x, y));
                    ++exact;
                }
                for (int c = 0; c < 3; ++c)
                    need(std::fabs(here[c] - before[c] - full[c] * light * (1.0f - float(taken) / Sub)) < 3.1f,
                         "at an edge the skin has what the eye leaves: " + std::to_string(here[c] - before[c]) + where +
                             at(x, y));
            }
        }
        need(pure > 5000, "there is skin around the eye" + where);
        need(exact > 500 || pose.upper > 0.9f, "and edges in its full tone" + where);
    }
}

// An eye that is drawn at once, as on a sheet of poses, has its skin in the first picture, whether its style is that of
// the pack or its own.
void at_once(int which)
{
    if constexpr (styles::Skinned) {
        PosedEye eye(which);
        const Pose pose{.upper = 0.2f, .lower = 0.4f, .white = 1.0f};
        Picture first, second;
        eye.draw(pose, first);
        need(eye.skin->step() == Skin::Steps, "the first picture of an eye that is drawn at once has its skin");
        eye.draw(pose, second);
        need(first == second, "and the second one is the same");
    }
}

// It comes in no more than Steps tones, never two in pictures that follow each other, and goes in one. Whatever the
// white does, that holds.
void steps(int which)
{
    Eye eye(which);
    if constexpr (styles::Skinned) {
        const auto step = [&](float white) {
            Pose pose  = poses(eye.lids->style())[1].pose;
            pose.white = white;
            eye.pose(pose);
            return eye.skin->step();
        };
        for (int round = 0; round < 2; ++round) {
            int last = step(0.0f), changes = 0;
            need(last == 0, "without the white there is no skin");
            bool changed = false;
            for (int i = 1; i <= 24; ++i) {
                const int now = step(std::min(i / 21.0f, 1.0f));
                need(now >= last, "the skin comes and does not go again on its way");
                need(!(now != last && changed), "its tone changes in no two pictures that follow each other");
                changed = now != last, changes += changed, last = now;
            }
            need(last == Skin::Steps && changes <= 8,
                 "when the white is there the skin is, after 8 changes at most: " + std::to_string(changes));
            need(step(1.0f) == last && step(1.0f) == last, "a skin that is there stays as it is");
            need(step(0.66f) == 0, "when the white begins to go the skin is gone");
            need(step(0.33f) == 0 && step(0.0f) == 0, "and it does not come back on the way");
        }
        // A white that comes and goes as no eye does it.
        int last      = step(0.0f);
        bool changed  = false;
        uint32_t dice = 1;
        for (int i = 0; i < 3000; ++i) {
            dice          = dice * 1664525u + 1013904223u;
            const int now = step(float(dice >> 24) / 255.0f);
            need(!(now != last && changed), "its tone changes in no two pictures that follow each other");
            changed = now != last, last = now;
        }
    }
}

// A skin that is not there in full yet has tones between two of the panel, in a pattern that goes on up to the edges of
// the eye without a break.
void pattern(int which)
{
    Eye eye(which), without(which);
    without.skinless = true;
    if constexpr (styles::Skinned) {
        const float full = std::min(eye.lids->style().skin_full * Radius * feel::Size, Radius) - 1.0f;
        Pose pose        = poses(eye.lids->style())[1].pose;
        int mixed        = 0;
        for (const float white : {0.13f, 0.38f, 0.63f}) {
            pose.white = white;
            Picture picture, plain;
            for (int i = 0; i < 2; ++i) eye.draw(pose, picture), without.draw(pose, plain);
            std::array<int, 4> tones{-1, -1, -1, -1};
            for (int x = 0; x < ScreenSize; ++x) {
                const LidLine::Edges rim = eye.lids->rim(x);
                const int up = SoftRows[std::max(rim.up, 1)], down = SoftRows[std::max(rim.down, 1)];
                for (int y = 0; y < ScreenSize; ++y) {
                    if (away(x, y) > full) continue;
                    if (rim.lower > rim.upper && (y + 1) * Sub >= rim.upper - up * Sub && y * Sub <= rim.lower + down * Sub)
                        continue;
                    int& tone = tones[2 * (y & 1) + (x & 1)];
                    if (tone < 0) tone = picture[y * ScreenSize + x];
                    need(picture[y * ScreenSize + x] == tone, "the skin has one pattern all over" + at(x, y));
                }
            }
            for (int x = 0; x < ScreenSize; ++x) {
                for (int y = 0; y < ScreenSize; ++y) {
                    if (away(x, y) > full) continue;
                    const int i = y * ScreenSize + x, tone = tones[2 * (y & 1) + (x & 1)];
                    const int left = (Sub - taken_by(*eye.lids, x, y)) >> 1;
                    need(picture[i] == sum(plain[i], dimmed(uint16_t(tone), left)), "and at an edge its part of it" + at(x, y));
                }
            }
            mixed += std::count(tones.begin(), tones.end(), tones[0]) < 4;
        }
        need(mixed > 0, "a skin on its way has tones between those of the panel");
    }
}

// The halo of an eye that glows is light on the skin, and blood on it has no dark edge.
void over(int which)
{
    Eye eye(which);
    const Style& style = eye.lids->style();
    Pose pose          = poses(style)[1].pose;
    Picture plain, picture;
    eye.draw(pose, plain);
    pose.glow = 1.0f;
    eye.draw(pose, picture);
    // Where there is nothing but skin, each pixel is the sum of the skin and of the halo in the night.
    Eye without(which);
    without.skinless = true;
    Picture night;
    without.draw(pose, night);
    int on_skin = 0;
    for (int x = 0; x < ScreenSize; ++x) {
        const LidLine::Edges rim = eye.lids->rim(x);
        const int up = SoftRows[std::max(rim.up, 1)], down = SoftRows[std::max(rim.down, 1)];
        for (int y = 0; y < ScreenSize; ++y) {
            if (rim.lower > rim.upper && (y + 1) * Sub >= rim.upper - up * Sub && y * Sub <= rim.lower + down * Sub) continue;
            const int i = y * ScreenSize + x;
            need(picture[i] == sum(night[i], plain[i]), "on the skin the halo is added to it, and to nothing else" + at(x, y));
            on_skin += night[i] != 0;
        }
    }
    need(on_skin > 3000, "the halo of this eye goes on over its skin");
    // And at an edge no pixel gets more than it has of the two alone: the skin does not lie there twice.
    for (int i = 0; i < ScreenSize * ScreenSize; ++i) {
        const auto both = levels(picture[i]), halo = levels(night[i]), skin = levels(plain[i]);
        for (int c = 0; c < 3; ++c)
            need(both[c] <= halo[c] + skin[c], "nowhere is it lighter than the skin and the halo" +
                                                   at(i % ScreenSize, i / ScreenSize));
    }
    int lighter = 0;
    for (int x = 0; x < ScreenSize; ++x) {
        const LidLine::Edges rim = eye.lids->rim(x);
        if (rim.lower <= rim.upper) continue;
        for (int y = 0; y < rim.upper / Sub - 8; ++y) {
            const int i = y * ScreenSize + x;
            need(brightness(picture[i]) >= brightness(plain[i]), "a halo takes no light from the skin" + at(x, y));
            lighter += brightness(picture[i]) > brightness(plain[i]);
        }
    }
    need(lighter > 100, "the halo lies on the skin");
    pose.glow = 0.0f, pose.blood = {0.0f, 1.0f};
    eye.draw(pose, picture);
    int blood = 0;
    for (int i = 0; i < ScreenSize * ScreenSize; ++i) {
        const int x = i % ScreenSize, y = i / ScreenSize;
        if (picture[i] == plain[i] || light_at(style, away(x, y)) < 1.0f || away(x, y) > Radius - 2.0f) continue;
        ++blood;
        const auto here = levels(picture[i]), below = levels(plain[i]);
        const std::array<int, 3> red = {126 >> 3, 10 >> 2, 14 >> 3};  // Tears::Colour.
        for (int c = 0; c < 3; ++c)
            need(here[c] >= std::min(red[c], below[c]) - 2 && here[c] <= std::max(red[c], below[c]) + 1,
                 "at its edge blood goes over into the skin, and not into the night" + at(x, y));
    }
    need(blood > 1000, "blood runs over the skin");
}

// The first eye of each style of the pack.
std::vector<int> one_of_each()
{
    std::vector<int> all;
    std::vector<const Style*> seen;
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        const Style* style = &styles::All[styles::Worn_by.of[eye]];
        if (std::find(seen.begin(), seen.end(), style) != seen.end()) continue;
        seen.push_back(style), all.push_back(eye);
    }
    return all;
}

// An eye lives, glows, bleeds, is turned into its negative, and becomes another one with another skin or none. The
// panel shows every picture as it was drawn. And what a strip says of itself is true: with the same number it has the
// same pixels, also with other tones between the two pictures.
void living(int first)
{
    const auto screen = std::make_unique<EyeScreen>(first);
    Panel panel;
    Picture picture;
    uint32_t now = 0;
    std::map<const Style*, std::map<std::pair<int, int>, std::vector<uint16_t>>> said;  // By the strip and its number.
    int again = 0, tones = 0, quiet = 0, asked = 0, lit = 0;
    const auto& effects = screen->life().effects();
    const std::array<const char*, 3> powers{"glow", "blood", "negative"};
    const std::vector<int> all = one_of_each();
    for (int i = 0; i < 2600; ++i) {
        const bool finger = i % 500 >= 250 && i % 500 < 254;
        if (i % 400 == 399) {
            // The next kind of eye; in a pack of one style just the next eye.
            const int count = int(designs().size());
            screen->step(all.size() < 2 ? 1 : (all[asked++ % all.size()] - screen->current() + count) % count);
        }
        if (i % 130 == 129) {
            const int effect = effects.named(powers[i / 130 % powers.size()]);
            if (effect >= 0) screen->cast(int8_t(effect));
        }
        screen->shake(i > 1300 && i < 1360 ? 0.8f : 0.0f);
        screen->touch(finger, 233, 300, now += 17);
        panel.show(*screen, picture);
        need(panel.wrong(picture).empty(), "the panel shows the picture as it was drawn: picture " + std::to_string(i));
        need(panel.seams == 0, "a strip that is only sent again changes nothing: picture " + std::to_string(i));
        const Style* style = nullptr;
        const Lids* lids   = nullptr;
        const Halo* halo   = nullptr;
        const Skin* skin   = nullptr;
        screen->parts([&](const char*, auto* part) {
            using Part = std::remove_cv_t<std::remove_pointer_t<decltype(part)>>;
            if constexpr (std::is_same_v<Part, Lids>) lids = part, style = &part->style();
            if constexpr (std::is_same_v<Part, Halo>) halo = part;
            if constexpr (std::is_same_v<Part, Skin>) skin = part;
        });
        // While it glows, and neither bleeds nor is a negative, its halo is laid on the skin of this very picture.
        if (skin && skin->step() > 0 && i > 130 && i % 390 > 130 && i % 390 < 250) {
            for (int top = 0; top < ScreenSize; top += EyeRaster::HalfRows) {
                const int rows = std::min(EyeRaster::HalfRows, ScreenSize - top);
                if (!halo->in(top, rows) || !skin->in(top, rows)) continue;
                std::vector<uint16_t> alone(rows * ScreenSize, 0);
                skin->lay(*lids, true, top, rows, 0, ScreenSize, alone.data());
                for (int spot = 0; spot < rows * ScreenSize; ++spot) {
                    const auto here = levels(picture[top * ScreenSize + spot]), least = levels(alone[spot]);
                    for (int c = 0; c < 3; ++c)
                        need(here[c] >= least[c], "the halo of a living eye takes nothing from its skin: picture " +
                                                      std::to_string(i));
                }
                ++lit;
            }
        }
        int plain = 0;
        for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
            const int number = int(screen->ground(strip));
            if (number == int(Ground::None)) continue;
            const int top = strip * EyeRaster::StripRows, rows = std::min(EyeRaster::StripRows, ScreenSize - top);
            const std::vector<uint16_t> pixels(&picture[top * ScreenSize],
                                               &picture[top * ScreenSize] + rows * ScreenSize);
            const auto [place, fresh] = said[style].try_emplace({strip, number}, pixels);
            need(place->second == pixels, "a strip with the same number has the same pixels: strip " +
                                              std::to_string(strip) + ", number " + std::to_string(number) +
                                              ", picture " + std::to_string(i));
            again += !fresh, tones += fresh && number > int(Ground::Bled) + 2, plain += number > int(Ground::Bled) + 2;
        }
        quiet = std::max(quiet, plain);
    }
    need(again > 1000 && tones > 8,
         "strips with nothing but skin are kept, in " + std::to_string(tones) + " tones and places");
    need(lit > 200, "a halo lies on the skin of a living eye");
    std::printf("%s lives: %d strips at most stand with nothing but skin\n", design_file(first), quiet);
}

// From one eye to another, without the night in which the life does it: between two tones that have the same number
// there is a picture without a skin, and what comes then is as in an eye that was never another one.
void others()
{
    if constexpr (styles::Skinned) {
        const Pose pose{.upper = 0.2f, .lower = 0.4f, .white = 1.0f};
        const auto skin_of = [](const Eye& eye) {
            Picture picture(ScreenSize * ScreenSize, 0);
            for (int top = 0; top < ScreenSize; top += EyeRaster::HalfRows)
                if (eye.skin->in(top, EyeRaster::HalfRows))
                    eye.skin->lay(*eye.lids, false, top, std::min(EyeRaster::HalfRows, ScreenSize - top), 0, ScreenSize,
                                  &picture[top * ScreenSize]);
            return picture;
        };
        const std::vector<int> eyes = one_of_each();
        std::vector<int> order;  // Each style after each other one.
        for (int from = 0; from < int(eyes.size()); ++from)
            for (int to = 0; to < from; ++to)
                for (const int next : {from, to, from})
                    if (order.empty() ? next != 0 : next != order.back()) order.push_back(next);
        Eye eye(eyes[0]);
        for (const int next : order) {
            for (int i = 0; i < 3; ++i) eye.pose(pose);
            const bool had = eye.skin->step() > 0;
            eye.iris->wear(designs()[eyes[next]]);
            eye.pose(pose);
            need(!had || eye.skin->step() == 0, "the first picture of another skin has none");
            for (int i = 0; i < 3; ++i) eye.pose(pose);
            Eye first(eyes[next]);
            for (int i = 0; i < 3; ++i) first.pose(pose);
            need(skin_of(eye) == skin_of(first),
                 "an eye has the skin of its own style, whichever eye was there before");
        }
        // The eyes and the white change as on no watch. No tone follows another one at once, not even that of another
        // eye, and between the tones of two styles there is a picture without a skin. Only to that one the skin goes at
        // once: what it was is of the last eye.
        int tone = 0, met = 0;
        bool changed        = false;
        const Style* before = nullptr;
        uint32_t dice       = 1;
        for (int i = 0; i < 6000; ++i) {
            dice = dice * 1664525u + 1013904223u;
            if ((dice >> 16 & 3) == 0) eye.iris->wear(designs()[eyes[(dice >> 20) % eyes.size()]]);
            eye.pose({.upper = 0.2f, .lower = 0.4f, .white = dice >> 31 ? 1.0f : float(dice >> 24 & 127) / 127.0f});
            const int now      = eye.skin->step();
            const Style* style = &eye.lids->style();
            need(!(now != tone && changed) || (style != before && now == 0),
                 "no two pictures that follow each other change the tone, whichever eye comes");
            need(style == before || tone == 0 || now == 0, "between the skins of two eyes there is the night");
            met += style != before && tone == 0 && now > 0;
            changed = now != tone, tone = now, before = style;
        }
        need(met > 50, "an eye that comes after the night has its skin at once");
    }
}

// Beside an eye without a skin there is the night.
void nothing(int which)
{
    if constexpr (styles::Skinned) {
        Eye eye(which);
        for (const auto& [name, pose] : poses(eye.lids->style())) {
            eye.pose(pose);
            need(eye.skin->step() == 0, "an eye without a skin has none");
        }
    }
}

}  // namespace

int main()
{
    int skinned = 0, plain = 0;
    std::vector<const Style*> seen;
    for (int which = 0; which < int(designs().size()); ++which) {
        const Style& style = Eye(which).lids->style();
        if (std::find(seen.begin(), seen.end(), &style) != seen.end()) continue;
        seen.push_back(&style);
        if (!styles::has_skin(style)) {
            nothing(which), ++plain;
            continue;
        }
        around(which), at_once(which), steps(which), pattern(which), over(which);
        living(which);
        ++skinned;
    }
    sums();
    if (skinned > 1) others();
    std::printf("%d styles with a skin and %d without one\nok\n", skinned, plain);
}
