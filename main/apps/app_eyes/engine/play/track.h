/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include "../model/words.h"
#include <array>
#include <cstdint>
#include <initializer_list>
#include <limits>
#include <string_view>

// What the description of an effect is made of. A description is a constant: numbers and names, and no code.
// played.h carries it out, and effects/glow.h is one.
//
// An effect is one or more tracks. A track is a value that rests at zero and follows its keys: from its moment on, a
// key sends the value to a target at a pace, through the spring that the lids use (engine/model/soft.h). Its outs say
// which numbers of the pose get the value. Two tracks are two effects at once, or one movement if the second follows
// the first.
//
// The words of a description (the seven lists of names below, from Channel to Motion) have numbers, and a pack file
// says them by these. So a number is never given to another word, and a word never changes what it means. A new one
// goes to the end of its list with the next number, and into tests/effects/vocabulary_test.cpp.
namespace eyes::play {

// Which of these words an engine knows, as one number: a pack file says in its head the lowest that it needs, which is
// what words_of() below gives for each word. 1 is all up to Channel::Dark, as no firmware was given out that reads a
// file and does not know those. 2 is Channel::Pupil, and 3 is Ink1 to Ink4. Whoever adds a word after a release makes
// it one more, there and here.
inline constexpr uint32_t Vocabulary = 3;

// A number of the pose that a track can write.
enum class Channel : uint8_t {
    Split = 0,  // The pattern is seen twice, so many radians apart.
    Glow  = 1,  // The eye glows, 0..1.
    Near  = 2,  // The ball is this part nearer.
    Tight = 3,  // Its pattern is drawn together by this part.
    Turn  = 4,  // The pattern turns by itself by this angle in this picture, in radians, clockwise: with Mix::Step.
    // The lids and the look, on top of what the life does with them, and in every style the same: see Lean in
    // engine/model/pose.h. A blink does not add to a lid that is lowered: the one that is further shut counts.
    Upper = 5,  // The upper lid: 0 is where it stands, 1 shut, -1 wide open.
    Lower = 6,  // The lower lid, in the same way.
    LookX = 7,  // The look: from -1, as far to the left as it goes, to 1, to the right.
    LookY = 8,  // And from -1, up, to 1, down. The lids go with it.
    // The faces of the lids. 1 is as far as the character of the eye goes with that face, which may be not at all:
    // Habits::smile_most, laugh_most, worry_most and anger_most.
    Smile = 9,   // The lower lid comes up as cheeks push it. With shut lids the eye laughs.
    Slant = 10,  // The upper lid slants: below 0 the eye is worried, and above 0 angry.
    // The light of the iris goes. The white around it and the halo stay as they are.
    Dim  = 11,  // The whole iris gives this part less light.
    Dark = 12,  // The dark runs from the pupil over the iris: 0 is none of it, and 1 all, up to the rim. An eye without
                // a white has no rim at which it could stop: all of that one gets darker instead.
    // The pupil, in an eye that has a shape for it (Contour::pupil). It keeps its length: below 0 it gets narrower, and
    // is gone at -1, and above 0 it opens, up to a circle at 1.
    Pupil = 13,
    // The shapes that have a colour, in an eye that has this ink (EyeDesign::inks): 0 is their colour as it is drawn,
    // and 1 the one that they have when they are lit.
    Ink1 = 14,
    Ink2 = 15,
    Ink3 = 16,
    Ink4 = 17,
};
// All of them.
inline constexpr std::array Channels{Channel::Split, Channel::Glow,  Channel::Near,  Channel::Tight, Channel::Turn,
                                     Channel::Upper, Channel::Lower, Channel::LookX, Channel::LookY, Channel::Smile,
                                     Channel::Slant, Channel::Dim,   Channel::Dark,  Channel::Pupil, Channel::Ink1,
                                     Channel::Ink2,  Channel::Ink3,  Channel::Ink4};
// Whether it is the lids, their faces or the look, which the life puts into the pose.
constexpr bool leans(Channel channel)
{
    return channel >= Channel::Upper && channel <= Channel::Slant;
}
// Whether it takes light from the iris.
constexpr bool dims(Channel channel)
{
    return channel == Channel::Dim || channel == Channel::Dark;
}
// The vocabulary that has this word.
constexpr uint32_t words_of(Channel channel)
{
    return channel >= Channel::Ink1 ? 3 : channel >= Channel::Pupil ? 2 : 1;
}
// Whether it narrows or opens the pupil.
constexpr bool widens(Channel channel)
{
    return channel == Channel::Pupil;
}
// Which ink of the eye it lights up, counted from 1, or 0.
constexpr int ink_of(Channel channel)
{
    return channel >= Channel::Ink1 && channel <= Channel::Ink4 ? int(channel) - int(Channel::Ink1) + 1 : 0;
}
static_assert(ink_of(Channel::Ink4) == MostInks);

// How the pose gets the value of a track.
enum class Mix : uint8_t {
    Add  = 0,  // On top of what is there.
    Most = 1,  // The larger of the two.
    Step = 2,  // On top of what is there, but only what the value has moved since the last picture: for a number that
               // is a step and not a place. At rest again, all steps together are nothing.
};

// What a time or a pace is counted in.
enum class Per : uint8_t {
    Second = 0,  // Seconds, and for a pace 1 / seconds.
    Pace   = 1,  // The pace of the eye in this use of its power: the stronger the eye, the more slowly it does things.
    Key    = 2,  // The pace of the last key of the track, as it was this time.
};

// What a track does when something cuts the power short.
enum class Cut : uint8_t {
    Rest   = 0,  // Its value goes to rest at once, at the pace `cut_pace`.
    Finish = 1,  // No further key is taken, and what is under way ends as it would by itself.
};

// How a key brings its value to the target.
enum class Curve : uint8_t {
    Spring = 0,  // Through the spring that the lids use. It comes as near as one likes, and is never quite there.
    Settle = 1,  // The way of that spring from rest, but with an end: after SettleEnd times 1 / its pace the value is
                 // there exactly, and the track is over. For a pattern that must lie as it lay: nothing cuts it short.
};
inline constexpr float SettleEnd = 8.0f;

// What a list of a description holds beyond its room. It is declared and nowhere defined: a constant that calls it is
// no constant, and the compiler says so with this name.
void more_than_a_list_of_a_description_holds();

// A few things of one kind: so many at most.
template <typename Item, int Most>
struct List {
    std::array<Item, Most> items{};
    uint8_t count = 0;

