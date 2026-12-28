/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../../choice.h"
#include EYES_FILE(../../effects, effects)
#include "dice.h"
#include "feel.h"
#include "pose.h"
#include "soft.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <memory>
#include <numbers>
#include <type_traits>
#include <utility>

namespace eyes {

/**
 * @brief What makes the resting eye alive: somebody behind it who decides, and a body that follows.
 *
 * After a change the eye rests like a pattern. Then, at a moment that nobody can guess, it blinks, and from then on
 * it is a whole eye, lit as far as its corners. It rests on you and blinks. Now and then it glances aside, or loses
 * interest: the look wanders off and the lids sink, until one jump brings it back. And sometimes it stares: it is on
 * you at once, with the lids wide open, and stays so. Rarely it glows for a while: its lids narrow a little, and a
 * light comes into the eye and goes again, slowly.
 *
 * Fight: while the watch is shaken the lids are wide open and the look jumps from point to point, exact and locked
 * between the jumps; harder shaking makes the jumps longer and the stops shorter. When the shaking ends, the look
 * comes back to the middle, the lids narrow to a glare in which the eye glows, and a blink ends it. For a while
 * after that it is more awake.
 *
 * Not everybody fights. A character names what its eye does while the watch is shaken, from when on the shaking is
 * hard for it and what it does then, and how it ends: On::ShakeLight and the three behind it (engine/kinds/events.h).
 * Whoever says nothing is only a little disturbed.
 *
 * A finger turns the pattern of an eye whose character says that it turns, and ends all that the eye does. Any other
 * eye stays alive under it: it looks at the finger, or its iris is pushed along, or it goes on with what it does
 * (On::Finger). When the finger has gone the look comes back, and the eye may blink or use its power.
 *
 * Now and then it makes a gesture of its own, if its character has some (Gestures): a nod, a twitch, a grin. That is an
 * effect, and no use of the power: nothing comes before it or after it, its lids and its look stay where they are but
 * for what the gesture does with them, and whatever ends the calm ends it.
 *
 * Nothing of it is a film. One side decides what comes next: where to look, which pose the lids should take, when
 * to blink. The other side is the body: a jump takes the longer the further it goes, a far one may shut the lid for a
 * moment, the lids follow the ball a little late, fly open fast and come back slowly, and a look that holds a point
 * still makes tiny jumps. So every pose has a way in and a way out, from wherever the body is.
 *
 * The power: now and then, and at once when it is asked for, the eye uses it. It is on you, and then something
 * shows the power: an effect, or one after another (effects/effects.h). The acting around it is done here. What the
 * power costs is seen in the lids, and depends on what kind of eye it is (Habits::powers). No two times are the same:
 * the dice say what comes before, whether the lids open, stay or narrow and how long they hold, how fast the eye
 * is this time, and how it ends.
 *
 * It takes the time, how hard the watch is shaken and where a finger is, and gives a pose. It knows nothing of the
 * screen or the sensor, and all its times and points come from a seed. A key or a finger ends everything within
 * feel::QuickEnd, from where it is and without a jump; the white goes out with it. The next rest begins anew.
 */
class Life {
    EYES_WEARS_A_STYLE
    EYES_HAS_A_CHARACTER

public:
    using Look = eyes::Look;
    using Pose = eyes::Pose;

    explicit Life(uint32_t seed = feel::LifeSeed) : _dice(seed) {}

    // Which eye it is: the eye itself says what can show its power, its style where its lids stand and how far it looks,
    // and its character what it does, how often and how fast, and what its power costs an eye of its kind.
    void be(const EyeDesign& eye)
    {
        _eye = &eye;
        // What it does, it ends as the eye that did it: the pose that it leaves is taken with the numbers of that
        // eye, before it puts on those of the next.
        if (!(wears(eye) && behaves_as(eye)) && !_ending && feel::Alive && !quiet()) leave();
        wear(eye);
        behave_as(eye);
    }
    // A tap: it is asked for its power, and uses it as soon as it is at rest, or does what its character says instead.
    // Not while it uses its power already, nor sooner than Habits::cast_again after that, nor in a fight or behind lids
    // that the shaking has shut, nor if a tap is nothing to it: false then, and nothing happens. The films and the tests may ask for one effect by its number in Effects: it is shown alone then, if the
    // eye can show it. A tap has a place, as that of a finger below: some eyes look there first.
    bool cast(int8_t effect = Effects::None, Look place = {0.0f, 0.0f})
    {
        come(_alone);
        if (!feel::Alive || _fight || casting() || hides(_answering)) return false;
        const Does answer = effect == Effects::None ? does(On::Tap) : Does::Power;
        if (answer == Does::Nothing) return false;
        // A gesture that it makes already goes on to its end.
        if (answer == Does::Gesture ? gesturing() : _since_cast < _habits->cast_again) return false;
        ask(On::Tap, effect, place);
        return true;
    }
    const Effects& effects() const
    {
        return _effects;
    }

    // The finger, before update(): whether one is on the glass, whether it is a hand and no tap any more, and where,
    // from the middle in parts of the way to the rim. Only for an eye whose pattern does not turn: for any other one a
    // finger is no rest.
    struct Touch {
        bool on = false, hand = false;
        Look at{0.0f, 0.0f};
    };
    void touch(const Touch& finger)
    {
        if (finger.on) come(_alone);
        take(_finger, finger);
    }

    // Once for a picture. At rest: no change, no turn, no finger, not opening and not leaving. How hard the
    // watch is shaken, 0..1, counts only then.
    void update(float seconds, bool rest, float shaken = 0.0f)
    {
        if (!feel::Alive) return;
        if (!rest) {
            if (!_ending) {
                if (quiet()) return anew();
                leave();
            }
            end(seconds);
            return;
        }
        if (_ending) {
            // It was only a moment: the rest goes on when all is back.
            end(seconds);
            if (_ending) return;
        }
        // No blink opens an eye that never blinks: it is there at once, and its lids come into sight from wide open.
        if (characters::Unblinking && !_awake && characters::never_blinks(*_habits)) {
            _awake = _seen = true;
            aim(Lid::Calm, _habits->settle_pace);
        }
        _shaken = std::clamp(shaken, 0.0f, 1.0f);
        if (_shaken >= _habits->fight_from) come(_alone);
        answer(_answering, seconds);
        mind(_finger, seconds);
        if (_count == 0 || (_asked && !changing(_answering))) plan();
        const bool alert = _alert > 0.0f;
        _alert           = std::max(_alert - seconds, 0.0f);
        lean(_slant, seconds);
        // It is not awake any more: the lid that hangs sinks again, if nothing else has moved it.
        if (_habits->droop > 0.0f && alert && _alert == 0.0f && !_casting && _glare_to == 0.0f &&
            _upper_to == hangs(true))
            aim(Lid::Calm, feel::DroopPace);
        _since_stare += seconds;
        _since_ember += seconds;
        _since_cast += seconds;
        pass(_alone, seconds);
        wait(_gesture, seconds);
        for (float left = seconds; left > 0.0f;) {
            const Step& step = _steps[_at];
            const float used = std::min(left, step.time - _done);
            const bool first = _done == 0.0f;
            _done += used;
            left -= used;
            act(step, step.time > 0.0f ? _done / step.time : 1.0f, first);
            if (_done < step.time) break;
            _done = 0.0f;
            _from = _look;
            if (++_at == _count) plan();
        }
        follow(seconds);
    }

    Pose pose() const
    {
        if (_ending) {
            Pose pose  = _left;
            const float part = _end_part;
            pose.look  = {pose.look.x * part, pose.look.y * part};
            pose.press *= part, pose.near *= part, pose.tight *= part, pose.split *= part, pose.glow *= part;
            if constexpr (Effects::Dims) pose.dim *= part, pose.dark *= part;
            if constexpr (Effects::Widens) pose.pupil *= part;
            pose.ink1 *= part, pose.ink2 *= part, pose.ink3 *= part, pose.ink4 *= part;
            pose.white *= part;
            end_size(pose, part);
            // A negative comes back from the middle, as it does by itself: Zone::burst().
            pose.negative.from += (pose.negative.to - pose.negative.from) * Zone::burst(part * feel::QuickEnd);
            // Blood runs off, as it does by itself.
            pose.blood.from += (pose.blood.to - pose.blood.from) * (1.0f - part);
            // The lids let go slowly at first: the white goes out where it stands, and is gone when they are open.
            const float held = part * (2.0f - part);
            pose.upper *= held, pose.lower *= held, pose.glare *= held, pose.bright *= held, pose.follow *= held;
            if constexpr (Effects::Leans || characters::Slants) pose.smile *= held;
            if constexpr (Effects::Leans || characters::Slants) pose.slant *= held;
            return pose;
        }
        // Never beyond wide open, not by the hair's breadth that a lid may swing over when it is told to go on more
        // slowly.
        const float blink = beaten(_beat, std::max(_blink, _dip));
        const float upper = std::max(_upper.value, 0.0f), lower = std::max(_lower.value, 0.0f);
        // How far the upper lid is shut: only then does it press the ball.
        const float shut = Effects::Leans ? std::max(blink, _lean.upper) : blink;
        Pose pose{.look   = look(),
                  .upper  = Effects::Leans ? lid(upper, _style->upper_wide, _lean.upper, blink)
                                           : upper + (1.0f - upper) * blink,
                  .lower  = Effects::Leans ? lid(lower, _style->lower_wide, _lean.lower, 0.0f) : lower,
                  .glare  = std::max(_glare.value, 0.0f),
                  .follow = _follow.value,
                  .white  = _white,
                  .press  = _style->press_most * shut * shut,
                  .near   = _near.value,
                  .tight  = _tight.value,
                  .glow   = _glow.value};
        pose.bright = _habits->glare_light * pose.glare;
        if constexpr (Effects::Leans || characters::Slants) {
            // An effect says a part of a face, and the character how far this eye goes with it. The smile that the eye
            // has at rest is there before it: an effect takes it the rest of the way, and one that lets the lids worry
            // or be angry takes it away.
            // Some smile a little and laugh with shut eyes: so there the way goes over to that of a laugh as the lid
            // shuts.
            const float rest = _style->upper_rest, shut = std::clamp((pose.upper - rest) / (1.0f - rest), 0.0f, 1.0f);
            const float laughs = shut * shut * (3.0f - 2.0f * shut);
            const float smile  = _lean.smile + smiles(_slant) * (1.0f - _lean.smile) * (1.0f - std::fabs(_lean.slant));
            pose.smile         = smile * (_habits->smile_most + (_habits->laugh_most - _habits->smile_most) * laughs);
        }
        if constexpr (Effects::Leans || characters::Slants) {
            // The lids slant by themselves, and an effect takes them the rest of the way to where it says.
            const float slant = _lean.slant + slants(_slant) * (1.0f - std::fabs(_lean.slant));
            pose.slant        = slant * (slant < 0.0f ? _habits->worry_most : _habits->anger_most);
        }
        tighten(_finger, pose);
        size_with_white(pose);
        _effects.show(pose);
        turns(_answering, pose);
        return pose;
    }
    // Where it looks: at its point, with the tiny jumps around it, and as far from there as an effect takes the look.
    // That is never further than this eye looks.
    Look look() const
    {
        Look look = _look;
        if constexpr (Effects::Leans) {
            const auto taken = [](float from, float lean, float before, float after) {
                if (lean == 0.0f) return from;
                const float to = from + lean * (lean < 0.0f ? before : after);
                return std::clamp(to, std::min(from, -before), std::max(from, after));
            };
            look = {taken(look.x, _lean.look_x, _style->look_wide, _style->look_wide),
                    taken(look.y, _lean.look_y, _style->look_up, _style->look_down)};
        }
        return {look.x + _tiny.x, look.y + _tiny.y};
    }
    // Only the pattern can be seen: lids wide open, the look in the middle and night around the iris.
    bool quiet() const
    {
        return pose() == Pose{};
    }
    bool fighting() const
    {
        return _fight;
    }
    // It answers to the shaking: it fights, or does what its character does instead.
    bool answering() const
    {
        return _fight || begun(_answering);
    }
    // What stands in the place of the pattern. It changes behind shut lids, but for one case: a key or a finger takes
    // it away at once.
    Sign sign() const
    {
        return _ending ? Sign::None : sign(_answering);
    }
    // The first blink of this rest has been: the eye is seen as a whole.
    bool awake() const
    {
        return _awake;
    }
    // It uses its power: from the first of it until nothing of any effect is left in the picture.
    bool casting() const
    {
        return _casting || (_effects.busy() && !gesturing());
    }
    // It makes a gesture by itself, from the first of it until nothing of it is left in the picture.
    bool gesturing() const
    {
        return moves(_gesture);
    }
    // It does what is the most work to draw: it uses its power, it fights, or it glows by itself. All of that is one
    // scene, without a gap: from the picture in which it begins until its last light is gone. So the way from a fight
    // to its glare belongs to it, and what comes before and after a light in the same plan.
    bool heavy() const
    {
        if (casting() || _asked || _fight || _won || _glow.value > 0.0f || lit(_gesture)) return true;
        return std::any_of(_steps.begin(), _steps.begin() + _count,
                           [](const Step& step) { return step.act == Act::Glow; });
    }

