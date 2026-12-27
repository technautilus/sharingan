/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/negative.h"
#include "../eye_watch.h"
#include "effect_check.h"

using namespace eyes;

namespace {

constexpr float Middle = ScreenSize / 2.0f;

// The numbers of its description.
constexpr const play::Moves& Moves = effects::negative.moves;

// The three colours of a pixel, as the panel gets them: 0..31, 0..63 and 0..31.
struct Colour {
    int r, g, b;
};
Colour colour(uint16_t swapped)
{
    const int c = __builtin_bswap16(swapped);
    return {c >> 11, c >> 5 & 63, c & 31};
}

// The ring, picture by picture: the negative bursts from the middle to the rim, stays, and the picture comes back
// the same way. Each place turns over once and back once, and all of it takes well under a second.
void way()
{
    Negative negative;
    const EyeDesign& eye = eye_of(Level::Mangekyo);
    float longest = 0.0f, shortest = 10.0f;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(negative, eye, seed * 0x9E3779B9u, 4.0f);
        Zone last{0.0f, 0.0f};
        int whole = 0;
        for (const Pose& pose : shown.poses) {
            const Zone zone = pose.negative;
            // Both edges only go outwards: so no place turns over twice.
            assert(zone.from >= last.from && zone.to >= last.to && zone.from < zone.to && zone.to <= 1.0f);
            // The picture does not begin to come back before all of it is turned over.
            assert(zone.from == 0.0f || zone.to == 1.0f);
            // An edge on its way goes twice as far with every picture, and a little more.
            if (last.to > 0.0f && zone.to < 1.0f) assert(zone.to > 2.0f * last.to && zone.to < 2.1f * last.to);
            if (last.from > 0.0f) assert(zone.from > 2.0f * last.from && zone.from < 2.1f * last.from);
            whole += zone.from == 0.0f && zone.to == 1.0f;
            last = zone;
            Pose rest     = pose;
            rest.negative = {};
            assert(rest == Pose{});  // It changes nothing else.
        }
        // It begins as a point in the pupil. In the sixth picture it is at the rim, and in the one before that at
        // half of the way: no more than the eye fills anyway. The picture comes back the same way, in three pictures.
        assert(shown.poses[0].negative.to * Middle < 8.0f);
        assert(shown.poses[5].negative.to == 1.0f && shown.poses[4].negative.to < 0.52f);
        assert(last.from > 0.5f && last.from < 0.52f);
        // Whole for as long as it says, or for one picture more.
        assert(whole * Refresh > Moves.held.from - Refresh && whole * Refresh < Moves.held.to + 2.0f * Refresh);
        // It is over when it says, or up to two pictures sooner: the way back begins with a picture.
        assert(shown.took() > shown.times.over - 2.5f * Refresh && shown.took() <= shown.times.over);
        longest = std::max(longest, shown.took()), shortest = std::min(shortest, shown.took());
    }
    std::printf("the negative takes %.2f to %.2f s\n", shortest, longest);
    assert(shortest > 0.35f && longest < 0.6f && longest > shortest + 0.1f);
    // Cut short while it is whole, or while it still spreads: the picture is back within three pictures, as it
    // comes back by itself.
    for (const float after : {0.03f, 0.2f}) {
        const Shown cut = show(negative, eye, 5, 4.0f, after);
        assert(cut.took() <= after + 3.5f * Refresh);
        for (size_t i = 1; i < cut.poses.size(); ++i) {
            const Zone before = cut.poses[i - 1].negative, now = cut.poses[i].negative;
            assert(now.from >= before.from && now.to >= before.to);
            if (before.from > 0.0f) assert(now.from > 2.0f * before.from && now.from < 2.1f * before.from);
        }
        // Whole, it goes as it does by itself, only sooner. Still small, it is gone with the next picture.
        if (after > Moves.out) assert(cut.poses.back().negative.from > 0.5f);
        else assert(cut.poses.back().negative.to * Middle < 20.0f);
    }
}

