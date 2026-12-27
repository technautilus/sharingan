/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The player of descriptions (main/apps/app_eyes/engine/play/). An effect that is a description must be what its
// class was, in every picture: so effects are played here beside classes that are written by hand and do the same with
// the same numbers. And what a description cannot be is refused by the compiler.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/engine/play/played.h"
#include "by_hand.h"
#include "effect_check.h"
#include <cstring>

using namespace eyes;
using play::Character, play::Per;

namespace {

// Both of them at once, as two tracks of one effect.
constexpr play::Effect BothDescribed = {
    .name   = "both",
    .tracks = {effects::afterimage.tracks[0], effects::heartbeat.tracks[0]},
};

// clang-format off
// The push of the rings as a description, with the numbers of its class. It stands here until it takes the place of that
// class in effects/. The second track goes on where the first one ends: the rings draw together, and are pushed out.
constexpr play::Effect RingPushDescribed = {
    .name   = "ring_push",
    .fits   = {.least = Level::Rinnegan},
    .tracks = {
        {.keys     = {{.to = {.times = RingPush::GatherTight, .less = Character::StareTight}, .pace = RingPush::GatherPace},
                      {.at = {.times = RingPush::GatherTime, .varies = {RingPush::GatherFrom, RingPush::GatherTo}},
                       .to = {.of = {0.0f, 0.0f}}, .pace = RingPush::PushPace,
                       .held = RingPush::PushHeld, .back = Character::SettlePace}},
         .outs     = {{play::Channel::Tight}},
         .cut_pace = Character::SettlePace,
         .gone     = RingPush::Gone},
        {.follows  = true,
         .keys     = {{.to = {.times = RingPush::PushNear, .of = {RingPush::PushFrom, 1.0f}, .less = Character::StareNear},
                       .pace = RingPush::PushPace, .held = RingPush::PushHeld, .back = Character::SettlePace}},
         .outs     = {{play::Channel::Near}},
         .cut_pace = Character::SettlePace,
         .gone     = RingPush::Gone,
         .after    = {.held = RingPush::PushTime, .over = RingPush::PushTime, .left = RingPush::PushTime}},
    },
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

// They have one name, and the same eyes can show them.
bool alike(const Effect& real, const Effect& played)
{
    for (const EyeDesign& eye : designs())
        if (real.fits(eye) != played.fits(eye)) return false;
    return std::strcmp(real.name(), played.name()) == 0;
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
        if (pictures == 0 && played.over()) {
            // Cut short before its first picture. A class may need that picture to see that nothing is there.
            if (!real.over()) real.update(step);
            assert(real.over());
            break;
        }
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
    std::printf("%s: %ld uses, %ld pictures, each as the classes give it\n", what, count, pictures);
}

void as_their_classes()
{
    by_hand::Afterimage afterimage;
    by_hand::Heartbeat heartbeat;
    Afterimage afterimage_played;
    Heartbeat heartbeat_played;
    RingPush ring_push;
    play::PlayedAs<RingPushDescribed> ring_push_played;
    assert(alike(afterimage, afterimage_played) && alike(heartbeat, heartbeat_played));
    assert(alike(ring_push, ring_push_played));
    uses("afterimage", [&](uint32_t seed, float pace, float step, int stop_at) {
        return beside(afterimage, afterimage_played, seed, pace, step, stop_at);
    });
    uses("heartbeat", [&](uint32_t seed, float pace, float step, int stop_at) {
        return beside(heartbeat, heartbeat_played, seed, pace, step, stop_at);
    });
    uses("ring_push", [&](uint32_t seed, float pace, float step, int stop_at) {
        return beside(ring_push, ring_push_played, seed, pace, step, stop_at);
    });
}

// Two tracks are two effects at once: the dice go from the first to the second, each writes its numbers of the pose,
// and the effect takes as long as the longer of them.
void two_tracks()
{
    by_hand::Afterimage afterimage;
    by_hand::Heartbeat heartbeat;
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

// A number of the character by its name is that number: an effect that comes on top of the stare, and goes back as the
// stare does, once with the names and once with the numbers of the character that is built.
constexpr play::Effect on_top(play::Amount to, play::Pace back)
{
    return {.name   = "on top of the stare",
            .tracks = {{.keys     = {{.to = to, .pace = 40.0f, .held = 0.15f, .back = back}},
                        .outs     = {{play::Channel::Near}},
                        .cut_pace = back,
                        .gone     = 0.0005f,
                        .after    = {.held = 0.3f, .over = 0.6f, .left = 0.6f}}}};
}
constexpr play::Effect NearNamed    = on_top({.times = 0.12f, .less = Character::StareNear}, Character::SettlePace);
constexpr play::Effect NearWritten  = on_top({.times = 0.12f - feel::StareNear}, feel::SettlePace);
constexpr play::Effect TightNamed   = on_top({.times = 0.16f, .less = Character::StareTight}, Character::SettlePace);
constexpr play::Effect TightWritten = on_top({.times = 0.16f - feel::StareTight}, feel::SettlePace);
void numbers_of_the_character()
{
    play::PlayedAs<NearNamed> near;
    play::PlayedAs<NearWritten> near_written;
    play::PlayedAs<TightNamed> tight;
    play::PlayedAs<TightWritten> tight_written;
    uses("names of the character", [&](uint32_t seed, float pace, float step, int stop_at) {
        return beside(near_written, near, seed, pace, step, stop_at) +
               beside(tight_written, tight, seed, pace, step, stop_at);
    });
}

// How long it takes yet: a track that a cut sends to rest counts the seconds down, from its beginning and from the cut.
void counts_down()
{
    play::PlayedAs<NearNamed> near;
    for (const int stop_at : {-1, 3, 12, 30}) {
        Dice dice(1);
        const Times times = near.plan({eye_of(Level::Tomoe), 5.6f}, dice);
        near.begin();
        float before = times.over;
        assert(near.left() == before);
        for (int picture = 0; !near.over(); ++picture) {
            if (picture == stop_at) {
                near.stop();
                // Before the key has let go, the cut brings that forward. After it, there is nothing to bring forward.
                assert(picture < 9 ? near.left() < before && std::fabs(near.left() - 0.6f) < 1e-6f
                                   : near.left() == before);
                before = near.left();
            }
            near.update(Refresh);
            if (!near.over()) assert(std::fabs(near.left() - std::max(before - Refresh, 0.0f)) < 1e-6f);
            before = near.left();
        }
        assert(before == 0.0f);
    }
}

// A key that sends the value to rest and is held changes only its pace after that: as two keys would. The value comes
// back so fast that it swings past its rest when it is slowed down, and that is not its end.
constexpr play::Effect let_go(play::List<play::Key, play::MostKeys> keys)
{
    return {.name   = "let go",
            .tracks = {{.keys     = keys,
                        .outs     = {{play::Channel::Tight}},
                        .cut_pace = 9.0f,
                        .gone     = 0.0005f,
                        .after    = {.held = 0.3f, .over = 0.6f, .left = 0.6f}}}};
}
constexpr play::Key Gather = {.to = {.times = 0.12f}, .pace = 3.5f};
constexpr play::Range Rest = {0.0f, 0.0f};
constexpr play::Effect LetGoHeld =
    let_go({Gather, {.at = {1.5f}, .to = {.of = Rest}, .pace = 40.0f, .held = 0.125f, .back = 7.0f}});
constexpr play::Effect LetGoKeys = let_go(
    {Gather, {.at = {1.5f}, .to = {.of = Rest}, .pace = 40.0f}, {.at = {1.625f}, .to = {.of = Rest}, .pace = 7.0f}});
void held_at_rest()
{
    play::PlayedAs<LetGoHeld> held;
    play::PlayedAs<LetGoKeys> keys;
    uses("held at rest", [&](uint32_t seed, float pace, float step, int stop_at) {
        // A cut while it is held is not what the two keys do: see below.
        if (stop_at * step > 1.5f && stop_at * step < 1.75f) return 0;
        return beside(keys, held, seed, pace, step, stop_at);
    });
    // Alone, and cut short while it is held: then it goes on at the pace of the cut at once.
    for (const int stop_at : {-1, 92}) {
        Dice dice(1);
        held.plan({eye_of(Level::Tomoe), 5.6f}, dice), held.begin();
        Soft by_hand;
        float time = 0.0f, least = 0.0f;
        for (int picture = 0;; ++picture) {
            if (picture == stop_at) assert(time > 1.5f && time < 1.625f), held.stop();
            time += Refresh, held.update(Refresh);
            const bool cut = stop_at >= 0 && picture >= stop_at;
            by_hand.go(time > 1.5f ? 0.0f : 0.12f,
                       cut             ? 9.0f
                       : time > 1.625f ? 7.0f
                       : time > 1.5f   ? 40.0f
                                       : 3.5f,
                       Refresh);
            if (held.over()) break;
            Pose pose;
            held.show(pose);
            assert(same(pose.tight, by_hand.value));
            least = std::min(least, pose.tight);
        }
        assert(std::fabs(by_hand.value) < 0.0005f && least < -0.001f);
    }
}

// Which eyes an effect is for: every eye when nothing is said, those with shapes, those of some kinds, or both.
constexpr play::Effect for_eyes(play::Fits fits)
{
    return {.name = "for some eyes", .fits = fits, .tracks = effects::afterimage.tracks};
}
constexpr play::Effect ForAll    = for_eyes({});
constexpr play::Effect ForShapes = for_eyes({.shapes = true});
constexpr play::Effect ForMiddle = for_eyes({.least = Level::Mangekyo, .greatest = Level::Eternal});
constexpr play::Effect ForBoth   = for_eyes({.shapes = true, .least = Level::Rinnegan});
void which_eyes()
{
    const play::PlayedAs<ForAll> all;
    const play::PlayedAs<ForShapes> shapes;
    const play::PlayedAs<ForMiddle> middle;
    const play::PlayedAs<ForBoth> both;
    int seen[4] = {};
    for (const EyeDesign& eye : designs()) {
        const bool drawn = !eye.contours.empty(), last = eye.level == Level::Rinnegan;
        assert(all.fits(eye) && shapes.fits(eye) == drawn && both.fits(eye) == (drawn && last));
        assert(middle.fits(eye) == (eye.level == Level::Mangekyo || eye.level == Level::Eternal));
        ++seen[2 * last + drawn];
    }
    assert(seen[1] > 0 && seen[2] > 0 && seen[3] > 0);  // The eyes of the watch ask all of it.
}

// What the compiler refuses: a description that the player could not carry out, or that would never end.
constexpr play::Track with(play::Track track, void (*change)(play::Track&))
{
    change(track);
    return track;
}
static_assert(play::sound(effects::afterimage) && play::sound(effects::heartbeat) && play::sound(BothDescribed) &&
              play::sound(RingPushDescribed));
// A track that can be played: each line below spoils one thing in it.
constexpr const play::Track& Good = effects::afterimage.tracks[0];
static_assert(!play::sound(play::Effect{.name = "nothing"}));
static_assert(!play::sound(play::Effect{.tracks = {Good}}));
static_assert(!play::sound(play::Effect{.name = "", .tracks = {Good}}));
// Its first track follows, and there is none before it.
static_assert(!play::sound(play::Effect{.name = "follows", .tracks = {RingPushDescribed.tracks[1]}}));
// It is for no eye.
static_assert(!play::sound(for_eyes({.least = Level::Eternal, .greatest = Level::Mangekyo})));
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
// A name of the character in the wrong place: a pace that is none, a target that is a pace, and a rest that is none.
static_assert(!play::sound(with(Good, [](play::Track& track) { track.cut_pace = Character::StareNear; })));
static_assert(!play::sound(with(Good,
                                [](play::Track& track) { track.keys.items[0].to.less = Character::SettlePace; })));
static_assert(!play::sound(with(Good, [](play::Track& track) { track.keys.items[1].to.less = Character::StareNear; })));
// A time in paces of a key, before any key has a pace; dice that pick from the larger to the smaller.
static_assert(!play::sound(with(Good, [](play::Track& track) { track.keys.items[1].at.per = Per::Key; })));
static_assert(!play::sound(with(Good, [](play::Track& track) { track.keys.items[0].to.of = {1.0f, 0.8f}; })));
// The lids let go after another effect may follow.
static_assert(!play::sound(with(Good, [](play::Track& track) { track.after.held = track.after.over + 1.0f; })));

}  // namespace

int main()
{
    as_their_classes();
    two_tracks();
    numbers_of_the_character();
    counts_down();
    held_at_rest();
    which_eyes();
    std::puts("ok");
}
