/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Which scenes have 30 pictures in a second. The test is built three times, once for each word that EYES_AT_30 may be.
// How even such a scene is, tests/eye_rhythm_test.cpp says.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <cassert>
#include <cstdio>
#include <memory>

using namespace eyes;

namespace {

constexpr At30 Word = At30::EYES_AT_30;

// An eye that is played as the watch plays it: each picture goes on by the refreshes that it has.
struct Played {
    std::unique_ptr<EyeScreen> screen;
    uint32_t now = 1000;
    float shaken = 0.0f;
    bool finger  = false;
    float across = 233.0f;
    int pictures = 0, slow = 0;
    int begun = 0, ended = 0;  // So often the pace went down to 30 and came back.
    bool was = false;          // The last picture was one of 30.

    explicit Played(int eye) : screen(std::make_unique<EyeScreen>(eye))
    {
    }

    // One picture. Returns whether something in it is heavy.
    bool picture()
    {
        const bool at_30 = screen->at30();
        begun += at_30 && !was, ended += !at_30 && was;
        was = at_30;
        now += at_30 ? 34 : 17;
        screen->shake(shaken);
        screen->touch(finger, across, 300.0f, now);
        screen->update(at_30 ? 2 / 59.45f : 1 / 59.45f);
        ++pictures, slow += at_30;
        const Life& life = screen->life();
        return life.casting() || life.fighting() || life.pose().glow > 0.0f || life.pose().glare > 0.05f;
    }
    void forget()
    {
        pictures = slow = begun = ended = 0;
    }
    // Until the eye is whole, and rests without any light.
    void rest()
    {
        for (int quiet = 0; quiet < 30;) quiet = picture() || !screen->life().awake() ? 0 : quiet + 1;
        forget();
    }
};

// A heavy scene has one pace, from the picture after its first to its last. It is over when nothing is heavy for a
// second, and `least` heavy pictures were seen.
void one_scene(Played& eye, int least, const char* what)
{
    int heavy = 0, light = 0;
    bool last = false;
    while (light < 60) {
        const bool is = eye.picture();
        // The first heavy picture was planned before anybody knew of it. Each one after it has the pace of the scene.
        if (last && is && Word == At30::Heavy) assert(eye.was);
        last = is;
        heavy += is;
        light = is ? 0 : light + 1;
        assert(eye.pictures < 6000);
    }
    std::printf("%s: %d pictures, %d of them heavy, %d at 30\n", what, eye.pictures, heavy, eye.slow);
    assert(heavy >= least);
    if (Word == At30::Never) assert(eye.slow == 0);
    if (Word == At30::Always) assert(eye.slow == eye.pictures);
    if (Word == At30::Heavy) assert(eye.begun == 1 && eye.ended == 1 && eye.slow >= heavy - 1);
}

void power()
{
    for (const char* effect : {"turn", "afterimage", "glow", "negative", "blood"}) {
        Played eye(eye_named("佐助 · 永恒"));
        eye.rest();
        const int8_t number = eye.screen->life().effects().named(effect);
        assert(number != Effects::None && eye.screen->cast(number));
        one_scene(eye, 15, effect);
    }
}

// The way from the last jump to the glare is a part of the fight: the pace does not go up between them.
void fight()
{
    for (int time = 0; time < 5; ++time) {
        Played eye(eye_named("佐助 · 永恒"));
        eye.rest();
        for (int i = 0; i < 23 * time; ++i) eye.picture();
        eye.shaken = 0.9f;
        for (int i = 0; i < 90; ++i) eye.picture();
        assert(eye.screen->life().fighting());
        eye.shaken = 0.0f;
        one_scene(eye, 60, "a fight and its glare");
    }
}

// The light that the life lights by itself, whenever that is. The pace goes down once for each.
void own_light()
{
    Played eye(eye_named("佐助 · 永恒"));
    eye.rest();
    int lights = 0;
    bool last  = false;
    for (int i = 0; i < 40000; ++i) {
        const bool is = eye.picture();
        lights += is && !last;
        if (last && is && Word == At30::Heavy) assert(eye.was);
        last = is;
    }
    std::printf("alone: %d heavy scenes, %d of %d pictures at 30\n", lights, eye.slow, eye.pictures);
    assert(lights > 2);
    if (Word == At30::Heavy) assert(eye.begun >= lights - 1 && eye.begun <= lights + 1 && eye.slow < eye.pictures / 2);
}

// A finger that turns a calm eye keeps the full pace.
void finger()
{
    Played eye(eye_named("佐助 · 永恒"));
    eye.rest();
    eye.finger = true;
    for (int i = 0; i < 60; ++i) eye.across = 233.0f + float(i), eye.picture();
    assert(eye.slow == (Word == At30::Always ? eye.pictures : 0));
}

}  // namespace

int main()
{
    power();
    fight();
    own_light();
    finger();
    std::puts("ok");
}