// On the watch. The strips that a negative changes must be sent, also where it is night: the whole screen, in the
// picture in which its edge comes to the rim and in the one in which the last of it goes. By the model of the panel
// no picture is late for that, with an eye that is heavy to draw. An edge that went evenly would send most of the
// screen in twice as many pictures, and is late a little sooner.
void in_time()
{
    // Its lids half of the way from their rest to wide open: more than this eye opens them for its power.
    constexpr float U = (feel::UpperRest + feel::UpperWide) / 2, L = (feel::LowerRest + feel::LowerWide) / 2;
    PosedEye eye(eye_named("佐助 · 永恒"));
    const Pose stare{.upper = U, .lower = L, .white = 1.0f};
    // The strips that the eye fills.
    eye.pose(stare);
    int eye_from = EyeRaster::Strips, eye_to = 0;
    for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
        if (eye.ground(strip) != Ground::None) continue;
        eye_from = std::min(eye_from, strip), eye_to = std::max(eye_to, strip + 1);
    }
    const int filled = eye_to - eye_from;
    std::printf("the eye fills strips %d to %d\n", eye_from, eye_to - 1);
    assert(filled >= 10 && filled <= 16);  // As on the watch: 12 on the average, with the power.

    Negative negative;
    // The rings of one negative, picture by picture: as the effect makes them, or with edges that go evenly.
    const auto rings = [&](uint32_t seed, bool even) {
        std::vector<Zone> zones;
        const Shown shown = show(negative, eye_of(Level::Mangekyo), seed, 4.0f);
        for (const Pose& pose : shown.poses) zones.push_back(pose.negative);
        if (!even) return zones;
        const float back = shown.times.held;
        for (size_t i = 0; i < zones.size(); ++i) {
            const float time = (i + 1) * Refresh;
            zones[i] = {std::clamp((time - back) / Moves.back, 0.0f, 1.0f), std::min(time / Moves.out, 1.0f)};
        }
        while (!zones.empty() && zones.back().from >= zones.back().to) zones.pop_back();
        return zones;
    };
    struct Result {
        int late = 0, torn = 0;
        int all = 0;   // Pictures of a negative that sent every strip of the screen,
        int wide = 0;  // and those that sent more than three quarters of them.
    };
    // The watch shows them, with an eye whose pictures take so much work, in microseconds: as much before the first
    // strip as the heaviest eye takes, and the rest in the strips that it fills. A strip that is turned over takes
    // 85 microseconds longer, and so does the night: by the instructions that the compiler makes of Inversion, 11
    // for two pixels, on two cores. Nobody has measured that on the watch.
    const auto shown = [&](int work, bool even) {
        constexpr int Before = 5500, Turning = 85;
        Result result;
        for (uint32_t seed = 1; seed <= 24; ++seed) {
            Watch watch(5e6 + seed * 677.0);
            Night<EyeRaster::Strips> night;
            night.forget();
            const std::vector<Zone> zones = rings(seed * 0x9E3779B9u, even);
            for (int picture = -30; picture < int(zones.size()) + 12; ++picture) {
                const bool turned = picture >= 0 && picture < int(zones.size());
                Pose pose     = stare;
                pose.negative = turned ? zones[picture] : Zone{0.0f, 0.0f};
                eye.pose(pose);
                night.begin();
                Work cost{.before = Before, .strip = (work - Before) / filled + (turned ? Turning : 0), .from = 0, .to = 0,
                          .eye_from = eye_from, .eye_to = eye_to, .plain = 60 + (turned ? Turning : 0)};
                int sent = 0;
                for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
                    const Sending sending = night.needed(strip, eye.ground(strip));
                    if (sending == Sending::Repeat) cost.again = strip;
                    if (sending != Sending::Change) continue;
                    // They lie together, around the middle.
                    assert(sent == 0 || strip == cost.to);
                    cost.from = sent++ == 0 ? strip : cost.from, cost.to = strip + 1;
                }
                watch.picture(cost);
                if (picture == -1) watch.reset();  // What the panel showed before does not count.
                if (picture < 0) continue;
                assert(sent >= filled);
                result.all += sent == EyeRaster::Strips;
                result.wide += sent > EyeRaster::Strips * 3 / 4;
            }
            result.late += watch.late, result.torn += watch.torn;
        }
        return result;
    };
    // Each negative sends the whole screen twice, and no other picture of it sends much more than the eye.
    const Result light = shown(9000, false);
    assert(light.all == 2 * 24 && light.wide == light.all && light.late == 0 && light.torn == 0);
    const Result plain = shown(9000, true);
    std::printf("of 24 negatives: %d pictures send the whole screen and %d most of it; with an even edge %d and %d\n",
                light.all, light.wide, plain.all, plain.wide);
    assert(plain.all == light.all && plain.wide > light.wide);
    // The most work with which no picture is late or torn.
    const auto most = [&](bool even) {
        int work = 9000;
        while (work < 20000) {
            const Result next = shown(work + 250, even);
            if (next.late != 0 || next.torn != 0) break;
            work += 250;
        }
        return work;
    };
    const int burst = most(false), even = most(true);
    std::printf("by the model no picture of a negative is late while a picture of the eye takes up to %.2f ms of work: "
                "with an even edge up to %.2f ms\n", burst / 1000.0, even / 1000.0);
    // The heaviest pictures of the power that the watch has measured without a glow take 12.4 ms.
    assert(burst >= 13500 && burst >= even);
}

