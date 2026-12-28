/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../../choice.h"
#include EYES_FILE(../../characters, characters)
#include "../kinds/effect.h"
#include "../model/feel.h"
#include "../model/soft.h"
#include "moved.h"
#include "track.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <type_traits>

namespace eyes::play {

/**
 * @brief Carries the description of an effect out (track.h), behind the interface that every effect has.
 *
 * An effect that is a description has no code of its own: it is played here. From the same dice it is the same
 * again, because the plan throws them in the order of the description: for each track the number of its beats, then
 * for each key of each beat its moment, its target and whether that lies on the other side, and after each beat the
 * time to the next.
 *
 * It runs once for a picture and asks nothing of the drawing: what a description costs is what its channels cost
 * there, as with an effect that is a class.
 */
class Played : public eyes::Effect {
public:
    explicit Played(const play::Effect& described) : _described(&described)
    {
    }

    const char* name() const override
    {
        return _described->name;
    }
    int closes() const override
    {
        return _described->closes_of;
    }
    const char* joins() const override
    {
        return _described->joins;
    }
    // As long as the longest of its tracks.
    Times plan(const Cue& cue, Dice& dice) override
    {
        Times times{0.0f, 0.0f};
        for (int i = 0; i < tracks().count; ++i) {
            const float from  = tracks()[i].follows ? playing()[i - 1].last() : 0.0f;
            const Times track = playing()[i].plan(tracks()[i], cue, dice, from);
            times             = {std::max(times.held, track.held), std::max(times.over, track.over)};
        }
        return times;
    }
    void begin() override
    {
        for (int i = 0; i < tracks().count; ++i) playing()[i].begin();
    }
    void stop() override
    {
        for (int i = 0; i < tracks().count; ++i) playing()[i].stop(tracks()[i]);
        // Cut short before anything of it was seen: there is nothing to end.
        end([](const Playing& playing, const Track& track) { return track.cut == Cut::Rest && playing.still(); });
    }
    void update(float seconds) override
    {
        for (int i = 0; i < tracks().count; ++i) playing()[i].update(tracks()[i], seconds);
        end([](const Playing& playing, const Track& track) { return playing.gone(track); });
    }
    bool over() const override
    {
        for (int i = 0; i < tracks().count; ++i)
            if (!playing()[i].over()) return false;
        return true;
    }
    float left() const override
    {
        float left = 0.0f;
        for (int i = 0; i < tracks().count; ++i) left = std::max(left, playing()[i].left(tracks()[i]));
        return left;
    }
    void show(Pose& pose) const override
    {
        for (int i = 0; i < tracks().count; ++i) playing()[i].show(tracks()[i], pose);
    }
    void lean(Lean& lean) const override
    {
        for (int i = 0; i < tracks().count; ++i) playing()[i].show(tracks()[i], lean);
    }

protected:
    ~Played() = default;  // Nobody owns an effect through this.

    // One track of the description, in this use of the power. The eye that uses it has a character, which some numbers of
    // a description name.
    class Playing {
        EYES_HAS_A_CHARACTER

