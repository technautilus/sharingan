/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What every character of the eye must keep (main/apps/app_eyes/characters/). It is built once with the character of
// the watch as it comes, once with the example, and once with each of those that wait in the folder.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../main/apps/app_eyes/engine/model/life.h"
#include "eye_pictures.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <memory>
#include <string>

using namespace eyes;

namespace {

namespace f = feel;

// What the life relies on. The compiler says which of these a character does not keep.
// "One of so many": dice without a side cannot be thrown.
static_assert(f::TwiceOf >= 1 && f::LongTwiceOf >= 1 && f::CastOf >= 1);
// Shares of a hundred. Of what the eye may do next, some must be left over: those are the times that it rests on you
// and blinks.
static_assert(f::GlanceOf >= 0 && f::AwayOf >= 0 && f::StareOf >= 0 && f::EmberOf >= 0);
static_assert(f::GlanceOf + f::AwayOf + f::StareOf + f::EmberOf <= 90);
static_assert(f::QuickOf >= 0 && f::SlowOf >= 0 && f::HalfOf >= 0 && f::QuickOf + f::SlowOf + f::HalfOf <= 100);
static_assert(f::BriefOf >= 0 && f::LongOf >= 0 && f::BriefOf + f::LongOf <= 100);
static_assert(f::OpenOf >= 0 && f::StillOf >= 0 && f::OpenOf + f::StillOf <= 100);
// What something is divided by, and the paces: at none the lids would never arrive.
static_assert(f::DipTime > 0.0f && f::JumpLeast > 0.0f && f::LidShut > 0.0f && f::LidOpen > 0.0f);
static_assert(f::FollowPace > 0.0f && f::SnapPace > 0.0f && f::LidPace > 0.0f && f::SettlePace > 0.0f && f::GlarePace > 0.0f);
// No time is less than none.
static_assert(std::min({f::LidHeld, f::JumpEach, f::BriefFrom, f::HoldFrom, f::HoldTo, f::LongTo, f::PauseFrom, f::PauseTo,
                        f::SideLockFrom, f::SideLockTo, f::TinyFrom, f::TinyTo, f::AwayFrom, f::AwayTo, f::AwayHeldFrom,
                        f::AwayHeldTo, f::StareFrom, f::StareTo, f::StareEvery, f::CastHoldFrom, f::CastHoldTo,
                        f::CastEvery, f::CastAgain, f::LockFrom, f::LockTo, f::GlareFrom, f::GlareTo, f::AlertTime,
                        f::EmberEvery, f::EmberHeldFrom, f::EmberHeldTo, f::EmberOutFrom, f::EmberOutTo}) >= 0.0f);
// The shortest blink is shut for a picture, or it may never be seen shut: LidHeld times QuickFrom, or SlowFrom.
static_assert(f::LidHeld * std::min({f::QuickFrom, f::SlowFrom, 1.0f - f::BlinkVaries}) >= Refresh);
static_assert(f::QuickFrom > 0.0f && f::QuickTo > 0.0f && f::SlowFrom > 0.0f && f::SlowTo > 0.0f && f::BlinkVaries < 1.0f);
// Parts of a way go from none of it to all of it: beyond that the lids, the look and the light leave what the shape
// of the eye and the drawing are made for.
constexpr bool part(float number)
{
    return number >= 0.0f && number <= 1.0f;
}
static_assert(part(f::HalfFrom) && part(f::HalfTo) && part(f::BlinkDip));
static_assert(part(f::SideFrom) && part(f::SideTo) && part(f::FightNear));
static_assert(part(f::OpenLeast) && part(f::StillMost) && part(f::NarrowWeak) && part(f::NarrowStrong) && part(f::NarrowLeast));
static_assert(part(f::GlareGlow) && part(f::EmberFrom) && part(f::EmberTo) && part(f::EmberNarrow) && part(f::PaceVaries));
// The ball comes only a little nearer, and a tiny jump is tiny.
static_assert(f::StareNear >= 0.0f && f::StareNear <= 0.1f && f::StareTight >= 0.0f && f::StareTight <= 0.2f);
static_assert(f::TinyJump >= 0.0f && f::TinyJump <= 0.1f);
// The fight begins with more shaking than it ends with: or it would begin and end in every picture.
static_assert(f::FightUntil > 0.0f && f::FightUntil < f::FightFrom && f::FightFrom <= 1.0f);
// What the power costs, for each of the four kinds of eye.
static_assert(std::size(f::Powers) == 4);
constexpr bool powers()
{
    for (const f::Power& power : f::Powers)
        if (!part(power.open) || !part(power.strain) || power.pace <= 0.0f) return false;
    return true;
}
static_assert(powers());

constexpr Level Levels[] = {Level::Tomoe, Level::Mangekyo, Level::Eternal, Level::Rinnegan};
constexpr uint32_t Seeds[] = {1u, 77u, f::LifeSeed};

bool sound(const Pose& pose)
{
    const float reach = f::LookWide + f::TinyJump + 1e-4f;
    for (float number : {pose.look.x, pose.look.y, pose.upper, pose.lower, pose.glare, pose.follow, pose.white, pose.press,
                         pose.near, pose.tight, pose.split, pose.turn, pose.glow})
        if (!std::isfinite(number)) return false;
    return part(pose.upper) && part(pose.lower) && part(pose.glare) && part(pose.white) && part(pose.glow) &&
           std::fabs(pose.look.x) <= reach && pose.look.y >= -f::FightUp - f::TinyJump && pose.look.y <= f::FightDown + f::TinyJump;
}
bool shut(const Pose& pose)
{
    return pose.upper >= 0.999f;
}
bool on_you(const Pose& pose)
{
    return std::hypot(pose.look.x, pose.look.y) <= 2.0f * f::TinyJump + 1e-4f;
}

// Ten minutes of each kind of eye. Before its first blink it is only a pattern, and nobody can guess the moment.
// Then it lives: every pose is one that the drawing can draw, it blinks, and it comes back to you again and again.
void living()
{
    int fewest = 1 << 30;
    float least = 1.0f;
    for (const Level level : Levels) {
        for (const uint32_t seed : Seeds) {
            Life life(seed);
            life.be(eye_of(level));
            int blinks = 0, on = 0, awake = 0;
            bool was = false;
            float first = -1.0f;
            const int pictures = int(600.0f / Refresh);
            for (int i = 0; i < pictures; ++i) {
                life.update(Refresh, true);
                const Pose pose = life.pose();
                assert(sound(pose));
                const float now = (i + 1) * Refresh;
                if (first < 0.0f && !(pose == Pose{})) first = now;
                if (!life.awake()) assert(pose.white == 0.0f && pose.look.x == 0.0f && pose.look.y == 0.0f);
                blinks += shut(pose) && !was;
                was = shut(pose);
                awake += life.awake();
                on += life.awake() && on_you(pose);
            }
            assert(first >= f::FirstFrom && first <= f::FirstTo + 2.0f * Refresh);
            fewest = std::min(fewest, blinks);
            least  = std::min(least, float(on) / awake);
        }
    }
    std::printf("in ten minutes it blinks %d times or more, and looks at you for %.0f%% of the time or more\n", fewest,
                100.0f * least);
    // An eye that does not blink is a picture. And this one is looking at you.
    need(fewest >= 20, "it blinks 20 times in ten minutes or more. HoldFrom, HoldTo and LongTo say how long it waits.");
    need(least >= 0.5f,
         "it looks at you for half of its time or more. GlanceOf and AwayOf say how often it does not, "
         "SideLockTo and AwayHeldTo for how long.");
}

// What a character has a share of none for, it never does: also not when something else that the dice have picked
// cannot be now, as a stare so soon after the last one, or losing interest after a fight.
void never()
{
    if (f::StareOf > 0 && f::EmberOf > 0) return;
    for (const uint32_t seed : Seeds) {
        Life life(seed);
        life.be(eye_of(Level::Mangekyo));
        // Shaken for a second, again and again. The glare after a fight glows, and that is no matter of these shares:
        // it is over long before the next one.
        constexpr float Every = 40.0f, Glares = 12.0f;
        for (int i = 0; i < int(2400.0f / Refresh); ++i) {
            const float since = std::fmod(i * Refresh, Every);
            life.update(Refresh, true, i * Refresh > Every && since < 1.0f ? 0.9f : 0.0f);
            const Pose pose = life.pose();
            const bool won  = since < Glares;
            if (life.casting()) continue;
            if (f::StareOf == 0) need(pose.tight == 0.0f, "with StareOf = 0 it never stares by itself");
            if (f::EmberOf == 0 && !won) need(pose.glow == 0.0f, "with EmberOf = 0 it never glows by itself");
        }
    }
    std::puts("what it has a share of none for, it never does");
}

// The same seed gives the same life again: the films and the tests rely on it.
void again()
{
    Life one(f::LifeSeed), other(f::LifeSeed);
    one.be(eye_of(Level::Mangekyo)), other.be(eye_of(Level::Mangekyo));
    for (int i = 0; i < 6000; ++i) {
        if (i == 1500) assert(one.cast() == other.cast());
        const float shaken = i >= 3000 && i < 3200 ? 0.9f : 0.0f;
        one.update(Refresh, true, shaken), other.update(Refresh, true, shaken);
        assert(one.pose() == other.pose());
    }
    std::puts("the same seed gives the same life again");
}

// A tap: every kind of eye uses its power soon, does not take a second tap while it does, and is done with it. A key
// or a finger ends whatever it does at once: it is the pattern again.
void asked()
{
    for (const Level level : Levels) {
        Life life(f::LifeSeed);
        life.be(eye_of(level));
        for (int i = 0; i < int(12.0f / Refresh); ++i) life.update(Refresh, true);
        assert(life.awake() && life.cast());
        int began = -1, over = -1;
        for (int i = 0; i < int(60.0f / Refresh) && over < 0; ++i) {
            life.update(Refresh, true);
            assert(sound(life.pose()));
            if (began < 0 && life.casting()) began = i, assert(!life.cast());
            if (began >= 0 && !life.casting()) over = i;
        }
        need(began >= 0 && began * Refresh < 3.0f,
             "a tap is answered within three seconds, and also when a blink comes first: "
             "LidShut, LidHeld and LidOpen say how long that takes.");
        need(over > began, "its power is over within a minute.");

        // A tap counts again a moment after the power has been used.
        for (int i = 0; i * Refresh < f::CastAgain + 0.5f; ++i) life.update(Refresh, true);
        assert(life.cast());
        for (int i = 0; i < int(1.5f / Refresh); ++i) life.update(Refresh, true);
        for (int i = 0; i * Refresh < f::QuickEnd + 2.0f * Refresh; ++i) life.update(Refresh, false);
        assert(life.quiet() && !life.awake());
    }
    std::puts("a tap makes every kind of eye use its power, and a key ends it at once");
}

// Shaking: it fights, and its look jumps to more than one point. When the shaking ends it finds you, glares, and a
// blink ends that.
void shaken()
{
    Life life(f::LifeSeed);
    life.be(eye_of(Level::Tomoe));
    for (int i = 0; i < int(8.0f / Refresh); ++i) life.update(Refresh, true);
    Look last{};
    int points = 0;
    for (int i = 0; i < int(3.0f / Refresh); ++i) {
        life.update(Refresh, true, 1.0f);
        const Pose pose = life.pose();
        assert(sound(pose) && life.fighting());
        if (std::hypot(pose.look.x - last.x, pose.look.y - last.y) > 0.2f) ++points, last = pose.look;
    }
    need(
        points >= 3,
        "shaken for three seconds, it looks at three points or more: LockFrom and LockTo say how long it stays on one, "
        "and FightNear how far they lie apart.");
    float glare = 0.0f, glow = 0.0f;
    bool blinked = false;
    for (int i = 0; i < int(12.0f / Refresh) && !blinked; ++i) {
        life.update(Refresh, true, 0.0f);
        const Pose pose = life.pose();
        assert(sound(pose) && !life.fighting());
        glare   = std::max(glare, pose.glare), glow = std::max(glow, pose.glow);
        blinked = glare > 0.9f && shut(pose);
    }
    need(blinked,
         "after a fight it glares, and a blink ends that within twelve seconds: GlareFrom, GlareTo and GlarePace.");
    need(glow >= 0.5f * f::GlareGlow,
         "in the glare it glows about as much as GlareGlow says: it needs more time for that, GlareFrom.");
    std::puts("shaken, it fights; then it glares, and a blink ends it");
}

// Every kind of eye, drawn while it lives, is shaken and uses its power: nothing is drawn outside the round screen,
// and the screen is never all dark once the eye is open. With every seed it lives another life, and a pixel beyond
// the rim comes rarely: so with a few of them. (With the second one, a halo that did not end at the rim was found.)
void drawn()
{
    for (const uint32_t seed : {f::LifeSeed, 15838u, 1u, 2u}) {
        for (const Level level : Levels) {
            const auto screen = std::make_unique<EyeScreen>(int(&eye_of(level) - designs().data()), seed);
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
    }
    std::puts("every kind of eye is drawn with it");
}

}  // namespace

int main()
{
    living();
    never();
    again();
    asked();
    shaken();
    if (f::Alive) drawn();
    std::puts("ok");
}
