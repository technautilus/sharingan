/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <array>
#include <cstdint>
#include <initializer_list>

// What the description of an effect is made of. A description is a constant: numbers and names, and no code.
// played.h carries it out, and effects/glow.h is one.
//
// An effect is one or more tracks. A track is a value that rests at zero and follows its keys: from its moment on, a
// key sends the value to a target at a pace, through the spring that the lids use (model/soft.h). Its outs say which
// numbers of the pose get the value. Two tracks are two effects at once.
namespace eyes::play {

// A number of the pose that a track can write.
enum class Channel : uint8_t {
    Split,  // The pattern is seen twice, so many radians apart.
    Glow,   // The eye glows, 0..1.
    Near,   // The ball is this part nearer.
    Tight,  // Its pattern is drawn together by this part.
    Turn,   // The pattern turns by itself by this angle in this picture, in radians, clockwise: with Mix::Step.
};

// How the pose gets the value of a track.
enum class Mix : uint8_t {
    Add,   // On top of what is there.
    Most,  // The larger of the two.
    Step,  // On top of what is there, but only what the value has moved since the last picture: for a number that is
           // a step and not a place. At rest again, all steps together are nothing.
};

// What a time or a pace is counted in.
enum class Per : uint8_t {
    Second,  // Seconds, and for a pace 1 / seconds.
    Pace,    // The pace of the eye in this use of its power: the stronger the eye, the more slowly it does things.
    Key,     // The pace of the last key of the track, as it was this time.
};

// What a track does when something cuts the power short.
enum class Cut : uint8_t {
    Rest,    // Its value goes to rest at once, at the pace `cut_pace`.
    Finish,  // No further key is taken, and what is under way ends as it would by itself.
};

// How a key brings its value to the target.
enum class Curve : uint8_t {
    Spring,  // Through the spring that the lids use. It comes as near as one likes, and is never quite there.
    Settle,  // The way of that spring from rest, but with an end: after SettleEnd times 1 / its pace the value is there
             // exactly, and the track is over. For a pattern that must lie as it lay: nothing cuts it short.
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

// Where a key sends the value: so many times what the dice give, or so many times the target of an earlier key of
// the same beat, which `like` names by its place.
struct Amount {
    float times       = 1.0f;
    Range of          = {};
    int8_t like       = -1;
    uint8_t other_way = 0;  // One time in so many the dice turn it round, to the other side of rest. 0: never.
};

struct Key {
    Time at      = {};    // So long after the beginning of its beat. Nothing: at once.
    Amount to    = {};    // The value goes there,
    float pace   = 1.0f;  // at this pace, per second or in paces of the eye.
    Per pace_per = Per::Second;
    float held   = 0.0f;  // Above zero: so many seconds after its moment the value goes back to rest,
    float back   = 0.0f;  // at this pace, per second.
    Curve curve  = Curve::Spring;
};

// A number of the pose gets so many times the value.
struct Out {
    Channel channel = Channel::Glow;
    Mix mix         = Mix::Add;
    float times     = 1.0f;
};

// What a track says about its time, counted from its last key: from when that one is there, if it is held, and else
// from its moment. In seconds, or in 1 / the pace of that key.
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

inline constexpr int MostKeys    = 4;
inline constexpr int MostOuts    = 4;
inline constexpr int MostTracks  = 2;
inline constexpr int MostPlanned = 8;  // Of the keys of all beats of a track, as the player lays them out for one use.

struct Track {
    Beats beats              = {};
    Time every               = {};  // From the beginning of one beat to that of the next.
    List<Key, MostKeys> keys = {};
    List<Out, MostOuts> outs = {};
    Cut cut                  = Cut::Rest;
    float cut_pace           = 0.0f;  // Per second.
    float gone               = 0.0f;  // At rest again, the track is over when less than this is left of its value,
                                      // on whichever side of rest it is.
    After after              = {};
};

// Which eyes can show it. Nothing said: every eye.
struct Fits {
    bool shapes = false;  // Only an eye with shapes: rings alone would not be seen to turn.
    bool white  = false;  // Only an eye with a white around its iris: the rings of the last eyes go on to the corners.
};

// An effect of the power, as its description.
struct Effect {
    const char* name               = nullptr;  // For films and tests: no two effects share it.
    Fits fits                      = {};
    List<Track, MostTracks> tracks = {};
};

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

// Whether the player can carry a track out, and it ends by itself. A description that is not sound does not compile
// (PlayedAs in played.h); this is the list of what it must keep.
constexpr bool sound(const Track& track)
{
    const auto range = [](const Range& of) { return of.from <= of.to; };
    // A length that the plan can lay out: not counted in the pace of a key, which is not known before the plan.
    const auto length = [&](const Time& time) {
        return time.times >= 0.0f && range(time.varies) && time.per != Per::Key;
    };
    if (track.keys.count == 0 || track.outs.count == 0) return false;
    if (track.beats.from < 1 || track.beats.from > track.beats.to) return false;
    if (track.beats.to * track.keys.count > MostPlanned) return false;
    // Beats that all begin at once are one beat.
    if (!length(track.every) || (track.beats.to > 1 && track.every.times <= 0.0f)) return false;
    for (int at = 0; at < track.keys.count; ++at) {
        const Key& key = track.keys[at];
        if (!length(key.at) || !range(key.to.of) || key.to.like >= at || key.to.like < -1) return false;
        if (key.pace <= 0.0f || key.pace_per == Per::Key) return false;
        if (key.held < 0.0f || (key.held > 0.0f && key.back <= 0.0f)) return false;
    }
    // A turn is a step: the value itself, added in every picture, would turn on and on.
    for (const Out& out : track.outs)
        if (out.channel == Channel::Turn && out.mix != Mix::Step) return false;
    // What settles is one key from the beginning on, and has no other end than its own: no cut, no way back. Where it
    // is then is no rest, so only its steps may be seen.
    if (settles(track)) {
        const Key& key = track.keys[0];
        for (const Out& out : track.outs)
            if (out.mix != Mix::Step) return false;
        if (track.keys.count > 1 || track.beats.to > 1 || key.at.times != 0.0f || key.held > 0.0f) return false;
        if (track.cut != Cut::Finish || track.gone != 0.0f) return false;
    }
    for (const Key& key : track.keys)
        if (key.curve == Curve::Settle && !settles(track)) return false;
    // It comes to rest by itself: its last key sends it there, or lets it go back.
    const Key& last = track.keys[track.keys.count - 1];
    const bool rests =
        last.to.like < 0 && (last.to.times == 0.0f || (last.to.of.from == 0.0f && last.to.of.to == 0.0f));
    if (!rests && last.held <= 0.0f && !settles(track)) return false;
    // And then it is over: a value on a spring never is zero.
    if ((track.gone <= 0.0f && !settles(track)) || (track.cut == Cut::Rest && track.cut_pace <= 0.0f)) return false;
    const After& after = track.after;
    return after.per != Per::Pace && after.held >= 0.0f && after.held <= after.over && after.left >= 0.0f &&
           after.left_gone >= 0.0f;
}

constexpr bool sound(const Effect& effect)
{
    if (effect.name == nullptr || effect.name[0] == 0 || effect.tracks.count == 0) return false;
    for (const Track& track : effect.tracks)
        if (!sound(track)) return false;
    return true;
}

}  // namespace eyes::play
