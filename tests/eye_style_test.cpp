/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <cassert>
#include <cmath>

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

// What the drawing relies on, whatever the style is.
void shape()
{
    const Outline& o = feel::Shape;
    // Both corners lie on the round screen, and the inner one is at the left.
    assert(o.inner_x < 0.0f && o.outer_x > 0.0f);
    assert(std::hypot(o.inner_x, o.inner_y) * IrisRadius <= Radius && std::hypot(o.outer_x, o.outer_y) * IrisRadius <= Radius);
    // The white needs no pattern of thresholds: it is a colour of the panel.
    assert(feel::White.r % 8 == 0 && feel::White.g % 4 == 0 && feel::White.b % 8 == 0);

    const auto lids = std::make_unique<Lids>();
    // Wide open, the lids and the shadow stand clear of the iris that rests in the middle: a fast turn is drawn
    // without them.
    lids->set({});
    assert(lids->wide());
    for (int x = int(Radius - IrisRadius) + 1; x < int(Radius + IrisRadius); ++x) {
        const float across = x + 0.5f - Radius, high = std::sqrt(IrisRadius * IrisRadius - across * across);
        const Rows at = rows(*lids, x);
        assert(at.upper <= Radius - high && at.shade <= Radius - high && at.lower >= Radius + high);
    }
    // In every pose that the life gives the lids, the pupil is seen between them.
    const int middle = ScreenSize / 2;
    const Lids::Pose open[] = {{feel::UpperRest, feel::LowerRest},
                               {feel::UpperAlert, feel::LowerAlert},
                               {feel::UpperBored, feel::LowerBored},
                               {feel::UpperRest, feel::LowerRest, 1.0f}};
    for (const Lids::Pose& pose : open) {
        lids->set(pose);
        const Rows at = rows(*lids, middle);
        assert(at.upper < Radius && at.lower > Radius && at.shade >= at.upper);
    }
    // The further a lid closes, the less is open, all the way from wide open to shut.
    float last = 1e9f;
    for (int step = 0; step <= 100; ++step) {
        lids->set({step * 0.01f, feel::LowerRest});
        const Rows at    = rows(*lids, middle);
        const float open = at.lower - at.upper;
        assert(open <= last + 0.02f);
        last = open;
    }
    // Shut, no light is left.
    lids->set({1.0f, feel::LowerRest});
    for (int x = 0; x < ScreenSize; ++x) assert(lids->at(x).lower <= lids->at(x).upper);
    for (int y = 0; y < ScreenSize; ++y) assert(lids->from(y) >= lids->to(y));
    std::puts("the corners are on the screen, the open lids are clear of the iris, and shut they leave no light");
}

// Every kind of eye lives in this style for a while, is shaken and uses its power: nothing is drawn outside the
// round screen, and the screen is never all dark once the eye is open.
void living()
{
    for (const Level level : {Level::Tomoe, Level::Mangekyo, Level::Eternal, Level::Rinnegan}) {
        const auto screen = std::make_unique<EyeScreen>(int(&eye_of(level) - designs().data()));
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
                    if (on) assert(std::hypot(x + 0.5f - Radius, y + 0.5f - Radius) <= Radius + 1.0f);
                }
            }
            // The first blink shuts the round pattern: the eye is open once its white is there.
            const Pose pose = screen->life().pose();
            if (i > 60 && pose.white > 0.0f && pose.upper < 0.9f) assert(lit > 1000);
        }
    }
    std::puts("every kind of eye lives in it");
}

// An eye that bleeds, in this style. The blood lies in the night below the lower lid, inside the round screen, there
// is a good deal of it, and the panel shows every picture of it: the strips in which it stands are kept truly.
void bleeding()
{
    const int eye     = eye_named("佐助 · 永恒");
    const auto screen = std::make_unique<EyeScreen>(eye);
    PosedEye posed(eye);
    Picture picture;
    Panel panel;
    uint32_t now = 0;
    long most    = 0;
    bool asked   = false;
    for (int i = 0; i < 1500; ++i) {
        if (i >= 500 && !asked) asked = screen->cast(screen->life().effects().named("blood"));
        screen->touch(false, 233, 300, now += 17);
        panel.show(*screen, picture);
        assert(panel.wrong(picture).empty());
        const Life::Pose pose = screen->life().pose();
        if (pose.blood.to <= pose.blood.from) continue;
        posed.pose(pose);
        long red = 0;
        for (int x = 0; x < ScreenSize; ++x) {
            for (int y = posed.lids->at(x).lower / Sub + 2; y < ScreenSize; ++y) {
                const int c = __builtin_bswap16(picture[y * ScreenSize + x]);
                if (c == 0) continue;
                assert(std::hypot(x + 0.5f - Radius, y + 0.5f - Radius) <= Radius + 1.0f);
                assert((c >> 11) <= 15 && (c >> 5 & 63) <= 2 && (c & 31) <= 1);
                ++red;
            }
        }
        most = std::max(most, red);
    }
    std::printf("an eye bleeds in it: %ld pixels of blood at most\n", most);
    assert(asked && most > 5000 && panel.seams == 0 && !screen->life().casting());
}

}  // namespace

int main()
{
    shape();
    living();
    bleeding();
    std::puts("ok");
}
