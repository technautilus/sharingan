/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The effects that a file brings, in a build that takes them (engine/play/own.h): the watch as it comes, with its six
// effects, is given others. That a file shows the same as the build of its pack is asked by the tests own_effects_*,
// which compare films. Here is what those cannot see:
//
//   - Which effect a name is, if the file and the build both have one, and what a list of a character makes of it.
//   - The word of the file for the heavy scenes.
//   - The players: five effects at once keep theirs, and are seen in the order of their numbers.
//   - A file of a stranger: whatever is sound may be drawn. The dice write effects with all that a description can say,
//   the
//     eye lives with them and is drawn, and the compiler watches the memory.
//   - The smallest ball that an effect can ask for, with the pattern drawn as tight or as wide as it can be, on any
//   ball
//     of a look: the pattern is still there.
#include "eye_pictures.h"
#include "../main/apps/app_eyes/take_words.h"
#include <cmath>
#include <cstring>

// Whoever gives an eye its looks and its character is the test. They are those of the build, but for the list of
// effects.
namespace {
eyes::Shares listed;
const eyes::Style* look = nullptr;  // Another look than that of the build.
}  // namespace
const eyes::Style& eyes::styles::given(const EyeDesign& eye)
{
    return look ? *look : built(eye);
}
const eyes::Style& eyes::styles::given_pack()
{
    return All[0];
}
const eyes::Habits& eyes::characters::given(const EyeDesign& eye)
{
    return built(eye);
}
const eyes::Shares& eyes::characters::given_shares(const EyeDesign&)
{
    return listed;
}
const eyes::Shares& eyes::characters::given_moves(const EyeDesign& eye)
{
    return built_moves(eye);
}
const eyes::Places& eyes::characters::given_ways(const EyeDesign& eye)
{
    return built_ways(eye);
}

using namespace eyes;
using play::Channel, play::Mix, play::OwnEffect;

namespace {

OwnEffect own(const char* name, play::Effect effect)
{
    effect.name = name;
    need(play::sound(effect), std::string("the effect of the test is sound: ") + name);
    return {effect, 0, play::glows(effect), play::turns(effect)};
}
// An eye as the watch plays it: before every picture it hears that no finger is on the glass. Else it never rests.
struct Shown {
    std::unique_ptr<EyeScreen> screen;
    uint32_t now = 1000;

