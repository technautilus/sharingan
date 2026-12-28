/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What every character of the eye must keep (main/apps/app_eyes/characters/). It is built once with the character of
// the watch as it comes, once with the example, and once with each of those that wait in the folder.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../main/apps/app_eyes/engine/model/life.h"
#include "../main/apps/app_eyes/engine/kinds/habit_limits.h"
#include "eye_habit_ranges.h"
#include "eye_pictures.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <memory>
#include <string>

using namespace eyes;

namespace {

namespace f = feel;

// A part of a way: from none of it to all of it.
constexpr bool part(float number)
{
    return number >= 0.0f && number <= 1.0f;
}
constexpr uint8_t Kinds[] = {kinds::Tomoe, kinds::Mangekyo, kinds::Eternal, kinds::Rinnegan};
constexpr uint32_t Seeds[] = {1u, 77u, f::LifeSeed};

bool sound(const Pose& pose)
{
    // A fight may go further than the look of a calm eye.
    const float more = std::max(1.0f, f::FightReach), reach = more * f::LookWide + f::TinyJump + 1e-4f;
    for (float number : {pose.look.x, pose.look.y, pose.upper, pose.lower, pose.glare, pose.follow, pose.white, float(pose.press),
                         pose.near, pose.tight, pose.split, pose.turn, pose.glow})
        if (!std::isfinite(number)) return false;
    return part(pose.upper) && part(pose.lower) && part(pose.glare) && part(pose.white) && part(pose.glow) &&
           std::fabs(pose.look.x) <= reach && pose.look.y >= -more * f::FightUp - f::TinyJump &&
           pose.look.y <= more * f::FightDown + f::TinyJump;
}
bool shut(const Pose& pose)
{
    return pose.upper >= 0.999f;
}
bool on_you(const Pose& pose)
{
    return std::hypot(pose.look.x, pose.look.y) <= 2.0f * f::TinyJump + 1e-4f;
}
// Or where its look rests, if that is not on you.
bool at_home(const Pose& pose)
{
    const float x = f::HomeX * f::LookWide, y = f::HomeY * (f::HomeY > 0.0f ? f::LookDown : f::LookUp);
    return std::hypot(pose.look.x - x, pose.look.y - y) <= 2.0f * f::TinyJump + 1e-4f;
}

// Every number is in its range, and those that belong together do.
void numbers()
{
    for (const Habits& habits : characters::All) {
        need(outside(habits).empty(), outside(habits));
        const char* const why = broken(habits);
        need(!why, why ? why : "");
    }
}

// Ten minutes of each kind of eye. Before its first blink it is only a pattern, and nobody can guess the moment. One
// that never blinks is there at once. Then it lives: every pose is one that the drawing can draw, it blinks, and it
// comes back to you again and again.
void living()
{
    int fewest = 1 << 30;
    float least = 1.0f, longest = 0.0f;
    for (const uint8_t kind : Kinds) {
        for (const uint32_t seed : Seeds) {
            Life life(seed);
            life.be(eye_of(kind));
            int blinks = 0, on = 0, awake = 0;
            bool was = false;
            float first = -1.0f, gone = 0.0f;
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
                const bool home = !life.awake() || on_you(pose) || at_home(pose);
                on += life.awake() && home;
                gone    = home ? 0.0f : gone + Refresh;
                longest = std::max(longest, gone);
            }
            if (characters::never_blinks(life.habits()))
                assert(first <= 2.0f * Refresh);
            else
                assert(first >= f::FirstFrom && first <= f::FirstTo + 2.0f * Refresh);
            fewest = std::min(fewest, blinks);
            least  = std::min(least, float(on) / awake);
        }
    }
    std::printf(
        "in ten minutes it blinks %d times or more, and looks at you, or where its look rests, for %.0f%% of the time "
        "or more. It is away from there for %.1f s at most\n",
        fewest, 100.0f * least, longest);
    // An eye that does not blink is a picture, unless its character says so. How much of its time it looks at you is a
    // trait: one that drifts is on its way for most of it. But it comes back.
    const bool never = f::BlinkOf == 0 && f::BlinkEvery == 0.0f;
    need(never || fewest >= 20,
         "it blinks 20 times in ten minutes or more. HoldFrom, HoldTo and LongTo say how long it waits.");
    need(longest <= 60.0f && least > 0.0f,
         "within a minute it looks at you again, or where HomeX and HomeY say: it is away for " +
             std::to_string(longest) +
             " s. GlanceOf and AwayOf say how often it looks away, SideLockTo and AwayHeldTo "
             "for how long.");
}

// What a character has a share of none for, it never does: also not when something else that the dice have picked
// cannot be now, as a stare so soon after the last one, or losing interest after a fight.
void never()
{
    if (f::StareOf > 0 && f::EmberOf > 0) return;
    for (const uint32_t seed : Seeds) {
        Life life(seed);
        life.be(eye_of(kinds::Mangekyo));
        // Shaken for a second, again and again. The glare after a fight glows, and that is no matter of these shares:
        // it is over long before the next one.
        constexpr float Every = 40.0f, Glares = 12.0f;
        for (int i = 0; i < int(2400.0f / Refresh); ++i) {
            const float since = std::fmod(i * Refresh, Every);
            life.update(Refresh, true, i * Refresh > Every && since < 1.0f ? 0.9f : 0.0f);
            const Pose pose = life.pose();
            const bool won  = since < Glares;
            if (life.casting()) continue;
            // A gesture may draw the pattern together, and it may glow: that is on its own list.
            if (life.gesturing()) continue;
            // A hard blow draws the pattern of some eyes in. That is their answer and no stare, and fades to nothing.
            const bool blows  = life.habits().blow_tight != 0.0f;
            const float moved = blows && won ? 0.0f : std::fabs(pose.tight);
            if (f::StareOf == 0) need(moved <= (blows ? 1e-6f : 0.0f), "with StareOf = 0 it never stares by itself");
            if (f::EmberOf == 0 && !won) need(pose.glow == 0.0f, "with EmberOf = 0 it never glows by itself");
        }
    }
    std::puts("what it has a share of none for, it never does");
}

