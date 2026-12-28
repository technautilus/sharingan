/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// How many pictures a second an eye has in all that it does: a calm eye, a finger, a power, a fight, a light of its own
// and a change. The eye lives on the model of the watch, and the test says what its pictures cost. Nobody sets a pace:
// each of these is one scene, in which it changes once at most. How even it is, tests/eye_rhythm_test.cpp says.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include "eye_watch.h"
#include <cassert>
#include <cstdio>
#include <memory>

using namespace eyes;

namespace {

constexpr Work Light{}, Heavy{.before = 5500, .strip = 500};  // 7.6 and 20.5 ms.

struct Played {
    std::unique_ptr<EyeScreen> screen;
    Watch watch;
    Work calm, scene;  // What a picture costs in each of the two.
    float shaken = 0.0f;
    bool finger  = false;
    float across = 233.0f;
    int pictures = 0, slow = 0, scenes = 0;
    int begun = 0, ended = 0;  // So often the pace went down to 30 and came back.
    bool was = false;          // The last picture belonged to a scene.

    Played(Work calm, Work scene)
        : screen(std::make_unique<EyeScreen>(eye_named("佐助 · 永恒"))), calm(calm), scene(scene)
    {
    }

    // One picture, as the app draws it. Returns whether it belongs to a scene.
    bool picture()
    {
        const int before = watch.rhythm.refreshes(), steps = watch.steps;
        const bool is = screen->scene();
        Work work     = is ? scene : calm;
        work.scene    = is;
        watch.picture(work);
        screen->shake(shaken);
        screen->touch(finger, across, 300.0f, watch.clock() / 1000);
        screen->update(float(watch.steps - steps) * Refresh);
        // Whatever shines or fights is a part of a scene, up to its last light.
        const Life& life = screen->life();
        if (life.casting() || life.fighting() || life.pose().glow > 0.0f || life.pose().glare > 0.05f)
            assert(screen->scene());
        const int now = watch.rhythm.refreshes();
        begun += now > before, ended += now < before;
        ++pictures, slow += now == 2, scenes += is && !was;
        was = is;
        assert(watch.torn == 0);
        return is;
    }
    void forget()
    {
        pictures = slow = scenes = begun = ended = 0;
        watch.reset();
    }
    // Until the eye is whole, and rests.
    void rest()
    {
        for (int quiet = 0; quiet < 30;) quiet = picture() || !screen->life().awake() ? 0 : quiet + 1;
        forget();
    }
    void play(int count)
    {
        for (int i = 0; i < count; ++i) picture();
    }
};

// What an eye can do, each from rest. It is over when nothing has gone on for a second.
struct Doing {
    const char* name;
    void (*begin)(Played&);
};
template <int8_t which>
void power(Played& eye)
{
    assert(eye.screen->cast(which));
}
constexpr Doing Doings[] = {
    {"power 0", power<0>},
    {"power 1", power<1>},
    {"power 2", power<2>},
    {"power 3", power<3>},
    {"power 4", power<4>},
    {"a fight and its glare",
     [](Played& eye) {
         eye.shaken = 0.9f, eye.play(90);
         assert(eye.screen->life().fighting());
         eye.shaken = 0.0f;
     }},
    {"a finger that turns it",
     [](Played& eye) {
         eye.finger = true;
         for (int i = 0; i < 60; ++i) eye.across = 233.0f + float(i), eye.picture();
         eye.finger = false;
     }},
    {"a change", [](Played& eye) { eye.screen->step(1); }},
    {"two keys", [](Played& eye) { eye.screen->step(1), eye.play(8), eye.screen->step(1); }},
};

// Each of them is one scene without a gap, whenever it begins. If it is too much work it goes down to 30 once, stays
// there, and comes back once, when it is over. And if not, it has 59 all the time.
void one_scene_one_pace()
{
    for (const Doing& doing : Doings) {
        for (const bool heavy : {false, true}) {
            int pictures = 0, slow = 0, late = 0;
            for (int time = 0; time < 5; ++time) {
                Played eye(Light, heavy ? Heavy : Light);
                eye.rest();
                for (int i = 0; i < 23 * time || eye.was; ++i) eye.picture();
                eye.forget();
                doing.begin(eye);
                for (int quiet = 0; quiet < 60;) quiet = eye.picture() ? 0 : quiet + 1;
                assert(eye.scenes == 1 && eye.begun == heavy && eye.ended == heavy && eye.watch.late <= heavy);
                assert(heavy ? eye.slow > 15 : eye.slow == 0);
                pictures += eye.pictures, slow += eye.slow, late += eye.watch.late;
            }
            std::printf("%s, %s: %d pictures, %d at 30, %d late\n", doing.name, heavy ? "heavy" : "light", pictures,
                        slow, late);
        }
    }
}

// Alone for a quarter of an hour: the lights that it lights by itself go down to 30, and nothing else does.
void alone()
{
    Played eye(Light, Heavy);
    eye.rest();
    eye.play(40000);
    std::printf("alone: %d scenes, %d of %d pictures at 30\n", eye.scenes, eye.slow, eye.pictures);
    assert(eye.scenes > 2 && eye.begun == eye.ended && eye.begun <= eye.scenes && eye.slow < eye.pictures / 2);
    assert(eye.slow > 0);
}

// An eye that is too much work when it is calm has 30 in all that it does. A scene that is over lets it try 59 once.
void a_calm_eye_settles()
{
    Played eye(Heavy, Heavy);
    eye.rest();
    eye.play(20000);
    std::printf("a heavy eye alone: %d scenes, %d of %d pictures at 30\n", eye.scenes, eye.slow, eye.pictures);
    assert(eye.ended <= eye.scenes && eye.begun <= eye.scenes + 1 && eye.slow > eye.pictures - 8 * (eye.scenes + 1));
}

// At either pace a key and a finger are answered in the next picture.
void a_press_is_answered()
{
    for (const Work& calm : {Light, Heavy}) {
        Played eye(calm, calm);
        eye.rest();
        eye.play(20);
        assert(eye.watch.rhythm.refreshes() == (calm.strip == Heavy.strip ? 2 : 1));
        eye.screen->step(1), eye.picture();
        assert(eye.screen->figure().changing());
        eye.rest();
        eye.finger         = true, eye.picture();
        const float turned = eye.screen->figure().turnedByHand();
        eye.across += 60.0f, eye.picture();
        eye.across += 60.0f, eye.picture();
        assert(eye.screen->figure().turnedByHand() != turned);
    }
}

}  // namespace

int main()
{
    one_scene_one_pace();
    alone();
    a_calm_eye_settles();
    a_press_is_answered();
    std::puts("ok");
}
