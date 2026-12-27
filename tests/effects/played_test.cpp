/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The player of descriptions (main/apps/app_eyes/engine/play/). An effect that is a description must be what its
// class was, in every picture: so two effects that are still classes are written as descriptions here, and played
// beside their classes. And what a description cannot be is refused by the compiler.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/afterimage.h"
#include "../../main/apps/app_eyes/effects/heartbeat.h"
#include "../../main/apps/app_eyes/engine/play/played.h"
#include "effect_check.h"
#include <cstring>

using namespace eyes;
using play::Channel, play::Cut, play::Mix, play::Per;

namespace {

// clang-format off
// The afterimage and the heartbeat as descriptions, with the numbers of their classes. They stand here until they
// take the place of those classes in effects/.
constexpr play::Effect AfterimageDescribed = {
    .name   = "afterimage",
    .tracks = {{
        .keys = {
            {.to = {.times = Afterimage::Far, .of = {Afterimage::FarFrom, Afterimage::FarTo}}, .pace = Afterimage::Pace},
            {.at = {.times = 1.0f, .varies = {Afterimage::HeldFrom, Afterimage::HeldTo}},
             .to = {.of = {0.0f, 0.0f}}, .pace = Afterimage::MergePace, .pace_per = Per::Pace},
        },
        .outs     = {{Channel::Split, Mix::Most, 1.0f}},
        .cut      = Cut::Rest,
        .cut_pace = Afterimage::StopPace,
        .gone     = Afterimage::Gone,
        .after    = {.held = Afterimage::MergeHeld, .over = Afterimage::MergeDone,
                     .left = Afterimage::MergeHeld + Afterimage::MergeLeft, .left_gone = Afterimage::MergeLeft,
                     .per  = Per::Key},
    }},
};
constexpr play::Range About = {1.0f - Heartbeat::Varies, 1.0f + Heartbeat::Varies};
constexpr play::Effect HeartbeatDescribed = {
    .name   = "heartbeat",
    .tracks = {{
        .beats = {2, Heartbeat::MostBeats},
        .every = {.times = Heartbeat::Every, .varies = About, .per = Per::Pace},
        .keys  = {
            {.to = {.of = {Heartbeat::LeastThump, 1.0f}}, .pace = Heartbeat::RisePace,
             .held = Heartbeat::RiseTime, .back = Heartbeat::SinkPace},
            {.at = {.times = Heartbeat::Apart, .varies = About, .per = Per::Pace},
             .to = {.times = Heartbeat::Second, .like = 0}, .pace = Heartbeat::RisePace,
             .held = Heartbeat::RiseTime, .back = Heartbeat::SinkPace},
        },
        .outs  = {{Channel::Near, Mix::Add, Heartbeat::Near}, {Channel::Tight, Mix::Add, -Heartbeat::Wide}},
        .cut   = Cut::Finish,
        .gone  = Heartbeat::Gone,
        .after = {.held = Heartbeat::SinkHeld, .over = Heartbeat::SinkTime, .left = Heartbeat::SinkTime},
    }},
};
// Both of them at once, as two tracks of one effect.
constexpr play::Effect BothDescribed = {
    .name   = "both",
    .tracks = {AfterimageDescribed.tracks[0], HeartbeatDescribed.tracks[0]},
};
// clang-format on

bool same(float a, float b)
{
    return std::memcmp(&a, &b, sizeof a) == 0;
}
bool same(const Pose& a, const Pose& b)
{
    return std::memcmp(&a, &b, sizeof a) == 0;
}

// What an effect finds in the pose: the life has put something there already.
Pose found()
{
    Pose pose;
    pose.near = 0.025f, pose.tight = 0.045f, pose.glow = 0.3f, pose.split = 0.01f;
    return pose;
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
        if (real.over()) break;
        real.update(step), played.update(step);
        Pose pose = found(), pose_played = found();
        if (!real.over()) real.show(pose);
        played.show(pose_played);  // What is over shows nothing, also when it is asked.
        assert(same(pose, pose_played));
        assert(pictures < 2000);
    }
    return pictures;
}

