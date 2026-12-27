/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Eyes that stand upright (EyeDesign::upright), and those that their power may not turn (EyeDesign::turns), on the
// whole screen: the three eyes of tests/packs/standing, which no watch has. The way back itself is tested with the
// wheel, in turntable_test.cpp.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <memory>
#include <string_view>

using namespace eyes;

namespace {

// What nobody has to say of an effect: how far it turns the pattern.
static_assert(play::turned_by(effects::turn.tracks) > 6.28f && play::turned_by(effects::turn.tracks) < 6.29f);
static_assert(play::turned_by(effects::clench.tracks) > 0.0f &&
              play::turned_by(effects::clench.tracks) <= play::Tremble);
static_assert(play::turned_by(effects::glow.tracks) == 0.0f);
// Two tracks that turn it do so together. A key that goes where an earlier one went, but further, counts as such.
constexpr play::Track Little = {
    .keys     = {{.to = {.of = {-0.04f, 0.02f}}}, {.to = {.times = -1.5f, .like = 0}}, {.to = {.times = 0.0f}}},
    .outs     = {{play::Channel::Turn, play::Mix::Step, -1.0f}},
    .cut_pace = 1.0f,
    .gone     = 0.001f};
static_assert(play::turned_by({Little}) > 0.0599f && play::turned_by({Little}) < 0.0601f);
static_assert(play::turned_by({Little, Little}) > play::Tremble);
static_assert(play::Tremble == 0.1f, "The packs that there are count on this number: it never changes");

struct Watch {
    std::unique_ptr<EyeScreen> screen;
    uint32_t now = 1000;
    float angle  = 0.0f;  // Of the finger.

    explicit Watch(int eye, uint32_t seed = feel::LifeSeed) : screen(std::make_unique<EyeScreen>(eye, seed))
    {
        while (screen->life().pose().white < 1.0f) next();
    }
    void next(bool down = false)
    {
        now += 17;
        screen->touch(down, int(std::lround(233 + 150 * std::cos(angle))),
                      int(std::lround(233 + 150 * std::sin(angle))), now);
        screen->update(Refresh);
    }
    void turn(float way, float flick)
    {
        for (int i = 0; i < 30; ++i) angle += way / 30, next(true);
        for (int i = 0; i < 20; ++i) next(true);
        for (int i = 0; i < 7 && flick != 0.0f; ++i) angle += flick * Refresh, next(true);
    }
    float aslant() const
    {
        return std::remainder(screen->figure().turned(), 2.0f * 3.14159265f / designs()[screen->current()].upright);
    }
    // Until it stands. As long as it does not, only the pattern is seen: no lid is there and none comes.
    void stands()
    {
        int i = 0;
        for (int upright = 0; upright < 3; ++i) {
            next();
            assert(i < 400);
            const bool aside = std::fabs(aslant()) > 0.003f;
            need(!aside || screen->life().quiet(), "the lids are back before the eye stands upright");
            upright = aside || !screen->still() ? 0 : upright + 1;
        }
        assert(std::fabs(aslant()) < 1e-4f && screen->figure().resting());
    }
    void wait(float seconds)
    {
        for (float time = 0.0f; time < seconds; time += Refresh) next();
    }
};

// A finger turns it and lets go, or flicks it: it comes back, and then it lives on.
void let_go()
{
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        for (const float way : {-2.5f, -0.7f, 0.3f, 1.4f, 3.0f}) {
            for (const float flick : {0.0f, 4.0f, -12.0f}) {
                Watch watch(eye);
                watch.turn(way, flick);
                assert(watch.screen->life().quiet());
                watch.stands();
                for (int i = 0; watch.screen->life().pose().white < 1.0f; ++i) watch.next(), assert(i < 900);
            }
        }
    }
    std::puts("let go, every one of them swings back upright before its lids come");
}

// A key while it is on its way back: the next eye stands upright, too, and nothing goes on from the last one.
void key()
{
    for (const int after : {2, 12, 25, 50}) {
        for (int eye = 0; eye < int(designs().size()); ++eye) {
            Watch watch(eye);
            watch.turn(1.3f, 0.0f);
            for (int i = 0; i < after; ++i) watch.next();
            watch.screen->step(1);
            for (int i = 0; i < 300; ++i) watch.next();
            assert(std::fabs(watch.aslant()) < 1e-4f && watch.screen->still());
        }
    }
    std::puts("a key in the middle of it ends upright");
}

// How fast it swings back is a matter of its character: that of the third eye is twice as fast.
void pace()
{
    const auto pictures = [](int eye) {
        Watch watch(eye);
        watch.turn(1.3f, 0.0f);
        int count = 0;
        while (std::fabs(watch.aslant()) > 0.02f) watch.next(), ++count;
        return count;
    };
    const int slow = pictures(0), fast = pictures(2);
    std::printf("by 1.3 radians aslant, it is back in %.2f s, and with a quick character in %.2f s\n", slow * Refresh,
                fast * Refresh);
    need(fast < 0.7f * slow && fast > 0.4f * slow, "an eye swings back at the pace of its own character");
}

// The power of an eye that may not be turned only makes it tremble, and that of the others may turn it. Cut short in
// the middle of a turn, the pattern lies aslant, and comes back.
void power()
{
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        const EyeDesign& design = designs()[eye];
        Watch watch(eye);
        const Effects& all = watch.screen->life().effects();
        const int8_t turn  = all.named("turn");
        need(all[turn].fits(design) == design.turns, "the turn is for those eyes that may be turned");
        float furthest = 0.0f;
        for (int use = 0; use < 60; ++use) {
            watch.wait(1.0f);
            const bool taken = watch.screen->cast(Effects::None);
            for (int i = 0; taken && i < 60 * 20 && (i < 5 || watch.screen->life().casting()); ++i) {
                watch.next();
                furthest = std::fmax(furthest, std::fabs(std::remainder(watch.screen->figure().turned(), 6.2831853f)));
            }
        }
        std::printf("%s: its power turned it by %.2f at most\n", design_file(eye), furthest);
        assert(design.turns ? furthest > 3.0f : furthest <= play::Tremble);
        assert(std::fabs(watch.aslant()) < 1e-3f);
        if (!design.turns) continue;
        int aslant = 0;
        for (int pictures = 40; pictures <= 160; pictures += 20) {
            watch.wait(2.0f);
            while (!watch.screen->cast(turn)) watch.next();
            for (int i = 0; i < pictures; ++i) watch.next();
            for (int i = 0; i < 40; ++i) watch.next(true);  // A finger that only rests on it.
            aslant += std::fabs(watch.aslant()) > 0.1f;
            watch.stands();
            while (watch.screen->life().pose().white < 1.0f) watch.next();
        }
        assert(aslant >= 2);
    }
    std::puts("the power turns only what it may turn");
}

}  // namespace

int main()
{
    assert(designs().size() == 3);
    let_go();
    key();
    pace();
    power();
    std::puts("ok");
}