    constexpr List() = default;
    constexpr List(std::initializer_list<Item> given)
    {
        if (int(given.size()) > Most) more_than_a_list_of_a_description_holds();
        for (const Item& item : given) items[count++] = item;
    }
    constexpr const Item& operator[](int at) const
    {
        return items[at];
    }
    constexpr const Item* begin() const
    {
        return items.data();
    }
    constexpr const Item* end() const
    {
        return items.data() + count;
    }
};

// What the dice pick from, each time anew. The same twice: nothing is thrown.
struct Range {
    float from = 1.0f, to = 1.0f;
};

// A length of time: so many times what the dice give, in seconds or in 1 / the pace of the eye.
struct Time {
    float times  = 0.0f;
    Range varies = {};
    Per per      = Per::Second;
};

// A number of the character of the eye (characters/), by its name: each character has its own. The power begins with
// the stare, so these are what an effect finds when it begins, and how fast the life takes that back. The three names
// mean just that, wherever a character keeps the numbers: a list of the player's own, and no index of the fields of a
// character (engine/kinds/habits.h). Their numbers are those of the eye that shows the effect.
enum class Character : uint8_t {
    None       = 0,
    StareNear  = 1,  // The ball is this part nearer already,
    StareTight = 2,  // and its pattern is drawn together by this part.
    SettlePace = 3,  // Both go back at this pace, per second.
};

// A pace per second: a number, or that of the character.
struct Pace {
    float number    = 0.0f;
    Character named = Character::None;