    // A point in one of eight directions, every eighth of a turn from the right, clockwise: so much of the way to
    // where the look of a fight ends there.
    static constexpr int Points = 8;
    Look point(int eighth, float part) const
    {
        constexpr float H = 0.70710678f;
        constexpr std::array<Look, Points> Ways = {{{1, 0}, {H, H}, {0, 1}, {-H, H}, {-1, 0}, {-H, -H}, {0, -1}, {H, -H}}};
        const Look way = Ways[eighth];
        return {_style->look_wide * part * way.x, (way.y > 0.0f ? _style->fight_down : _style->fight_up) * part * way.y};
    }
    // How long a jump of the look takes.
    float jumpTime(Look from, Look to) const
    {
        return _habits->jump_least + _habits->jump_each * std::hypot(to.x - from.x, to.y - from.y);
    }
    // What this eye does when that happens: engine/kinds/events.h.
    Does does(On event) const
    {
        return (*_habits)[event];
    }

private:
    enum class Act : uint8_t {
        Wait,  // The look holds its point, and is never quite still.
        Lock,  // It holds it exactly.
        Shut,
        Held,
        Open,
        Jump,
        Away,  // The look wanders to a point, slowly.
        Go,    // It goes with the finger,
        Back,  // and comes back when that has gone.
        Lids,  // The lids get another pose to go to. No time.
        Wake,  // Behind the shut lids: the eye becomes a whole eye, and the lids will open to their rest. No time.
        See,   // It has seen you, or lets go again: the ball comes nearer and its pattern draws together. No time.
        Show,  // An effect of the power begins. No time.
        Glow,  // The eye glows by itself, so much, or stops. No time.
    };
    // The poses that the lids go to. Apart is Wide after a blow, where a lid that hangs may stay lower. Narrow is a
    // part of the way to the glare. The last two are those of the power, and depend on the eye.
    enum class Lid : uint8_t { Calm, Wide, Apart, Alert, Bored, Glare, Narrow, Stare, Strain };
    struct Step {
        float time;
        Look to;
        float pace;
        Act act;
        Lid lid;
        int8_t effect;  // Of Act::Show: its number in Effects. Of Act::Wake: the sign from now on, if any.
    };
    static constexpr int MostSteps = 20;
    static constexpr float LongAgo = 1e6f;  // More seconds than any character waits.

    std::array<Step, MostSteps> _steps{};
    int _count  = 0;
    int _at     = 0;
    float _done = 0.0f;      // Seconds of the step.
    Look _from{0.0f, 0.0f};  // Where the look was when the step began.
    Look _look{0.0f, 0.0f};
    Look _tiny{0.0f, 0.0f};  // What a tiny jump has added to it,
    Look _tiny_to{0.0f, 0.0f};
    float _tiny_in = 0.0f;   // and the seconds until the next one.
    bool _still    = true;   // The look holds its point exactly.
    float _blink   = 0.0f;   // How far a blink has shut the upper lid, 0..1,
    float _dip     = 0.0f;   // and the small one at the start of a far jump.
    float _dip_time = -1.0f;  // Seconds of that, below zero without one.
    Soft _upper, _lower, _glare, _follow, _near, _tight, _glow;
    float _upper_to = 0.0f, _lower_to = 0.0f, _glare_to = 0.0f, _lid_pace = 1.0f;
    float _near_to = 0.0f, _tight_to = 0.0f, _see_pace = 1.0f;
    float _glow_to = 0.0f, _glow_pace = characters::GlowOut;
    float _white    = 0.0f;
    bool _awake     = false;
    float _shaken   = 0.0f;
    bool _fight     = false;
    bool _won       = false;  // The fight is over, and its end has not been shown.
    bool _seen      = false;  // The first blink of this rest is planned.
    float _alert    = 0.0f;   // Seconds that it stays more awake.
    float _lifted      = 1.0f;   // Of a lid that hangs so much is taken up by what it does now, or did last.
    float _since_stare = 0.0f;
    float _since_ember = 0.0f;
    // The power.
    const EyeDesign* _eye = &designs().front();
    Effects _effects;
    Lean _lean{};                       // Where they take the lids and the look in this picture.
    bool _asked      = false;          // For it, and it has not begun:
    On _asks         = On::Tap;        // by this event, a tap or a finger that has gone.
    int8_t _wish     = Effects::None;  // The effect that is asked for, if it is one.
    // Where the tap was that asked for it. In a build in which no eye looks there, there is nothing of it.
    struct Nowhere {};
    [[no_unique_address]] std::conditional_t<characters::LooksThere, Look, Nowhere> _tapped{};
    // How long nobody has touched the watch. In a build in which no eye gets bored by that, there is nothing of it.
    struct Never {};
    struct Alone {
        float time = 0.0f;
    };
    [[no_unique_address]] std::conditional_t<characters::Bored, Alone, Never> _alone{};
    int8_t _shown    = Effects::None;  // The effect that showed it first the last time.
    float _open      = 1.0f;   // This time the lids open so much of what the eye opens them at most,
    float _narrow    = 0.0f;   // or narrow so far on the way to the glare: also when it glows by itself.
    bool _casting    = false;
    float _since_cast = LongAgo;
    int8_t _point   = -1;     // Where the look jumped to last.
    uint8_t _last   = 0;      // What it did last.
    Dice _dice;
    // A key or a finger: what was left of the pose then, and how much of it is still there.
    bool _ending      = false;
    Pose _left{};
    float _end_part   = 0.0f;
    // The answers to shaking beside the fight. In a build in which every eye fights there is nothing of them.
    struct Fights {};
    struct Answering {
        enum class Out : uint8_t { No, Falls, Lies, Wakes };
        bool on    = false;  // The watch is shaken,
        bool hard  = false;  // and hard: from then on until it is over.
        bool due   = false;  // The answer has not begun: it waits for a blink or the power to end.
        bool begun = false;
        bool nods  = false;  // The lids have sunk with a nod, and come up a little.
        bool over  = false;  // The shaking is over, and the end of the answer has not been shown.
        bool breaks = false;  // It has got hard in the middle of a gesture: that one goes, and the answer begins anew.
        bool sprung = false;  // The lids have sprung open in this shaking.
        float drawn = 0.0f;   // The blows have drawn the pattern in by this part, and it has stayed so.
        Does now    = Does::Disturbed;
        float worn = 0.0f;  // How much of the shaking has got to it: feel::WornIn.
        // Of an eye that gets dizzy, or is knocked out.
        Sign sign   = Sign::None;  // In the place of the pattern.
        bool trades = false;       // The last blink was for a sign, that came or went.
        Out out     = Out::No;     // Knocked out: that goes on to its end, whatever the shaking does.
        float again = 0.0f;        // Seconds until it can be so again,
        float held  = 0.0f;        // and since the answer began or the sign changed.
        float swims = 0.0f;        // Where the look is on its way round, in turns.
        float turn  = 0.0f;        // The sign turns by this angle in this picture.
    };
    [[no_unique_address]] std::conditional_t<characters::Answers, Answering, Fights> _answering;

    // The finger on an eye whose pattern does not turn, or that lets you wait after a tap. In a build in which every
    // pattern turns and nobody waits there is nothing of it.
    struct Turning {};
    struct Touched {
        Touch now;
        bool was  = false;        // One was on the glass in the last picture,
        bool hand = false;        // and has been more than a tap.
        bool goes = false;        // The look or the iris goes with it.
        bool back = false;        // It has gone, and what follows that has not been shown:
        bool nods = false;        // a gesture, as it was more than a tap.
        Look from{0.0f, 0.0f};    // Where the finger came down,
        Look looked{0.0f, 0.0f};  // and the look when it began to go with it.
        Soft tight;               // The pattern draws together a little under it.
    };
    [[no_unique_address]] std::conditional_t<characters::Feels, Touched, Turning> _finger;

    // The gestures. In a build in which no eye has one there is nothing of them.
    struct Calm {};
    struct Gesturing {
        bool on     = false;    // One is in the picture,
        bool glows  = false;    // and it makes the eye glow.
        float since = LongAgo;  // Seconds since the last one was chosen.
    };
    [[no_unique_address]] std::conditional_t<characters::Gesture, Gesturing, Calm> _gesture;

