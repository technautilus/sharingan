/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What an eye does with a tap, as its character says it, and where its look rests (engine/model/life.h). Built with the
// pack tests/packs/taps.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <cmath>
#include <string>

using namespace eyes;

namespace {

constexpr int Middle = ScreenSize / 2;

float length(Look look)
{
    return std::hypot(look.x, look.y);
}
float between(Look one, Look other)
{
    return std::hypot(one.x - other.x, one.y - other.y);
}

// One eye on the whole screen, picture by picture.
struct Watched {
    std::unique_ptr<EyeScreen> screen;
    const Style& style;
    const Habits& habits;
    Pose pose{};
    uint32_t now = 1000;

    explicit Watched(const char* name, uint32_t seed)
        : screen(std::make_unique<EyeScreen>(eye_named(name), seed)),
          style(styles::of(designs()[eye_named(name)])),
          habits(characters::of(designs()[eye_named(name)]))
    {
        while (pose.white < 1.0f) step();
    }
    const Life& life() const
    {
        return screen->life();
    }
    Look home() const
    {
        return {habits.home_x * style.look_wide,
                habits.home_y * (habits.home_y > 0.0f ? style.look_down : style.look_up)};
    }
    void step(bool down = false, int x = Middle, int y = Middle)
    {
        screen->touch(down, x, y, now += 17);
        screen->update(Refresh);
        screen->finish();
        pose = life().pose();
    }
    void paint(Picture& picture, bool down)
    {
        screen->touch(down, Middle, Middle, now += 17);
        draw(*screen, picture);
        pose = life().pose();
    }
    // On until it rests where its look is at home, with open lids, and in the middle of nothing.
    void calm()
    {
        for (int quiet = 0; quiet < 12;) {
            step();
            const bool rests = !life().casting() && pose.glow == 0.0f && pose.near < 0.001f &&
                               pose.upper < style.upper_rest + 0.02f && between(pose.look, home()) < 0.04f;
            quiet = rests ? quiet + 1 : 0;
        }
    }
    void tap(int x = Middle, int y = Middle)
    {
        for (int i = 0; i < 5; ++i) step(true, x, y);
        while (!life().casting()) step();
    }
};

// However long an eye lets you wait: the picture is another one as soon as the finger is down.
void felt_at_once()
{
    for (const char* name : {"itachi", "nagato", "shisui", "sasuke_eternal"}) {
        for (uint32_t seed = 1; seed <= 4; ++seed) {
            Watched eye(name, seed), alone(name, seed);
            eye.calm(), alone.calm();
            Picture touched, untouched;
            int first = 0;
            for (int i = 1; i <= 3 && first == 0; ++i) {
                eye.paint(touched, true), alone.paint(untouched, false);
                int other = 0;
                for (std::size_t at = 0; at < touched.size(); ++at)
                    other += std::abs(brightness(touched[at]) - brightness(untouched[at])) > 8;
                if (other > 100) first = i;
            }
            need(first > 0, std::string(name) + " shows within three pictures that it has felt the finger");
        }
    }
}

// It lets you wait, then its look comes, and then the power is seen.
void lets_you_wait()
{
    for (const char* name : {"itachi", "nagato"}) {
        for (uint32_t seed = 1; seed <= 4; ++seed) {
            Watched eye(name, seed);
            const std::string who = std::string(name) + ", seed " + std::to_string(seed) + ": ";
            eye.calm();
            eye.tap();
            const Look from = eye.life().pose().look;
            float waited    = 0.0f;
            while (eye.pose.near < 0.002f && between(eye.pose.look, from) < 0.04f && eye.pose.glow == 0.0f)
                eye.step(), waited += Refresh;
            need(waited > 0.55f, who + "nothing comes before TapWaitFrom is over, " + std::to_string(waited) + " s");
            need(waited < 0.85f, who + "and it comes soon after TapWaitTo, " + std::to_string(waited) + " s");
            if (length(from) < 0.1f) continue;
            // The way to you, softly.
            float took = 0.0f, last = length(eye.pose.look);
            while (length(eye.pose.look) > 0.01f) {
                eye.step(), took += Refresh;
                const float left = length(eye.pose.look);
                need(left < last + 0.001f && last - left < 0.08f, who + "its look comes to you, and does not jump");
                last = left;
                need(took < 1.0f, who + "it comes in TapComes");
            }
            need(took > 0.3f, who + "it takes TapComes for the way, " + std::to_string(took) + " s");
        }
    }
    // Who says nothing of it is there at once.
    Watched eye("three_tomoe", 1);
    eye.calm(), eye.tap();
    need(eye.habits.tap_wait_to == 0.0f && eye.habits.tap_comes == 0.0f, "the character of the pack does not wait");
}

// What a use of the power begins with, and what it ends in.
void before_and_after()
{
    for (const char* name : {"shisui", "sasuke_eternal"}) {
        const bool blinks = std::string(name) == "shisui";
        for (uint32_t seed = 1; seed <= 6; ++seed) {
            Watched eye(name, seed);
            const std::string who = std::string(name) + ", seed " + std::to_string(seed) + ": ";
            eye.calm(), eye.tap();
            bool shut = false, aside = false;
            while (eye.pose.glow < 0.1f) {
                eye.step();
                shut |= eye.pose.upper > 0.99f, aside |= std::fabs(eye.pose.look.x) > 0.2f;
            }
            need(shut == blinks, who + "a blink comes first as BlinkBefore says it");
            need(aside == !blinks, who + "a look aside comes first as AsideBefore says it");
            // The shortest rest of these two takes six seconds, so a blink before that is the end of the power.
            while (eye.life().casting()) eye.step();
            shut = false;
            for (float time = 0.0f; time < 5.0f; time += Refresh) eye.step(), shut |= eye.pose.upper > 0.99f;
            need(shut != blinks, who + "a blink ends it as BlinkAfterPower says it");
            need(std::fabs(eye.pose.upper - eye.style.upper_rest) < 0.02f,
                 who + "its lids are back where they rest, with a blink or without: " + std::to_string(eye.pose.upper));
        }
    }
}

// It looks past you, comes to you now and then and holds you, and is never anywhere else for long.
void looks_past_you()
{
    int home = 0, on_you = 0, other = 0, visits = 0;
    float longest = 0.0f, held = 0.0f;
    for (uint32_t seed = 1; seed <= 4; ++seed) {
        Watched eye("itachi", seed);
        eye.calm();
        need(length(eye.home()) > 0.3f && eye.home().y < 0.0f, "its home is not where you are, but above");
        for (int i = 0; i < int(240.0f / Refresh); ++i) {
            if (i == int(60.0f / Refresh)) eye.tap();
            eye.screen->shake(i > int(120.0f / Refresh) && i < int(122.0f / Refresh) ? 0.8f : 0.0f);
            eye.step();
            const bool you = length(eye.pose.look) < 0.08f;
            visits += you && held == 0.0f;
            held    = you ? held + Refresh : 0.0f;
            longest = std::max(longest, held);
            home += between(eye.pose.look, eye.home()) < 0.08f, on_you += you, ++other;
        }
    }
    other -= home + on_you;
    need(home > 2 * on_you, "its look is mostly at home");
    need(on_you > home / 40 && visits >= 12, "and comes to you now and then, " + std::to_string(visits) + " times");
    need(longest > 2.0f, "it holds you when it comes");
    need(other < home / 10, "it goes nowhere else: " + std::to_string(home) + " pictures at home, " +
                                std::to_string(on_you) + " on you, " + std::to_string(other) + " elsewhere");
}

// It looks to the place of the tap, stays there for a moment or for as long as it lets you wait, and only then its look
// comes to you, and the power with it.
void looks_to_the_place()
{
    struct Place {
        int x, y;
        float right, below;  // Of all the way that a tap can take the look.
    };
    constexpr Place Places[] = {{Middle + 200, Middle, 1.0f, 0.0f},
                                {Middle, Middle - 200, 0.0f, -1.0f},
                                {Middle - 70, Middle + 70, -0.5f, 0.5f},
                                {Middle - 150, Middle - 35, -1.0f, -0.25f}};
    for (const char* name : {"two_tomoe", "izuna"}) {
        for (const Place& place : Places) {
            for (uint32_t seed = 1; seed <= 4; ++seed) {
                Watched eye(name, seed);
                const std::string who = std::string(name) + ", seed " + std::to_string(seed) + ", " +
                                        std::to_string(place.x) + " " + std::to_string(place.y) + ": ";
                const float far  = eye.habits.tap_look,
                            down = place.below < 0.0f ? eye.style.look_up : eye.style.look_down;
                const Look there{far * place.right * eye.style.look_wide, far * place.below * down};
                const float wait = eye.habits.tap_wait_to;
                eye.calm(), eye.tap(place.x, place.y);
                float went = 0.0f, held = 0.0f, came = 0.0f;
                bool shut = false;
                while (between(eye.pose.look, there) > 0.02f && went < 1.0f) eye.step(), went += Refresh;
                need(went < 0.2f, who + "its look is at the place of the tap at once, " + std::to_string(went) + " s");
                while (between(eye.pose.look, there) < 0.02f && held < 2.0f)
                    eye.step(), held += Refresh, shut |= eye.pose.upper > 0.99f;
                need(held > (wait > 0.0f ? wait - 0.03f : 0.1f) && held < (wait > 0.0f ? wait : 0.25f) + 0.08f,
                     who + "it stays there for a moment, or as long as you wait: " + std::to_string(held) + " s");
                need(eye.pose.glow == 0.0f, who + "nothing of the power is seen before that");
                while (length(eye.pose.look) > 0.01f && came < 1.0f) eye.step(), came += Refresh;
                need(came < 0.2f, who + "and then it is on you");
                while (eye.pose.glow < 0.1f) {
                    eye.step(), shut |= eye.pose.upper > 0.99f;
                    need(length(eye.pose.look) < 0.01f, who + "it looks at you for its power");
                }
                need(!shut, who + "no blink comes between");
            }
        }
        // A tap in the middle is on you, and one that has no place says nothing: the power begins as it does by itself.
        for (uint32_t seed = 1; seed <= 4; ++seed) {
            Watched eye(name, seed), asked(name, seed);
            eye.calm(), asked.calm();
            eye.tap(Middle + 20, Middle - 20);
            asked.screen->cast(Effects::None);
            for (Watched* one : {&eye, &asked}) {
                bool shut = false, aside = false;
                while (one->pose.glow < 0.1f) {
                    one->step();
                    shut |= one->pose.upper > 0.99f, aside |= std::fabs(one->pose.look.x) > 0.2f;
                }
                need(shut == (one->habits.blink_before == 4) && aside == (one->habits.aside_before == 4),
                     std::string(name) + " begins as its character says when there is no place to look at");
            }
        }
    }
}

}  // namespace

int main()
{
    felt_at_once();
    lets_you_wait();
    before_and_after();
    looks_past_you();
    looks_to_the_place();
    std::puts("ok");
}