    constexpr Pace(float number) : number(number)
    {
    }
    constexpr Pace(Character named) : named(named)
    {
    }
};

// Where a key sends the value: so many times what the dice give, or so many times the target of an earlier key of
// the same beat, which `like` names by its place. And less by what the stare has done already, if that is named: then
// `times` and the dice give the whole of the way, with the stare. That is for a track with one out, which adds the value
// itself. In a new description the out names the stare (Out::less).
struct Amount {
    float times       = 1.0f;
    Range of          = {};
    int8_t like       = -1;
    uint8_t other_way = 0;  // One time in so many the dice turn it round, to the other side of rest. 0: never.
    Character less    = Character::None;
};

struct Key {
    Time at      = {};    // So long after the beginning of its beat. Nothing: at once.
    Amount to    = {};    // The value goes there,
    float pace   = 1.0f;  // at this pace, per second or in paces of the eye.
    Per pace_per = Per::Second;
    float held   = 0.0f;  // Above zero: so many seconds after its moment the value goes back to rest,
    Pace back    = 0.0f;  // at this pace, per second. A key that sends it to rest goes on there at this pace.
    Curve curve  = Curve::Spring;
};

// A number of the pose gets so many times the value.
struct Out {
    Channel channel = Channel::Glow;
    Mix mix         = Mix::Add;
    float times     = 1.0f;
    // Taken off `times`: with the stare, the value 1 comes to `times`. So the dice give a part of the way from where the
    // stare is to there. Only for the number of the pose that the stare has moved by this name, and an out that adds.
    Character less = Character::None;
};

// What a track says about its time, counted from its last key: from when that one is there, if it is held, and else
// from its moment. In seconds, or in 1 / the pace of that key. A cut that sends the track to rest is as good as the end
// of that key: in seconds, the track counts down to `left` from there. One that finishes says `left` until it is over.
struct After {
    float held      = 0.0f;  // The lids hold their pose of the power until here.
    float over      = 0.0f;  // Another effect may follow.
    float left      = 0.0f;  // Nothing of it is seen any more, as it says so before its last key,
    float left_gone = 0.0f;  // and after it, where a track in paces of its key goes by the pace that it has now.
    Per per         = Per::Second;
};

// The keys so many times, one beat after the other: the dice pick a whole number.
struct Beats {
    uint8_t from = 1, to = 1;
};

inline constexpr int MostKeys    = 8;
inline constexpr int MostOuts    = 4;
inline constexpr int MostTracks  = 4;  // One that a description does not have costs the watch no memory while it plays.
inline constexpr int MostPlanned = 8;  // Of the keys of all beats of a track, as the player lays them out for one use.

struct Track {
    // It goes on where the track before it ends: its time begins with the last key of that one, and the two are over
    // together, when less than their `gone` is left of both.
    bool follows             = false;
    Beats beats              = {};
    Time every               = {};  // From the beginning of one beat to that of the next.
    List<Key, MostKeys> keys = {};
    List<Out, MostOuts> outs = {};
    Cut cut                  = Cut::Rest;
    Pace cut_pace            = 0.0f;  // Per second.
    float gone               = 0.0f;  // At rest again, the track is over when less than this is left of its value.
    After after              = {};
};

// Which eyes can show an effect. Nothing said: every eye.
struct Fits {
    bool shapes   = false;  // Only those with shapes in their pattern: rings alone cannot show it.
    int8_t white  = -1;     // 1: only those with a white. 0: only those without one, whose rings go on to the corners.
    // Only those that carry all of these: "glows", or "glows, sings" for both. These are the letters: whoever carries the
    // effect out has their numbers. If the pack that is shown does not have one of the words, that is no eye.
    const char* tags = "";
};

// Whether this eye is one of those. `tags` are the numbers of those.tags in the pack of the eye: asked_in().
constexpr bool fits(const Fits& those, const EyeDesign& eye, uint16_t tags)
{
    return (!those.shapes || !eye.contours.empty()) && (those.white < 0 || eye.white == (those.white > 0)) &&
           has_tags(eye, tags);
}

// How far the tracks of a description take a number of the pose from rest, to both sides: the furthest that any key of a
// track can go, and all tracks together. Where a description names what the stare has done, that is a part of it. An out
// that is the larger of the two (Mix::Most) takes nothing below what is there, and adds nothing to another such out.
struct Reach {
    float least = 0.0f, greatest = 0.0f;
};
constexpr Reach reach(const List<Track, MostTracks>& tracks, Channel channel)
{
    const auto scaled = [](Reach of, float times) {
        return times < 0.0f ? Reach{times * of.greatest, times * of.least} : Reach{times * of.least, times * of.greatest};
    };
    Reach all;
    float most = 0.0f;
    for (const Track& track : tracks) {
        float times = 0.0f;
        for (const Out& out : track.outs)
            if (out.channel == channel && out.mix != Mix::Most) times += out.times;
        Reach value;
        std::array<Reach, MostKeys> keys{};
        for (int at = 0; at < track.keys.count; ++at) {
            const Amount& to = track.keys[at].to;
            Reach& key       = keys[at];
            key              = scaled(to.like >= 0 ? keys[to.like] : Reach{to.of.from, to.of.to}, to.times);
            if (to.other_way > 0) {
                const float far = -key.least > key.greatest ? -key.least : key.greatest;
                key             = {-far, far};
            }
            value = {key.least < value.least ? key.least : value.least,
                     key.greatest > value.greatest ? key.greatest : value.greatest};
        }
        for (const Out& out : track.outs) {
            if (out.channel != channel || out.mix != Mix::Most) continue;
            const float far = scaled(value, out.times).greatest;
            most            = far > most ? far : most;
        }
        value = scaled(value, times);
        all   = {all.least + value.least, all.greatest + value.greatest};
    }
    return {all.least, all.greatest + most};
}
// The furthest that a description turns the pattern away from where it lay, in radians.
constexpr float turned_by(const List<Track, MostTracks>& tracks)
{
    const Reach turn = reach(tracks, Channel::Turn);
    return -turn.least > turn.greatest ? -turn.least : turn.greatest;
}

// Between these a description may take a number of the pose, with what it names of the stare: further than that the
// drawing is not made for. As with every number of a pack, a limit may become wider one day, and never narrower.
constexpr Reach limits(Channel channel)
{
    switch (channel) {
        case Channel::Split:
            return {0.0f, 1.0f};  // Radians.
        case Channel::Glow:
            return {0.0f, 1.0f};
        case Channel::Near:
            return {-0.5f, 0.3f};  // Half as large, and by three tenths larger.
        case Channel::Tight:
            return {-0.2f, 0.2f};  // Up to here the drawing is right to a quarter of a pixel.
        case Channel::Upper:
        case Channel::Lower:
        case Channel::LookX:
        case Channel::LookY:
        case Channel::Slant:
        case Channel::Pupil:
            return {-1.0f, 1.0f};  // All of the way.
        case Channel::Smile:
            return {0.0f, 1.0f};
        case Channel::Dim:
            return {0.0f, 0.9f};  // Of an eye that is rings up to the corners nothing would be left at 1.
        case Channel::Dark:
        case Channel::Ink1:
        case Channel::Ink2:
        case Channel::Ink3:
        case Channel::Ink4:
            return {0.0f, 1.0f};
        case Channel::Turn:
            break;
    }
    return {-12.6f, 12.6f};  // Radians: twice around.
}

// So far a pattern only trembles, in radians. An effect that turns it further is not for an eye whose character
// says that its pattern does not turn (Habits::turns): nobody has to say so of an effect. This number, and the way in
// which turned_by() counts, decide which effects an eye shows: a pack is made with them in mind, so they are a part of
// what a description means, and neither ever changes.
inline constexpr float Tremble = 0.1f;

// A motion of the engine, for what no keys can say: its time belongs to how its layer is drawn and to the refresh of
// the panel. The engine knows its way, and which number of the pose it writes. moved.h carries it out.
enum class Motion : uint8_t {
    None  = 0,
    Burst = 1,  // Out and back: the ring of the negative bursts out to the rim of the screen, and then the picture
                // comes back the same way, from the middle. See Zone::burst().
    Flow = 2,  // Down and off: blood runs from the lower lid to the rim of the screen, hangs there, and runs off. Both
               // of its ends go evenly, and one that is cut short runs on while the last of it follows, and faster.
};

// A motion and its numbers, all in seconds. It comes, stays for a while, and leaves.
struct Moves {
    Motion motion = Motion::None;
    // Until it has come. An edge that bursts sends the whole screen in one picture only if it comes to the rim right
    // before a picture: a few refreshes of the panel, less a little. This is for both ways of it.
    float out  = 0.0f;
    Range held = {0.0f, 0.0f};  // It stays for so long: the dice pick.
    float back = 0.0f;          // Until it has left, also when something cuts it short.
};

// An effect of the power, as its description: tracks, or a motion of the engine.
struct Effect {
    const char* name               = nullptr;  // For films and tests: no two effects share it.
    Fits fits                      = {};
    List<Track, MostTracks> tracks = {};
    uint8_t closes_of              = 0;  // One time in so many it closes a use of the power: see Effect::closes().
    Moves moves                    = {};
    const char* joins              = nullptr;  // The name of an effect that it never comes without: see Effect::joins().
};

// Whether all that is seen of an effect is on some shapes of the eye: on its pupil, or on those of an ink.
constexpr bool only_on_shapes(const Effect& effect)
{
    if (effect.moves.motion != Motion::None) return false;
    for (const Track& track : effect.tracks)
        for (const Out& out : track.outs)
            if (!widens(out.channel) && ink_of(out.channel) == 0) return false;
    return true;
}

constexpr bool has_pupil(const EyeDesign& eye)
{
    for (const Contour& contour : eye.contours)
        if (contour.pupil) return true;
    return false;
}

// Whether an eye has a shape on which something of such an effect is seen.
constexpr bool has_one_of(const Effect& effect, const EyeDesign& eye)
{
    for (const Track& track : effect.tracks)
        for (const Out& out : track.outs) {
            const int ink = ink_of(out.channel);
            if (ink > 0 ? ink <= int(eye.inks.size()) : has_pupil(eye)) return true;
        }
    return false;
}

// Whether this eye can show it, with the numbers of its tags. Nobody has to say of an effect that it needs a pupil or
// an ink: where all of it is on such shapes, it is not for an eye that has none of them.
constexpr bool fits(const Effect& effect, const EyeDesign& eye, uint16_t tags)
{
    return fits(effect.fits, eye, tags) && (!only_on_shapes(effect) || has_one_of(effect, eye));
}

// Whether a number of the pose gets the steps of the value: then its last step must be seen, too.
constexpr bool steps(const Track& track)
{
    for (const Out& out : track.outs)
        if (out.mix == Mix::Step) return true;
    return false;
}

// Whether the value goes once to its target and is there: the only key of such a track settles.
constexpr bool settles(const Track& track)
{
    return track.keys.count > 0 && track.keys[0].curve == Curve::Settle;
}

// Whether one of its tracks moves the lids or the look.
constexpr bool leans(const Effect& effect)
{
    for (const Track& track : effect.tracks)
        for (const Out& out : track.outs)
            if (leans(out.channel)) return true;
    return false;
}
// And whether one takes light from the iris.
constexpr bool dims(const Effect& effect)
{
    for (const Track& track : effect.tracks)
        for (const Out& out : track.outs)
            if (dims(out.channel)) return true;
    return false;
}
// And whether one narrows or opens the pupil.
constexpr bool widens(const Effect& effect)
{
    for (const Track& track : effect.tracks)
        for (const Out& out : track.outs)
            if (widens(out.channel)) return true;
    return false;
}

// Whether it makes the eye glow: one of its tracks takes the glow anywhere above rest.
constexpr bool glows(const Effect& effect)
{
    return reach(effect.tracks, Channel::Glow).greatest > 0.0f;
}
// Whether it turns the pattern further than a tremble.
constexpr bool turns(const Effect& effect)
{
    return turned_by(effect.tracks) > Tremble;
}

// An effect that comes in the file of a pack, as the reader puts it into the table: own.h plays it. The tags that it
// asks for are those of the pack, and are numbers here already: the letters in the description stay empty.
struct OwnEffect {
    Effect effect;
    uint16_t tags = 0;
    // What is asked of every effect when one is picked: glows() and turns(), worked out once.
    bool glows = false, turns = false;
};

// What the stare does to a number of the pose, by its name.
constexpr Character stare_on(Channel channel)
{
    return channel == Channel::Near ? Character::StareNear : channel == Channel::Tight ? Character::StareTight : Character::None;
}

// What a description breaks, in words for whoever has to change it: nothing if it is sound. The compiler asks for the
// effects that are compiled (PlayedAs in played.h), and whoever takes a description while the engine runs has to ask
// for himself. This is the list of what a description must keep, and there is no second one.
//
// It holds the numbers against each other. That each is a number at all, and not infinite, must be known before.
struct Broken {
    const char* rule = nullptr;
    int8_t track     = -1;  // In which of its tracks, or in none of them.