    // The lids that slant while the watch is shaken, or always, and those that smile at rest. In a build without such
    // an eye there is nothing of them.
    struct Level {};
    struct Slanting {
        Soft now;
        Soft smile;          // At rest alone: shaking and the power take it away.
        float held = 0.0f;   // What shaking has made of it,
        bool on    = false;  // until the eye has answered to the end,
        bool ends  = false;  // which has begun.
    };
    [[no_unique_address]] std::conditional_t<characters::Slants, Slanting, Level> _slant;

    // The blinks of an eye that blinks like a clock. In a build without one there is nothing of them.
    struct Even {};
    struct Beating {
        float since = 0.0f;   // Seconds since the beat of the last one,
        float off   = 0.0f;   // so much later than its beat comes the next,
        float time  = -1.0f;  // seconds of the one that is seen, below zero without one,
        float shut  = 0.0f;   // and how far it has shut the lid.
    };
    [[no_unique_address]] std::conditional_t<characters::Beats, Beating, Even> _beat;

    void ask(On event, int8_t effect = Effects::None, Look place = {0.0f, 0.0f})
    {
        come(_alone);
        _asked = true, _asks = event;
        _wish = effect;
        mark(_tapped, place);
    }
    // From where everything is now to rest, at an even speed.
    void leave()
    {
        _left       = pose();
        _left.turn  = 0.0f;  // A pattern that turns by itself stops where it is.
        _ending     = true;
        _end_part   = 1.0f;
    }
    void end(float seconds)
    {
        if (!_ending) return;
        _end_part = std::max(_end_part - seconds / feel::QuickEnd, 0.0f);
        if (_end_part > 0.0f) return;
        anew();
    }
    // All is as before the first blink. Only the dice roll on, and it is the same eye, which may be asked for its
    // power.
    // The new life is made in the place of the old one, and not beside it: it holds the players of all effects, which
    // were 10 KB with a large pack, and that is the whole stack of the main task of a watch.
    void anew()
    {
        // What stays.
        struct Kept {
            const Style& looks;
            const Habits& does;
            const Style& style() const
            {
                return looks;
            }
            const Habits& habits() const
            {
                return does;
            }
        };
        const Kept worn{style(), habits()};
        const uint32_t dice = _dice.state();
        const auto eye      = _eye;
        const bool asked    = _asked;
        const On asks       = _asks;
        const auto wish = _wish, shown = _shown;
        const auto tapped = _tapped;

        std::destroy_at(this);
        std::construct_at(this, dice);
        _eye = eye, _asked = asked, _asks = asks, _wish = wish, _shown = shown;
        _tapped = tapped;
        if constexpr (characters::Strikes) {
            if (!_asked) _wish = Effects::None;  // The answer to the shaking is not for another rest.
        }
        wear(worn);
        behave_as(worn);
    }

    static float slants(const Level&)
    {
        return 0.0f;
    }
    static float slants(const Slanting& my)
    {
        return my.now.value;
    }
    static float smiles(const Level&)
    {
        return 0.0f;
    }
    static float smiles(const Slanting& my)
    {
        return my.smile.value;
    }
    static bool dazed(const Fights&)
    {
        return false;
    }
    // The shaking makes it dizzy, or disturbs it.
    static bool dazed(const Answering& my)
    {
        return my.on && (my.now == Does::Dizzy || my.now == Does::Disturbed);
    }
    // It does something else for the shaking, or no answer of it is left.
    bool level(const Fights&) const
    {
        return true;
    }
    bool level(const Answering& my) const
    {
        if (my.on) return my.now != Does::Fight;
        return !waits(my);
    }
    static void lean(Level&, float)
    {
    }
    void lean(Slanting& my, float seconds)
    {
        if (_fight || dazed(_answering)) {
            my.on = true, my.ends = false;
            my.held = _fight ? _habits->fight_slant : _habits->shaken_slant;
        } else if (!my.ends && !_won && level(_answering)) {
            my.on = false;  // It was over before the eye began to answer.
        }
        // Until the first blink it is only a pattern. A fight does not wait for that.
        const float to = !_awake && !_fight ? 0.0f : my.on ? my.held : _habits->rest_slant;
        my.now.go(to, my.on ? _habits->snap_pace : _habits->settle_pace, seconds);
        if (std::fabs(my.now.value - to) < 0.0001f) my.now.set(to);
        const bool busy   = my.on || casting();
        const float smile = _awake && !busy ? _habits->rest_smile : 0.0f;
        my.smile.go(smile, busy ? _habits->snap_pace : _habits->settle_pace, seconds);
        if (std::fabs(my.smile.value - smile) < 0.0001f) my.smile.set(smile);
    }
    // It has begun to end its answer: behind the blink of that, or with what comes next, the lids are level again.
    static void ending(Level&, bool)
    {
    }
    static void ending(Slanting& my, bool ends)
    {
        if (ends)
            my.ends = my.on;
        else if (my.ends)
            my.on = my.ends = false;
    }
    void hide(Level&)
    {
    }
    void hide(Slanting& my)
    {
        ending(my, false);
        if (my.on) return;
        my.now.set(_habits->rest_slant);
        if (!casting()) my.smile.set(_habits->rest_smile);
    }

