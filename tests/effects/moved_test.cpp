/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The motions of the engine (main/apps/app_eyes/engine/play/moved.h). An effect whose description names one must be
// what its class was, in every picture; and with other numbers it must keep what they say.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/blood.h"
#include "../../main/apps/app_eyes/effects/negative.h"
#include "../../main/apps/app_eyes/engine/play/played.h"
#include "effect_check.h"
#include <cstring>

using namespace eyes;
using play::Motion;

namespace {

// The negative and the blood as descriptions, with the numbers of their classes. They stand here until they take the
// place of those classes in effects/.
constexpr play::Effect NegativeDescribed = {
    .name      = "negative",
    .closes_of = Negative::Of,
    .moves     = {.motion = Motion::Burst,
                  .out    = Negative::OutTime,
                  .held   = {Negative::HeldFrom, Negative::HeldTo},
                  .back   = Negative::BackTime},
};
constexpr play::Effect BloodDescribed = {
    .name      = "blood",
    .closes_of = Blood::Of,
    .moves     = {.motion = Motion::Flow,
                  .out    = Blood::RunTime,
                  .held   = {Blood::HeldFrom, Blood::HeldTo},
                  .back   = Blood::OffTime},
};

bool same(float a, float b)
{
    return std::memcmp(&a, &b, sizeof a) == 0;
}

// One use of a class and of its description, from the same dice, picture by picture: the times that they plan, where
// the dice stand then, what is left, whether it is over, and the pose. Bit for bit.
int beside(Effect& real, Effect& played, uint32_t seed, float pace, float step, int stop_at)
{
    const EyeDesign& eye = eye_of(Level::Tomoe);
    Dice dice(seed), dice_played(seed);
    const Times times = real.plan({eye, pace}, dice), times_played = played.plan({eye, pace}, dice_played);
    assert(same(times.held, times_played.held) && same(times.over, times_played.over));
    assert(dice.state() == dice_played.state() && played.over());
    real.begin(), played.begin();
    int pictures = 0;
    for (;; ++pictures) {
        if (pictures == stop_at) real.stop(), played.stop();
        assert(same(real.left(), played.left()) && real.over() == played.over());
        Pose pose{.near = 0.025f, .tight = 0.045f}, pose_played = pose;  // The life has put something there already.
        real.show(pose), played.show(pose_played);
        assert(std::memcmp(&pose, &pose_played, sizeof pose) == 0);
        if (real.over()) break;
        real.update(step), played.update(step);
        assert(pictures < 2000);
    }
    return pictures;
}

// Every use of the power that a seed, a rhythm of the pictures and a cut can make.
void as_its_class(Effect& real, Effect& played)
{
    assert(std::strcmp(real.name(), played.name()) == 0 && real.closes() == played.closes());
    long count = 0, pictures = 0;
    for (uint32_t seed = 1; seed <= 600; ++seed) {
        for (const float step : {Refresh, 2.0f * Refresh, 0.7f * Refresh}) {
            for (const int stop_at : {-1, 0, 1, 3, 5, 6, 12, 20, 25, 30, 40, 75, 130, 200}) {
                pictures += beside(real, played, seed * 0x9E3779B9u, 4.0f, step, stop_at);
                ++count;
            }
        }
    }
    std::printf("%s: %ld uses, %ld pictures, each as the class gives it\n", real.name(), count, pictures);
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
    const EyeDesign& eye = eye_of(Level::Tomoe);
    // The same twice: nothing is thrown.
    Dice dice(3);
    const Times times = effect.plan({eye, 4.0f}, dice);
    assert(dice.state() == Dice(3).state());
    assert(same(times.held, moves.out + moves.held.from) && same(times.over, times.held + moves.back));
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

// What the compiler refuses: a motion that never comes, or never leaves.
constexpr play::Effect with(play::Effect effect, void (*change)(play::Effect&))
{
    change(effect);
    return effect;
}
constexpr const play::Effect& Good = BloodDescribed;
constexpr float Never              = std::numeric_limits<float>::infinity();
static_assert(play::sound(Good) && play::sound(NegativeDescribed));
static_assert(play::sound(LongBurst) && play::sound(SlowFlow));
static_assert(!play::sound(with(Good, [](play::Effect& effect) { effect.name = ""; })));
static_assert(!play::sound(with(Good, [](play::Effect& effect) { effect.moves.motion = Motion::None; })));
static_assert(!play::sound(with(Good, [](play::Effect& effect) { effect.moves.out = 0.0f; })));
static_assert(!play::sound(with(Good, [](play::Effect& effect) { effect.moves.back = 0.0f; })));
static_assert(!play::sound(with(Good, [](play::Effect& effect) { effect.moves.back = Never; })));
static_assert(!play::sound(with(Good, [](play::Effect& effect) { effect.moves.held = {0.0f, 0.0f}; })));
static_assert(!play::sound(with(Good, [](play::Effect& effect) { effect.moves.held = {0.4f, 0.2f}; })));
static_assert(!play::sound(with(Good, [](play::Effect& effect) { effect.moves.held.to = Never; })));
// A flow whose end does not go faster than its head.
static_assert(!play::sound(with(Good, [](play::Effect& effect) { effect.moves.back = effect.moves.out; })));
// Tracks and a motion: two players would have to carry it out.
static_assert(!play::sound(with(Good, [](play::Effect& effect) {
    effect.tracks = {{.keys = {{.held = 1.0f, .back = 1.0f}}, .outs = {{}}, .cut_pace = 1.0f, .gone = 0.1f}};
})));

}  // namespace

int main()
{
    Negative negative;
    Blood blood;
    play::PlayedAs<NegativeDescribed> negative_played;
    play::PlayedAs<BloodDescribed> blood_played;
    as_its_class(negative, negative_played);
    as_its_class(blood, blood_played);
    play::PlayedAs<LongBurst> long_burst;
    play::PlayedAs<SlowFlow> slow_flow;
    as_its_numbers(long_burst, LongBurst.moves);
    as_its_numbers(slow_flow, SlowFlow.moves);
    // What every effect keeps, with these numbers too.
    check(negative_played, eye_of(Level::Tomoe));
    check(blood_played, eye_of(Level::Tomoe));
    check(long_burst, eye_of(Level::Tomoe));
    check(slow_flow, eye_of(Level::Tomoe));
    std::puts("ok");
}
