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
using play::Channel, play::Character, play::Cut, play::Mix, play::Per;

namespace {

// Whether a description breaks this rule, and is refused for it and for nothing else before.
constexpr bool breaks(const play::Track& track, std::string_view rule)
{
    const char* const is = play::broken(track);
    return is != nullptr && is == rule;
}
constexpr bool breaks(const play::Effect& effect, std::string_view rule, int track = -1)
{
    const play::Broken is = play::broken(effect);
    return is && is.rule == rule && is.track == track;
}

// Both of them at once, as two tracks of one effect.
constexpr play::Effect BothDescribed = {
    .name   = "both",
    .tracks = {effects::afterimage.tracks[0], effects::heartbeat.tracks[0]},
};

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
    const EyeDesign& eye = eye_of(kinds::Tomoe);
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
    std::printf("%s: %ld uses, %ld pictures, each as it must be\n", what, count, pictures);
}

void as_their_classes()
{
    by_hand::Afterimage afterimage;
    by_hand::Heartbeat heartbeat;
    Afterimage afterimage_played;
    Heartbeat heartbeat_played;
    by_hand::RingPush ring_push;
    RingPush ring_push_played;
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
        const EyeDesign& eye = eye_of(kinds::Tomoe);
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
constexpr play::Effect on_top(Channel channel, play::Amount to, play::Pace back)
{
    return {.name   = "on top of the stare",
            .tracks = {{.keys     = {{.to = to, .pace = 40.0f, .held = 0.15f, .back = back}},
                        .outs     = {{channel}},
                        .cut_pace = back,
                        .gone     = 0.0005f,
                        .after    = {.held = 0.3f, .over = 0.6f, .left = 0.6f}}}};
}
constexpr play::Effect NearNamed    = on_top(Channel::Near, {.times = 0.12f, .less = Character::StareNear}, Character::SettlePace);
constexpr play::Effect NearWritten  = on_top(Channel::Near, {.times = 0.12f - feel::StareNear}, feel::SettlePace);
constexpr play::Effect TightNamed   = on_top(Channel::Tight, {.times = 0.16f, .less = Character::StareTight}, Character::SettlePace);
constexpr play::Effect TightWritten = on_top(Channel::Tight, {.times = 0.16f - feel::StareTight}, feel::SettlePace);
// Two numbers of the pose that get the same value, each less what the stare has done to it.
constexpr play::Effect both_less(play::Out near, play::Out tight)
{
    return {.name   = "each less its stare",
            .tracks = {{.keys     = {{.to = {.of = {0.8f, 1.0f}}, .pace = 3.0f, .held = 0.5f, .back = 9.0f}},
                        .outs     = {near, tight},
                        .cut_pace = 20.0f,
                        .gone     = 0.005f,
                        .after    = {.held = 0.3f, .over = 0.6f, .left = 0.6f}}}};
}
constexpr play::Effect OutsNamed   = both_less({Channel::Near, Mix::Add, -0.25f, Character::StareNear},
                                               {Channel::Tight, Mix::Add, 0.165f, Character::StareTight});
constexpr play::Effect OutsWritten = both_less({Channel::Near, Mix::Add, -0.25f - feel::StareNear},
                                               {Channel::Tight, Mix::Add, 0.165f - feel::StareTight});
void numbers_of_the_character()
{
    play::PlayedAs<OutsNamed> outs;
    play::PlayedAs<OutsWritten> outs_written;
    play::PlayedAs<NearNamed> near;
    play::PlayedAs<NearWritten> near_written;
    play::PlayedAs<TightNamed> tight;
    play::PlayedAs<TightWritten> tight_written;
    uses("names of the character", [&](uint32_t seed, float pace, float step, int stop_at) {
        return beside(near_written, near, seed, pace, step, stop_at) +
               beside(tight_written, tight, seed, pace, step, stop_at) +
               beside(outs_written, outs, seed, pace, step, stop_at);
    });
}

// How long it takes yet: a track that a cut sends to rest counts the seconds down, from its beginning and from the cut.
void counts_down()
{
    play::PlayedAs<NearNamed> near;
    for (const int stop_at : {-1, 3, 12, 30}) {
        Dice dice(1);
        const Times times = near.plan({eye_of(kinds::Tomoe), 5.6f}, dice);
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
        held.plan({eye_of(kinds::Tomoe), 5.6f}, dice), held.begin();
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

// Which eyes an effect is for: every eye when nothing is said, those with shapes, those with a white or without one, those
// that carry some tags, or several of these.
constexpr play::Effect for_eyes(play::Fits fits)
{
    return {.name = "for some eyes", .fits = fits, .tracks = effects::afterimage.tracks};
}
constexpr play::Effect ForAll    = for_eyes({});
constexpr play::Effect ForShapes = for_eyes({.shapes = true});
constexpr play::Effect ForWhite  = for_eyes({.white = 1});
constexpr play::Effect ForBoth   = for_eyes({.shapes = true, .white = 0});
constexpr play::Effect ForTag    = for_eyes({.tags = "bleeds"});
constexpr play::Effect ForTags   = for_eyes({.tags = "bleeds, kamui"});
constexpr play::Effect ForAlien  = for_eyes({.tags = "unheard_of"});  // The pack does not list this word.
void which_eyes()
{
    const play::PlayedAs<ForAll> all;
    const play::PlayedAs<ForShapes> shapes;
    const play::PlayedAs<ForWhite> white;
    const play::PlayedAs<ForBoth> both;
    const play::PlayedAs<ForTag> tag;
    const play::PlayedAs<ForTags> tags;
    const play::PlayedAs<ForAlien> alien;
    int seen[4] = {}, tagged = 0;
    for (const EyeDesign& eye : designs()) {
        const bool drawn = !eye.contours.empty(), last = !eye.white;
        assert(all.fits(eye) && shapes.fits(eye) == drawn && both.fits(eye) == (drawn && last));
        assert(white.fits(eye) == eye.white);
        assert(tag.fits(eye) == ((eye.tags & tags_of("bleeds")) != 0) && !alien.fits(eye));
        EyeDesign more = eye;
        more.tags      = tags_of("bleeds, kamui, unheard_of");
        assert(!tags.fits(eye) && tags.fits(more) && tag.fits(more) && !alien.fits(more));
        tagged += tag.fits(eye);
        ++seen[2 * last + drawn];
    }
    assert(seen[1] > 0 && seen[2] > 0 && seen[3] > 0 && tagged > 0 && tagged < int(designs().size()));  // The eyes of the watch ask all of it.
}

// A track with something changed in it.
constexpr play::Track with(play::Track track, void (*change)(play::Track&))
{
    change(track);
    return track;
}

// One time in so many a value goes to the other side of rest, and is there what it is on this side: the dice are
// thrown once more for that, after the target. It comes back from there as softly, also when it is cut short.
constexpr play::Effect OneSide  = {.name   = "one side",
                                   .tracks = {with(effects::afterimage.tracks[0], [](play::Track& track) {
                                      track.outs = {{Channel::Near, Mix::Add, 0.75f}};
                                  })}};
constexpr play::Effect TwoSides = {
    .name   = "two sides",
    .tracks = {with(OneSide.tracks[0], [](play::Track& track) { track.keys.items[0].to.other_way = 4; })}};

void other_way()
{
    play::PlayedAs<OneSide> one;
    play::PlayedAs<TwoSides> two;
    constexpr play::Time Held = OneSide.tracks[0].keys[1].at;
    constexpr float HeldFrom  = Held.times * Held.varies.from;
    int count = 0, turned = 0;
    uses("two sides", [&](uint32_t use, float pace, float step, int stop_at) {
        const EyeDesign& eye = eye_of(kinds::Tomoe);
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
            alike = alike && (pictures + 1) * step < HeldFrom;
            if (alike) assert(pose_two.near == (round ? -pose.near : pose.near));
            // Never a jump, also at the end: what is left when it is over is less than nobody sees.
            if (two.over()) assert(std::fabs(last) < 3.0f * OneSide.tracks[0].gone);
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
        const EyeDesign& eye = eye_of(kinds::Tomoe);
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
        const Times times = settling.plan({eye_of(kinds::Tomoe), pace}, dice);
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
    settling.plan({eye_of(kinds::Tomoe), 1.0f}, dice);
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
static_assert(play::sound(effects::afterimage) && play::sound(effects::heartbeat) && play::sound(BothDescribed) &&
              play::sound(effects::ring_push));
// A track that can be played: each line below spoils one thing in it.
constexpr const play::Track& Good = effects::afterimage.tracks[0];
static_assert(breaks(play::Effect{.name = "nothing"}, "an effect has a track or a motion"));
static_assert(breaks(play::Effect{.tracks = {Good}}, "an effect has a name"));
static_assert(breaks(play::Effect{.name = "", .tracks = {Good}}, "an effect has a name"));
// Its first track follows, and there is none before it.
static_assert(breaks(play::Effect{.name = "follows", .tracks = {effects::ring_push.tracks[1]}},
                     "the first track follows none", 0));
// It asks for a white in a way that there is not. A tag that the pack does not list is sound: the effect may be for others.
static_assert(breaks(for_eyes({.white = 2}), "an effect is for eyes with a white, without, or both") &&
              breaks(for_eyes({.white = -2}), "an effect is for eyes with a white, without, or both") &&
              play::sound(ForAlien));
// It has no key, or nothing to write.
static_assert(breaks(with(Good, [](play::Track& track) { track.keys = {}; }), "a track has a key"));
static_assert(breaks(with(Good, [](play::Track& track) { track.outs = {}; }), "a track has an out"));
// It never comes to rest: its last key sends it somewhere, and does not let it go back.
static_assert(breaks(with(Good, [](play::Track& track) { track.keys = {track.keys[0]}; }),
                     "a track comes to rest: its last key is held or goes to 0, and each key if a cut lets it finish"));
// Cut short after its first key it would stay where that sends it: no other key comes that lets it go.
static_assert(breaks(with(Good, [](play::Track& track) { track.cut = play::Cut::Finish; }),
                     "a track comes to rest: its last key is held or goes to 0, and each key if a cut lets it finish"));
// At rest it is never over.
static_assert(breaks(with(Good, [](play::Track& track) { track.gone = 0.0f; }),
                     "a track has a size above 0 at which it counts as gone"));
// Cut short, it has no pace to go to rest at.
static_assert(breaks(with(Good, [](play::Track& track) { track.cut_pace = 0.0f; }),
                     "a track that a cut sends to rest has a pace for it"));
// More beats than the player has room for, and beats that all begin at once.
static_assert(breaks(with(Good, [](play::Track& track) { track.beats = {1, 5}, track.every = {.times = 1.0f}; }),
                     "all beats of a track have 8 keys together at most"));
static_assert(breaks(with(Good, [](play::Track& track) { track.beats = {1, 2}; }), "there is time between two beats"));
static_assert(breaks(with(Good, [](play::Track& track) { track.beats = {3, 2}, track.every = {.times = 1.0f}; }),
                     "beats go from 1 or more up"));
// A key that goes at no pace, that follows a key which comes after it, or that is held and has no way back.
static_assert(breaks(with(Good, [](play::Track& track) { track.keys.items[0].pace = 0.0f; }),
                     "a key has a pace above 0, and not in that of a key"));
static_assert(breaks(with(Good, [](play::Track& track) { track.keys.items[0].to.like = 0; }),
                     "a key is like an earlier one of its track"));
static_assert(breaks(with(Good, [](play::Track& track) { track.keys.items[0].held = 0.1f; }),
                     "a key that is held has a pace for its way back"));
// A name of the character in the wrong place: a pace that is none, a target or a part that is a pace, a rest that is
// none, and a target that may lie on the side of rest where the stare has done nothing.
static_assert(breaks(with(Good, [](play::Track& track) { track.cut_pace = Character::StareNear; }),
                     "a track that a cut sends to rest has a pace for it"));
static_assert(breaks(with(Good, [](play::Track& track) { track.keys.items[0].to.less = Character::SettlePace; }),
                     "a key takes the stare off only in a track with one out that adds the value as it is"));
static_assert(breaks(with(Good, [](play::Track& track) { track.outs.items[0].less = Character::SettlePace; }),
                     "an out takes off what the stare does to its own number, and only if it adds"));
constexpr const play::Track& Near = NearNamed.tracks[0];
static_assert(play::sound(Near) && play::sound(TightNamed) && play::sound(OutsNamed));
static_assert(breaks(with(Near, [](play::Track& track) { track.keys.items[0].to.other_way = 2; }),
                     "a key that takes the stare off goes to one side only"));
static_assert(breaks(with(Near,
                          [](play::Track& track) {
                              track.keys = {track.keys[0],
                                            {.at = {1.0f}, .to = {.of = {0.0f, 0.0f}, .less = Character::StareNear}}};
                          }),
                     "a track comes to rest: its last key is held or goes to 0, and each key if a cut lets it finish"));
// What the stare has done is taken off a target that is not what the pose gets: a part of it, the larger of two, one
// that two numbers get, one that the out takes it off again, or another number than the stare has moved by this name.
static_assert(breaks(with(Near, [](play::Track& track) { track.outs.items[0].times = 0.5f; }),
                     "a key takes the stare off only in a track with one out that adds the value as it is"));
static_assert(breaks(with(Near, [](play::Track& track) { track.outs.items[0].mix = Mix::Most; }),
                     "a key takes the stare off only in a track with one out that adds the value as it is"));
static_assert(breaks(with(Near, [](play::Track& track) { track.outs = {{Channel::Near}, {Channel::Glow}}; }),
                     "a key takes the stare off only in a track with one out that adds the value as it is"));
static_assert(breaks(with(Near, [](play::Track& track) { track.outs.items[0].less = Character::StareNear; }),
                     "a key takes the stare off only in a track with one out that adds the value as it is"));
static_assert(breaks(with(Near, [](play::Track& track) { track.outs = {{Channel::Tight}}; }),
                     "a key takes off what the stare does to its own number"));
static_assert(breaks(with(Near, [](play::Track& track) { track.outs = {{Channel::Glow}}; }),
                     "a key takes off what the stare does to its own number"));
// The same for an out that takes it off: one that does not add, and another number of the pose.
constexpr const play::Track& Outs = OutsNamed.tracks[0];
static_assert(breaks(with(Outs, [](play::Track& track) { track.outs.items[0].mix = Mix::Most; }),
                     "an out takes off what the stare does to its own number, and only if it adds"));
static_assert(breaks(with(Outs, [](play::Track& track) { track.outs.items[0].less = Character::StareTight; }),
                     "an out takes off what the stare does to its own number, and only if it adds"));
static_assert(breaks(with(Outs, [](play::Track& track) { track.outs.items[1].channel = Channel::Split; }),
                     "an out takes off what the stare does to its own number, and only if it adds"));
// A time in paces of a key, before any key has a pace; dice that pick from the larger to the smaller.
static_assert(breaks(with(Good, [](play::Track& track) { track.keys.items[1].at.per = Per::Key; }),
                     "a key comes at 0 or later, and not in the pace of a key"));
static_assert(breaks(with(Good, [](play::Track& track) { track.keys.items[0].to.of = {1.0f, 0.8f}; }),
                     "what the dice give goes from the smaller to the larger"));
// A turn that is the value itself, and not its steps: it would turn on and on.
static_assert(breaks(with(Good, [](play::Track& track) { track.outs = {{Channel::Turn, Mix::Add, 1.0f}}; }),
                     "a turn goes by steps, and nothing else does"));
static_assert(play::sound(with(Good, [](play::Track& track) { track.outs = {{Channel::Turn, Mix::Step, 1.0f}}; })));
// The steps of a place: it would flicker.
static_assert(breaks(with(Good, [](play::Track& track) { track.outs = {{Channel::Split, Mix::Step, 1.0f}}; }),
                     "a turn goes by steps, and nothing else does"));
static_assert(breaks(with(Good, [](play::Track& track) { track.outs = {{Channel::Near, Mix::Step, 0.1f}}; }),
                     "a turn goes by steps, and nothing else does"));
static_assert(breaks(with(Good, [](play::Track& track) { track.outs = {{Channel::Tight, Mix::Step, 0.1f}}; }),
                     "a turn goes by steps, and nothing else does"));
static_assert(breaks(with(Good, [](play::Track& track) { track.outs = {{Channel::Glow, Mix::Step, 0.1f}}; }),
                     "a turn goes by steps, and nothing else does"));
// What settles is one key from the beginning on: not a second one, no later moment, no way back. It has its own end,
// which nothing cuts short. And it is seen by its steps, because where it ends is no rest.
constexpr const play::Track& Once = Settling.tracks[0];
static_assert(breaks(with(Once, [](play::Track& track) { track.keys = {track.keys[0], track.keys[0]}; }),
                     "what settles is one key, at once, and not held"));
static_assert(breaks(with(Once, [](play::Track& track) { track.keys = {Good.keys[1], track.keys[0]}; }),
                     "a track comes to rest: its last key is held or goes to 0, and each key if a cut lets it finish"));
static_assert(breaks(with(Once, [](play::Track& track) { track.beats = {2, 2}, track.every = {.times = 1.0f}; }),
                     "what settles is one key, at once, and not held"));
static_assert(breaks(with(Once, [](play::Track& track) { track.keys.items[0].at.times = 0.1f; }),
                     "what settles is one key, at once, and not held"));
static_assert(breaks(with(Once,
                          [](play::Track& track) { track.keys.items[0].held = 0.1f, track.keys.items[0].back = 1.0f; }),
                     "what settles is one key, at once, and not held"));
static_assert(breaks(with(Once, [](play::Track& track) { track.cut = Cut::Rest, track.cut_pace = 20.0f; }),
                     "what settles has its own end, and no cut"));
static_assert(breaks(with(Once, [](play::Track& track) { track.gone = 0.1f; }),
                     "what settles has its own end, and no cut"));
static_assert(breaks(with(Once, [](play::Track& track) { track.outs = {{Channel::Glow, Mix::Most, 1.0f}}; }),
                     "what settles is seen by its steps"));
// Its end is that of the curve: a description cannot say that nothing is left sooner, or count that in seconds.
static_assert(breaks(with(Once, [](play::Track& track) { track.after.left = 6.0f; }),
                     "of what settles nothing is left after 8, in the pace of its key"));
static_assert(breaks(with(Once, [](play::Track& track) { track.after.per = Per::Second; }),
                     "of what settles nothing is left after 8, in the pace of its key"));
// It goes with no other track: neither follows the other.
constexpr play::Track After = with(Good, [](play::Track& track) { track.follows = true; });
constexpr play::Track Later = with(Once, [](play::Track& track) { track.follows = true; });
static_assert(play::sound(play::Effect{.name = "two", .tracks = {Once, Good}}));
// It may join another effect: not itself, not nothing, and not if it closes the power.
static_assert(play::sound(play::Effect{.name = "one", .tracks = {Good}, .joins = "two"}));
static_assert(breaks(play::Effect{.name = "one", .tracks = {Good}, .joins = "one"},
                     "an effect does not go with itself"));
static_assert(breaks(play::Effect{.name = "one", .tracks = {Good}, .joins = ""},
                     "what an effect goes with has a name"));
static_assert(breaks(play::Effect{.name = "one", .tracks = {Good}, .closes_of = 3, .joins = "two"},
                     "what closes the power goes with no other effect"));
static_assert(breaks(play::Effect{.name = "two", .tracks = {Once, After}},
                     "what settles follows no track, and none follows it", 1));
static_assert(breaks(play::Effect{.name = "two", .tracks = {Good, Later}},
                     "what settles follows no track, and none follows it", 1));
static_assert(breaks(with(Good, [](play::Track& track) { track.keys.items[1].curve = play::Curve::Settle; }),
                     "only the first key of a track can settle"));
// The lids let go after another effect may follow. What comes after the last key is counted in the pace of the eye.
static_assert(breaks(with(Good, [](play::Track& track) { track.after.held = track.after.over + 1.0f; }),
                     "after its last key a track is held for 0 or more, and is over then or later"));
static_assert(breaks(with(Good, [](play::Track& track) { track.after.per = Per::Pace; }),
                     "what comes after the last key is in seconds or in the pace of that key"));
// Beats that go back in time, a key that is held for less than nothing, and a tag that is asked for twice.
static_assert(breaks(with(Good, [](play::Track& track) { track.every.times = -1.0f; }),
                     "the time between two beats is 0 or more, and not in the pace of a key"));
static_assert(breaks(with(Good, [](play::Track& track) { track.keys.items[0].held = -0.1f; }),
                     "a key is held for 0 seconds or more"));
static_assert(breaks(for_eyes({.tags = "sings, sings"}),
                     "the tags that an effect asks for are words, each there once"));
// The second track is the one that breaks it.
static_assert(breaks(play::Effect{.name   = "two",
                                  .tracks = {Good, with(Good, [](play::Track& track) { track.keys = {}; })}},
                     "a track has a key", 1));

// How often it closes a use of the power is a number of the description. Without it, it is none of those that do.
constexpr play::Effect ClosingDescribed = {.name = "closing", .tracks = {Good}, .closes_of = 5};
void closing()
{
    assert(play::PlayedAs<ClosingDescribed>().closes() == 5 && Afterimage().closes() == 0);
}

}  // namespace

int main()
{
    as_their_classes();
    two_tracks();
    numbers_of_the_character();
    counts_down();
    held_at_rest();
    which_eyes();
    closing();
    other_way();
    step_by_step();
    settles();
    std::puts("ok");
}