    // The watch is shaken so hard: _shaken.
    void answer(Fights&, float)
    {
        if (!_fight && _shaken >= _habits->fight_from) {
            fight();
        } else if (_fight && _shaken < _habits->fight_until) {
            _fight = false;
            _won   = true;  // After the jump that is on its way.
        }
    }
    void fight()
    {
        // At once, also in the middle of a blink or of the glare: the lids fly open and the look jumps.
        _fight = true;
        _won   = false;
        plan();
    }
    void answer(Answering& my, float seconds)
    {
        my.worn += _shaken > my.worn ? (_shaken - my.worn) * (1.0f - std::exp(-seconds / feel::WornIn))
                                     : -std::min(seconds / feel::WornOut, my.worn - _shaken);
        if constexpr (characters::Signs) {
            daze(my, seconds);
            if (my.out != Answering::Out::No) return;
        }
        const bool was = my.on;
        my.on          = _shaken >= (was ? _habits->fight_until : _habits->fight_from) ||
                (characters::Signs && was && my.begun && my.now == Does::Dizzy && my.worn > feel::DazeOut);
        if (my.on) {
            const bool gentle = !was || !my.hard;
            my.hard           = !gentle || my.worn >= _habits->hard_from;
            if (!was) my.sprung = my.breaks = false, my.drawn = 0.0f;
            const Does now    = does(during(my));
            if (!was || now != my.now) {
                my.now  = now;
                my.held = 0.0f;
                my.over = my.begun = false;
                my.due             = now != Does::Fight || my.sign != Sign::None;
                if (!my.due) return fight();
                _fight = _won = false;
            }
            if (gentle && my.hard && now == Does::Gesture) breaks(_gesture, my);
        } else if (was) {
            // A fight ends after the jump that is on its way. An answer that had no time to begin has no end either.
            if (_fight)
                _fight = false, _won = true;
            else
                my.over = my.due = my.begun;
        }
        // Nobody sees where an answer that is not a fight begins: it lets a blink end, and one that is not moved also
        // the power.
        const Act act     = _steps[_at].act;
        const bool blinks = _blink > 0.0f && !(my.now == Does::Shut && my.begun);
        const bool moves  = act == Act::Jump || act == Act::Shut;
        if constexpr (characters::Signs) {
            // Hard shaking knocks it out for a moment, once what it did before has been seen.
            if (my.on && does(On::ShakeHard) == Does::KnockedOut && my.worn >= _habits->hard_from && my.again <= 0.0f &&
                my.held >= feel::KnockLeast && (my.begun || _fight) && !blinks && !moves && !casting()) {
                my.out = Answering::Out::Falls;
                _fight = _won = false;
                return plan();
            }
        }
        const bool waits = my.now == Does::Unmoved || my.now == Does::Gesture || (my.now == Does::Dizzy && my.over);
        if (my.due && _count > 0 && !blinks && !moves && !(waits && casting()) && !acts(_gesture, my)) plan();
    }
    // Which row it answers by while it is shaken. Knocked out it is for a moment only, and beside the other answer.
    On during(const Answering& my) const
    {
        const Does hard = does(On::ShakeHard);
        return my.hard && hard != Does::AsLight && hard != Does::KnockedOut ? On::ShakeHard : On::ShakeLight;
    }
    // An eye whose answer is a gesture ends the one that it makes: it does not break off a laugh, neither to begin
    // with one nor because nobody shakes it any more. Only shaking that gets hard breaks one off: that is seen at once.
    static void breaks(Calm&, Answering&)
    {
    }
    void breaks(Gesturing& my, Answering& answer)
    {
        if (!my.on) return;
        _effects.stop();
        answer.due = answer.breaks = true;
    }
    bool acts(const Calm&, const Answering&) const
    {
        return false;
    }
    bool acts(const Gesturing& my, const Answering& answer) const
    {
        return answer.now == Does::Gesture && !answer.breaks && my.on && _at > 0 && _steps[_at - 1].act == Act::Show;
    }
    static bool begun(const Fights&)
    {
        return false;
    }
    static bool begun(const Answering& my)
    {
        return my.on && my.begun;
    }
    static Sign sign(const Fights&)
    {
        return Sign::None;
    }
    static Sign sign(const Answering& my)
    {
        return my.sign;
    }
    static void turns(const Fights&, Pose&)
    {
    }
    static void turns(const Answering& my, Pose& pose)
    {
        if constexpr (characters::Signs) pose.turn += my.turn;
    }
    // The lids are shut: what stands in the place of the pattern may change.
    static void swap(Fights&, int8_t)
    {
    }
    static void swap(Answering& my, int8_t sign)
    {
        if constexpr (characters::Signs) {
            my.sign   = sign > 0 ? Sign(sign) : Sign::None;
            my.trades = sign >= 0;
            my.held   = 0.0f;
            my.turn   = 0.0f;  // The last bit of its turn was that of the sign before.
        }
    }
    // A blink changes the sign, or is about to: the power that is asked for waits until the lids are open again.
    static bool changing(const Fights&)
    {
        return false;
    }
    bool changing(const Answering& my) const
    {
        return characters::Signs && (my.trades || my.sign != Sign::None) && _blink > 0.0f;
    }
    // A tap clears its head: what it is asked for now is not cut short by the end of the dizziness.
    static void clear(Fights&)
    {
    }
    static void clear(Answering& my)
    {
        if constexpr (characters::Signs) {
            my.out = Answering::Out::No;
            if (my.now == Does::Dizzy) my.worn = std::min(my.worn, feel::DazeOut);
        }
    }
    // Dizzy or knocked out, picture by picture: the look, the lids, and how fast the sign turns.
    void daze(Answering& my, float seconds)
    {
        my.held += seconds;
        my.again             = std::max(my.again - seconds, 0.0f);
        constexpr float Turn = 2.0f * std::numbers::pi_v<float>;
        // The harder it has been shaken the faster the sign turns, and it slows down with what is left of that.
        const bool turning = my.now == Does::Dizzy && my.sign != Sign::None && my.sign == _habits->daze;
        const float strong = std::min(my.worn / _habits->hard_from, 1.0f);
        my.turn            = turning ? Turn * _habits->spin_pace * strong * seconds : 0.0f;
        if (my.out == Answering::Out::Lies && _steps[_at].act == Act::Lock) {
            // It trembles, less and less.
            const float left = std::max(1.0f - my.held / _habits->knock_held, 0.0f);
            _look            = {feel::Tremble * left * std::sin(95.0f * my.held), 0.0f};
        }
        if (my.now != Does::Dizzy || !my.on || !my.begun || !_awake || _casting || my.out != Answering::Out::No) return;
        const float most = std::min(my.worn / feel::DazeFrom, 1.0f);
        my.swims         = std::fmod(my.swims + feel::SwimTurns * seconds, 100.0f);
        const float high = std::min(_style->look_up, _style->look_down);
        const Look to    = {most * feel::SwimWide * _style->look_wide * std::cos(Turn * my.swims),
                            most * feel::SwimHigh * high * std::sin(Turn * my.swims)};
        const float gone = std::min(feel::SwimPace * seconds, 1.0f);
        _look            = {_look.x + (to.x - _look.x) * gone, _look.y + (to.y - _look.y) * gone};
        // Not in step with the look: so no two rounds are the same.
        const float hangs =
            my.sign == Sign::None ? 1.0f + feel::SwimLids * most * std::sin(Turn * 0.37f * my.swims) : feel::SignLids;
        _upper_to = _style->upper_rest * hangs, _lower_to = _style->lower_rest * std::min(hangs, 1.0f);
        _glare_to = 0.0f;
        _lid_pace = _habits->lid_pace;
    }
    // The lids are shut because the watch is shaken. A tap opens them, as it ends everything: a finger is no rest.
    static bool hides(const Fights&)
    {
        return false;
    }
    static bool hides(const Answering& my)
    {
        return my.now == Does::Shut && (my.on ? my.begun : my.over);
    }
    // What it does next while the watch is shaken, or when that is over. False: nothing of that kind.
    bool answers(Fights&)
    {
        return false;
    }
    bool answers(Answering& my)
    {
        if constexpr (characters::Signs) {
            using Out = Answering::Out;
            if (my.out == Out::Falls) {
                // For a moment nothing is left of it but the sign.
                my.out = Out::Lies;
                add(Act::See, 0.0f, {}, Lid::Calm, _habits->snap_pace);
                if (_look.x != 0.0f || _look.y != 0.0f) jump(_look, {0.0f, 0.0f}, false);
                behind(_habits->knock_out, Lid::Wide);
                add(Act::Lock, _habits->knock_held);
                return true;
            }
            if (my.out == Out::Lies) {
                my.out = Out::Wakes;
                behind(my.now == Does::Dizzy && my.worn > feel::DazeOut ? _habits->daze : Sign::None);
                add(Act::Lock, 0.15f);
                return true;
            }
            if (my.out == Out::Wakes) {
                my.out   = Out::No;
                my.again = feel::KnockAgain;
                // It is dizzy until that has gone. Any other eye is itself again if nobody shakes it any more.
                if (my.now != Does::Dizzy && _shaken < _habits->fight_until) my.on = false, my.over = true;
            }
            if (my.over && my.sign != Sign::None) {
                ending(_slant, true);
                // The blink that ends it is the one behind which the pattern comes back.
                my.due = my.begun = false;
                add(Act::Away, 0.25f, {0.0f, 0.0f});
                behind(Sign::None);
                add(Act::Wait, 0.4f);
                if (does(after(my)) == Does::Blink) my.over = false, _last = 0;
                return true;
            }
        }
        if (my.over) {
            my.over = my.due = false;
            if (_habits->blow_tight != 0.0f) add(Act::See, 0.0f);
            if (my.now == Does::Shut) {
                // It opens again when it has been quiet for a while, and is on you.
                _look = _from = {0.0f, 0.0f};
                add(Act::Held, feel::ShutOn, {1.0f, 0.0f});
                add(Act::Wake, 0.0f, {}, Lid::Calm);
                add(Act::Open, feel::ShutOpen, {1.0f, 0.0f});
            } else if (_look.x != 0.0f || _look.y != 0.0f) {
                add(Act::Away, 0.35f, {0.0f, 0.0f});
            }
            ends();
            return true;
        }
        if (!my.on) return false;
        if constexpr (characters::Signs) {
            if (my.now != Does::Dizzy && my.sign != Sign::None) {
                behind(Sign::None);  // The sign of what it did before.
                return true;
            }
            if (my.now == Does::Fight) {
                my.due = false;
                fight();
                return true;
            }
        }
        const bool first = !my.begun || my.breaks;
        my.due = my.breaks = false, my.begun = true;
        if (_habits->spring_open > 0.0f && my.hard && !my.sprung && _awake && my.now != Does::Shut &&
            my.now != Does::Dizzy) {
            my.sprung = _seen = true;
            spring(_habits->spring_open);
            add(Act::See, 0.0f);
            if (_look.x != 0.0f || _look.y != 0.0f) jump(_look, {0.0f, 0.0f}, false);
            add(Act::Lock, _habits->spring_held);
            return true;
        }
        switch (my.now) {
            case Does::Shut:
                if (first) add(Act::Shut, feel::ShutIn, {1.0f, 0.0f});
                if (first) add(Act::Wake, 0.0f, {}, Lid::Calm);
                add(Act::Held, 0.1f, {1.0f, 0.0f});
                break;
            case Does::Gesture:
                if (!_awake) {
                    blink(Lid::Calm, Blink::Plain);
                    break;
                }
                lids(Lid::Calm, _habits->lid_pace);
                add(Act::See, 0.0f);
                if (_look.x != 0.0f || _look.y != 0.0f) jump(_look, {0.0f, 0.0f}, false);
                add(Act::Lock, std::max(first ? 0.0f : between(feel::AgainFrom, feel::AgainTo), _effects.left()));
                gesture(_gesture, during(my));  // If it can show none, it goes on looking at you.
                break;
            case Does::Unmoved:
                if (_awake) lids(Lid::Calm, _habits->settle_pace);
                if (_habits->blow_tight != 0.0f && my.hard) {
                    if (_look.x != 0.0f || _look.y != 0.0f) jump(_look, {0.0f, 0.0f}, false);
                    draw(my);
                    break;
                }
                add(Act::See, 0.0f);
                if (_look.x != 0.0f || _look.y != 0.0f) jump(_look, {0.0f, 0.0f}, false);
                add(Act::Lock, 0.1f);
                break;
            case Does::Rocked: {
                if (!_awake) {
                    blink(Lid::Calm, Blink::Plain);
                    break;
                }
                add(Act::See, 0.0f);
                // The lids sink with a nod, come up a little, and sink again.
                my.nods          = !my.nods;
                const float gone = std::min(my.worn / _habits->hard_from, 1.0f);
                const float deep = feel::RockFrom + (feel::RockTo - feel::RockFrom) * gone;
                sink(my.nods ? deep : deep - feel::RockBack, feel::RockPace);
                const Look low{0.0f, 0.5f * _style->look_down};
                const float time = my.nods ? feel::RockDown : feel::RockUp;
                if (!(_look == low))
                    add(Act::Away, time, low);
                else
                    add(Act::Lock, time);
                break;
            }
            case Does::Dizzy:
                if constexpr (characters::Signs) {
                    if (!_awake) {
                        blink(Lid::Calm, Blink::Plain);
                        break;
                    }
                    if (first) add(Act::See, 0.0f);
                    // The look and the lids are not steps: they swim, daze().
                    if (my.sign != _habits->daze && my.worn > feel::DazeFrom) behind(_habits->daze);
                    add(Act::Lock, 0.05f);
                }
                break;
            default: {
                // Disturbed: the look slips, and is held again.
                if (!_awake) {
                    blink(Lid::Calm, Blink::Plain);
                    break;
                }
                add(Act::See, 0.0f);
                sink(feel::SlipLids, _habits->lid_pace);
                add(Act::Away, 0.16f, other(feel::SlipFar * (0.5f + 0.5f * _shaken)));
                add(Act::Lock, between(0.12f, 0.30f));
                break;
            }
        }
        _seen = true;
        return true;
    }
    static bool moves(const Calm&)
    {
        return false;
    }
    static bool moves(const Gesturing& my)
    {
        return my.on;
    }
    static bool lit(const Calm&)
    {
        return false;
    }
    static bool lit(const Gesturing& my)
    {
        return my.on && my.glows;
    }
    static void wait(Calm&, float)
    {
    }
    static void wait(Gesturing& my, float seconds)
    {
        my.since += seconds;
    }
    // Whether it may be a gesture now: the last one is long ago, and nothing of it is left.
    bool may(const Calm&) const
    {
        return false;
    }
    bool may(const Gesturing& my) const
    {
        return _habits->gesture_of > 0 && !my.on && my.since >= _habits->gesture_every;
    }
    // One of them, while the look and the lids go on as they are. False: this eye can show none.
    bool gesture(Calm&, On)
    {
        return false;
    }
    bool gesture(Gesturing& my, On event)
    {
        const int8_t which = _effects.one(*_eye, event, Does::Gesture, _dice);
        if (which == Effects::None) return false;
        const float varies = between(1.0f - _habits->pace_varies, 1.0f + _habits->pace_varies);
        const Times times  = _effects[which].plan({*_eye, _habits->power(_eye->kind).pace * varies, *_habits}, _dice);
        my.since           = 0.0f;
        add(Act::Show, 0.0f, {}, Lid::Calm, 0.0f, which);
        add(Act::Wait, times.over);
        return true;
    }
    // An effect begins, for the power or as a gesture.
    static void show(Calm&, int8_t)
    {
    }
    void show(Gesturing& my, int8_t effect)
    {
        my.on    = !_casting;
        my.glows = _effects[effect].glows();
    }
    // Nothing of an effect is in the picture any more.
    static void rest(Calm&)
    {
    }
    static void rest(Gesturing& my)
    {
        my.on = false;
    }
    // The power comes in the middle of a gesture: that one goes, and no effect begins before it is over. So long the
    // stare is held at least.
    static float held(Calm&, float hold)
    {
        return hold;
    }
    float held(Gesturing& my, float hold)
    {
        if (!my.on) return hold;
        _effects.stop();
        my.on = false;
        return std::max(hold, _effects.left());
    }
    // A blink behind which a sign comes into the place of the pattern, or leaves it.
    void behind(Sign sign, Lid lid = Lid::Calm)
    {
        add(Act::Shut, _habits->lid_shut, {1.0f, 0.0f});
        add(Act::Wake, 0.0f, {}, lid, 0.0f, int8_t(sign));
        add(Act::Held, std::max(_habits->lid_held, 0.05f), {1.0f, 0.0f});
        add(Act::Open, _habits->lid_open, {1.0f, 0.0f});
    }
    static void take(Turning&, const Touch&)
    {
    }
    static void take(Touched& my, const Touch& finger)
    {
        if (finger.on && !my.now.on) my.from = finger.at;
        my.now = finger;
    }
    // The power begins: it takes the look back to you, and the blink for a finger that has gone is not for a tap.
    static void forget(Turning&)
    {
    }
    static void forget(Touched& my)
    {
        my.back = false;
    }
    // A finger comes, or goes. An answer to shaking has its end first, and so has the power, unless it is a hand.
    void mind(Turning&, float)
    {
    }
    void mind(Touched& my, float seconds)
    {
        const bool free   = !_fight && !_won && !waits(_answering);
        const bool takes  = free && !_habits->turns;
        const bool counts = takes && my.now.on && (my.now.hand || !casting());
        const bool moves  = does(On::Finger) != Does::Nothing;
        const bool left   = my.was && !my.now.on;
        my.was            = my.now.on;
        my.hand           = my.now.on ? my.hand || my.now.hand : my.hand && left;
        // What says at once that the eye has felt it. A pattern that turns says it by that, or by the power that comes
        // at once: only if it lets you wait for that, it has this sign too.
        const bool waited = free && _habits->tap_wait_to > 0.0f && my.now.on && !casting();
        const bool shows  = counts || waited;
        my.tight.go(shows ? _habits->finger_tight : 0.0f, shows ? _habits->snap_pace : _habits->finger_back, seconds);
        if (!shows && my.tight.value < 0.0001f) my.tight.set(0.0f);
        if (counts && moves && !my.goes) {
            my.goes   = true;
            my.looked = _look;
            return plan();
        }
        const bool went = my.goes && !counts;
        if (went) my.goes = false;
        if (!takes || (!went && !left)) return;
        const Does after = does(On::AfterFinger);
        if (left && my.hand && after == Does::Power && !casting() && _since_cast >= _habits->cast_again)
            ask(On::AfterFinger);
        my.nods = my.hand && after == Does::Gesture;
        my.back = went || ((after == Does::Blink || my.nods) && !casting());
        if (my.back && !_asked) plan();
    }
    static bool waits(const Fights&)
    {
        return false;
    }
    bool waits(const Answering& my) const
    {
        // A sign that stands in the eye goes behind a blink, and no finger cuts that short.
        if (characters::Signs && (my.sign != Sign::None || my.out != Answering::Out::No || changing(my))) return true;
        return my.over || begun(my);
    }
    static void tighten(const Turning&, Pose&)
    {
    }
    static void tighten(const Touched& my, Pose& pose)
    {
        pose.tight += my.tight.value;
    }
    // What it does next because of a finger. False: nothing of that kind.
    bool felt(Turning&)
    {
        return false;
    }
    bool felt(Touched& my)
    {
        if (my.goes) {
            // An eye that was only a pattern is lit at once, as for its power.
            _awake = _seen = true;
            lids(Lid::Calm, _habits->lid_pace);
            add(Act::See, 0.0f);
            add(Act::Go, 0.25f);
            _last = 0;
            return true;
        }
        if (!my.back) return false;
        my.back = false;
        if (_look.x != 0.0f || _look.y != 0.0f) add(Act::Back, 5.0f / _habits->finger_back);
        if (my.nods) {
            // An eye that was only a pattern opens first.
            if (!_awake) blink(Lid::Calm, Blink::Plain);
            _seen = true;
            nod(On::AfterFinger);
            return true;
        }
        if (does(On::AfterFinger) == Does::Blink) blink();
        add(Act::Wait, between(0.4f, 1.0f));
        _last = 0;
        return true;
    }
    // One picture of the way with the finger, or back.
    void go(Turning&, Act, float)
    {
    }
    void go(Touched& my, Act now, float seconds)
    {
        if (now != Act::Go && now != Act::Back) return;
        Look to{0.0f, 0.0f};
        const float far = _habits->finger_far, wide = far * _style->look_wide;
        const float up = far * _style->look_up, down = far * _style->look_down;
        if (now == Act::Go && does(On::Finger) == Does::Push) {
            // First as far as the finger goes, and then less and less, up to where the eye looks at most.
            const auto pushed = [](float from, float by, float before, float after) {
                const float room = by < 0.0f ? before : after;
                const float to   = room > 0.0f ? from + room * by / (room + std::fabs(by)) : from;
                return std::clamp(to, std::min(from, -before), std::max(from, after));
            };
            to = {pushed(my.looked.x, (my.now.at.x - my.from.x) / pattern_size(), wide, wide),
                  pushed(my.looked.y, (my.now.at.y - my.from.y) / pattern_size(), up, down)};
        } else if (now == Act::Go) {
            const float x = std::clamp(my.now.at.x / feel::FingerRim, -1.0f, 1.0f);
            const float y = std::clamp(my.now.at.y / feel::FingerRim, -1.0f, 1.0f);
            to            = {x * wide, y * (y < 0.0f ? up : down)};
        }
        const float part = 1.0f - std::exp(-(now == Act::Go ? _habits->finger_pace : _habits->finger_back) * seconds);
        _look            = {_look.x + (to.x - _look.x) * part, _look.y + (to.y - _look.y) * part};
    }
    // The upper lid sinks this part of the way from its rest to shut.
    void sink(float part, float pace)
    {
        // Never less than it hangs by itself.
        const float down = _habits->droop > 0.0f ? std::max(part, _habits->droop) : part;
        _upper_to        = _style->upper_rest + (1.0f - _style->upper_rest) * down;
        _lower_to = _style->lower_rest;
        _glare_to = 0.0f;
        _lid_pace = pace;
    }
    // The lids spring open, this part of the way from their rest to wide open.
    void spring(float part)
    {
        _upper_to = _style->upper_rest + (_style->upper_wide - _style->upper_rest) * part;
        _lower_to = _style->lower_rest + (_style->lower_wide - _style->lower_rest) * part;
        _glare_to = 0.0f;
        _lid_pace = _habits->snap_pace;
    }
    // How long the look stays on a point in a fight, and how soon a blow follows the one before.
    float beat()
    {
        return (_habits->lock_to + (_habits->lock_from - _habits->lock_to) * _shaken) * between(0.8f, 1.2f);
    }
    // A blow that moves nothing but the pattern. Some of it may stay.
    void draw(Answering& my)
    {
        const float time = std::max(beat(), feel::BlowLeast), blow = _habits->blow_tight;
        const float room = TightBounds.greatest - std::fabs(blow);  // The next blow is seen too.
        add(Act::See, 0.0f, {0.0f, my.drawn + blow}, Lid::Calm, _habits->snap_pace);
        my.drawn = std::clamp(my.drawn + blow * _habits->blow_gathers, -room, room);
        add(Act::Lock, feel::BlowIn);
        add(Act::See, 0.0f, {0.0f, my.drawn}, Lid::Calm, feel::BlowBack);
        add(Act::Lock, time - feel::BlowIn);
    }
    // By which row it answers when the shaking is over. The look is on you.
    On after(const Fights&) const
    {
        return On::AfterShakeLight;
    }
    On after(const Answering& my) const
    {
        return my.hard && does(On::AfterShakeHard) != Does::AsLight ? On::AfterShakeHard : On::AfterShakeLight;
    }
    // An answer that is one gesture, a moment after what it did before: that of a tap comes at once. Without one that it
    // can show it blinks.
    void nod(On event)
    {
        const float quiet = event == On::Tap ? 0.0f : between(0.2f, 0.4f);
        add(Act::Lock, std::max(quiet, _effects.left()));
        if (!gesture(_gesture, event)) blink();
        _last = 0;
    }
    // A tap on an eye that answers with a gesture. The look comes to you, and the lids to their rest.
    void nod_at_tap()
    {
        forget(_finger);
        const bool whole = std::exchange(_awake, true);
        _seen            = true;
        if (characters::Signs && sign() != Sign::None) {
            behind(Sign::None);
            if (_look.x != 0.0f || _look.y != 0.0f) jump(_look, {0.0f, 0.0f}, false);
        } else {
            lids(Lid::Calm, _habits->lid_pace);
            const Look from = heed(tapped(_tapped), whole);
            if (from.x != 0.0f || from.y != 0.0f) comes(from);
        }
        add(Act::See, 0.0f);
        nod(On::Tap);
    }
    void ends()
    {
        const On event = after(_answering);
        ending(_slant, true);
        if constexpr (characters::Strikes) {
            if (does(event) == Does::Power && strikes(event)) return;
        }
        switch (does(event)) {
            case Does::Gesture:
                if (_awake) lids(Lid::Calm, _habits->settle_pace);
                nod(event);
                break;
            case Does::Glare:
                glare();
                break;
            case Does::SlowBlink:
                if (_awake) lids(Lid::Calm, _habits->settle_pace);
                add(Act::Lock, between(0.5f, 0.9f));
                blink_for(feel::SlowShut, feel::SlowHeld, feel::SlowOpen);
                add(Act::Wait, 0.8f);
                break;
            case Does::Gaze:
                if (_awake) lids(Lid::Calm, _habits->settle_pace);
                add(Act::Lock, between(_habits->after_from, _habits->after_to));
                blink_for(feel::SlowShut, feel::SlowHeld, feel::SlowOpen);
                add(Act::Wait, 0.4f);
                glance(true);
                _last = 1;
                return;
            case Does::Sleep:
                add(Act::Lock, 0.3f);
                blink_for(feel::SleepIn, between(_habits->after_from, _habits->after_to), feel::SleepOut);
                add(Act::Wait, 0.8f);
                break;
            default:
                add(Act::Lock, between(0.15f, 0.4f));
                blink();
                break;
        }
        _last = 0;
    }
    // It looks at you for a moment, and what plan() does next is the power, with one effect of that row, alone. False: it
    // can show none, or has only just used its power.
    bool strikes(On event)
    {
        if (_since_cast < _habits->cast_again) return false;
        const int8_t which = _effects.one(*_eye, event, Does::Power, _dice);
        if (which == Effects::None) return false;
        if (_awake) lids(Lid::Calm, _habits->settle_pace);
        add(Act::Lock, between(0.2f, 0.4f));
        _wish = which;
        _last = 0;
        return true;
    }
    void blink_for(float shut, float held, float open)
    {
        add(Act::Shut, shut, {1.0f, 0.0f});
        add(Act::Wake, 0.0f, {}, Lid::Calm);
        add(Act::Held, held, {1.0f, 0.0f});
        add(Act::Open, open, {1.0f, 0.0f});
    }
    // It has found you: the lids narrow, it glows, and a blink ends that.
    void glare()
    {
        lift(_habits->lift_in_fight);
        lids(Lid::Glare, _habits->glare_pace);
        add(Act::Glow, 0.0f, {_habits->glare_glow, 0.0f}, Lid::Calm, characters::number_of<&Habits::glow_in>(*_habits));
        add(Act::Lock, 0.6f + between(_habits->glare_from, _habits->glare_to));
        add(Act::Glow, 0.0f, {}, Lid::Calm, characters::number_of<&Habits::glow_out>(*_habits));
        _alert = _habits->alert_time + 4.0f;
        if (blinks(_habits->blink_ends)) blink();
    }