    public:
        // Lays out the keys of all beats from this moment on, and says when the lids let go and when another effect may
        // follow.
        Times plan(const Track& track, const Cue& cue, Dice& dice, float from)
        {
            // So many times what the dice give, less what is there already. In one expression: a compiler may do both
            // at once, and then an effect written by hand gives the same bits.
            const auto pick = [&](float times, const Range& of, float less = 0.0f) {
                return of.from == of.to ? times * of.from - less : times * dice.between(of.from, of.to) - less;
            };
            const auto seconds = [&](const Time& time) {
                const float length = pick(time.times, time.varies);
                return time.per == Per::Pace ? length / cue.pace : length;
            };
            behave_as(cue.habits);
            const Beats& beats = track.beats;
            const int times    = beats.from == beats.to
                                     ? beats.from
                                     : beats.from + int(dice.next() % uint32_t(beats.to - beats.from + 1));
            _eye_pace          = cue.pace;
            _count             = 0;
            float base         = from;  // When the beat begins.
            for (int beat = 0; beat < times; ++beat) {
                const int first = _count;
                for (const Key& key : track.keys) {
                    Thrown now;
                    const float less = number(key.to.less);
                    now.at           = key.at.times == 0.0f ? base : base + seconds(key.at);
                    now.to           = key.to.like >= 0 ? _keys[first + key.to.like].to * key.to.times - less
                                                        : pick(key.to.times, key.to.of, less);
                    if (key.to.other_way > 0 && dice.next() % key.to.other_way == 0) now.to = -now.to;
                    _keys[_count++] = now;
                }
                if (track.every.times != 0.0f) base += seconds(track.every);
            }
            const Key& last = track.keys[track.keys.count - 1];
            const float at  = _keys[_count - 1].at;
            _end            = last.held > 0.0f ? at + last.held : at;
            _unit           = track.after.per == Per::Key ? pace(last) : 1.0f;
            return {_end + track.after.held / _unit, _end + track.after.over / _unit};
        }
        void begin()
        {
            _time   = 0.0f;
            _next   = 0;
            _to     = 0.0f;
            _until  = Never;
            _on     = true;
            _last   = false;
            _before = _value.value;
        }
        void stop(const Track& track)
        {
            if (settles(track)) return;  // Also before its first picture: it goes all the way.
            _next = _count;
            if (track.cut == Cut::Finish) return;
            if (_to != 0.0f || _until != Never) _to = 0.0f, _pace = pace(track.cut_pace), _until = Never;
            // What is counted from its last key begins now.
            _time = std::max(_time, _end);
        }
        void update(const Track& track, float seconds)
        {
            if (!_on) return;
            if (_last) return end(track);
            _before = _value.value;
            _time += seconds;
            if (_next < _count && _time > _keys[_next].at) take(track);
            if (_time > _until) _to = 0.0f, _pace = _back, _until = Never;
            if (settles(track)) return settle(track);
            _value.go(_to, _pace, seconds);
        }
        // The moment of its last key.
        float last() const
        {
            return _keys[_count - 1].at;
        }
        // Nothing of it is in the picture now,
        bool still() const
        {
            return _value.value == 0.0f;
        }
        // or nothing that is seen, and nothing more comes. A value that came fast and goes on slowly swings a little
        // past its rest: it may be below zero.
        bool gone(const Track& track) const
        {
            return _to == 0.0f && _until == Never && _next == _count && std::fabs(_value.value) < track.gone;
        }
        // It is at rest. If the pose gets the steps of the value, the last one is still to be seen: then it is over
        // with the next picture.
        void end(const Track& track)
        {
            _on = _last = _on && !_last && steps(track) && _before != 0.0f;
            _value.set(0.0f);
            if (!_on) _before = 0.0f;
        }
        bool over() const
        {
            return !_on;
        }
        float left(const Track& track) const
        {
            if (!_on) return 0.0f;
            const After& after = track.after;
            if (settles(track)) return _last ? 0.0f : std::max(after.left / _unit - _time, 0.0f);
            if (after.per == Per::Key) {
                return _next < _count ? std::max(_end - _time, 0.0f) + after.left / _unit : after.left_gone / _pace;
            }
            if (track.cut == Cut::Rest) return std::max(_end + after.left - _time, 0.0f);
            const float last = _next < _count ? _end : _until != Never ? _until : _time;
            return std::max(last - _time, 0.0f) + after.left;
        }
        // Its value goes into those numbers that lie in this one: in the pose, or in where the lids and the look go.
        template <typename Shown>
        void show(const Track& track, Shown& shown) const
        {
            for (const Out& out : track.outs) {
                const auto place = place_in(out.channel, shown);
                if (!place) continue;
                float& number     = shown.*place;
                const float times = out.times - Playing::number(out.less);
                if (out.mix == Mix::Step) {
                    const float step = times * (_value.value - _before);
                    number += step;
                    continue;
                }
                number = out.mix == Mix::Most ? std::max(number, times * _value.value) : number + times * _value.value;
            }
        }

    private:
        static constexpr float Never = std::numeric_limits<float>::infinity();
        static constexpr float Pose::* place_in(Channel channel, const Pose&)
        {
            switch (channel) {
                case Channel::Split:
                    return &Pose::split;
                case Channel::Glow:
                    return &Pose::glow;
                case Channel::Near:
                    return &Pose::near;
                case Channel::Tight:
                    return &Pose::tight;
                case Channel::Turn:
                    return &Pose::turn;
                case Channel::Dim:
                    return &Pose::dim;
                case Channel::Dark:
                    return &Pose::dark;
                case Channel::Pupil:
                    return &Pose::pupil;
                case Channel::Ink1:
                    return &Pose::ink1;
                case Channel::Ink2:
                    return &Pose::ink2;
                case Channel::Ink3:
                    return &Pose::ink3;
                case Channel::Ink4:
                    return &Pose::ink4;
                default:
                    return nullptr;
            }
        }
        static constexpr float Lean::* place_in(Channel channel, const Lean&)
        {
            switch (channel) {
                case Channel::Upper:
                    return &Lean::upper;
                case Channel::Lower:
                    return &Lean::lower;
                case Channel::LookX:
                    return &Lean::look_x;
                case Channel::LookY:
                    return &Lean::look_y;
                case Channel::Smile:
                    return &Lean::smile;
                case Channel::Slant:
                    return &Lean::slant;
                default:
                    return nullptr;
            }
        }
        // What the character of the eye has under a name.
        float number(Character named) const
        {
            switch (named) {
                case Character::StareNear:
                    return _habits->stare_near;
                case Character::StareTight:
                    return _habits->stare_tight;
                case Character::SettlePace:
                    return _habits->settle_pace;
                case Character::None:
                    break;
            }
            return 0.0f;
        }
        float pace(const Pace& pace) const
        {
            return pace.named == Character::None ? pace.number : number(pace.named);
        }
        // What the dice gave a key this time: its moment, and where the value goes. All else of it is in the
        // description.
        struct Thrown {
            float at, to;
        };
        float pace(const Key& key) const
        {
            return key.pace_per == Per::Pace ? key.pace * _eye_pace : key.pace;
        }
        // When a key that came at this moment lets the value go back to rest.
        static float there(const Key& key, float at)
        {
            return key.held > 0.0f ? at + key.held : Never;
        }
        void take(const Track& track)
        {
            const Key& key    = track.keys[_next % track.keys.count];
            const Thrown& now = _keys[_next++];
            _to = now.to, _pace = pace(key), _until = there(key, now.at), _back = pace(key.back);
        }