// Every use of the power that a seed, a pace of the eye, a rhythm of the pictures and a cut can make.
template <typename Use>
void uses(const char* what, Use&& use)
{
    long count = 0, pictures = 0;
    for (uint32_t seed = 1; seed <= 60; ++seed) {
        for (const float pace : {5.6f, 4.6f, 3.8f, 3.2f, 5.6f * 0.92f, 3.2f * 1.08f}) {
            for (const int refreshes : {1, 2}) {
                for (const int stop_at : {-1, 0, 1, 3, 12, 40, 75, 130, 260}) {
                    pictures += use(seed, pace, refreshes * Refresh, stop_at);
                    ++count;
                }
            }
        }
    }
    std::printf("%s: %ld uses, %ld pictures, each as it must be\n", what, count, pictures);
}

void as_their_classes()
{
    Afterimage afterimage;
    Heartbeat heartbeat;
    play::PlayedAs<AfterimageDescribed> afterimage_played;
    play::PlayedAs<HeartbeatDescribed> heartbeat_played;
    assert(std::strcmp(afterimage_played.name(), afterimage.name()) == 0);
    uses("afterimage", [&](uint32_t seed, float pace, float step, int stop_at) {
        return beside(afterimage, afterimage_played, seed, pace, step, stop_at);
    });
    uses("heartbeat", [&](uint32_t seed, float pace, float step, int stop_at) {
        return beside(heartbeat, heartbeat_played, seed, pace, step, stop_at);
    });
}

// Two tracks are two effects at once: the dice go from the first to the second, each writes its numbers of the pose,
// and the effect takes as long as the longer of them.
void two_tracks()
{
    Afterimage afterimage;
    Heartbeat heartbeat;
    play::PlayedAs<BothDescribed> both;
    uses("two tracks", [&](uint32_t seed, float pace, float step, int stop_at) {
        const EyeDesign& eye = eye_of(Level::Tomoe);
        Dice dice(seed), dice_both(seed);
        const Times first = afterimage.plan({eye, pace}, dice), second = heartbeat.plan({eye, pace}, dice);
        const Times times = both.plan({eye, pace}, dice_both);
        assert(same(times.held, std::max(first.held, second.held)) &&
               same(times.over, std::max(first.over, second.over)));
        assert(dice.state() == dice_both.state());
        afterimage.begin(), heartbeat.begin(), both.begin();
        int pictures = 0;
        for (;; ++pictures) {
            if (pictures == stop_at) afterimage.stop(), heartbeat.stop(), both.stop();
            assert(same(both.left(), std::max(afterimage.left(), heartbeat.left())));
            assert(both.over() == (afterimage.over() && heartbeat.over()));
            if (both.over()) break;
            if (!afterimage.over()) afterimage.update(step);
            if (!heartbeat.over()) heartbeat.update(step);
            both.update(step);
            Pose pose = found(), pose_both = found();
            if (!afterimage.over()) afterimage.show(pose);
            if (!heartbeat.over()) heartbeat.show(pose);
            both.show(pose_both);
            assert(same(pose, pose_both));
            assert(pictures < 2000);
        }
        return pictures;
    });
}

// Which eyes can show an effect: every eye, only one with shapes, only one with a white around its iris, or both.
constexpr play::Effect ForShapes = {
    .name = "shapes", .fits = {.shapes = true}, .tracks = {AfterimageDescribed.tracks[0]}};
constexpr play::Effect ForWhites = {
    .name = "whites", .fits = {.white = true}, .tracks = {AfterimageDescribed.tracks[0]}};
constexpr play::Effect ForBoth = {
    .name = "both", .fits = {.shapes = true, .white = true}, .tracks = {AfterimageDescribed.tracks[0]}};

void which_eyes()
{
    const play::PlayedAs<HeartbeatDescribed> every;
    const play::PlayedAs<ForShapes> shapes;
    const play::PlayedAs<ForWhites> whites;
    const play::PlayedAs<ForBoth> both;
    EyeDesign copy        = eye_of(Level::Tomoe);
    copy.contours         = {};
    const EyeDesign& bare = copy;  // No such eye is on the watch: a white, and nothing in its iris.
    for (const EyeDesign* eye : {&eye_of(Level::Tomoe), &eye_of(Level::Mangekyo), &eye_of(Level::Eternal), &bare,
                                 &eye_of(Level::Rinnegan), &eye_of(Level::Rinnegan, false)}) {
        const bool shaped = !eye->contours.empty(), white = eye->level != Level::Rinnegan;
        assert(every.fits(*eye) && shapes.fits(*eye) == shaped && whites.fits(*eye) == white);
        assert(both.fits(*eye) == (shaped && white));
    }
}