    constexpr explicit operator bool() const
    {
        return rule != nullptr;
    }
};

// The numbers that the words below say.
static_assert(MostPlanned == 8 && SettleEnd == 8.0f);

// For a track by itself: the player can carry it out, and it ends by itself.
constexpr const char* broken(const Track& track)
{
    const auto range = [](const Range& of) { return of.from <= of.to; };
    const auto runs  = [](const Pace& pace) {
        return pace.named == Character::None ? pace.number > 0.0f : pace.named == Character::SettlePace;
    };
    // A length that the plan can lay out: not counted in the pace of a key, which is not known before the plan.
    const auto length = [&](const Time& time) {
        return time.times >= 0.0f && range(time.varies) && time.per != Per::Key;
    };
    if (track.keys.count == 0) return "a track has a key";
    if (track.outs.count == 0) return "a track has an out";
    if (track.beats.from < 1 || track.beats.from > track.beats.to) return "beats go from 1 or more up";
    if (track.beats.to * track.keys.count > MostPlanned) return "all beats of a track have 8 keys together at most";
    if (!length(track.every)) return "the time between two beats is 0 or more, and not in the pace of a key";
    // Beats that all begin at once are one beat.
    if (track.beats.to > 1 && track.every.times <= 0.0f) return "there is time between two beats";
    for (int at = 0; at < track.keys.count; ++at) {
        const Key& key = track.keys[at];
        if (!length(key.at)) return "a key comes at 0 or later, and not in the pace of a key";
        if (!range(key.to.of)) return "what the dice give goes from the smaller to the larger";
        if (key.to.like >= at || key.to.like < -1) return "a key is like an earlier one of its track";
        if (key.pace <= 0.0f || key.pace_per == Per::Key) return "a key has a pace above 0, and not in that of a key";
        if (key.held < 0.0f) return "a key is held for 0 seconds or more";
        if (key.held > 0.0f && !runs(key.back)) return "a key that is held has a pace for its way back";
        if (key.to.less != Character::None) {
            // It is taken off the value itself: so that must be what one number of the pose gets, and the number that
            // the stare has moved by this name.
            const Out& out = track.outs[0];
            if (track.outs.count != 1 || out.mix != Mix::Add || out.times != 1.0f || out.less != Character::None)
                return "a key takes the stare off only in a track with one out that adds the value as it is";
            if (key.to.less != stare_on(out.channel)) return "a key takes off what the stare does to its own number";
            // What the stare has done lies on one side of rest: on the other one there is nothing to take off.
            if (key.to.other_way > 0) return "a key that takes the stare off goes to one side only";
        }
    }
    // It comes to rest by itself: its last key sends it there, or lets it go back. And if a cut lets it finish what is
    // under way, any key may be the last.
    for (int at = track.cut == Cut::Finish ? 0 : track.keys.count - 1; at < track.keys.count; ++at) {
        const Amount& to = track.keys[at].to;
        const bool rests =
            to.like < 0 && to.less == Character::None && (to.times == 0.0f || (to.of.from == 0.0f && to.of.to == 0.0f));
        if (!rests && track.keys[at].held <= 0.0f && !settles(track))
            return "a track comes to rest: its last key is held or goes to 0, and each key if a cut lets it finish";
    }
    for (const Out& out : track.outs) {
        // A turn is a step: the value itself, added in every picture, would turn on and on. All others are places, and
        // the steps of a place are a flicker.
        if ((out.channel == Channel::Turn) != (out.mix == Mix::Step))
            return "a turn goes by steps, and nothing else does";
        // The stare lies under what is added, and only by its own name: the larger of two has it already.
        if (out.less != Character::None && (out.mix != Mix::Add || out.less != stare_on(out.channel)))
            return "an out takes off what the stare does to its own number, and only if it adds";
    }
    // What settles is one key from the beginning on, and has no other end than its own: no cut, no way back. Where it
    // is then is no rest, so only its steps may be seen.
    if (settles(track)) {
        const Key& key = track.keys[0];
        for (const Out& out : track.outs)
            if (out.mix != Mix::Step) return "what settles is seen by its steps";
        if (track.keys.count > 1 || track.beats.to > 1 || key.at.times != 0.0f || key.held > 0.0f)
            return "what settles is one key, at once, and not held";
        if (track.cut != Cut::Finish || track.gone != 0.0f) return "what settles has its own end, and no cut";
        // It is there after SettleEnd, whatever a description would like: so it says that nothing of it is left then.
        if (track.after.per != Per::Key || track.after.left != SettleEnd)
            return "of what settles nothing is left after 8, in the pace of its key";
    }
    for (const Key& key : track.keys)
        if (key.curve == Curve::Settle && !settles(track)) return "only the first key of a track can settle";
    // And then it is over: a value on a spring never is zero.
    if (track.gone <= 0.0f && !settles(track)) return "a track has a size above 0 at which it counts as gone";
    if (track.cut == Cut::Rest && !runs(track.cut_pace)) return "a track that a cut sends to rest has a pace for it";
    const After& after = track.after;
    if (after.per == Per::Pace) return "what comes after the last key is in seconds or in the pace of that key";
    if (!(after.held >= 0.0f && after.held <= after.over && after.left >= 0.0f && after.left_gone >= 0.0f))
        return "after its last key a track is held for 0 or more, and is over then or later";
    return nullptr;
}

// The same for a motion: it comes, and it leaves, in a time that ends.
constexpr const char* broken(const Moves& moves)
{
    const auto ends = [](float seconds) { return seconds > 0.0f && seconds < std::numeric_limits<float>::infinity(); };
    if (!ends(moves.out) || !ends(moves.back)) return "a motion comes and leaves, each in a time that ends";
    // The end of a flow would never catch up with its head.
    if (moves.motion == Motion::Flow && moves.back >= moves.out) return "a flow leaves faster than it comes";
    if (!(moves.held.from >= 0.0f && moves.held.from <= moves.held.to && ends(moves.held.to)))
        return "a motion stays for a time that ends";
    return nullptr;
}

constexpr Broken broken(const Effect& effect)
{
    if (effect.name == nullptr || effect.name[0] == 0) return {"an effect has a name"};
    if (effect.joins != nullptr) {
        if (effect.joins[0] == 0) return {"what an effect goes with has a name"};
        // What closes the power comes by itself, at the very end, and nothing waits for itself.
        if (effect.closes_of > 0) return {"what closes the power goes with no other effect"};
        if (std::string_view(effect.joins) == effect.name) return {"an effect does not go with itself"};
    }
    if (effect.fits.white < -1 || effect.fits.white > 1)
        return {"an effect is for eyes with a white, without, or both"};
    if (effect.fits.tags == nullptr || !sound_words(effect.fits.tags, MostTags))
        return {"the tags that an effect asks for are words, each there once"};
    // It has tracks or a motion, and not both: one player carries it out.
    if (effect.moves.motion != Motion::None)
        return {effect.tracks.count != 0 ? "an effect has tracks or a motion, and not both" : broken(effect.moves)};
    if (effect.tracks.count == 0) return {"an effect has a track or a motion"};
    if (effect.tracks[0].follows) return {"the first track follows none", 0};
    for (int8_t i = 0; i < effect.tracks.count; ++i)
        if (const char* const rule = broken(effect.tracks[i])) return {rule, i};
    // What settles has its own end, and shares it with no other track.
    for (int8_t i = 1; i < effect.tracks.count; ++i)
        if (effect.tracks[i].follows && (settles(effect.tracks[i]) || settles(effect.tracks[i - 1])))
            return {"what settles follows no track, and none follows it", i};
    for (const Channel channel : Channels) {
        const Reach far = reach(effect.tracks, channel), most = limits(channel);
        if (far.least < most.least || far.greatest > most.greatest)
            return {"all tracks together take a number of the pose no further than the drawing is made for"};
    }
    return {};
}

// Whether nothing is broken.
constexpr bool sound(const Track& track)
{
    return broken(track) == nullptr;
}
constexpr bool sound(const Effect& effect)
{
    return !broken(effect);
}

}  // namespace eyes::play
