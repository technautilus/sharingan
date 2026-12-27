/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// An eye whose style says Even30 has 30 pictures in a second in all that it does, and its neighbours in the pack have
// the pace that the pack gives them. Between two of them the pace changes once: to such an eye at the beginning of the
// change, and from one at its end. For the pack tests/packs/even_30 with each word that EYES_AT_30 may be, and for the
// packs of the app that have such an eye.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <cstdio>
#include <memory>
#include <string>

using namespace eyes;

namespace {

constexpr At30 Word = At30::EYES_AT_30;

bool even(int eye)
{
    return styles::of(designs()[eye]).even_30;
}
std::string name(int eye)
{
    return design_file(eye);
}

// An eye that is played as the watch plays it: each picture goes on by the refreshes that it has.
struct Played {
    std::unique_ptr<EyeScreen> screen;
    uint32_t now = 1000;
    float shaken = 0.0f;
    bool finger  = false;
    float across = 233.0f;

    explicit Played(int eye, uint32_t seed = feel::LifeSeed) : screen(std::make_unique<EyeScreen>(eye, seed))
    {
    }

    // One picture. Returns whether it is one of 30.
    bool picture()
    {
        const bool at_30 = screen->at30();
        now += at_30 ? 34 : 17;
        screen->shake(shaken);
        screen->touch(finger, int(across), 300, now);
        screen->update(at_30 ? 2 / 59.45f : 1 / 59.45f);
        return at_30;
    }
    // Until the eye is whole, and rests without any light.
    void rest()
    {
        for (int quiet = 0, all = 0; quiet < 30; ++all) {
            picture();
            quiet = screen->life().awake() && !screen->life().heavy() && !screen->figure().changing() ? quiet + 1 : 0;
            need(all < 6000, "the eye comes to rest");
        }
    }
};

// All that an eye does, from its first picture on: it opens, looks around, glows by itself, uses its power, is turned
// by a finger, fights, and closes.
void one_eye(int eye)
{
    Played played(eye);
    int pictures = 0, slow = 0, calm = 0, calm_slow = 0;
    const auto play = [&](int count) {
        for (int i = 0; i < count; ++i) {
            const bool heavy = played.screen->life().heavy(), at_30 = played.picture();
            ++pictures, slow += at_30;
            if (!heavy) ++calm, calm_slow += at_30;
        }
    };
    play(400);
    for (int tap = 0; tap < 4; ++tap) {
        played.finger = true, play(2), played.finger = false, play(300);
    }
    played.finger = true;
    for (int i = 0; i < 60; ++i) played.across = 233.0f + float(i), play(1);
    played.finger = false, play(100);
    played.shaken = 0.9f, play(120), played.shaken = 0.0f, play(6000);
    played.screen->leave(), play(5);
    std::printf("%s: %d of %d pictures at 30, and %d of its %d calm ones\n", name(eye).c_str(), slow, pictures,
                calm_slow, calm);
    need(calm > 500, name(eye) + " is mostly calm");
    if (even(eye) || Word == At30::Always) return need(slow == pictures, name(eye) + " never leaves its pace of 30");
    need(calm_slow == 0, name(eye) + " has 59 when it is calm, beside an eye with an even 30");
    need((slow > 0) == (Word == At30::Heavy),
         name(eye) + " has 30 in its heavy scenes if the pack says so, and only then");
}

// From one eye to others, by keys with so many pictures between them. The pace goes down with the first key that leads
// to an eye at 30, and up when the last change is over: so it changes once between two eyes, and nowhere else.
void change(int from, const std::vector<int>& keys, int between)
{
    Played played(from);
    played.rest();
    std::string what = name(from);
    bool was = played.picture(), slow = even(from);
    int turns       = 0;
    const auto look = [&](bool at_30) { turns += at_30 != was, was = at_30; };
    for (std::size_t key = 0; key < keys.size(); ++key) {
        played.screen->step(keys[key]);
        const int to = played.screen->current();
        what += " to " + name(to);
        slow = slow || even(to);
        for (int i = 0; key + 1 < keys.size() ? i < between : played.screen->figure().changing() || i == 0; ++i) {
            // The key comes before the picture, so this one is planned with it.
            look(played.picture());
            need(i < 1000, "a change comes to rest: " + what);
            if (played.screen->figure().changing() && Word != At30::Always)
                need(was == slow, "a change with an eye at 30 has its pace from the beginning to the end: " + what);
        }
    }
    const int last = played.screen->current();
    for (int i = 0; i < 20; ++i) look(played.picture());
    const int needed = Word == At30::Always || !slow ? 0 : int(!even(from)) + int(!even(last));
    need(turns == needed, "the pace changes at the beginning or at the end, and only there: " + what);
    need(was == (even(last) || Word == At30::Always), "and is that of the new eye then: " + what);
}

}  // namespace

int main()
{
    const int count = int(designs().size());
    int evened      = 0;
    for (int eye = 0; eye < count; ++eye) evened += even(eye), one_eye(eye);
    need(styles::Evened && evened > 0 && evened < count, "one eye has an even 30, and one has not");
    for (int eye = 0; eye < count; ++eye) {
        for (const int way : {1, -1}) {
            change(eye, {way}, 0);
            // The next key comes in the middle of the change, soon or late.
            for (const int between : {1, 6, 20}) change(eye, {way, way}, between), change(eye, {way, -way}, between);
            change(eye, {way, way, way}, 5);
        }
    }
    std::puts("ok");
}