    // How far the lid of a blink is down: it gets faster on its way, and comes up fast at first and softly at the end.
    static float shutting(float part)
    {
        return part * std::sqrt(part);
    }
    static float opening(float part)
    {
        const float left = 1.0f - part;
        return left * left * left;
    }
    static void beat(Even&, float)
    {
    }
    // The beat goes on whatever the eye does. A blink that would come into its power, a fight or another blink is left
    // out, and the next one comes on its beat again.
    void beat(Beating& my, float seconds)
    {
        if (_habits->blink_every == 0.0f || !_awake) {
            my = {};
            return;
        }
        my.since += seconds;
        if (my.since >= _habits->blink_every + my.off) {
            my.since -= _habits->blink_every;
            my.off = between(-_habits->blink_spread, _habits->blink_spread);
            if (!casting() && !_fight && _blink == 0.0f) my.time = 0.0f;
        }
        if (my.time < 0.0f) return;
        my.time += seconds;
        const float held = _habits->lid_shut + _habits->lid_held, over = held + _habits->lid_open;
        my.shut = my.time < _habits->lid_shut ? shutting(my.time / _habits->lid_shut)
                  : my.time < held            ? 1.0f
                  : my.time < over            ? opening((my.time - held) / _habits->lid_open)
                                              : 0.0f;
        if (my.time >= over) my.time = -1.0f;
    }
    static float beaten(const Even&, float blink)
    {
        return blink;
    }
    static float beaten(const Beating& my, float blink)
    {
        return std::max(blink, my.shut);
    }
    // Whether what it does now ends in a blink, of a hundred times so often. If not, the lids go to where they rest by
    // themselves. One that blinks like a clock has no other blinks here.
    bool blinks(uint32_t of)
    {
        if (_habits->blink_every == 0.0f && (of >= 100 || next() % 100 < of)) return true;
        lids(Lid::Calm, _habits->settle_pace);
        return false;
    }