        // The way of a spring from rest, in closed form: from its time alone, so that it is there exactly at its end.
        void settle(const Track& track)
        {
            constexpr float Whole = 0.99698084f;  // Of the way of a spring, at SettleEnd.
            const float x         = _time * _pace;
            _last                 = x >= SettleEnd;
            _value.set(_to * (_last ? 1.0f : (1.0f - (1.0f + x) * std::exp(-x)) * (1.0f / Whole)));
            // The last thousandth of a pixel may have been too small to be a step.
            if (_last && _value.value == _before) end(track);
        }

        std::array<Thrown, MostPlanned> _keys{};
        uint8_t _count  = 0;      // Of the keys that are laid out,
        uint8_t _next   = 0;      // and the next of them to come.
        bool _on        = false;  // Something of it is in the picture, or will be.
        bool _last      = false;  // This picture shows its last step, and with the next one it is over.
        float _eye_pace = 1.0f;   // The pace of the eye in this use.
        float _end      = 0.0f;   // When the last key has come, and is there if it is held.
        float _unit     = 1.0f;   // What the track counts its time after that in.
        float _time     = 0.0f;   // Seconds since it began.
        float _to       = 0.0f;   // Where the value is going now,
        float _pace     = 1.0f;   // how fast,
        float _until    = Never;  // until when,
        float _back     = 0.0f;   // and how fast back to rest then.
        float _before   = 0.0f;   // Where the value was in the picture before this one.
        Soft _value;
    };

    // The tracks as they are played, as many as the description has: they lie in the class of that description.
    virtual Playing* playing()             = 0;
    virtual const Playing* playing() const = 0;

private:
    // Ends what is over: a track by itself, or together with those that follow it.
    template <typename Over>
    void end(Over over)
    {
        for (int i = 0; i < tracks().count;) {
            int next = i + 1;
            bool all = over(playing()[i], tracks()[i]);
            for (; next < tracks().count && tracks()[next].follows; ++next)
                all = all && over(playing()[next], tracks()[next]);
            for (; i < next; ++i)
                if (all) playing()[i].end(tracks()[i]);
        }
    }
    const List<Track, MostTracks>& tracks() const
    {
        return _described->tracks;
    }

    const play::Effect* _described;  // Not a reference: the life is copied when an eye begins anew.
};

// The room for so many tracks: an effect with one of them does not pay for more.
template <int Count>
class PlayedWith : public Played {
public:
    using Played::Played;

protected:
    ~PlayedWith() = default;
    Playing* playing() final
    {
        return _playing.data();
    }
    const Playing* playing() const final
    {
        return _playing.data();
    }

private:
    std::array<Playing, Count> _playing{};
};

// Who carries this description out: a motion needs none of the room that tracks do.
template <const play::Effect& Described>
using PlayerOf = std::conditional_t<Described.moves.motion == Motion::None, PlayedWith<Described.tracks.count>, Moved>;

/**
 * @brief The class of one description, for the roster, which is a list of classes: `using Glow =
 * play::PlayedAs<effects::glow>;`. A description that the player cannot carry out does not compile.
 */
template <const play::Effect& Described>
class PlayedAs final : public PlayerOf<Described> {
    static_assert(sound(Described),
                  "This description cannot be played: broken() in engine/play/track.h lists what it must keep.");

public:
    static constexpr const play::Effect& Description = Described;

    PlayedAs() : PlayerOf<Described>(Described)
    {
    }
    // The letters of the tags that it asks for, and their numbers in the pack that is shown. The numbers are those of the
    // description, and not of one player of it: a life has no room for them, and there is more than one life.
    static constexpr const char* Words = Described.fits.tags;
    static uint16_t numbers()
    {
        return _tags;
    }
    // Once for a pack, before one of its eyes is shown.
    static void take_words(const WordLists& lists)
    {
        _tags = asked_in(lists.tags, Words);
    }
    bool fits(const EyeDesign& eye) const override
    {
        // As play::fits() for a description, but what this one is made of is asked once, by the compiler.
        return play::fits(Described.fits, eye, _tags) && (!OnlyOnShapes || play::has_one_of(Described, eye));
    }
    static constexpr bool Leans = leans(Described);
    static constexpr bool Dims  = dims(Described);
    static constexpr bool Widens = widens(Described);
    static constexpr bool OnlyOnShapes = only_on_shapes(Described);
    bool glows() const override
    {
        constexpr bool Glows = play::glows(Described);
        return Glows;
    }
    bool turns() const override
    {
        constexpr bool Turns = play::turns(Described);
        return Turns;
    }

private:
    static inline constinit uint16_t _tags = asked_in(TagWords, Words);
};

}  // namespace eyes::play
