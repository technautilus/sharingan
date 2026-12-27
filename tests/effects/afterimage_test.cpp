/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/afterimage.h"
#include "effect_check.h"

using namespace eyes;

namespace {

constexpr float Middle     = ScreenSize / 2.0f;
constexpr float IrisRadius = Radius * feel::Size;

// What the description of the afterimage says: it has one track, with a key that parts the two images and one that lets
// them go together again.
constexpr const play::Track& Apart = effects::afterimage.tracks[0];
constexpr float Far                = Apart.keys[0].to.times;                                 // So far apart,
constexpr float FarFrom            = Apart.keys[0].to.of.from;                               // a little less
constexpr float FarTo              = Apart.keys[0].to.of.to;                                 // or more,
constexpr float HeldFrom           = Apart.keys[1].at.times * Apart.keys[1].at.varies.from;  // for so many seconds,
constexpr float Gone               = Apart.gone;                                             // and then nothing.

// How far apart the two images are, picture by picture: apart fast, held, and together again without parting anew.
// The slower the eye, the more slowly they go together.
void way()
{
    Afterimage afterimage;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    float before = 0.0f;
    for (const feel::Power& power : feel::Powers) {
        float longest = 0.0f;
        for (uint32_t seed = 1; seed <= 200; ++seed) {
            const Shown shown = show(afterimage, eye, seed, power.pace);
            float most = 0.0f, last = 0.0f;
            bool closing = false;
            int apart = 0;
            for (const Pose& pose : shown.poses) {
                closing = closing || pose.split < last;
                if (closing) assert(pose.split <= last);
                most = std::max(most, pose.split), last = pose.split;
                apart += pose.split > 0.8f * Far * FarFrom;
                Pose rest = pose;
                rest.split = 0.0f;
                assert(pose.split > 0.0f && rest == Pose{});  // It changes nothing else.
            }
            // A short moment apart is over before they are quite as far apart as they would go.
            assert(most > 0.9f * Far * FarFrom && most <= Far * FarTo);
            // Apart within a few pictures, and so for as long as it says.
            assert(shown.poses[6].split > 0.8f * most && apart * Refresh > HeldFrom - 3.0f * Refresh);
            assert(last < 2.0f * Gone);
            longest = std::max(longest, shown.took());
        }
        std::printf("afterimage at pace %.1f: at most %.2f s\n", power.pace, longest);
        assert(longest > before && longest < 2.6f);
        before = longest;
    }
    // Cut short while the two are apart, they are one within a moment.
    const Shown cut = show(afterimage, eye, 5, 3.2f, 0.1f);
    assert(cut.took() < 0.1f + 0.45f && cut.poses.back().split < 2.0f * Gone);
}

// In the picture: the shapes of the pattern are seen twice, each half as dark, one before its place and one behind
// it. Nothing else changes, and hardly any light is won or lost: only where shapes of one eye lie on top of each
// other, the two images together are a little darker. Rings alone have nothing to be seen twice.
void picture()
{
    constexpr Pose Stare{.white = 1.0f, .near = feel::StareNear, .tight = feel::StareTight};
    Pose apart  = Stare;
    apart.split = Far;
    Picture one, two;
    for (const int which : {0, 2, eye_named("宇智波鼬"), eye_named("佐助 · 永恒")}) {
        PosedEye eye(which);
        eye.draw(Stare, one);
        assert(eye.raster->copies() == 1);
        eye.draw(apart, two);
        assert(eye.raster->copies() == 2);
        long light[2] = {}, ink = 0, gone = 0, came = 0, outside = 0;
        for (int y = 0; y < ScreenSize; ++y) {
            for (int x = 0; x < ScreenSize; ++x) {
                const int was = brightness(one[y * ScreenSize + x]), is = brightness(two[y * ScreenSize + x]);
                const float far = std::hypot(x + 0.5f - Middle, y + 0.5f - Middle);
                if (far > 1.03f * IrisRadius) {
                    outside += was != is;
                    continue;
                }
                light[0] += was, light[1] += is;
                if (far < 0.25f * IrisRadius || far > 0.9f * IrisRadius) continue;  // The pupil and the rim are dark anyway.
                ink  += was < 12;
                gone += was < 12 && is > was + 8;
                came += is < was - 8;
            }
        }
        std::printf("the afterimage of %s: %ld dark pixels, %ld of them lighter, %ld others darker; the light of the iris "
                    "%.1f %% of what it was\n", designs()[which].name, ink, gone, came, 100.0 * light[1] / light[0]);
        assert(outside == 0 && ink > 500 && gone > ink / 3 && came > ink / 3);
        assert(std::fabs(double(light[1]) / light[0] - 1.0) < 0.10);
        // Back in one piece, it is the picture that it was.
        eye.draw(Stare, two);
        assert(one == two);
    }
    PosedEye rings(eye_named("长门 · 斑"));
    rings.draw(Stare, one), rings.draw(apart, two);
    assert(one == two);
}

}  // namespace

int main()
{
    Afterimage afterimage;
    assert(afterimage.fits(eye_of(kinds::Tomoe)) && afterimage.fits(eye_of(kinds::Eternal)));
    assert(!afterimage.fits(eye_of(kinds::Rinnegan, false)) && !afterimage.fits(eye_of(kinds::Rinnegan)));
    check(afterimage, eye_of(kinds::Mangekyo));
    way();
    picture();
    std::puts("ok");
}
