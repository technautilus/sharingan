/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What an eye does under a finger if its pattern does not turn: Turns, and On::Finger and On::AfterFinger of
// its character (engine/kinds/events.h). Built with the pack tests/packs/fingers. The wheel under the finger of an eye
// that turns has its test in turntable_test. And that no change turns such an eye.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <memory>
#include <string>

using namespace eyes;

namespace {

constexpr int Middle = ScreenSize / 2;

// One eye on the whole screen, picture by picture, and the finger on it.
struct Watched {
    std::unique_ptr<EyeScreen> screen;
    const EyeDesign& eye;
    const Style& style;
    const Habits& habits;
    Pose pose{};
    uint32_t now = 1000;
    float turned = 0.0f;  // How far its pattern has been turned altogether, in radians.
    int casts    = 0;     // How often it has begun to use its power,
    int blinks   = 0;     // and how often its lids were shut.
    float most   = 0.0f;  // The furthest step of the look from one picture to the next.

    explicit Watched(const char* name, uint32_t seed = feel::LifeSeed)
        : screen(std::make_unique<EyeScreen>(eye_named(name), seed)),
          eye(designs()[eye_named(name)]),
          style(styles::of(eye)),
          habits(characters::of(eye))
    {
        while (pose.white < 1.0f) step();
        calm();
    }
    const Life& life() const
    {
        return screen->life();
    }
    void step(bool down = false, int x = Middle, int y = Middle)
    {
        const Pose before  = pose;
        const bool casting = life().casting();
        screen->touch(down, x, y, now += 17);
        screen->update(Refresh);
        screen->finish();
        pose = life().pose();
        turned += std::fabs(screen->figure().turnedByHand() - _angle);
        _angle = screen->figure().turnedByHand();
        casts += life().casting() && !casting;
        blinks += pose.upper > 0.995f && before.upper <= 0.995f;
        most = std::max(most, std::hypot(pose.look.x - before.look.x, pose.look.y - before.look.y));
        assert(std::fabs(pose.look.x) <= style.look_wide + habits.tiny_jump);
        assert(pose.look.y <= style.look_down + habits.tiny_jump && pose.look.y >= -style.look_up - habits.tiny_jump);
    }
    void run(int pictures, bool down = false, int x = Middle, int y = Middle)
    {
        for (int i = 0; i < pictures; ++i) step(down, x, y);
    }
    // On you, with open lids, and in the middle of nothing.
    void calm()
    {
        for (int quiet = 0; quiet < 12;) {
            step();
            const bool rests = !life().casting() && pose.glow == 0.0f && pose.upper < style.upper_rest + 0.02f &&
                               std::hypot(pose.look.x, pose.look.y) < 0.02f;
            quiet = rests ? quiet + 1 : 0;
        }
        casts = blinks = 0;
        turned = most = 0.0f;
    }

private:
    float _angle = 0.0f;
};

// Whatever it does, the eye stays a whole eye, its pattern does not go with the finger, and one feels at once that the
// finger is there: also in the middle, where there is nothing to look at.
void at_once()
{
    for (const char* name : {"itachi", "sasuke_eternal", "sennin", "shisui", "nagato"}) {
        for (const auto& [x, y] : {std::pair{Middle, Middle}, {60, 200}, {400, 300}}) {
            Watched eye(name), alone(name);
            eye.step(true, x, y), alone.step();
            need(eye.pose.tight > alone.pose.tight,
                 std::string(name) + " shows in the first picture that a finger is there");
            for (int i = 0; i < 5; ++i) eye.step(true, x, y), alone.step();
            need(eye.pose.tight - alone.pose.tight > 0.9f * eye.habits.finger_tight, "and all of it a moment later");
            for (int i = 0; i < 80; ++i) {
                eye.step(true, x + (x > Middle ? -3 : 3) * i, y);
                need(eye.pose.white == 1.0f, std::string(name) + " stays a whole eye under a finger");
            }
            for (int i = 0; i < 120; ++i) {
                eye.step();
                need(eye.pose.white == 1.0f, "and when it has gone");
            }
            need(eye.turned == 0.0f, "its pattern does not turn with it");
        }
    }
}

// It looks at the finger, goes with it, and comes back.
void looks()
{
    for (const char* name : {"itachi", "sasuke_eternal", "sennin"}) {
        Watched eye(name);
        eye.run(40, true, 30, Middle);
        const float far = eye.habits.finger_far * eye.style.look_wide;
        need(std::fabs(eye.pose.look.x + far) < 0.02f && std::fabs(eye.pose.look.y) < 0.02f,
             "it looks to the left, where the finger is");
        for (int x = 30; x < 430; x += 5) {
            const float before = eye.pose.look.x;
            eye.step(true, x, Middle);
            need(eye.pose.look.x > before - 0.01f, "it goes with the finger, and never against it");
        }
        eye.run(30, true, Middle, 440);
        need(eye.pose.look.y > 0.5f * eye.style.look_down, "it looks down at a finger at the bottom");
        eye.run(60);
        need(std::hypot(eye.pose.look.x, eye.pose.look.y) < 0.05f, "and at you again when the finger has gone");
        need(eye.casts == 0, "a hand is no tap");
        need(eye.most < 0.35f, "the look goes there, and does not appear there");
    }
}

// The finger pushes the iris along, wherever it is put down. Then the iris springs back, and the eye blinks.
void pushed()
{
    Watched eye("shisui");
    eye.run(30, true, 380, 150);
    need(std::hypot(eye.pose.look.x, eye.pose.look.y) < 0.01f, "a finger that does not move pushes nothing");
    for (int i = 0; i < 10; ++i) eye.step(true, 380 - 4 * i, 150);
    const float little = eye.pose.look.x;
    need(little < -0.05f, "it goes to the left with a finger that comes down at the right");
    for (int i = 10; i < 80; ++i) eye.step(true, 380 - 4 * i, 150);
    need(eye.pose.look.x < 2.0f * little && eye.pose.look.x > -eye.style.look_wide,
         "further with more, and never too far");
    eye.blinks = 0;
    eye.run(5 + 15);  // The panel may have lost a finger for so long.
    need(std::fabs(eye.pose.look.x) < 0.1f, "it is back in a moment");
    eye.run(30);
    need(eye.blinks == 1, "and blinks once");
}

// A finger is nothing to it: it lives as if there was none. When it has gone, the eye uses its power.
void nothing()
{
    Watched eye("nagato"), alone("nagato");
    for (int i = 0; i < 150; ++i) {
        eye.step(true, 100 + 2 * i, 200), alone.step();
        need(eye.pose.look == alone.pose.look && eye.pose.upper == alone.pose.upper,
             "it does what it does without a finger");
    }
    need(eye.casts == 0, "nothing comes while the finger is there");
    eye.run(10);
    need(eye.casts == 1, "and the power when it has gone");
}

// A tap is a tap for all of them, and only one use of the power. A hand ends the power of an eye that minds it.
void taps()
{
    for (const char* name : {"itachi", "shisui", "nagato"}) {
        Watched eye(name), once(name);
        eye.run(5, true, 150, 150), once.run(5, true, 150, 150);
        eye.run(30), once.run(30);
        need(eye.casts == 1, std::string(name) + " uses its power when it is tapped");
        need(std::hypot(eye.pose.look.x, eye.pose.look.y) < 0.05f, "and is on you for it");
        for (int i = 0; i < 40; ++i) {
            eye.step(i < 4, 150, 150), once.step();
            need(eye.pose == once.pose, "a second tap changes nothing in it");
        }
    }
    // The blink for a finger that has gone is not for a tap: nothing shuts the lids while the power is seen.
    for (uint32_t seed = 1; seed <= 6; ++seed) {
        Watched blinks("shisui", seed);
        need(blinks.habits[On::AfterFinger] == Does::Blink, "this eye blinks when a finger has gone");
        blinks.run(5, true, 150, 150);
        while (blinks.casts == 0) blinks.step();
        blinks.blinks = 0;
        while (blinks.life().casting()) blinks.step();
        need(blinks.blinks == 0, "a tap brings no blink into the middle of the power");
    }
    Watched eye("itachi");
    eye.run(5, true);
    eye.run(30);
    eye.run(60, true, 60, Middle);
    need(eye.pose.look.x < -0.3f, "a hand ends the power, and the eye looks at it");
    eye.run(60, true, 60, Middle);
    need(!eye.life().casting(), "what was left of an effect has faded");
}

// A turn is not for them, and it is for the others. What only trembles is for all.
void turns()
{
    const auto screen      = std::make_unique<EyeScreen>(0);
    const Effects& effects = screen->life().effects();
    const int turn         = effects.named("turn");
    for (int i = 0; i < int(designs().size()); ++i) {
        const EyeDesign& eye = designs()[i];
        need(effects.fits(turn, eye) == (effects[turn].fits(eye) && characters::of(eye).turns),
             std::string("the turn is for who turns: ") + design_file(i));
    }
    need(!effects.fits(turn, designs()[eye_named("itachi")]) && effects[turn].fits(designs()[eye_named("itachi")]),
         "its drawing could be turned, and its character says no");
    int others = 0;
    for (int i = 0; i < Effects::Count; ++i) others += effects.shows(i, designs()[eye_named("itachi")]);
    need(others >= 2, "all else of its power it has");
    // The key: from an eye that has been turned to one that does not turn, and on, with the finger still there.
    Watched eye("itachi");
    eye.run(20, true, 100, Middle);
    eye.screen->step(1);
    for (int i = 0; i < 200; ++i)
        eye.screen->touch(true, 100 + i, Middle, eye.now += 17), eye.screen->update(Refresh), eye.screen->finish();
    eye.screen->step(-1);
    eye.run(200);
    need(eye.life().awake() || eye.life().quiet(), "it lives on");
}

// A key from an eye that turns to one that does not, and on. Whatever still spins stands still at once, and no change
// turns: also not one that begins in the middle of another one.
void keys()
{
    const auto still = [](Watched& eye, int pictures, const char* what) {
        for (int i = 0; i < pictures; ++i) {
            eye.step();
            const EyeFigure& figure = eye.screen->figure();
            need(figure.turned() == 0.0f && figure.speed() == 0.0f && figure.moved() == 0.0f, what);
        }
    };
    // A finger sets the wheel running.
    Watched flung("three_tomoe");
    for (int i = 0; i < 12; ++i) flung.step(true, 120 + 20 * i, 80);
    flung.run(6);
    need(std::fabs(flung.screen->figure().speed()) > 1.0f, "the eye that turns still spins when the finger has gone");
    flung.screen->step(1);
    still(flung, 150, "from a wheel that runs to an eye that does not turn");
    need(flung.screen->figure().resting(), "and that change ends");
    // The same eye again, which turns. In the middle of that the next key.
    Watched quick("three_tomoe");
    quick.screen->step(int(designs().size()));
    quick.run(12);
    need(std::fabs(quick.screen->figure().speed()) > 1.0f, "an eye that turns has a change that turns");
    quick.screen->step(1);
    still(quick, 8, "from the middle of a change that turns to an eye that does not");
    for (const int direction : {1, 1, 1, -1, 1, 1}) {
        quick.screen->step(direction);
        still(quick, 8, "from one eye that does not turn to the next, with a key in the middle of each change");
    }
    still(quick, 150, "until the last of them is there");
    need(quick.screen->figure().resting() && quick.screen->current() == eye_named("nagato"), "which is the right one");
    // Back to the one that turns: it is the other of the two that does not.
    quick.screen->step(1);
    still(quick, 100, "nothing turns on the way back to an eye that does");
}

}  // namespace

int main()
{
    static_assert(!characters::AllTurn);
    at_once();
    looks();
    pushed();
    nothing();
    taps();
    turns();
    keys();
    std::puts("ok");
}