    // So many times as far as its style says does the look of a fight go. The iris stays on the screen.
    float reach() const
    {
        if (_habits->fight_reach == 1.0f) return 1.0f;
        const float widest = std::max({_style->look_wide, _style->fight_up, _style->fight_down});
        const float room   = 0.98f / (_style->iris_size * (1.0f + _habits->fight_ball)) - 1.0f - _habits->tiny_jump;
        return std::min(_habits->fight_reach, room / widest);
    }
    // A blow: the lids come together and the ball nearer, while the look jumps.
    void blow()
    {
        const float hard  = 0.5f + 0.5f * _shaken;
        const float shut  = _habits->fight_lids * hard;
        const float upper = lifted(_style->upper_alert), lower = _style->lower_alert;
        _upper_to = upper + (1.0f - upper) * shut, _lower_to = lower + (1.0f - lower) * 0.5f * shut, _glare_to = 0.0f;
        _lid_pace = _habits->snap_pace;
        _near_to  = _habits->fight_ball * hard;
        _tight_to = 0.0f;
        _see_pace = _habits->snap_pace;
    }

    void act(const Step& step, float part, bool first)
    {
        switch (step.act) {
        case Act::Wait:
            _still = false;
            break;
        case Act::Lock:
            _still = true;
            break;
        // A blink goes as far as its step says: all the way, or only a part of it.
        case Act::Shut:
            _blink = step.to.x * shutting(part);
            break;
        case Act::Held:
            _blink = step.to.x;
            break;
        case Act::Open: {
            _blink = step.to.x * opening(part);
            break;
        }
        case Act::Jump: {
            // Most of the way at the beginning, and no further than the point.
            if (first && step.pace > 0.0f) _dip_time = 0.0f;
            const float gone = 1.0f - (1.0f - part) * (1.0f - part);
            _look            = {_from.x + (step.to.x - _from.x) * gone, _from.y + (step.to.y - _from.y) * gone};
            _still           = true;
            _tiny = _tiny_to = {0.0f, 0.0f};
            if (part >= 1.0f) _look = step.to;
            break;
        }
        case Act::Away: {
            const float gone = part * part * (3.0f - 2.0f * part);  // Softly at both ends.
            _look            = {_from.x + (step.to.x - _from.x) * gone, _from.y + (step.to.y - _from.y) * gone};
            _still           = true;
            _tiny = _tiny_to = {0.0f, 0.0f};
            break;
        }
        case Act::Go:
        case Act::Back:
            _still = true;
            _tiny = _tiny_to = {0.0f, 0.0f};
            if (step.act == Act::Back && part >= 1.0f)
                _look = {0.0f, 0.0f};  // Less than a hundredth of the way is left.
            break;
        case Act::Lids:
            aim(step.lid, step.pace);
            break;
        case Act::Wake:
            // Nobody sees it happen: the lids are shut.
            _awake = true;
            swap(_answering, step.effect);
            aim(step.lid, _habits->lid_pace);
            hide(_slant);
            _upper.set(_upper_to), _lower.set(_lower_to), _glare.set(_glare_to);
            break;
        case Act::See:
            _near_to  = step.to.x;
            _tight_to = step.to.y;
            _see_pace = step.pace > 0.0f ? step.pace : _habits->settle_pace;
            break;
        case Act::Show:
            ending(_slant, false);  // A face of its own is not mixed with that of the shaking.
            _effects.begin(step.effect);
            show(_gesture, step.effect);
            break;
        case Act::Glow:
            _glow_to   = step.to.x;
            _glow_pace = step.pace;
            break;
        }
    }
    // Where the upper lid stands at rest: where the style says, or lower, if it hangs.
    float hangs(bool alert) const
    {
        if (alert) return lifted(_style->upper_alert);
        const float rest = _style->upper_rest;
        return _habits->droop > 0.0f ? rest + (1.0f - rest) * _habits->droop : rest;
    }
    // Where it goes when something takes it up to there: all the way, or a part of it, as the character says.
    float lifted(float to) const
    {
        return _habits->droop > 0.0f ? to + (hangs(false) - to) * (1.0f - _lifted) : to;
    }
    // So much of the lid that hangs is taken up now. One that is up already does not sink for that.
    void lift(float part)
    {
        _lifted = _alert > 0.0f ? std::max(_lifted, part) : part;
    }
    void aim(Lid lid, float pace)
    {
        const bool alert = _alert > 0.0f;
        switch (lid) {
        case Lid::Calm:
            _upper_to = hangs(alert), _lower_to = alert ? _style->lower_alert : _style->lower_rest;
            _glare_to = 0.0f;
            break;
        case Lid::Wide:
            _upper_to = _style->upper_wide, _lower_to = _style->lower_wide, _glare_to = 0.0f;
            break;
        case Lid::Apart:
            _upper_to = lifted(_style->upper_wide), _lower_to = _style->lower_wide, _glare_to = 0.0f;
            break;
        case Lid::Alert:
            _upper_to = lifted(_style->upper_alert), _lower_to = _style->lower_alert, _glare_to = 0.0f;
            break;
        case Lid::Bored:
            _upper_to = _style->upper_bored, _lower_to = _style->lower_bored, _glare_to = 0.0f;
            if (_habits->droop > 0.0f && !alert) _upper_to = std::max(_upper_to, hangs(false));
            break;
        case Lid::Glare:
            _upper_to = lifted(_style->upper_rest), _lower_to = _style->lower_rest, _glare_to = 1.0f;
            break;
        case Lid::Narrow:
            _upper_to = hangs(alert), _lower_to = alert ? _style->lower_alert : _style->lower_rest;
            _glare_to = _narrow;
            break;
        case Lid::Stare:
        case Lid::Strain: {
            // Open as far as this eye needs it for its power, from where the lids rest now. While it works the lower
            // lid is tense: it comes back up.
            const Power& power = _habits->power(_eye->kind);
            const float left         = 1.0f - power.open * _open;
            if (lid == Lid::Strain) lift(_habits->lift_at_power);
            const float upper = lifted(alert ? _style->upper_alert : _style->upper_rest);
            const float lower = alert ? _style->lower_alert : _style->lower_rest;
            _upper_to = _style->upper_wide + (upper - _style->upper_wide) * left;
            _lower_to = _style->lower_wide + (lower - _style->lower_wide) * left;
            if (lid == Lid::Strain) _lower_to += (lower - _lower_to) * power.strain;
            _glare_to = _narrow;  // Or they narrow instead.
            break;
        }
        }
        _lid_pace = pace;
    }
    // The body, after the one who decides.
    void follow(float seconds)
    {
        _upper.go(_upper_to, _lid_pace, seconds);
        _lower.go(_lower_to, _lid_pace, seconds);
        _glare.go(_glare_to, _lid_pace, seconds);
        _near.go(_near_to, _see_pace, seconds);
        _tight.go(_tight_to, _see_pace, seconds);
        _glow.go(_glow_to, _glow_pace, seconds);
        if (_glow_to == 0.0f && _glow.value < feel::GlowGone) _glow.set(0.0f);
        // What shows the power goes its own way. The power is not used up before the last of it is gone.
        _effects.update(seconds);
        if constexpr (Effects::Leans) _lean = _effects.lean();
        if (!_effects.busy())
            rest(_gesture);
        else if (!gesturing())
            _since_cast = 0.0f;
        // The white comes up as soon as the lids are not shut any more. An eye that fights has no time for a blink:
        // it is lit at once.
        if (_awake && _blink < 1.0f) _white = std::min(_white + seconds / feel::WhiteIn, 1.0f);
        // A blink that something has cut short opens fast.
        const Act now = _steps[_at].act;
        go(_finger, now, seconds);
        if (now != Act::Shut && now != Act::Held && now != Act::Open && now != Act::Wake) {
            _blink = std::max(_blink - seconds / feel::QuickEnd, 0.0f);
        }
        // The small blink of a far jump. A fight cuts it short, too.
        if (_dip_time >= 0.0f && !_fight) {
            _dip_time += seconds;
            const float part = _dip_time / _habits->dip_time;
            _dip = part >= 1.0f ? 0.0f : _habits->blink_dip * (part < 0.35f ? part / 0.35f : (1.0f - part) / 0.65f);
            if (part >= 1.0f) _dip_time = -1.0f;
        } else {
            _dip_time = -1.0f;
            _dip      = std::max(_dip - seconds / feel::QuickEnd, 0.0f);
        }
        beat(_beat, seconds);
        // Tiny jumps around the point that the look holds. Locked, it goes to the point itself.
        if (_still || !_awake) {
            _tiny_in = 0.0f;
            _tiny_to = {0.0f, 0.0f};
        } else {
            if (_tiny_in <= 0.0f) {
                _tiny_in = between(_habits->tiny_from, _habits->tiny_to);
            } else if ((_tiny_in -= seconds) <= 0.0f) {
                _tiny_to = {between(-_habits->tiny_jump, _habits->tiny_jump),
                            between(-0.5f * _habits->tiny_jump, 0.5f * _habits->tiny_jump)};
            }
        }
        const float dx = _tiny_to.x - _tiny.x, dy = _tiny_to.y - _tiny.y;
        const float far = std::hypot(dx, dy), step = seconds * (_habits->tiny_jump / _habits->jump_least);
        _tiny = far <= step ? _tiny_to : Look{_tiny.x + dx / far * step, _tiny.y + dy / far * step};
        _follow.go(look().y, _habits->follow_pace, seconds);
    }

