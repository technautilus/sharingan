/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../../effects/effect.h"
#include "../../model/soft.h"
#include "track.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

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
    bool fits(const EyeDesign& eye) const override
    {
        const Fits& fits = _described->fits;
        return (!fits.shapes || !eye.contours.empty()) && (!fits.white || eye.level != Level::Rinnegan);
    }
    // As long as the longest of its tracks.
    Times plan(const Cue& cue, Dice& dice) override
    {
        Times times{0.0f, 0.0f};
        for (int i = 0; i < tracks().count; ++i) {
            const Times track = _tracks[i].plan(tracks()[i], cue, dice);
            times             = {std::max(times.held, track.held), std::max(times.over, track.over)};
        }
        return times;
    }
    void begin() override
    {
        for (int i = 0; i < tracks().count; ++i) _tracks[i].begin();
    }
    void stop() override
    {
        for (int i = 0; i < tracks().count; ++i) _tracks[i].stop(tracks()[i]);
    }
    void update(float seconds) override
    {
        for (int i = 0; i < tracks().count; ++i) _tracks[i].update(tracks()[i], seconds);
    }
    bool over() const override
    {
        for (int i = 0; i < tracks().count; ++i)
            if (!_tracks[i].over()) return false;
        return true;
    }
    float left() const override
    {
        float left = 0.0f;
        for (int i = 0; i < tracks().count; ++i) left = std::max(left, _tracks[i].left(tracks()[i]));
        return left;
    }
    void show(Pose& pose) const override
    {
        for (int i = 0; i < tracks().count; ++i) _tracks[i].show(tracks()[i], pose);
    }

protected:
    ~Played() = default;  // Nobody owns an effect through this.

private:
    // One track of the description, in this use of the power.
    class Playing {
    public:
        // Lays out the keys of all beats, and says when the lids let go and when another effect may follow.
        Times plan(const Track& track, const Cue& cue, Dice& dice)
        {
            // So many times what the dice give.
            const auto pick = [&](float times, const Range& of) {
                return of.from == of.to ? times * of.from : times * dice.between(of.from, of.to);
            };
            const auto seconds = [&](const Time& time) {
                const float length = pick(time.times, time.varies);
                return time.per == Per::Pace ? length / cue.pace : length;
            };
            const Beats& beats = track.beats;
            const int times    = beats.from == beats.to
                                     ? beats.from
                                     : beats.from + int(dice.next() % uint32_t(beats.to - beats.from + 1));
            _eye_pace          = cue.pace;
            _count             = 0;
            float base         = 0.0f;  // When the beat begins.
            for (int beat = 0; beat < times; ++beat) {
                const int first = _count;
                for (const Key& key : track.keys) {
                    Thrown now;
                    now.at = key.at.times == 0.0f ? base : base + seconds(key.at);
                    now.to =
                        key.to.like >= 0 ? _keys[first + key.to.like].to * key.to.times : pick(key.to.times, key.to.of);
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
            _time  = 0.0f;
            _next  = 0;
            _to    = 0.0f;
            _until = Never;
            _on    = true;
            _last  = false;
            _moved = 0.0f;
        }
        void stop(const Track& track)
        {
            if (settles(track)) return;  // Also before its first picture: it goes all the way.
            _next = _count;
            if (track.cut == Cut::Finish) return;
            if (_to != 0.0f) _to = 0.0f, _pace = track.cut_pace;
            // Cut short before anything of it was seen: there is nothing to end.
            if (_value.value == 0.0f) end();
        }
        void update(const Track& track, float seconds)
        {
            if (!_on) return;
            if (_last) return end();
            const float before = _value.value;
            _time += seconds;
            if (_next < _count && _time > _keys[_next].at) take(track);
            if (_to != 0.0f && _time > _until) _to = 0.0f, _pace = _back;
            if (settles(track)) {
                settle();
                _moved = _value.value - before;
                // The last thousandth of a pixel may have been too small to be a step.
                if (_last && _moved == 0.0f) end();
                return;
            }
            _value.go(_to, _pace, seconds);
            if (_to == 0.0f && _next == _count && std::fabs(_value.value) < track.gone) _value.set(0.0f), _on = false;
            _moved = _value.value - before;
            // Its last step is still to be seen: it is over with the next picture.
            if (!_on && steps(track)) _on = _last = true;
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
            const float last = _next < _count ? _end : _to != 0.0f ? _until : _time;
            return std::max(last - _time, 0.0f) + after.left;
        }
        void show(const Track& track, Pose& pose) const
        {
            for (const Out& out : track.outs) {
                float& number = pose.*place(out.channel);
                if (out.mix == Mix::Step) {
                    const float step = out.times * _moved;
                    number += step;
                    continue;
                }
                number        = out.mix == Mix::Most ? std::max(number, out.times * _value.value)
                                                     : number + out.times * _value.value;
            }
        }

    private:
        static constexpr float Never = std::numeric_limits<float>::infinity();
        static constexpr float Pose::* place(Channel channel)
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
                    break;
            }
            return &Pose::turn;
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
            _to = now.to, _pace = pace(key), _until = there(key, now.at), _back = key.back;
        }

        void end()
        {
            _on    = false;
            _moved = 0.0f;
            _value.set(0.0f);
        }
        // The way of a spring from rest, in closed form: from its time alone, so that it is there exactly at its end.
        void settle()
        {
            constexpr float Whole = 0.99698084f;  // Of the way of a spring, at SettleEnd.
            const float x         = _time * _pace;
            _last                 = x >= SettleEnd;
            _value.set(_to * (_last ? 1.0f : (1.0f - (1.0f + x) * std::exp(-x)) * (1.0f / Whole)));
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
        float _moved    = 0.0f;   // What this picture has moved the value by.
        Soft _value;
    };

    const List<Track, MostTracks>& tracks() const
    {
        return _described->tracks;
    }

    const play::Effect* _described;  // Not a reference: the life is copied when an eye begins anew.
    std::array<Playing, MostTracks> _tracks{};
};

/**
 * @brief The class of one description, for the roster, which is a list of classes: `using Glow =
 * play::PlayedAs<effects::glow>;`. A description that the player cannot carry out does not compile.
 */
template <const play::Effect& Described>
class PlayedAs final : public Played {
    static_assert(sound(Described),
                  "This description cannot be played: sound() in engine/play/track.h lists what it must keep.");

public:
    PlayedAs() : Played(Described)
    {
    }
};

}  // namespace eyes::play