// The same seed gives the same life again: the films and the tests rely on it.
void again()
{
    Life one(f::LifeSeed), other(f::LifeSeed);
    one.be(eye_of(kinds::Mangekyo)), other.be(eye_of(kinds::Mangekyo));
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
    for (const uint8_t kind : Kinds) {
        Life life(f::LifeSeed);
        life.be(eye_of(kind));
        for (int i = 0; i < int(12.0f / Refresh); ++i) life.update(Refresh, true);
        // One that uses its power by itself just then ends that first.
        for (int i = 0; life.casting() || !life.cast(); ++i) life.update(Refresh, true), assert(i < int(30.0f / Refresh));
        assert(life.awake());
        int began = -1, over = -1;
        for (int i = 0; i < int(60.0f / Refresh) && over < 0; ++i) {
            life.update(Refresh, true);
            assert(sound(life.pose()));
            if (began < 0 && life.casting()) began = i, assert(!life.cast());
            if (began >= 0 && !life.casting()) over = i;
        }
        // A character that holds nothing after a tap (CastHoldTo = 0) and has no effect in this build: nothing is seen.
        Dice dice(1);
        const bool nothing = f::CastHoldTo == 0.0f && life.effects().pick(eye_of(kind), On::Tap, Effects::None, dice).count == 0;
        if (nothing && began < 0) continue;
        need(began >= 0 && began * Refresh < 3.0f,
             "a tap is answered within three seconds, and also when a blink comes first: "
             "LidShut, LidHeld and LidOpen say how long that takes, and TapWaitTo and TapComes what comes before it.");
        need(over > began, "its power is over within a minute.");

        // A tap counts again a moment after the power has been used.
        for (int i = 0; i * Refresh < f::CastAgain + 0.5f; ++i) life.update(Refresh, true);
        assert(life.cast());
        for (int i = 0; i < int(1.5f / Refresh); ++i) life.update(Refresh, true);
        for (int i = 0; i * Refresh < f::QuickEnd + 2.0f * Refresh; ++i) life.update(Refresh, false);
        assert(life.quiet() && !life.awake());
    }
    std::puts("a tap makes every kind of eye answer, with its power if it has an effect, and a key ends it at once");
}

// Shaking, for a character that answers with something else than a fight and its glare (engine/kinds/events.h): every
// pose can be drawn, it fights if it says so and not else, and soon after the end it looks at you as before.
void answers()
{
    for (const float strength : {0.3f, 1.0f}) {
        Life life(f::LifeSeed);
        life.be(eye_of(kinds::Tomoe));
        while (!life.awake()) life.update(Refresh, true);
        for (int i = 0; i < int(5.0f / Refresh); ++i) {
            life.update(Refresh, true, strength);
            assert(sound(life.pose()));
            if (life.fighting())
                assert(characters::pack::Whole[On::ShakeLight] == Does::Fight ||
                       characters::pack::Whole[On::ShakeHard] == Does::Fight);
        }
        int on             = 0;
        const int pictures = int((f::AfterTo + 20.0f) / Refresh);
        for (int i = 0; i < pictures; ++i) {
            life.update(Refresh, true);
            assert(sound(life.pose()) && !life.fighting());
            on += (on_you(life.pose()) || at_home(life.pose())) && !shut(life.pose());
        }
        need(on > pictures / 3,
             "after the shaking it looks at you again: AfterFrom and AfterTo say how long that takes.");
    }
    std::puts("shaken, it answers as it says, and then it looks at you");
}

// Shaking: it fights, and its look jumps to more than one point. When the shaking ends it finds you, glares, and a
// blink ends that.
void shaken()
{
    Life life(f::LifeSeed);
    life.be(eye_of(kinds::Tomoe));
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
        blinked = glare > 0.9f && (shut(pose) || (f::BlinkEnds < 100 && pose.glare < 0.05f));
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
        for (const uint8_t kind : Kinds) {
            const auto screen = std::make_unique<EyeScreen>(int(&eye_of(kind) - designs().data()), seed);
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

// A file that says how its eye fights says that it fights: the row On::ShakeLight. Without it its eye is only
// disturbed, and all that it says of the fight counts for nothing.
void answer_is_said()
{
    namespace engine  = characters;
    namespace file    = characters::pack;
    const auto says   = [](On on) {
        return std::any_of(std::begin(file::Events), std::end(file::Events),
                             [=](const Event& row) { return row.on == on; });
    };
    const bool fights = &file::FightFrom != &engine::FightFrom || &file::LockFrom != &engine::LockFrom ||
                        &file::LockTo != &engine::LockTo || &file::FightNear != &engine::FightNear ||
                        &file::FightReach != &engine::FightReach || &file::FightLids != &engine::FightLids ||
                        says(On::AfterShakeLight) || says(On::ShakeHard);
    if (fights && !says(On::ShakeLight)) {
        std::puts(
            "This character says something of a fight or of what follows it, and not what it does when the watch is "
            "shaken. Write in the table Events of its file: {On::ShakeLight, Does::Fight}, or another answer of "
            "engine/kinds/events.h");
        std::exit(1);
    }
}

int main()
{
    answer_is_said();
    numbers();
    living();
    never();
    again();
    asked();
    if (characters::Answers)
        answers();
    else
        shaken();
    if (f::Alive) drawn();
    std::puts("ok");
}