    uint32_t next()
    {
        return _dice.next();
    }
    float between(float from, float to)
    {
        return _dice.between(from, to);
    }
    void add(Act act, float time, Look to = {0.0f, 0.0f}, Lid lid = Lid::Calm, float pace = 0.0f,
             int8_t effect = Effects::None)
    {
        if (_count < MostSteps) _steps[_count++] = {time, to, pace, act, lid, effect};
    }
    void lids(Lid lid, float pace)
    {
        add(Act::Lids, 0.0f, {}, lid, pace);
    }
    // A blink. Behind the shut lids they can become what they like. The plain one is always the same. The others
    // take a little more or less time, and now and then one is quick, or slow and heavy; one that may be a half one
    // is that now and then: the lid comes down a part of the way, and nothing can change behind it.
    enum class Blink : uint8_t { Plain, Whole, Any };
    void blink(Lid behind = Lid::Calm, Blink kind = Blink::Whole)
    {
        float time = 1.0f, depth = 1.0f;
        if (kind != Blink::Plain) {
            const uint32_t dice = next() % 100;
            time = dice < _habits->quick_of ? between(_habits->quick_from, _habits->quick_to)
                   : dice < _habits->quick_of + _habits->slow_of
                       ? between(_habits->slow_from, _habits->slow_to)
                       : between(1.0f - _habits->blink_varies, 1.0f + _habits->blink_varies);
            if (kind == Blink::Any && dice >= 100 - _habits->half_of) depth = between(_habits->half_from, _habits->half_to);
        }
        add(Act::Shut, _habits->lid_shut * time, {depth, 0.0f});
        if (depth == 1.0f) add(Act::Wake, 0.0f, {}, behind);
        add(Act::Held, _habits->lid_held * time, {depth, 0.0f});
        add(Act::Open, _habits->lid_open * time, {depth, 0.0f});
    }
    // A jump of the look. A far one may shut the lid for a moment, if the eye is calm.
    Look jump(Look from, Look to, bool calm = true)
    {
        const bool dip = calm && std::hypot(to.x - from.x, to.y - from.y) >= _habits->blink_jump && (next() & 1);
        add(Act::Jump, jumpTime(from, to), to, Lid::Calm, dip ? 1.0f : 0.0f);
        return to;
    }
    // Another point than the last one.
    Look other(float part)
    {
        _point = int8_t(_point < 0 ? next() % Points : (_point + 1 + next() % (Points - 1)) % Points);
        return point(_point, part);
    }
    // A point at one side, a little above or below the middle.
    Look aside(int side, float part)
    {
        const Look to = point(side > 0 ? 0 : Points / 2, part);
        return {to.x, between(-0.5f * _style->look_up, 0.5f * _style->look_down) * part};
    }