// One time in so many a value goes to the other side of rest, and is there what it is on this side: the dice are
// thrown once more for that, after the target. It comes back from there as softly, also when it is cut short.
constexpr play::Track with(play::Track track, void (*change)(play::Track&))
{
    change(track);
    return track;
}
constexpr play::Effect OneSide  = {.name   = "one side",
                                   .tracks = {with(AfterimageDescribed.tracks[0], [](play::Track& track) {
                                      track.outs = {{Channel::Near, Mix::Add, 1.0f}};
                                   })}};
constexpr play::Effect TwoSides = {
    .name   = "two sides",
    .tracks = {with(OneSide.tracks[0], [](play::Track& track) { track.keys.items[0].to.other_way = 4; })}};

void other_way()
{
    play::PlayedAs<OneSide> one;
    play::PlayedAs<TwoSides> two;
    int count = 0, turned = 0;
    uses("two sides", [&](uint32_t use, float pace, float step, int stop_at) {
        const EyeDesign& eye = eye_of(Level::Tomoe);
        const uint32_t seed  = use * 2654435761u;  // The first throws of small seeds are alike.
        // What the dice give the target is the first throw, whether it is turned round the second: so the two effects
        // have the same target, and their times are not the same.
        Dice dice(seed), dice_one(seed), dice_two(seed);
        dice.next();
        const bool round = dice.next() % 4 == 0;
        one.plan({eye, pace}, dice_one), two.plan({eye, pace}, dice_two);
        dice.next();
        assert(dice.state() == dice_two.state());
        one.begin(), two.begin();
        ++count, turned += round;
        // They are alike until the first of them goes back.
        int pictures = 0;
        bool alike   = true;
        float last   = 0.0f;
        for (; !two.over(); ++pictures) {
            if (pictures == stop_at) one.stop(), two.stop();
            one.update(step), two.update(step);
            Pose pose, pose_two;
            one.show(pose), two.show(pose_two);
            alike = alike && (pictures + 1) * step < Afterimage::HeldFrom;
            if (alike) assert(pose_two.near == (round ? -pose.near : pose.near));
            // Never a jump, also at the end: what is left when it is over is less than nobody sees.
            if (two.over()) assert(std::fabs(last) < 3.0f * Afterimage::Gone);
            assert(round ? pose_two.near <= 0.0f : pose_two.near >= 0.0f);
            last = pose_two.near;
            assert(pictures < 2000);
        }
        while (!one.over()) one.update(step);
        return pictures;
    });
    assert(turned > count / 6 && turned < count / 3);
}

// The same value as a place and as steps: the steps up to any picture add up to the place in it. The last step, with
// which it is at rest again, is still shown, in a picture that the place does not need.
constexpr play::Effect Place = {
    .name   = "place",
    .tracks = {with(OneSide.tracks[0], [](play::Track& track) { track.outs = {{Channel::Near, Mix::Add, 0.7f}}; })}};
constexpr play::Effect Stepped = {.name = "steps", .tracks = {with(OneSide.tracks[0], [](play::Track& track) {
                                                       track.outs = {{Channel::Turn, Mix::Step, 0.7f},
                                                                     {Channel::Near, Mix::Add, 0.7f}};
                                                   })}};