    void next(Picture* picture = nullptr)
    {
        screen->touch(false, 0, 0, now), now += 17;
        if (picture)
            draw(*screen, *picture);
        else
            screen->update(Refresh);
    }
};

// It goes to `to`, stays for a second, and comes back.
play::Effect simple(Channel channel, float to)
{
    play::Effect effect{.name = "simple"};
    play::Track& track                   = effect.tracks.items[effect.tracks.count++];
    track.keys.items[track.keys.count++] = {.to = {.times = to}, .pace = 20.0f, .held = 1.0f, .back = 20.0f};
    track.outs.items[track.outs.count++] = {channel, channel == Channel::Turn ? Mix::Step : Mix::Add, 1.0f};
    track.cut_pace = 20.0f, track.gone = 0.001f;
    return effect;
}
const EyeDesign& eye_of(const char* file)
{
    return designs()[place_in(Order, file)];
}

void a_name_is_that_of_the_file()
{
    const Effects effects;
    static_assert(Effects::Built == 6 && Effects::Count == Effects::Built + MostOwnEffects);
    need(Effects::Leans && Effects::Dims && Effects::Widens,
         "one of a file may move the lids, take light from the iris, and move the pupil");
    const int glow = place_in(EYES_TEXT(EYES_EFFECTS), "Glow"), blood = place_in(EYES_TEXT(EYES_EFFECTS), "Blood");
    const Listed list[]  = {{"Glow", 3}, {"Mine", 2}, {"Blood", 1, 4}, {"Nobody's"}};
    const Listed every[] = {{"every"}};

    take_effects({}, false, At30::Never);
    need(effects.named("Mine") == Effects::None && effects.named("glow") == glow,
         "without a file the build has its own");
    Shares shares = play::shares_given(list);
    need(shares.share[glow] == 3 && shares.share[blood] == 1 && shares.closes_of[blood] == 4, "and a list means them");
    need(shares.first == glow, "and the first of it is the signature");
    shares = play::shares_given(every);
    for (int i = 0; i < Effects::Count; ++i)
        need(shares.share[i] == (i < Effects::Built), "every is each of the build");
    for (int i = Effects::Built; i < Effects::Count; ++i)
        need(!effects.fits(i, eye_of("itachi")) && effects[i].over() && !effects[i].glows() && !effects[i].turns() &&
                 effects[i].closes() == 0 && !effects[i].joins() && !*effects[i].name(),
             "a number that nobody has is no effect");

    std::vector<OwnEffect> mine{own("Mine", simple(Channel::Split, 0.1f)), own("Glow", simple(Channel::Glow, 0.5f)),
                                own("Spin", simple(Channel::Turn, 1.0f))};
    mine[0].tags = 1;
    take_effects(mine, true, At30::Never);
    const int first = Effects::Built;
    need(effects.named("Mine") == first && effects.named("Glow") == first + 1 && effects.named("Spin") == first + 2,
         "the effects of a file have the numbers behind those of the build");
    need(effects.named("glow") == first + 1, "the file has one of that name, so it stands for that of the build");
    need(effects.named("blood") == blood, "and what only the build has is still there");
    shares = play::shares_given(list);
    need(shares.share[first] == 2 && shares.share[first + 1] == 3 && shares.share[glow] == 0 &&
             shares.share[blood] == 1 && shares.closes_of[blood] == 4,
         "a list means those of the file first, and then those of the build");
    need(shares.first == first + 1, "and so does its first name, the signature of the eye");
    shares = play::shares_given(every);
    for (int i = 0; i < Effects::Count; ++i)
        need(shares.share[i] == (i >= first && i < first + 3),
             "every is each effect of the file, and none of the build");
    need(shares.every, "and is told apart from a list");
    need(effects[first + 1].glows() && !effects[first].glows() && effects[first + 2].turns() && !effects[first].turns(),
         "what is asked of an effect is asked of its description");
    const EyeDesign &still = eye_of("itachi"), carries = [&] {
        EyeDesign eye = still;
        eye.tags      = 3;
        return eye;
    }();
    EyeDesign bare = still;
    bare.tags      = 2;
    need(effects[first].fits(carries) && !effects[first].fits(bare), "an effect asks for its tags");

    take_effects({}, true, At30::Never);
    shares = play::shares_given(every);
    for (int i = 0; i < Effects::Count; ++i) need(shares.share[i] == 0, "a file that says it has no effect has none");
}

void the_file_says_which_scenes_are_slow()
{
    for (const At30 word : {At30::Never, At30::Heavy, At30::Always}) {
        const std::vector<OwnEffect> mine{own("Mine", simple(Channel::Split, 0.1f))};
        take_effects(mine, true, word);
        Shown shown{std::make_unique<EyeScreen>(0)};
        EyeScreen& screen = *shown.screen;
        for (int i = 0; i < 200; ++i) shown.next();
        need(!screen.life().heavy(), "an eye that rests is nothing heavy");
        need(screen.at30() == (word == At30::Always), "at rest only a file that always has 30 has them");
        need(screen.cast(int8_t(Effects::Built)), "it takes a wish");
        for (int i = 0; i < 20; ++i) shown.next();
        need(screen.life().heavy() && screen.at30() == (word != At30::Never),
             "and its power has them as the file says");
    }
    take_effects({}, false, At30::Always);
    need(play::own_effects().at_30 == At30::EYES_AT_30, "a file without effects leaves the word to the build");
}

void five_have_a_player()
{
    std::vector<OwnEffect> mine;
    static const char* const Names[] = {"A", "B", "C", "D", "E", "F", "G"};
    for (int i = 0; i < 7; ++i) mine.push_back(own(Names[i], simple(Channel::Split, 0.02f * float(i + 1))));
    take_effects(mine, true, At30::Never);
    const auto shown = [&](const Effects& effects) {
        Pose pose;
        effects.show(pose);
        return pose.split;
    };
    Effects effects;
    Dice dice(1);
    const Cue cue{eye_of("itachi"), 1.0f};
    const int first = Effects::Built;
    // One runs, and four are planned before the first of them begins.
    effects[first + 6].plan(cue, dice), effects.begin(first + 6), effects.update(0.5f);
    for (const int which : {3, 0, 5, 1}) effects[first + which].plan(cue, dice);
    need(std::fabs(shown(effects) - 0.14f) < 0.001f, "what runs goes on while others are planned");
    for (const int which : {3, 0, 5, 1}) effects.begin(first + which);
    effects.update(0.5f);
    for (int which = 0; which < 7; ++which)
        need(effects[first + which].over() == (which == 2 || which == 4), "five are seen at once, each by itself");
    need(std::fabs(shown(effects) - 0.02f * (4 + 1 + 6 + 2 + 7)) < 0.001f, "and each has its own numbers");
    // The first one ends, and another gets its place. What is asked for again keeps its own.
    for (int i = 0; i < 40; ++i) effects.update(Refresh);
    need(effects[first + 6].over() && !effects[first + 3].over(), "the first of them is over before the others");
    const Effects copy = effects;
    need(shown(copy) == shown(effects), "a copy shows the same");
    effects[first + 2].plan(cue, dice);
    for (const int which : {3, 0, 5, 1}) need(!effects[first + which].over(), "nobody that runs loses its player");
    effects.stop();
    for (int i = 0; i < 200; ++i) effects.update(Refresh);
    need(!effects.busy() && copy.busy(), "all of them end, and those of the copy run on");
    // The one that was planned first begins last. It still runs when the others are over, and a new one takes a place
    // of theirs.
    Effects late;
    for (int which = 0; which < 5; ++which) late[first + which].plan(cue, dice);
    for (int which = 1; which < 5; ++which) late.begin(first + which);
    for (int i = 0; i < 59; ++i) late.update(Refresh);
    late.begin(first);
    while (!late[first + 1].over()) late.update(Refresh);
    need(!late[first].over(), "the one that began last still runs");
    late[first + 5].plan(cue, dice);
    need(!late[first].over() && std::fabs(shown(late)) > 0.0f,
         "an effect that runs keeps its player, however long ago it was planned");
}

// Where one effect adds to a number and another takes the larger of the two, the order counts. It is that of the
// numbers, as in a build, whoever was planned first.
void they_are_seen_in_their_order()
{
    play::Effect most                      = simple(Channel::Split, 0.3f);
    most.tracks.items[0].outs.items[0].mix = Mix::Most;
    const std::vector<OwnEffect> mine{own("Adds", simple(Channel::Split, 0.1f)), own("Most", most)};
    take_effects(mine, true, At30::Never);
    Effects effects;
    Dice dice(1);
    const Cue cue{eye_of("itachi"), 1.0f};
    for (const int which : {1, 0})
        effects[Effects::Built + which].plan(cue, dice), effects.begin(Effects::Built + which);
    effects.update(0.5f);
    Pose pose;
    effects.show(pose);
    need(std::fabs(pose.split - 0.3f) < 0.001f,
         "the first one adds, and then the second one takes the larger of the two");
}

// Any description that is sound.
play::Effect thrown(Dice& dice)
{
    const auto pick  = [&](int below) { return int(dice.next() % uint32_t(below)); };
    const auto range = [&](float from, float to) {
        const float one = dice.between(from, to), other = dice.between(from, to);
        return play::Range{std::min(one, other), std::max(one, other)};
    };
    const auto pace   = [&] { return std::exp(dice.between(-1.0f, 5.2f)); };
    const bool motion = pick(8) == 0;  // It is always sound, and most of what has tracks is not.
    for (;;) {
        play::Effect effect{.name = "thrown"};
        if (motion) {
            effect.moves.motion = pick(2) == 0 ? play::Motion::Burst : play::Motion::Flow;
            effect.moves.out    = dice.between(0.01f, 2.0f);
            effect.moves.held   = range(0.0f, 2.0f);
            effect.moves.back   = dice.between(0.01f, 2.0f);
        } else {
            effect.tracks.count = int8_t(1 + pick(play::MostTracks));
        }
        for (int t = 0; t < effect.tracks.count; ++t) {
            play::Track& track = effect.tracks.items[t];
            track.keys.count   = int8_t(1 + pick(4));
            track.outs.count   = int8_t(1 + pick(3));
            const bool turns   = pick(4) == 0;
            for (int o = 0; o < track.outs.count; ++o) {
                play::Out& out = track.outs.items[o];
                out.channel    = turns ? Channel::Turn : play::Channels[std::size_t(pick(int(play::Channels.size())))];
                out.mix        = out.channel == Channel::Turn ? Mix::Step : pick(3) == 0 ? Mix::Most : Mix::Add;
                // As far as this number of the pose may go: so most of them go near to it, and some are refused.
                const play::Reach most = play::limits(out.channel);
                out.times              = turns                               ? dice.between(0.2f, 1.0f)
                                         : most.least < 0.0f && pick(2) == 0 ? most.least
                                                                             : most.greatest;
            }
            track.follows     = t > 0 && pick(3) == 0;
            track.beats       = {1, uint8_t(1 + pick(play::MostPlanned / track.keys.count))};
            track.every.times = dice.between(0.01f, 1.0f);
            const float far   = turns ? 6.0f : 0.9f;
            for (int k = 0; k < track.keys.count; ++k) {
                play::Key& key   = track.keys.items[k];
                key.at.times     = pick(3) == 0 ? 0.0f : dice.between(0.0f, 1.5f);
                key.at.varies    = range(0.5f, 1.5f);
                key.at.per       = pick(4) == 0 ? play::Per::Pace : play::Per::Second;
                key.to.of        = turns ? range(-far, far) : range(0.0f, far);
                key.to.like      = int8_t(k > 0 && pick(4) == 0 ? pick(k) : -1);
                key.to.other_way = uint8_t(turns ? pick(3) : 0);
                key.pace         = pace();
                key.pace_per     = pick(4) == 0 ? play::Per::Pace : play::Per::Second;
                key.held         = pick(2) == 0 ? dice.between(0.0f, 1.0f) : 0.0f;
                key.back         = pick(4) == 0 ? play::Pace(play::Character::SettlePace) : play::Pace(pace());
            }
            play::Key& last = track.keys.items[track.keys.count - 1];
            if (last.held == 0.0f) last.to = {.times = 0.0f};
            track.cut      = pick(4) == 0 ? play::Cut::Finish : play::Cut::Rest;
            track.cut_pace = pace();
            track.gone     = std::exp(dice.between(-9.0f, -3.0f));
        }
        if (play::sound(effect)) return effect;
    }
}

void a_stranger_may_write_what_is_sound(int rounds)
{
    Dice dice(20261228);
    static const char* const Names[] = {"one", "two", "three", "four", "five", "six"};
    const Listed every[]             = {{"every"}};
    Picture picture;
    float most_split = 0.0f, most_turn = 0.0f;
    int casts = 0, together = 0, drawn = 0;
    for (int round = 0; round < rounds; ++round) {
        // An eye that has all of them uses them one after another, and some together.
        std::vector<OwnEffect> mine;
        for (int i = 0; i < 6; ++i) {
            play::Effect effect = thrown(dice);
            if (i > 0 && dice.next() % 3 == 0)
                effect.joins = Names[0];
            else if (i > 0 && dice.next() % 4 == 0)
                effect.closes_of = 2;
            mine.push_back(own(Names[i], effect));
        }
        take_effects(mine, true, At30::Heavy);
        listed        = play::shares_given(every);
        const int eye = int(dice.next() % designs().size());
        Shown shown{std::make_unique<EyeScreen>(eye, dice.next())};
        EyeScreen* const screen = shown.screen.get();
        for (int i = 0; i < 1500; ++i) {
            if (i % 400 == 200) casts += screen->cast(Effects::None);
            if (i == 1100) screen->shake(1.0f);
            if (i == 1160) screen->shake(0.0f);
            if (i == 1480) screen->step(1);
            const bool draws = screen->life().casting() ? i % 9 == 0 : i % 100 == 0;
            shown.next(draws ? &picture : nullptr), drawn += draws;
            const Pose& pose = screen->life().pose();
            for (const float number : {pose.look.x, pose.look.y, pose.upper, pose.lower, pose.glare, pose.near,
                                       pose.tight, pose.split, pose.turn, pose.glow, pose.smile, pose.slant,
                                       pose.negative.from, pose.negative.to, pose.blood.from, pose.blood.to})
                need(std::isfinite(number), "every number of the pose is one");
            need(pose.negative.from >= 0.0f && pose.negative.to <= 1.0f && pose.blood.from >= 0.0f &&
                     pose.blood.to <= 1.0f,
                 "a layer is within its way");
            most_split = std::max(most_split, std::fabs(pose.split)),
            most_turn  = std::max(most_turn, std::fabs(pose.turn));
            int now    = 0;
            for (int which = Effects::Built; which < Effects::Built + 6; ++which)
                now += !screen->life().effects()[which].over();
            together = std::max(together, now);
        }
    }
    std::printf(
        "%d strangers: %d uses of the power, %d pictures, up to %d effects at once. An afterimage %.2f apart, and a "
        "turn of %.2f in one picture\n",
        rounds, casts, drawn, together, double(most_split), double(most_turn));
    need(together >= 3 && casts > 2 * rounds, "the eyes use them, and several at once");
}

// Which part of the iris is black, on the ball of this pose. Rows of the iris whose numbers do not fit have no shapes.
// On a ball that is turned far aside it is up to a fifth more or less than from the front: some of the iris is hidden.
float black(PosedEye& eye, const Pose& pose, Picture& picture)
{
    eye.draw(pose, picture);
    Eyeball ball;
    if (look) ball.wear(*eye.lids);
    ball.set({.x      = pose.look.x,
              .y      = pose.look.y,
              .near   = pose.near,
              .tight  = pose.tight,
              .larger = look ? styles::larger(*look) : 0.0f});
    const float unit = 1.0f / (Radius * pattern_size());
    int all = 0, dark = 0;
    for (int y = 0; y < ScreenSize; ++y)
        for (int x = 0; x < ScreenSize; ++x)
            if (ball.seen((x + 0.5f - Radius) * unit, (y + 0.5f - Radius) * unit) < 0.8f * 0.8f)
                ++all, dark += brightness(picture[y * ScreenSize + x]) < 8;
    need(all > 500, "the iris is on the screen");
    return float(dark) / float(all);
}

void the_smallest_ball_has_its_pattern()
{
    const auto picture   = std::make_unique<Picture>();
    int poses            = 0;
    float least          = 1.0f;
    const EyeDesign& eye = designs()[3];
    // The ball of the build, and the most that a pack file may say of one. Then an eye that is as small beside its
    // pack as one may be.
    Style strange     = styles::All[0];
    strange.ball_deep = 1.0f, strange.ball_most = 0.95f;
    for (const float size : {0.0f, 1.0f, styles::OwnSizeLeast}) {
        for (const float bowl : {-0.5f, 0.0f, 0.5f}) {
            strange.iris_size = styles::All[0].iris_size * std::max(size, styles::OwnSizeLeast);
            if (size == 1.0f) strange.iris_size = styles::All[0].iris_size;
            strange.ball_bowl = bowl;
            look              = size == 0.0f ? nullptr : &strange;
            PosedEye posed(eye);
            posed.bare = true;
            for (const float tight : {TightBounds.least, 0.0f, TightBounds.greatest}) {
                const float whole = black(posed, {.white = 1.0f, .near = 0.0f, .tight = tight}, *picture);
                for (const float near : {-0.4f, -0.45f, NearBounds.least}) {
                    for (const Look to :
                         {Look{}, Look{0.45f, 0.0f}, Look{-0.3f, 0.3f}, Look{0.0f, -0.5f}, Look{0.9f, 0.2f}}) {
                        const float part =
                            black(posed, {.look = to, .white = 1.0f, .near = near, .tight = tight}, *picture);
                        least = std::min(least, part / whole), ++poses;
                        need(part > 0.75f * whole && part < 1.25f * whole,
                             "a small ball has its pattern: size " + std::to_string(size) + ", bowl " +
                                 std::to_string(bowl) + ", tight " + std::to_string(tight) + ", near " +
                                 std::to_string(near) + ", look " + std::to_string(to.x) + " " + std::to_string(to.y));
                    }
                }
            }
        }
    }
    look = nullptr;
    std::printf("%d poses of a small ball have their pattern: %.2f of it at least\n", poses, least);
}

}  // namespace

int main(int count, char** arguments)
{
    a_name_is_that_of_the_file();
    the_file_says_which_scenes_are_slow();
    five_have_a_player();
    they_are_seen_in_their_order();
    the_smallest_ball_has_its_pattern();
    a_stranger_may_write_what_is_sound(count > 1 ? std::atoi(arguments[1]) : 60);
}
