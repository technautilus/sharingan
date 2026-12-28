/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The light of an eye and what it sheds, which its style and its character say: the breath of light, the glow, the
// halo, the streaks of blood, and how fast an eye that glows by itself does so. In the pack tests/packs/light three
// eyes have numbers of their own, and one has those of the engine.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <memory>
#include <numbers>
#include <string>
#include <vector>

using namespace eyes;

namespace {

const char* name(int eye)
{
    return designs()[eye].name;
}
// The lids at rest: the upper one covers a part of the iris, so the halo comes to the night as well.
Pose at_rest(const Style& style)
{
    return {.upper = style.upper_rest, .lower = style.lower_rest, .white = 1.0f};
}

// An eye of one light colour, from its middle to its rim.
const EyeDesign& even()
{
    static const EyeDesign eye = [] {
        EyeDesign one = designs()[0];
        one.inner = one.middle = one.outer = {240, 240, 240};
        one.rings = {}, one.stops = {}, one.pupil = 0.0f, one.core_out = 0.0f;
        return one;
    }();
    return eye;
}

// The light of an iris of one colour through a whole breath: at this part of its radius, the most of it, what is lost
// of that, and when it is the most.
struct Breath {
    float lost, at;
};
Breath breath(int eye, float part)
{
    constexpr int Times = 400;
    Iris iris;
    iris.wear(designs()[eye]);
    iris.show(even());
    const float away = part * Radius * feel::Size;  // In pixels, as the tables have the distance.
    const int square = int(away * away);
    const int step   = square < Iris::NearRadius * Iris::NearRadius ? square >> Iris::NearShift
                                                                    : Iris::FarOffset + (square >> Iris::FarShift);
    std::vector<float> light(Times);
    for (int i = 0; i < Times; ++i) {
        iris.set(1.0f, 1.0f, float(i) / Times);
        for (int half = 0; half < Iris::Halves; ++half) iris.update(half);
        // The four thresholds of the panel together are finer than its steps.
        for (int row = 0; row < 2; ++row)
            for (int column = 0; column < 2; ++column)
                light[i] += __builtin_bswap16(iris.base(row, column)[step]) >> 5 & 63;
    }
    const auto [least, most] = std::minmax_element(light.begin(), light.end());
    // The middle of the time in which it is the brightest, across the end of the breath as well.
    float x = 0.0f, y = 0.0f;
    for (int i = 0; i < Times; ++i) {
        const float angle = 2.0f * std::numbers::pi_v<float> * float(i) / Times;
        x += std::cos(angle) * light[i], y += std::sin(angle) * light[i];
    }
    return {1.0f - *least / *most, std::atan2(y, x) / (2.0f * std::numbers::pi_v<float>)};
}
void breathes(int eye)
{
    const Style& style = styles::of(designs()[eye]);
    const Breath in = breath(eye, 0.2f), out = breath(eye, 0.8f);
    for (const Breath& one : {in, out})
        need(std::abs(one.lost - style.breath_deep) < 0.03f,
             std::string(name(eye)) + " loses " + std::to_string(one.lost) + " of its light with its breath");
    if (style.breath_deep == 0.0f) return;
    float later = out.at - in.at;
    later -= std::round(later);
    need(std::abs(later - 0.6f * style.breath_lag) < 0.02f,
         std::string(name(eye)) + ": from 0.2 to 0.8 of the way out the breath is later by " + std::to_string(later));
}
// So long a breath takes.
void paces(int eye)
{
    const auto screen = std::make_unique<EyeScreen>(eye);  // Too large for the stack of a build that takes any size.
    const float time  = styles::of(designs()[eye]).breath_time;
    float all = 0.0f, last = screen->breath();
    int pictures = 0;
    static Picture picture;
    const auto panel = std::make_unique<Panel>();
    for (; pictures < 400; ++pictures) {
        panel->show(*screen, picture);
        const float step = screen->breath() - last;
        all += step < 0.0f ? step + 1.0f : step, last = screen->breath();
    }
    need(std::abs(all * time - Refresh * float(pictures)) < 0.1f,
         std::string(name(eye)) + " breathes " + std::to_string(all) + " times in 400 pictures");
}

// What of the picture changes with the whole glow, and how far from the iris.
void glows(int eye)
{
    const Style& style = styles::of(designs()[eye]);
    const float radius = styles::iris_radius(style);
    PosedEye posed(eye);
    static Picture dark, lit;
    Pose pose = at_rest(style);
    posed.draw(pose, dark);
    pose.glow = 1.0f;
    posed.draw(pose, lit);
    float reach = 0.0f;
    long iris = 0, white = 0, night = 0;
    for (int y = 0; y < ScreenSize; ++y) {
        for (int x = 0; x < ScreenSize; ++x) {
            const int at = y * ScreenSize + x;
            if (dark[at] == lit[at]) continue;
            const float away   = std::hypot(x + 0.5f - Radius, y + 0.5f - Radius);
            const auto opening = posed.lids->at(x);
            // The edge of a lid is soft: there the white and the night share a pixel, and neither counts.
            const bool beyond = (y + 1) * Lids::Sub <= opening.upper || y * Lids::Sub >= opening.lower;
            const bool inside = y * Lids::Sub >= opening.upper && (y + 1) * Lids::Sub <= opening.lower;
            if (beyond ? dark[at] != 0 : !inside) continue;
            (beyond ? night : away < radius - 1.0f ? iris : white) += away < radius - 1.0f || away > radius + 1.0f;
            reach = std::max(reach, away / radius - 1.0f);
        }
    }
    constexpr long Edge   = 20;  // Where a lid is steep its edge is soft for some rows.
    const std::string who = name(eye);
    std::printf(
        "%s: a glow changes %ld pixels of the iris, %ld of the white and %ld of the night, up to %.2f radii from the "
        "rim\n",
        name(eye), iris, white, night, double(reach));
    need((iris > Edge) == (style.glow_light > 0.0f || style.glow_heat > 0.0f),
         who + ": a glow changes " + std::to_string(iris) + " pixels of the iris");
    const Rgb light = posed.iris->glowing(), colour = designs()[eye].middle;
    need((light.r != colour.r || light.g != colour.g || light.b != colour.b) == (style.glow_heat > 0.0f),
         who + ": the light of the glow is whiter than the iris, or not");
    need((white > Edge) == (style.halo_light > 0.0f || style.halo_tint > 0.0f),
         who + ": a glow changes " + std::to_string(white) + " pixels of the white");
    need((night > Edge) == (style.halo_night > 0.0f),
         who + ": a glow changes " + std::to_string(night) + " pixels of the night");
    // The last of it is darker than a step of the panel.
    need(reach < style.halo_reach + 0.02f && reach > 0.7f * style.halo_reach,
         who + ": its halo reaches " + std::to_string(reach) + " radii");
}

// The light in the night is made for a style, and made anew when the eye turns into one with another style, also if its
// colour stays.
void one_after_the_other(int first, int second)
{
    PosedEye before(first), after(second), fresh(second);
    for (PosedEye* eye : {&before, &after, &fresh}) eye->iris->show(even());
    static Picture picture, wanted;
    Pose pose = at_rest(before.iris->style());
    pose.glow = 1.0f;
    before.draw(pose, picture);
    std::swap(before.halo, after.halo);
    pose      = at_rest(after.iris->style());
    pose.glow = 1.0f;
    after.draw(pose, picture), fresh.draw(pose, wanted);
    need(picture == wanted, std::string(name(second)) + " has its own halo, and not that of " + name(first));
}

// The blood, below the lids of an eye at rest: how many streaks, where, how wide, in which colour, and which runs
// first.
struct Seen {
    float middle, wide;
};
std::vector<Seen> streaks(PosedEye& posed, float to, int row)
{
    const Style& style = posed.iris->style();
    const float radius = styles::iris_radius(style);
    Pose pose          = at_rest(style);
    static Picture dry, wet;
    posed.draw(pose, dry);
    pose.blood = {0.0f, to};
    posed.draw(pose, wet);
    const Rgb colour      = style.blood_colour;
    const uint16_t wanted = __builtin_bswap16(uint16_t((colour.r >> 3) << 11 | (colour.g >> 2) << 5 | colour.b >> 3));
    std::vector<Seen> all;
    int from = -1;
    for (int x = 0; x <= ScreenSize; ++x) {
        const int at     = row * ScreenSize + x;
        const bool blood = x < ScreenSize && dry[at] != wet[at];
        // The end of a streak that still runs is soft.
        if (blood && to == 1.0f) need(wet[at] == wanted, "the blood has its colour in column " + std::to_string(x));
        if (blood && from < 0) from = x;
        if (!blood && from >= 0)
            all.push_back({(0.5f * float(from + x) - Radius) / radius, float(x - from) / radius}), from = -1;
    }
    return all;
}
// So many rows of a column are blood.
int below(PosedEye& posed, float to, int column)
{
    const Style& style = posed.iris->style();
    Pose pose          = at_rest(style);
    static Picture dry, wet;
    posed.draw(pose, dry);
    pose.blood = {0.0f, to};
    posed.draw(pose, wet);
    int rows = 0;
    for (int row = 0; row < ScreenSize; ++row) rows += dry[row * ScreenSize + column] != wet[row * ScreenSize + column];
    return rows;
}
void bleeds(int eye)
{
    const Style& style = styles::of(designs()[eye]);
    PosedEye posed(eye);
    const float pixel = 1.0f / styles::iris_radius(style);
    const int count   = style.blood_streaks;
    const auto all    = streaks(posed, 1.0f, 370);
    need(int(all.size()) == count, std::string(name(eye)) + " bleeds in " + std::to_string(all.size()) + " streaks");
    for (int i = 0; i < count; ++i) {
        const float part   = count > 1 ? float(i) / float(count - 1) : 1.0f;
        const float middle = style.blood_left + (style.blood_right - style.blood_left) * part;
        const float wide   = style.blood_left_wide + (style.blood_right_wide - style.blood_left_wide) * part;
        need(std::abs(all[i].middle - middle) <= pixel && std::abs(all[i].wide - wide) <= 1.5f * pixel,
             std::string(name(eye)) + ": streak " + std::to_string(i) + " stands at " + std::to_string(all[i].middle) +
                 " and is " + std::to_string(all[i].wide) + " wide");
    }
    // The one furthest to the right breaks loose while the one furthest to the left still hangs from the lid.
    const auto grows = [&](const Seen& one) {
        const int column = int(Radius + one.middle * styles::iris_radius(style));
        return below(posed, 0.28f, column) - below(posed, 0.18f, column);
    };
    need(grows(all.back()) > 2 && (count == 1 || grows(all.front()) == 0),
         std::string(name(eye)) + ": the streak at the left runs " + std::to_string(grows(all.front())) +
             " rows first, and the one at the right " + std::to_string(grows(all.back())));
    // Under way, each has come further than the one to its left.
    float before = -1.0f;
    for (const Seen& one : all) {
        const int column = int(Radius + one.middle * styles::iris_radius(style));
        const float part = float(below(posed, 0.5f, column)) / float(below(posed, 1.0f, column));
        need(part > before + 0.02f, std::string(name(eye)) + ": a streak has come " + std::to_string(part) +
                                        " of its way, and the one to its left " + std::to_string(before));
        before = part;
    }
}

// How fast its own glow comes and goes: the largest step from one picture to the next, as a part of the most light. On
// a spring that is so much for its pace.
struct Pace {
    float in = 0.0f, out = 0.0f;
};
Pace embers(int eye)
{
    Life life(7);
    life.be(designs()[eye]);
    Pace pace;
    float last = 0.0f, most = 0.0f, up = 0.0f, down = 0.0f;
    int seen = 0;
    for (int i = 0; i < 20000 && seen < 3; ++i) {
        life.update(Refresh, true);
        const float glow = life.pose().glow;
        up = std::max(up, glow - last), most = std::max(most, glow);
        if (glow > 0.0f) down = std::max(down, last - glow);  // The last little of it goes at once.
        last = glow;
        if (glow > 0.0f || most == 0.0f) continue;
        pace = {std::max(pace.in, up / most), std::max(pace.out, down / most)};
        most = up = down = 0.0f, ++seen;
    }
    need(seen == 3, std::string(name(eye)) + " glows by itself");
    return pace;
}

}  // namespace

int main()
{
    for (int eye = 0; eye < int(designs().size()); ++eye) breathes(eye), paces(eye), glows(eye), bleeds(eye);
    one_after_the_other(eye_named("three_tomoe"), eye_named("itachi"));
    const Pace quick = embers(eye_named("three_tomoe")), slow = embers(eye_named("itachi"));
    const float in = quick.in / slow.in, out = quick.out / slow.out;
    std::printf("the slow glow comes %.2f and goes %.2f times as slowly\n", double(in), double(out));
    need(in > 3.6f && in < 4.4f && out > 1.8f && out < 2.2f, "a glow comes and goes at the paces of the character");
    std::puts("each eye has the light and the tears that it says");
}