void step_by_step()
{
    play::PlayedAs<Place> place;
    play::PlayedAs<Stepped> stepped;
    uses("steps", [&](uint32_t seed, float pace, float step, int stop_at) {
        const EyeDesign& eye = eye_of(Level::Tomoe);
        Dice dice(seed), dice_stepped(seed);
        const Times times = place.plan({eye, pace}, dice), times_stepped = stepped.plan({eye, pace}, dice_stepped);
        assert(same(times.held, times_stepped.held) && same(times.over, times_stepped.over));
        place.begin(), stepped.begin();
        float all    = 0.0f;
        int pictures = 0;
        for (;; ++pictures) {
            if (pictures == stop_at) place.stop(), stepped.stop();
            const bool was_over = place.over();
            if (stepped.over()) break;
            place.update(step), stepped.update(step);
            Pose pose, pose_stepped;
            if (!place.over()) place.show(pose);
            stepped.show(pose_stepped);
            all += pose_stepped.turn;
            assert(same(pose.near, pose_stepped.near) && std::fabs(all - pose.near) < 1e-5f);
            assert(was_over ? stepped.over() && pose_stepped.turn == 0.0f : !stepped.over());
            assert(pictures < 2000);
        }
        assert(place.over() && std::fabs(all) < 1e-5f);
        return pictures;
    });
}

// A value that settles is after its time exactly where its key sends it, however long a picture is and whatever cuts it
// short, also before its first picture. On the way it is where the spring of the other keys would be, but for the
// three thousandths that the spring still lacks at that time.
constexpr play::Effect Settling = {
    .name   = "settling",
    .tracks = {{
        .keys  = {{.to = {.other_way = 2}, .pace = 1.0f, .pace_per = Per::Pace, .curve = play::Curve::Settle}},
        .outs  = {{Channel::Turn, Mix::Step, 1.0f}},
        .cut   = Cut::Finish,
        .after = {.held = 4.5f, .over = play::SettleEnd, .left = play::SettleEnd, .per = Per::Key},
    }},
};
static_assert(play::sound(Settling));

void settles()
{
    play::PlayedAs<Settling> settling;
    int count = 0, turned = 0;
    uses("settling", [&](uint32_t use, float pace, float step, int stop_at) {
        const uint32_t seed = use * 2654435761u;
        Dice dice(seed), thrown(seed);
        const float to    = thrown.next() % 2 == 0 ? -1.0f : 1.0f;
        const Times times = settling.plan({eye_of(Level::Tomoe), pace}, dice);
        assert(same(times.over, play::SettleEnd / pace) && dice.state() == thrown.state());
        settling.begin();
        ++count, turned += to < 0.0f;
        double all   = 0.0;
        int pictures = 0;
        Soft spring;
        for (;; ++pictures) {
            if (pictures == stop_at) settling.stop();
            const float left = settling.left();
            settling.update(step);
            Pose pose;
            settling.show(pose);
            if (settling.over()) {
                assert(left == 0.0f && pose.turn == 0.0f);
                break;
            }
            assert(std::fabs(left - (times.over - pictures * step)) < 1e-3f);
            spring.go(to, pace, step), all += pose.turn;
            assert(pose.turn * to > 0.0f && std::fabs(all - spring.value) < 0.0031f);
            assert(pictures < 2000);
        }
        assert(std::fabs(all - to) < 1e-6 && pictures == int(std::ceil(times.over / step)));
        return pictures;
    });
    assert(turned > count / 3 && turned < 2 * count / 3);
    // Here a picture falls so shortly before the end that the value is there already, to its last bit. Then the picture
    // of the end has nothing to show, and the track is over with it.
    constexpr int Most   = 64;
    constexpr float Step = 0.999999f * play::SettleEnd / Most;
    Dice dice(1);
    settling.plan({eye_of(Level::Tomoe), 1.0f}, dice);
    settling.begin();
    int pictures = 0;
    for (settling.update(Step); !settling.over(); settling.update(Step)) {
        Pose pose;
        settling.show(pose);
        assert(pose.turn != 0.0f && settling.left() > 0.0f);
        ++pictures;
    }
    assert(pictures == Most);
}