// In the picture: inside the ring every pixel is the negative of what it was, at half the light; outside it nothing
// changes. So the night is a grey there, and nothing is as light as the white of the eye.
void picture()
{
    constexpr float U = feel::UpperRest, L = feel::LowerRest;
    Picture plain, turned;
    for (const int which : {eye_named("宇智波鼬"), eye_named("长门 · 斑")}) {
        PosedEye eye(which);
        for (const Pose& pose : {Pose{.upper = U, .lower = L, .white = 1.0f}, Pose{.white = 1.0f, .glow = 1.0f}}) {
            eye.draw(pose, plain);
            for (const Zone zone : {Zone{0.0f, 1.0f}, Zone{0.0f, 0.4f}, Zone{0.3f, 1.0f}, Zone{0.5f, 0.5f}, Zone{0.0f, 0.0f}}) {
                Pose with     = pose;
                with.negative = zone;
                eye.draw(with, turned);
                long inside = 0, lit = 0;
                for (int y = 0; y < ScreenSize; ++y) {
                    for (int x = 0; x < ScreenSize; ++x) {
                        const float away = std::hypot(x + 0.5f - Middle, y + 0.5f - Middle) / Middle;
                        const uint16_t was = plain[y * ScreenSize + x], is = turned[y * ScreenSize + x];
                        // Within a pixel of an edge of the ring it may be either.
                        const float edge = 1.5f / Middle;
                        const bool in    = away > zone.from + edge && away < zone.to - edge;
                        const bool out   = away < zone.from - edge || away > zone.to + edge;
                        if (away >= 1.0f || (!in && !out)) continue;
                        if (out) {
                            assert(is == was);
                            continue;
                        }
                        const Colour before = colour(was), now = colour(is);
                        assert(now.r == (31 - before.r) / 2 && now.g == (63 - before.g) / 2 && now.b == (31 - before.b) / 2);
                        ++inside;
                        lit += was == 0;
                    }
                }
                // The night is lit in a ring that reaches beyond the lids.
                if (zone.to > zone.from) assert(inside > 1000 && (zone.to < 1.0f || lit > 20000));
                else assert(inside == 0 && turned == plain);
            }
        }
        // An eye that is only its round pattern is never turned over: nothing gives it away.
        eye.draw({}, plain, false);
        eye.draw({.negative = {0.0f, 1.0f}}, turned, false);
        assert(turned == plain);
    }
    // The grey of the night, and the white of the eye beside it.
    PosedEye eye(eye_named("宇智波鼬"));
    eye.draw({.upper = U, .lower = L, .white = 1.0f, .negative = {0.0f, 1.0f}}, turned);
    eye.draw({.upper = U, .lower = L, .white = 1.0f}, plain);
    int most = 0, white = 0;
    for (int i = 0; i < ScreenSize * ScreenSize; ++i) {
        most = std::max(most, brightness(turned[i])), white = std::max(white, brightness(plain[i]));
    }
    const Colour night = colour(turned[(ScreenSize / 2) * ScreenSize + 4]);
    std::printf("the negative: the night is %d %d %d of 31 63 31, its brightest pixel %d, and the white of the eye %d\n",
                night.r, night.g, night.b, most, white);
    assert(night.r == 15 && night.g == 31 && night.b == 15 && most == brightness(turned[(ScreenSize / 2) * ScreenSize + 4]));
    assert(most < 0.7 * white);
}

}  // namespace

int main()
{
    Negative negative;
    assert(negative.closes());
    for (const EyeDesign& eye : designs()) assert(negative.fits(eye));
    check(negative, eye_of(Level::Mangekyo));
    check(negative, eye_of(Level::Rinnegan, false));
    way();
    in_time();
    picture();
    std::puts("ok");
}
