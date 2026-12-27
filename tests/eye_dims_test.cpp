/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Effects that take light from the iris (Channel::Dim and Channel::Dark in engine/play/track.h): in the pictures, and in
// the life of an eye. The two of eye_dims.h are the effects of this build, beside Glow, which does neither.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <algorithm>
#include <cmath>
#include <string>

using namespace eyes;

namespace {

static_assert(Effects::Dims && Dusk::Dims && Nightfall::Dims && !Glow::Dims);

// An eye that is wide open and looks at you, without its lids.
struct Bare {
    PosedEye posed;
    float rim;  // Of the iris, in pixels of the screen.

    explicit Bare(const EyeDesign& eye) : posed(eye), rim(Radius * pattern_size())
    {
        posed.bare = true;
    }
    Picture draw(float dim, float dark, float glow = 0.0f)
    {
        Pose pose{.white = 1.0f, .glow = glow};
        pose.dim = dim, pose.dark = dark;
        Picture picture;
        posed.draw(pose, picture);
        return picture;
    }
};

// Of every pixel: how far it is from the middle, in parts of the way to the rim of the iris, and both pictures there.
template <typename Look>
void each(const Bare& eye, const Picture& before, const Picture& after, Look look)
{
    for (int y = 0; y < ScreenSize; ++y)
        for (int x = 0; x < ScreenSize; ++x) {
            const float off = std::hypot(x + 0.5f - Radius, y + 0.5f - Radius) / eye.rim;
            const int at    = y * ScreenSize + x;
            look(off, brightness(before[at]), brightness(after[at]), before[at] == after[at]);
        }
}

void all_of_the_iris()
{
    Pose far;
    far.dim = far.dark = 3.0f;
    need(held(far).dim == DimMost && held(far).dark == 1.0f, "two effects together do not take more light than there is");
    for (const EyeDesign& design : designs()) {
        const std::string who = std::string(design.name) + ": ";
        Bare eye(design);
        const Picture lit = eye.draw(0.0f, 0.0f), half = eye.draw(0.5f, 0.0f);
        long before = 0, after = 0;
        each(eye, lit, half, [&](float off, int was, int is, bool same) {
            // The white, and the line at the rim, keep their light. Rings that go on have no white.
            if (design.white && off > 1.0f + 2.0f / eye.rim) return need(same, who + "the white keeps its light");
            if (off < 0.95f || !design.white) before += was, after += is, need(is <= was + 2, who + "nothing gets lighter");
        });
        need(std::fabs(float(after) / float(before) - 0.5f) < 0.04f,
             who + "half of the light is left, and not " + std::to_string(float(after) / float(before)));
    }
}

void from_the_pupil_to_the_rim()
{
    for (const EyeDesign& design : designs()) {
        const std::string who = std::string(design.name) + ": ";
        Bare eye(design);
        const Picture lit = eye.draw(0.0f, 0.0f);
        if (!design.white) {
            need(eye.draw(0.0f, 1.0f) == eye.draw(DimMost, 0.0f) && eye.draw(0.0f, 0.4f) == eye.draw(0.4f, 0.0f),
                 who + "without a white all of the eye gets darker");
            continue;
        }
        const Picture half = eye.draw(0.0f, 0.5f), all = eye.draw(0.0f, 1.0f);
        const float pixel  = 1.5f / eye.rim;
        each(eye, lit, half, [&](float off, int, int is, bool same) {
            if (off < 0.46f - pixel) need(is == 0, who + "behind its edge it is quite dark, the red in a black shape too");
            if (off > 0.54f + pixel) need(same, who + "and before it nothing has changed");
        });
        each(eye, lit, all, [&](float off, int, int is, bool same) {
            if (off < 1.0f - pixel) need(is == 0, who + "at the end the iris is dark up to its rim");
            if (off > 1.0f + 2.0f / eye.rim) need(same, who + "and the white is not");
        });
        need(eye.draw(0.0f, 0.0f) == lit, who + "then all of it is as it was");
        // The light of an effect that glows at the same time lies on what is left.
        each(eye, lit, eye.draw(0.0f, 1.0f, 1.0f),
             [&](float off, int, int is, bool) { need(off > 1.0f - pixel || is == 0, who + "no glow in the dark"); });
    }
}

// One use of the power, in the life and on the screen. A finger, a key and a hand that shakes end it.
void in_the_life()
{
    const Effects effects;
    const int8_t dusk = effects.named("dusk"), night = effects.named("nightfall");
    for (const char* name : {"itachi", "three_tomoe", "nagato"}) {
        for (const int8_t which : {dusk, night}) {
            const std::string who = std::string(name) + ", " + effects[which].name() + ": ";
            for (const bool cut : {false, true}) {
                EyeScreen screen(eye_named(name), 3);
                uint32_t now    = 1000;
                const auto step = [&](bool finger) {
                    screen.touch(finger, 100, 233, now += 17), screen.update(Refresh), screen.finish();
                    return which == dusk ? screen.life().pose().dim : screen.life().pose().dark;
                };
                while (screen.life().pose().white < 1.0f) need(step(false) == 0.0f, who + "nothing by itself");
                for (int i = 0; i < 60; ++i) step(false);
                while (!screen.cast(which)) step(false);
                float most = 0.0f, last = 0.0f;
                int pictures = 0;
                for (; !(most > 0.3f && last < most - 0.05f) && !(cut && most > 0.3f) && pictures < 900; ++pictures) {
                    last = step(false), most = std::max(most, last);
                    need(which == night || screen.life().pose().dark == 0.0f, who + "it takes the light that it says");
                }
                if (!cut) need(std::fabs(most - (which == dusk ? 0.5f : 1.0f)) < 0.02f, who + "it goes as far as it says");
                // The way back is a way, also when a finger cuts it short, and then a short one.
                for (pictures = 0; last > 0.0f && pictures < 900; ++pictures) {
                    const float is = step(cut);
                    need(is <= last + 0.001f + (cut && pictures < 40 ? 0.2f : 0.0f) && last - is < 0.35f,
                         who + "the light comes back, and not in one picture");
                    last = is;
                }
                need(last == 0.0f && (!cut || pictures < 100), who + "all of it is back");
            }
        }
    }
}

}  // namespace

int main()
{
    all_of_the_iris();
    from_the_pupil_to_the_rim();
    in_the_life();
    std::puts("ok");
}