// What the compiler refuses: a description that the player could not carry out, or that would never end.
static_assert(play::sound(AfterimageDescribed) && play::sound(HeartbeatDescribed) && play::sound(BothDescribed));
// A track that can be played: each line below spoils one thing in it.
constexpr const play::Track& Good = AfterimageDescribed.tracks[0];
static_assert(!play::sound(play::Effect{.name = "nothing"}));
static_assert(!play::sound(play::Effect{.tracks = {Good}}));
static_assert(!play::sound(play::Effect{.name = "", .tracks = {Good}}));
// It has no key, or nothing to write.
static_assert(!play::sound(with(Good, [](play::Track& track) { track.keys = {}; })));
static_assert(!play::sound(with(Good, [](play::Track& track) { track.outs = {}; })));
// It never comes to rest: its last key sends it somewhere, and does not let it go back.
static_assert(!play::sound(with(Good, [](play::Track& track) { track.keys = {track.keys[0]}; })));
// At rest it is never over.
static_assert(!play::sound(with(Good, [](play::Track& track) { track.gone = 0.0f; })));
// Cut short, it has no pace to go to rest at.
static_assert(!play::sound(with(Good, [](play::Track& track) { track.cut_pace = 0.0f; })));
// More beats than the player has room for, and beats that all begin at once.
static_assert(!play::sound(with(Good,
                                [](play::Track& track) { track.beats = {1, 5}, track.every = {.times = 1.0f}; })));
static_assert(!play::sound(with(Good, [](play::Track& track) { track.beats = {1, 2}; })));
static_assert(!play::sound(with(Good,
                                [](play::Track& track) { track.beats = {3, 2}, track.every = {.times = 1.0f}; })));
// A key that goes at no pace, that follows a key which comes after it, or that is held and has no way back.
static_assert(!play::sound(with(Good, [](play::Track& track) { track.keys.items[0].pace = 0.0f; })));
static_assert(!play::sound(with(Good, [](play::Track& track) { track.keys.items[0].to.like = 0; })));
static_assert(!play::sound(with(Good, [](play::Track& track) { track.keys.items[0].held = 0.1f; })));
// A time in paces of a key, before any key has a pace; dice that pick from the larger to the smaller.
static_assert(!play::sound(with(Good, [](play::Track& track) { track.keys.items[1].at.per = Per::Key; })));
static_assert(!play::sound(with(Good, [](play::Track& track) { track.keys.items[0].to.of = {1.0f, 0.8f}; })));
// A turn that is the value itself, and not its steps: it would turn on and on.
static_assert(!play::sound(with(Good, [](play::Track& track) { track.outs = {{Channel::Turn, Mix::Add, 1.0f}}; })));
static_assert(play::sound(with(Good, [](play::Track& track) { track.outs = {{Channel::Turn, Mix::Step, 1.0f}}; })));
// What settles is one key from the beginning on: not a second one, no later moment, no way back. It has its own end,
// which nothing cuts short. And it is seen by its steps, because where it ends is no rest.
constexpr const play::Track& Once = Settling.tracks[0];
static_assert(!play::sound(with(Once, [](play::Track& track) { track.keys = {track.keys[0], track.keys[0]}; })));
static_assert(!play::sound(with(Once, [](play::Track& track) { track.keys = {Good.keys[1], track.keys[0]}; })));
static_assert(!play::sound(with(Once,
                                [](play::Track& track) { track.beats = {2, 2}, track.every = {.times = 1.0f}; })));
static_assert(!play::sound(with(Once, [](play::Track& track) { track.keys.items[0].at.times = 0.1f; })));
static_assert(!play::sound(with(Once, [](play::Track& track) {
    track.keys.items[0].held = 0.1f, track.keys.items[0].back = 1.0f;
})));
static_assert(!play::sound(with(Once, [](play::Track& track) { track.cut = Cut::Rest, track.cut_pace = 20.0f; })));
static_assert(!play::sound(with(Once, [](play::Track& track) { track.gone = 0.1f; })));
static_assert(!play::sound(with(Once, [](play::Track& track) { track.outs = {{Channel::Glow, Mix::Most, 1.0f}}; })));
// The lids let go after another effect may follow.
static_assert(!play::sound(with(Good, [](play::Track& track) { track.after.held = track.after.over + 1.0f; })));

}  // namespace

int main()
{
    as_their_classes();
    two_tracks();
    which_eyes();
    other_way();
    step_by_step();
    settles();
    // What every effect keeps, for the two as descriptions too.
    play::PlayedAs<AfterimageDescribed> afterimage;
    play::PlayedAs<HeartbeatDescribed> heartbeat;
    check(afterimage, eye_of(Level::Tomoe));
    check(heartbeat, eye_of(Level::Tomoe));
    std::puts("ok");
}