    // What the eye does next.
    void plan()
    {
        _count = _at = 0;
        _done        = 0.0f;
        _from        = _look;
        ending(_slant, false);
        // The power is used, or something has cut it short. What is left of its effects ends by itself.
        const bool spent = _casting;
        if (_casting) _casting = false, _since_cast = 0.0f;
        _effects.stop();
        // Its own light goes out too, unless what comes now lights it again: fast, if this cuts something short.
        if (_glow_to != 0.0f || _fight || _asked) _glow_pace = _habits->lid_pace;
        _glow_to = 0.0f;
        // The shaking is over, and it answers with its power: now, or not at all if anything else comes first.
        int8_t answer = Effects::None;
        if constexpr (characters::Strikes) {
            if (!_asked) answer = std::exchange(_wish, Effects::None);
        }
        if (_fight) {
            _asked = false;
            // One jump and its stop. Harder shaking: further and shorter. An eye that was only a pattern has no time
            // for its blink: it is lit at once, and its lids come into sight from wide open.
            _awake = true;
            lift(_habits->lift_in_fight);
            const bool blows = _habits->fight_lids > 0.0f || _habits->fight_ball > 0.0f;
            if (blows) {
                blow();
            } else {
                lids(Lid::Alert, _habits->snap_pace);
                add(Act::See, 0.0f);
            }
            const float far = _habits->fight_near + (1.0f - _habits->fight_near) * _shaken;
            const bool off = _look.x != 0.0f || _look.y != 0.0f;
            if (_habits->fight_home > 0 && off && next() % 100 < _habits->fight_home)
                jump(_look, {0.0f, 0.0f}, false);
            else
                jump(_look, other(far * between(0.85f, 1.0f) * reach()), false);
            if (blows) {
                lids(Lid::Apart, _habits->snap_pace);
                add(Act::See, 0.0f, {0.0f, 0.0f}, Lid::Calm, _habits->snap_pace);
            }
            add(Act::Lock, beat());
            _seen = true;
            return;
        }
        if (_won) {
            // One or two last jumps, back to the middle: it has found you.
            _won      = false;
            Look from = _look;
            for (int last = 1 + int(next() & 1); last > 0; --last) {
                from = jump(from, other(_habits->fight_near), false);
                add(Act::Lock, between(_habits->lock_from, _habits->lock_to));
            }
            jump(from, {0.0f, 0.0f}, false);
            add(Act::Lock, 0.12f);
            ends();
            return;
        }
        if (_asked) {
            _asked = false;
            clear(_answering);
            if (_asks == On::Tap && _wish == Effects::None && does(On::Tap) == Does::Gesture) return nod_at_tap();
            return power(true, _asks);
        }
        if (answers(_answering) || felt(_finger)) return;
        if constexpr (characters::Strikes) {
            if (answer != Effects::None) {
                _wish = answer;
                return power(false, On::Rest);
            }
        }
        if (spent) {
            // The use of its power has woken an eye whose lid hangs, if it took the lid up.
            if (_habits->droop > 0.0f && _habits->lift_at_power > 0.0f && _lifted > 0.0f)
                _alert = std::max(_alert, _habits->alert_time);
            // The lids come back slowly. An eye that it has cost much is mostly tired first: they sink. Mostly a
            // blink ends it, a tired eye may need two, and one that is not tired may do without.
            const uint32_t dice = next();
            const bool tired    = _habits->power(_eye->kind).tires && dice % 3 != 0;
            lids(tired ? Lid::Bored : Lid::Calm, _habits->settle_pace);
            add(Act::See, 0.0f);
            // The look stays locked for as long as something of the power is left in the picture.
            if (const float left = _effects.left(); left > 0.0f) add(Act::Lock, left);
            add(Act::Wait, between(0.4f, 0.9f) * (tired ? 1.5f : 1.0f));
            const uint32_t last = _habits->blink_after_power;
            if (last > 0 && (tired || (dice >> 8) % 3 >= 3 - last)) blink();
            // Without a blink the tired lids come up by themselves.
            if (last == 0 && tired) lids(Lid::Calm, _habits->settle_pace);
            if (last > 0 && tired && (dice >> 16) % 3 == 0) {
                add(Act::Lock, 0.07f);
                blink();
            }
            _last = 3;
            return;
        }
        if (!_seen || (characters::Answers && !_awake)) {
            // The first time after a rest has begun: until the blink it is only a pattern. Shaking may have thrown that
            // blink away, and an eye that never blinks by itself has no other.
            _seen = true;
            add(Act::Lock, between(feel::FirstFrom, feel::FirstTo));
            blink(Lid::Calm, Blink::Plain);
            add(Act::Wait, between(_habits->pause_from, _habits->pause_to));
            glance(true);
            _last = 1;
            return;
        }
        // Not the same twice, apart from resting on you; and the stare is rare.
        const bool awake = _alert > 0.0f;
        uint8_t what     = 0;
        const uint32_t dice = next() % 100;
        const uint32_t glances = _habits->glance_of, wanders = glances + bored(_alone);
        const uint32_t stares = wanders + _habits->stare_of;
        const uint32_t glows = stares + _habits->ember_of;
        if (dice < glances) what = 1;                                           // A glance.
        else if (dice < wanders && !awake) what = 2;                            // It loses interest.
        // What cannot be now leaves its share to the next. A share of none gets nothing from that: it never happens.
        else if (_habits->stare_of > 0 && dice < stares && _since_stare >= _habits->stare_every) what = 3;  // The stare.
        else if (_habits->ember_of > 0 && dice < glows && _since_ember >= _habits->ember_every) what = 4;   // It glows.
        else if (may(_gesture) && dice < glows + _habits->gesture_of)
            what = 5;  // One of its gestures.
        if (what == _last) what = 0;
        _last = what;
        switch (what) {
        case 1:
            glance(next() % 3 == 0);
            add(Act::Wait, between(0.4f, 1.0f) * (awake ? 0.6f : 1.0f));
            break;
        case 2: {
            const int side = next() & 1 ? 1 : -1;
            const Look to  = {side * _style->look_wide * between(0.35f, 0.6f), _style->look_down * between(0.3f, 0.7f)};
            lids(Lid::Bored, _habits->settle_pace);
            add(Act::Away, between(_habits->away_from, _habits->away_to), to);
            add(Act::Wait, between(_habits->away_held_from, _habits->away_held_to));
            lids(Lid::Calm, _habits->lid_pace);
            jump(to, elsewhere() ? home() : Look{0.0f, 0.0f});
            add(Act::Wait, between(0.5f, 1.2f));
            break;
        }
        case 3:
            _since_stare = 0.0f;
            // Now and then the stare is the beginning of the power.
            if (_since_cast >= _habits->cast_every && next() % _habits->cast_of == 0)
                return power(false, On::Rest);
            if (_look.x != 0.0f || _look.y != 0.0f) jump(_look, {0.0f, 0.0f}, false);
            add(Act::Lock, 0.10f);
            lids(Lid::Wide, _habits->snap_pace);
            add(Act::See, 0.0f, {_habits->stare_near, _habits->stare_tight}, Lid::Wide, _habits->snap_pace);
            add(Act::Lock, between(_habits->stare_from, _habits->stare_to));
            lids(Lid::Calm, _habits->settle_pace);
            add(Act::See, 0.0f);
            add(Act::Wait, between(0.6f, 1.0f));
            if (blinks(_habits->blink_ends)) blink();
            break;
        case 4:
            // It glows for a while, by itself. It is on you, its lids narrow a little or not at all, and the light
            // comes and goes slowly; the lids let go while it goes out, and a blink ends it.
            _since_ember = 0.0f;
            if (_look.x != 0.0f || _look.y != 0.0f) jump(_look, {0.0f, 0.0f});
            add(Act::Lock, between(0.2f, 0.5f));
            _narrow = between(0.0f, _habits->ember_narrow);
            lids(Lid::Narrow, _habits->settle_pace);
            add(Act::Glow, 0.0f, {between(_habits->ember_from, _habits->ember_to), 0.0f}, Lid::Calm,
                characters::number_of<&Habits::glow_in>(*_habits));
            add(Act::Lock, between(_habits->ember_held_from, _habits->ember_held_to));
            add(Act::Glow, 0.0f, {}, Lid::Calm, characters::number_of<&Habits::glow_out>(*_habits));
            lids(Lid::Calm, _habits->settle_pace);
            add(Act::Wait, between(_habits->ember_out_from, _habits->ember_out_to));
            if (blinks(_habits->blink_ends)) blink();
            break;
        case 5:
            if (gesture(_gesture, On::Rest)) break;
            _last = 0;
            [[fallthrough]];
        default: {
            // It rests on you, mostly for a few seconds: now and then only for a moment, or for a long time.
            if (elsewhere() && !(_look == home())) jump(_look, home());
            const uint32_t dice = next() % 100;
            const bool brief = dice < _habits->brief_of, lasting = !brief && dice < _habits->brief_of + _habits->long_of;
            const float hold = brief     ? between(_habits->brief_from, _habits->hold_from)
                               : lasting ? between(_habits->hold_to, _habits->long_to)
                                         : between(_habits->hold_from, _habits->hold_to);
            add(Act::Wait, hold * (awake ? 0.6f : 1.0f));
            if (!blinks(_habits->blink_of)) break;
            blink(Lid::Calm, Blink::Any);
            if (next() % (lasting ? _habits->long_twice_of : _habits->twice_of) == 0) {
                add(Act::Lock, 0.07f);
                blink();
            }
            break;
        }
        }
    }
    // Some look to the place of a tap first, and stay there for a moment, or for as long as they let you wait. What says
    // at once that the eye has felt it is the matter of the finger (finger_tight). Where the look is after that. An eye
    // that was only a pattern has its lids in the meantime.
    Look heed(Look place, bool whole)
    {
        const bool there = place.x != 0.0f || place.y != 0.0f, waits = _habits->tap_wait_to > 0.0f;
        if (!whole && (there || waits)) lids(Lid::Calm, _habits->lid_pace);
        const Look from = there ? jump(_look, place, false) : _look;
        if (waits)
            add(Act::Lock, between(_habits->tap_wait_from, _habits->tap_wait_to));
        else if (there)
            add(Act::Lock, between(0.12f, 0.25f));
        return from;
    }
    // From there to you.
    void comes(Look from)
    {
        if (_habits->tap_comes > 0.0f)
            add(Act::Away, _habits->tap_comes, {0.0f, 0.0f});
        else
            jump(from, {0.0f, 0.0f}, false);
    }
    // The power: the stare, and then what shows it, by the row of that event. Asked for, it begins at once.
    void power(bool at_once, On event)
    {
        const Power& power = _habits->power(_eye->kind);
        const bool whole         = _awake;
        lift(at_once ? _habits->lift_at_tap : _habits->lift_at_power);
        forget(_finger);
        _casting     = true;
        _since_stare = 0.0f;
        // How it looks at you for it: mostly its lids hardly move, or they narrow, the more, the more the power costs
        // the eye. Only now and then they open, a little or all the way that its kind opens them.
        const uint32_t face = next() % 100;
        const bool opens = face < _habits->open_of, still = !opens && face < _habits->open_of + _habits->still_of;
        _open   = opens ? between(_habits->open_least, 1.0f) : still ? between(0.0f, _habits->still_most) : 0.0f;
        _narrow = opens || still ? 0.0f
                                 : between(_habits->narrow_least, 1.0f) *
                                       (_habits->narrow_strong +
                                        (_habits->narrow_weak - _habits->narrow_strong) * power.open);
        // An eye that was only a pattern is lit at once, as in a fight: its lids come into sight from wide open.
        _awake = _seen = true;
        // A sign in the place of the pattern goes behind a blink, whatever the character says.
        const bool signs = characters::Signs && sign() != Sign::None;
        const Look place       = at_once && !signs ? tapped(_tapped) : Look{0.0f, 0.0f};
        const bool looks_there = place.x != 0.0f || place.y != 0.0f;
        Look from              = at_once ? heed(place, whole) : _look;
        // What comes before the stare: nothing, a blink that opens into it, or the look goes aside for a moment
        // first. A blink would give away an eye that was only a pattern.
        const uint32_t before = whole ? next() % 4 : 0;
        const bool looks_aside = !signs && !looks_there && before >= 4 - _habits->aside_before;
        const bool begins =
            signs || (!looks_aside && !looks_there && before >= 4 - _habits->aside_before - _habits->blink_before);
        if (looks_aside) {
            // One throw after the other: C++ leaves open which of two arguments is worked out first.
            const int side = next() & 1 ? 1 : -1;
            from           = jump(from, aside(side, between(0.3f, 0.55f)), false);
            add(Act::Lock, between(0.12f, 0.25f));
        }
        if (from.x != 0.0f || from.y != 0.0f) comes(from);
        if (begins) {
            blink(Lid::Stare, Blink::Plain);
        } else {
            if (!at_once || looks_aside || looks_there) add(Act::Lock, at_once || looks_aside ? 0.06f : 0.10f);
            lids(Lid::Stare, _habits->snap_pace);
        }
        add(Act::See, 0.0f, {_habits->stare_near, _habits->stare_tight}, Lid::Stare, _habits->snap_pace);
        const float hold =
            between(_habits->cast_hold_from, _habits->cast_hold_to) * (still ? _habits->still_hold : 1.0f);
        add(Act::Lock, held(_gesture, hold));
        // What shows the power this time: Effects picks it. Each effect throws its own dice now, and begins when
        // those before it are over, or together with the one before it. The lids strain from the first one on, and
        // let go while the last of it runs out.
        const Effects::Program program = _effects.pick(*_eye, event, _shown, _dice, _wish);
        _wish = Effects::None;
        // The eye is never quite as fast as the last time.
        const Cue cue{*_eye, power.pace * between(1.0f - _habits->pace_varies, 1.0f + _habits->pace_varies), *_habits};
        Times group{};  // Of the effects that begin together.
        for (int i = 0; i < program.count; ++i) {
            const Effects::Part part = program.parts[i];
            if (i == 0) {
                _shown = part.effect;
                lids(Lid::Strain, _habits->lid_pace);
            } else if (!part.together) {
                add(Act::Lock, group.over);
                group = {};
            }
            const Times times = _effects[part.effect].plan(cue, _dice);
            add(Act::Show, 0.0f, {}, Lid::Strain, 0.0f, part.effect);
            group = {std::max(group.held, times.held), std::max(group.over, times.over)};
        }
        if (program.count > 0) add(Act::Lock, group.held);
        _last = 3;
    }
    // Somebody has come, and time goes by without anybody.
    static void come(Never&)
    {
    }
    static void come(Alone& my)
    {
        my.time = 0.0f;
    }
    static void pass(Never&, float)
    {
    }
    static void pass(Alone& my, float seconds)
    {
        my.time += seconds;
    }
    // Of a hundred times it loses interest so often: more and more when nobody comes, up to AwayMost.
    uint32_t bored(const Never&) const
    {
        return _habits->away_of;
    }
    uint32_t bored(const Alone& my) const
    {
        const uint32_t least = _habits->away_of, most = _habits->away_most;
        if (most <= least) return least;
        return least + uint32_t((most - least) * std::min(my.time / _habits->bored_after, 1.0f) + 0.5f);
    }
    static void mark(Nowhere&, Look)
    {
    }
    static void mark(Look& mine, Look place)
    {
        mine = place;
    }
    // Where an eye looks at a tap: to the place of it, as far as its character goes. The middle if it does not.
    static Look tapped(const Nowhere&)
    {
        return {0.0f, 0.0f};
    }
    Look tapped(Look place) const
    {
        const float far = _habits->tap_look;
        if (far == 0.0f || std::hypot(place.x, place.y) < feel::TapMiddle) return {0.0f, 0.0f};
        const float x = std::clamp(place.x / feel::FingerRim, -1.0f, 1.0f);
        const float y = std::clamp(place.y / feel::FingerRim, -1.0f, 1.0f);
        return {far * x * _style->look_wide, far * y * (y < 0.0f ? _style->look_up : _style->look_down)};
    }
    // A calm glance: to one side, or to one and then to the other, and back.
    // Its look does not rest on you, but past you.
    bool elsewhere() const
    {
        return _habits->home_x != 0.0f || _habits->home_y != 0.0f;
    }
    Look home() const
    {
        const float y = _habits->home_y;
        return {_habits->home_x * _style->look_wide, y * (y > 0.0f ? _style->look_down : _style->look_up)};
    }
    void glance(bool both)
    {
        if (elsewhere()) {
            // From there it comes to you, holds you for a while, and leaves you again.
            if (_look.x != 0.0f || _look.y != 0.0f) jump(_look, {0.0f, 0.0f});
            add(Act::Wait, between(_habits->side_lock_from, _habits->side_lock_to));
            jump({0.0f, 0.0f}, home());
            return;
        }
        const int side = next() & 1 ? 1 : -1;
        Look from      = _look;
        from           = jump(from, aside(side, between(_habits->side_from, _habits->side_to)));
        add(Act::Wait, between(_habits->side_lock_from, _habits->side_lock_to));
        if (both) {
            from = jump(from, aside(-side, between(_habits->side_from, _habits->side_to)));
            add(Act::Wait, between(_habits->side_lock_from, _habits->side_lock_to));
        }
        jump(from, {0.0f, 0.0f});
    }
};

}  // namespace eyes
