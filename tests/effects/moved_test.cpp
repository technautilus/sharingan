/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The motions of the engine (main/apps/app_eyes/engine/play/moved.h). The negative and the blood have their own tests;
// here the motions get other numbers, as a pack may give them, and must keep what those say. And what a description of
// a motion cannot be is refused by the compiler.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/blood.h"
#include "../../main/apps/app_eyes/effects/negative.h"
#include "effect_check.h"
#include <limits>

using namespace eyes;
using play::Motion;

namespace {

// Whether a description breaks this rule, and is refused for it and for nothing else before.
constexpr bool breaks(const play::Effect& effect, std::string_view rule)
{
    const play::Broken is = play::broken(effect);
    return is && is.rule == rule && is.track == -1;
}

// Other numbers, as a pack may give them. It is there when they say, stays for so long, and has left when they say.
constexpr play::Effect LongBurst = {
    .name  = "long burst",
    .moves = {.motion = Motion::Burst, .out = 0.20f, .held = {1.5f, 1.5f}, .back = 0.10f},
};
constexpr play::Effect SlowFlow = {
    .name  = "slow flow",
    .moves = {.motion = Motion::Flow, .out = 2.6f, .held = {0.5f, 0.5f}, .back = 0.6f},
};

void as_its_numbers(Effect& effect, const play::Moves& moves)
{
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    // The same twice: nothing is thrown.
    Dice dice(3);
    const Times times = effect.plan({eye, 4.0f}, dice);
    assert(dice.state() == Dice(3).state());
    assert(times.held == moves.out + moves.held.from && times.over == times.held + moves.back);
    const auto stretch = [&](const Pose& pose) {
        // It writes its own number of the pose and nothing else.
        Pose own;
        if (moves.motion == Motion::Burst)
            own.negative = pose.negative;
        else
            own.blood = pose.blood;
        assert(pose == own);
        return Zone{own.negative.from + own.blood.from, own.negative.to + own.blood.to};
    };
    const auto near   = [](float a, float b) { return std::fabs(a - b) < 1.6f * Refresh; };
    const Shown whole = show(effect, eye, 3, 4.0f);
    int there = 0, stays = 0;
    for (const Pose& pose : whole.poses) {
        there += stretch(pose).to < 1.0f;
        stays += stretch(pose).to == 1.0f && stretch(pose).from == 0.0f;
    }
    assert(near(there * Refresh, moves.out) && near(stays * Refresh, moves.held.from));
    assert(near(whole.took(), times.over));
    // Cut short while all of it is there, it leaves in its time.
    const float cut_at = moves.out + 0.1f;
    assert(near(show(effect, eye, 3, 4.0f, cut_at).took(), cut_at + moves.back));
    // At any moment it says truly how long it will take, cut short or not.
    for (const float after : {-1.0f, 0.5f * moves.out, cut_at}) {
        const size_t pictures = show(effect, eye, 3, 4.0f, after).poses.size();
        effect.begin();
        for (size_t i = 0; i < pictures; ++i) {
            if (after >= 0.0f && i * Refresh >= after) effect.stop();
            effect.update(Refresh);
            if (after < 0.0f || i * Refresh >= after) assert(near(effect.left(), (pictures - i) * Refresh));
        }
        effect.update(Refresh);
        assert(effect.over());
    }
}

// A motion too says which eyes it is for.
constexpr play::Effect ForNoWhite = {
    .name  = "for eyes without a white",
    .fits  = {.shapes = true, .white = 0},
    .moves = {.motion = Motion::Burst, .out = 0.10f, .held = {0.2f, 0.2f}, .back = 0.05f},
};
void which_eyes()
{
    const play::PlayedAs<ForNoWhite> last;
    const play::PlayedAs<LongBurst> all;
    int shown = 0;
    for (const EyeDesign& eye : designs()) {
        assert(all.fits(eye) && last.fits(eye) == (!eye.white && !eye.contours.empty()));
        shown += last.fits(eye);
    }
    assert(shown > 0);
}

// What the compiler refuses: a motion that never comes, or never leaves.
constexpr play::Effect with(play::Effect effect, void (*change)(play::Effect&))
{
    change(effect);
    return effect;
}
constexpr const play::Effect& Good = effects::blood;
constexpr float Never              = std::numeric_limits<float>::infinity();
static_assert(play::sound(Good) && play::sound(effects::negative));
static_assert(play::sound(LongBurst) && play::sound(SlowFlow));
static_assert(breaks(with(Good, [](play::Effect& effect) { effect.name = ""; }), "an effect has a name"));
static_assert(breaks(with(Good, [](play::Effect& effect) { effect.moves.motion = Motion::None; }),
                     "an effect has a track or a motion"));
static_assert(breaks(with(Good, [](play::Effect& effect) { effect.moves.out = 0.0f; }),
                     "a motion comes and leaves, each in a time that ends"));
static_assert(breaks(with(Good, [](play::Effect& effect) { effect.moves.back = 0.0f; }),
                     "a motion comes and leaves, each in a time that ends"));
static_assert(breaks(with(Good, [](play::Effect& effect) { effect.moves.back = Never; }),
                     "a motion comes and leaves, each in a time that ends"));
static_assert(breaks(with(Good, [](play::Effect& effect) { effect.moves.held = {0.0f, 0.0f}; }),
                     "a motion stays for a time that ends"));
static_assert(breaks(with(Good, [](play::Effect& effect) { effect.moves.held = {0.4f, 0.2f}; }),
                     "a motion stays for a time that ends"));
static_assert(breaks(with(Good, [](play::Effect& effect) { effect.moves.held.to = Never; }),
                     "a motion stays for a time that ends"));
// It asks for a white in a way that there is not.
static_assert(breaks(with(Good, [](play::Effect& effect) { effect.fits.white = 2; }),
                     "an effect is for eyes with a white, without, or both"));
// A flow whose end does not go faster than its head.
static_assert(breaks(with(Good, [](play::Effect& effect) { effect.moves.back = effect.moves.out; }),
                     "a flow leaves faster than it comes"));
// Tracks and a motion: two players would have to carry it out.
static_assert(breaks(
    with(Good,
         [](play::Effect& effect) {
             effect.tracks = {{.keys = {{.held = 1.0f, .back = 1.0f}}, .outs = {{}}, .cut_pace = 1.0f, .gone = 0.1f}};
         }),
    "an effect has tracks or a motion, and not both"));

}  // namespace

int main()
{
    play::PlayedAs<LongBurst> long_burst;
    play::PlayedAs<SlowFlow> slow_flow;
    as_its_numbers(long_burst, LongBurst.moves);
    as_its_numbers(slow_flow, SlowFlow.moves);
    which_eyes();
    // What every effect keeps, with these numbers too.
    check(long_burst, eye_of(kinds::Tomoe));
    check(slow_flow, eye_of(kinds::Tomoe));
    std::puts("ok");
}
