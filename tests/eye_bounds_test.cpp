/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What is drawn is held within what the drawing can follow (held() in engine/model/pose.h), whatever the stare and the effects
// come to together. Two screens live the same life, and an effect of the tests (eye_beyond.h) takes one number of the
// pose of the first far beyond a bound, and that of the second just to it: they show the same pictures. Built once
// more for a pack whose eyes have sizes, which has one number more to hold.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../main/apps/app_eyes/engine/play/track.h"
#include "eye_pictures.h"
#include <cmath>
#include <limits>

using namespace eyes;

namespace {

constexpr float Nothing = std::numeric_limits<float>::quiet_NaN(), Endless = std::numeric_limits<float>::infinity();

struct Case {
    const char* name;
    float Pose::*channel;
    play::Channel described;
    float least, greatest;
};
// The numbers are written out here: a pack is made with them in mind.
constexpr Case Cases[] = {
    {"near", &Pose::near, play::Channel::Near, -0.5f, 0.5f},
    {"tight", &Pose::tight, play::Channel::Tight, -0.2f, 0.2f},
    {"glow", &Pose::glow, play::Channel::Glow, 0.0f, 1.0f},
    {"split", &Pose::split, play::Channel::Split, 0.0f, 1.0f},
};

void numbers_are_held()
{
    for (const Case& one : Cases) {
        const auto drawn = [&](float value) {
            Pose pose{.look = {0.3f, -0.2f}, .upper = 0.4f, .turn = 9.0f};
            pose.*one.channel = value;
            Pose all          = held(pose);
            const float to    = all.*one.channel;
            all.*one.channel  = value;
            need(!(value == value) || all == pose, std::string("nothing but ") + one.name + " is changed by holding it");
            return to;
        };
        const std::string name = one.name;
        for (const float value : {one.least, 0.5f * (one.least + one.greatest), 0.9f * one.greatest, one.greatest})
            need(drawn(value) == value, name + " is drawn as it is within its bounds");
        for (const float by : {0.001f, 0.5f, 3.0f, Endless}) {
            need(drawn(one.least - by) == one.least, name + " is held at its least");
            need(drawn(one.greatest + by) == one.greatest, name + " is held at its greatest");
        }
        need(drawn(Nothing) == one.least, name + " is a number whatever it was");
        const play::Reach described = play::limits(one.described);
        need(described.least >= one.least && described.greatest <= one.greatest, name + " of a description is drawn as it says");
    }
}

// The faces of the lids: a face ends at its whole.
void faces_are_held()
{
    const auto drawn = [](float smile, float slant) {
        const Pose all = held(Pose{.smile = smile, .slant = slant});
        return std::pair{all.smile, all.slant};
    };
    need(drawn(0.4f, -0.7f) == std::pair{0.4f, -0.7f}, "a face is drawn as it is within its bounds");
    need(drawn(1.5f, 1.5f) == std::pair{1.0f, 1.0f}, "a face ends at its whole");
    need(drawn(-0.5f, -1.5f) == std::pair{0.0f, -1.0f},
         "there is no smile below none, and no more worry than the whole");
}

// The drawing divides by the size of the ball. Two effects that each take it to its least together would make that
// nothing: what comes out of held() never does.
void the_ball_has_a_size()
{
    for (const float near : {-0.5f, -0.999f, -1.0f, -1.001f, -2.0f, -1e30f, -Endless, Nothing}) {
        const Pose pose = held({.look = {0.6f, 0.2f}, .near = near, .tight = near});
        Eyeball ball;
        ball.set({pose.look.x, pose.look.y, pose.near, pose.tight, pose.press});
        const Eyeball::Place place = ball.project(0.5f, 0.5f);
        need(std::isfinite(ball.seen(0.3f, 0.3f)) && std::isfinite(ball.wide()) && std::isfinite(place.x) && std::isfinite(place.y),
             "every point of the ball is somewhere, however far away two effects would have it");
        need(ball.wide() >= 0.4f, "the ball is never smaller than its bound says");
    }
}

// The pictures of a use of the power are the same, beyond the bound and at it. Gives how many there were.
int same_pictures(int eye, const Case& one, float beyond, float bound)
{
    struct Side {
        float to;
        EyeScreen screen;
        Picture picture{};

        Side(float to, int eye) : to(to), screen(eye) {}
    };
    const auto far = std::make_unique<Side>(beyond, eye), at = std::make_unique<Side>(bound, eye);
    Beyond::Channel = one.channel;
    uint32_t now    = 0;
    int shown       = 0;
    int tapped      = 0;
    for (int i = 0; i < 1200 && shown < 12; ++i) {
        now += 17;
        // A tap: a finger for three pictures, once the eye is awake.
        if (tapped == 0 && far->screen.life().awake()) tapped = i;
        const bool finger = tapped != 0 && i < tapped + 3;
        for (Side* side : {far.get(), at.get()}) {
            Beyond::To = side->to;
            side->screen.touch(finger, 233, 233, now);
            side->screen.update(Refresh);
        }
        Beyond::To = beyond;
        if (far->screen.life().pose().*one.channel != beyond) continue;
        ++shown;
        if (shown % 4 != 1) continue;
        for (Side* side : {far.get(), at.get()}) {
            for (int half = 0; half < EyeScreen::Halves; ++half) side->screen.prepare(half);
            side->screen.finish();
            assemble(side->picture, [&](int strip, uint16_t* pixels) {
                for (int half = 0; half < EyeScreen::Halves; ++half) side->screen.draw(strip, half, pixels);
            });
        }
        need(far->picture == at->picture, std::string("the screen holds ") + one.name + " at " + std::to_string(bound) +
                                              " when the life says " + std::to_string(beyond));
        need(std::count(far->picture.begin(), far->picture.end(), 0) < ScreenSize * ScreenSize - 1000, "there is an eye to be seen");
    }
    return shown;
}

// A build whose eyes have sizes has one number more in its pose: how much of its own size an eye has
// (engine/model/sized.h). It is held like the others. Beyond all of its size the eye would be smaller than its style
// says, and below nothing it would be larger than the pattern of its pack, which the drawing has no room for. No
// description can say this number, so it is no case of the list above. Gives the pictures that were compared.
template <typename Posed>
int the_size_is_held()
{
    int pictures = 0;
    if constexpr (styles::Sized) {
        const auto drawn = [](float value) {
            Posed pose{.look = {0.3f, -0.2f}, .upper = 0.4f, .white = 1.0f};
            pose.sized     = value;
            Posed all      = held(pose);
            const float to = all.sized;
            all.sized      = value;
            need(!(value == value) || all == pose, "nothing but the size is changed by holding it");
            return to;
        };
        for (const float value : {0.0f, 0.5f, 0.9f, 1.0f}) need(drawn(value) == value, "the size is drawn as it is within its bounds");
        for (const float by : {0.001f, 0.5f, 3.0f, Endless}) {
            need(drawn(0.0f - by) == 0.0f, "the size is held at nothing: an eye is never larger than the pattern of its pack");
            need(drawn(1.0f + by) == 1.0f, "the size is held at all of it: an eye is never smaller than its style says");
        }
        need(drawn(Nothing) == 0.0f, "the size is a number whatever it was");
        // On the screen, with the effect that takes the number too far: an eye that has a size of its own.
        int eye = -1;
        for (int i = 0; i < int(designs().size()) && eye < 0; ++i)
            if (styles::larger(styles::of(designs()[i])) != 0.0f && designs()[i].white) eye = i;
        need(eye >= 0, "an eye of the build has a size of its own");
        const Case size{"the size", &Posed::sized, play::Channel::Near, SizedBounds.least, SizedBounds.greatest};
        for (const auto [beyond, bound] : {std::pair{size.least - 0.5f, size.least}, std::pair{size.greatest + 0.5f, size.greatest}}) {
            const int shown = same_pictures(eye, size, beyond, bound);
            need(shown == 12, "the power of the eye shows the effect that takes the size too far");
            pictures += shown;
        }
    }
    return pictures;
}

}  // namespace

int main()
{
    numbers_are_held();
    faces_are_held();
    the_ball_has_a_size();
    int pictures = the_size_is_held<Pose>();
    for (const Case& one : Cases) {
        for (const auto [beyond, bound] : {std::pair{one.least - 0.5f, one.least}, std::pair{one.greatest + 0.5f, one.greatest}}) {
            for (const int eye : {0, int(designs().size()) - 1}) {
                const int shown = same_pictures(eye, one, beyond, bound);
                need(shown == 12, std::string("the power of the eye shows the effect that takes ") + one.name + " too far");
                pictures += shown;
            }
        }
    }
    std::printf("ok: %d pictures beyond a bound are those at it\n", pictures);
}
