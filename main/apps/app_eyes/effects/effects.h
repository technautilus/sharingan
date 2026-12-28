/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../choice.h"
#include "afterimage.h"
#include "appraise.h"
#include "beam.h"
#include "blood.h"
#include "cero.h"
#include "chakra_surge.h"
#include "cheer.h"
#include "clench.h"
#include "concern.h"
#include "deep_breath.h"
#include "discern.h"
#include "eclipse.h"
#include "../engine/kinds/effect.h"
#include "farsight.h"
#include "from_above.h"
#include "gather.h"
#include "glow.h"
#include "grin.h"
#include "hawk_strike.h"
#include "heartbeat.h"
#include "killing_intent.h"
#include "laugh.h"
#include "loom.h"
#include "moon_gaze.h"
#include "negative.h"
#include "notice.h"
#include "omen.h"
#include "outbreak.h"
#include "pang.h"
#include "pounce.h"
#include "quarry.h"
#include "recede.h"
#include "relish.h"
#include "ring_push.h"
#include "ring_wave.h"
#include "sand_coffin.h"
#include "sense.h"
#include "shy_smile.h"
#include "single_blow.h"
#include "smirk.h"
#include "sneer.h"
#include "snicker.h"
#include "soft_beats.h"
#include "sorrow.h"
#include "strike.h"
#include "tide.h"
#include "turn.h"
#include "twinkle.h"
#include "verdict.h"
#include <array>
#include <cstdint>
#include <string_view>
#include <tuple>
#ifdef EYES_CHARACTERS_LIVE
#include "../engine/play/own.h"
#endif

// The effects that are built, in the order in which the dice pick them, are a list of the pack of the build:
// EYES_EFFECTS in choice.h. A new effect is included above, and is in the watch of a pack that names it. The test of
// the life is built with the six effects that it is written for, whatever a pack names.

namespace eyes {

// Whether one of the effects of a roster moves the lids or the look.
template <typename Roster>
inline constexpr bool one_leans = false;
template <typename... Kinds>
inline constexpr bool one_leans<std::tuple<Kinds...>> = (Kinds::Leans || ...);
// And whether one takes light from the iris.
template <typename Roster>
inline constexpr bool one_dims = false;
template <typename... Kinds>
inline constexpr bool one_dims<std::tuple<Kinds...>> = (Kinds::Dims || ...);
// And whether one narrows or opens the pupil.
template <typename Roster>
inline constexpr bool one_widens = false;
template <typename... Kinds>
inline constexpr bool one_widens<std::tuple<Kinds...>> = (Kinds::Widens || ...);

/**
 * @brief All effects of the power, and the one place that knows them all. A new effect is its file in this folder
 * and its #include above, and its name in the list EYES_EFFECTS of a pack: nothing else changes for it.
 *
 * Here is also decided what one use of the power shows. One effect that the eye can show and that its character has on
 * its list, as often as the list says (engine/kinds/listed.h). Not the same as the last time, if there is another, but
 * for one with a greater share than others. One time in so many another one follows it: FollowOf of the character. They
 * never run on top of each other, but for those that belong together: an effect that joins another one begins with it,
 * and never comes alone in an eye that shows both: see Effect::joins(). And now and then an effect that closes the
 * power comes at the very end: each of them that the eye shows throws the dice for it, in their order here, and says
 * itself how often it comes, if the character does not: see Effect::closes(). Not after an effect that glows, of which
 * a tenth is still in the picture when the next one begins: the two would be seen at once, in the heaviest picture that
 * there is.
 *
 * The life keeps one of these, says when the power is used, and asks for the pose. An effect has a number here: its
 * place in the roster. In a build that is given a file while it runs, the effects of that file have the numbers behind
 * those of the roster, and own.h in engine/play/ plays them.
 */
class Effects {
public:
    using Roster = std::tuple<EYES_EFFECTS>;

    static constexpr int Built = std::tuple_size_v<Roster>;
#ifdef EYES_CHARACTERS_LIVE
    static constexpr int Count = Built + MostOwnEffects;  // A file has fewer, mostly: no eye shows what is not there.
#else
    static constexpr int Count = Built;
#endif
    static constexpr int8_t None = -1;

    // What one use of the power shows, in the order in which it begins. An effect begins when all before it are
    // over, or together with the one before it.
    struct Part {
        int8_t effect;
        bool together;
    };
    struct Program {
        std::array<Part, 4> parts{};
        int count = 0;
        void add(int8_t effect, bool together = false)
        {
            if (count < int(parts.size())) parts[count++] = {effect, together};
        }
    };

    // Looks the words up that the effects ask for: once for a pack, see take_words.h.
    static void take_words(const WordLists& lists)
    {
        [&]<typename... Kinds>(const std::tuple<Kinds...>*) {
            (take<Kinds>(lists), ...);
        }(static_cast<const Roster*>(nullptr));
    }

#ifdef EYES_CHARACTERS_LIVE
    // What can be asked of an effect, also of one that no player has. Where the file has none with this number it is
    // one that no eye can show.
    class One {
    public:
        const char* name() const
        {
            return built() ? built()->name() : own() ? own()->effect.name : "";
        }
        bool fits(const EyeDesign& eye) const
        {
            return built() ? built()->fits(eye) : own() && play::fits(own()->effect, eye, own()->tags);
        }
        int closes() const
        {
            return built() ? built()->closes() : own() ? own()->effect.closes_of : 0;
        }
        const char* joins() const
        {
            return built() ? built()->joins() : own() ? own()->effect.joins : nullptr;
        }
        bool glows() const
        {
            return built() ? built()->glows() : own() && own()->glows;
        }
        bool turns() const
        {
            return built() ? built()->turns() : own() && own()->turns;
        }
        bool over() const
        {
            const Effect* const player = built() ? built() : _all->_own.of(_which - Built);
            return !player || player->over();
        }

    protected:
        One(const Effects& all, int which) : _all(&all), _which(which)
        {
        }
        const Effect* built() const
        {
            return _which < Built ? _all->players()[_which] : nullptr;
        }
        const play::OwnEffect* own() const
        {
            const auto& all = play::own_effects().effects;
            return std::size_t(_which - Built) < all.size() ? &all[_which - Built] : nullptr;
        }
        const Effects* _all;
        int _which;
        friend class Effects;
    };
    One operator[](int which) const
    {
        return {*this, which};
    }
    // And what can be done with it. An effect of the file gets a player when it is planned.
    class Usable : public One {
    public:
        // It will be used: see Effect::plan().
        Times plan(const Cue& cue, Dice& dice) const
        {
            return _which < Built ? _its.players()[_which]->plan(cue, dice) : _its._own.plan(_which - Built, cue, dice);
        }
        void begin() const
        {
            if (Effect* const player = _which < Built ? _its.players()[_which] : _its._own.of(_which - Built))
                player->begin();
        }

    private:
        friend class Effects;
        Usable(Effects& all, int which) : One(all, which), _its(all)
        {
        }
        Effects& _its;
    };
    Usable operator[](int which)
    {
        return {*this, which};
    }
    // The number of the effect with this name, or None. One of the file stands for that of the build whose class has
    // its name, whichever of the two names it is asked for by.
    int8_t named(std::string_view name) const
    {
        const auto own = [](std::string_view name) {
            const int place = play::own_effects().place(name);
            return place < 0 ? None : int8_t(Built + place);
        };
        if (own(name) != None) return own(name);
        for (int8_t i = 0; i < Built; ++i)
            if (name == (*this)[i].name()) {
                const int8_t its = own(name_in(EYES_TEXT(EYES_EFFECTS), i));
                return its != None ? its : i;
            }
        return None;
    }
#else
    Effect& operator[](int which)
    {
        return *all()[which];
    }
    const Effect& operator[](int which) const
    {
        return *all()[which];
    }
    // The number of the effect with this name, or None.
    int8_t named(std::string_view name) const
    {
        for (int8_t i = 0; i < Count; ++i)
            if (name == (*this)[i].name()) return i;
        return None;
    }
#endif

    // Whether this eye can show it: its drawing has what the effect asks for, and an effect that turns the pattern is
    // only for an eye whose character lets it turn.
    bool fits(int which, const EyeDesign& eye) const
    {
        const auto& effect = (*this)[which];
        return effect.fits(eye) && (characters::AllTurn || !effect.turns() || characters::of(eye).turns);
    }
    // What the character of this eye shows when it answers to an event with its power, or with a gesture, in the numbers
    // of this build. The power by itself, at rest, is that of the tap if it has no row of its own. The names are looked
    // up each time, which is once for a use of the power: so nobody has to keep nine lists for each character.
    static Shares listed(const EyeDesign& eye, On on, Does does = Does::Power)
    {
        std::span<const Listed> list = characters::list_of(eye, on, does);
        if (on == On::Rest && does == Does::Power && list.empty()) list = characters::list_of(eye, On::Tap, does);
#ifdef EYES_CHARACTERS_LIVE
        return play::shares_given(list);
#else
        return shares_in<Shares>(list, EYES_TEXT(EYES_EFFECTS));
#endif
    }
    // Whether it shows it with its power: it can, and it is on the list of the tap, or on that of another event.
    bool shows(int which, const EyeDesign& eye) const
    {
        if (!fits(which, eye)) return false;
        for (int on = 0; on < EventCount; ++on)
            if (listed(eye, On(on)).share[which] > 0) return true;
        return false;
    }
    // The same for its gestures.
    bool moves(int which, const EyeDesign& eye) const
    {
        if (!fits(which, eye)) return false;
        for (int on = 0; on < EventCount; ++on)
            if (listed(eye, On(on), Does::Gesture).share[which] > 0) return true;
        return false;
    }
    // One time in so many it closes the power: as the list of the character says, or else as it says itself.
    int closes(int which, const Shares& given) const
    {
        const int own = (*this)[which].closes(), of = given.closes_of[which];
        return own != 0 && of != 0 ? of : own;
    }

    // What this eye shows this time with its power, that of this event: On::Tap, On::AfterFinger or On::Rest. `last` is
    // what it showed first the last time, and `wish` an effect that is asked for by its number: it is shown alone, if the
    // eye can show it, also when it is not on the list of its character. Films and tests wish, and the power that is the
    // answer to shaking: one().
    Program pick(const EyeDesign& eye, On on, int8_t last, Dice& dice, int8_t wish = None) const
    {
        Program program;
        if (wish != None && fits(wish, eye)) {
            program.add(wish);
            return program;
        }
        const Shares given = listed(eye, on);
        const auto has     = [&](int8_t which) { return which != None && given.share[which] > 0 && fits(which, eye); };
        // The effect that each of them comes together with in this eye, or None.
        std::array<int8_t, Count> with{};
        for (int8_t i = 0; i < Count; ++i) {
            const char* joins = (*this)[i].joins();
            with[i]           = joins != nullptr && has(named(joins)) ? named(joins) : None;
        }
        // Those that can come first: none that close the power or come together with another.
        const auto begins = [&](int8_t i) { return closes(i, given) == 0 && with[i] == None && has(i); };
        // One of those, but not `avoid`: the dice say which, if there is a choice, each as often as its share says.
        const auto one = [&](int8_t avoid) {
            std::array<int8_t, Count> can{};
            int count       = 0;
            uint32_t shares = 0;
            for (int8_t i = 0; i < Count; ++i)
                if (i != avoid && begins(i)) can[count++] = i, shares += given.share[i];
            if (count == 0) return None;
            if (count == 1) return can[0];
            uint32_t at = dice.next() % shares;
            int which   = 0;
            for (; at >= given.share[can[which]]; ++which) at -= given.share[can[which]];
            return can[which];
        };
        const auto add = [&](int8_t effect) {
            program.add(effect);
            for (int8_t i = 0; i < Count; ++i)
                if (with[i] == effect && has(i)) program.add(i, true);
        };
        // The same comes twice running only if its share is greater than that of another: it is what the eye mostly
        // shows, and could not come more often than every second time else.
        bool again = false;
        for (int8_t i = 0; i < Count && last != None; ++i)
            again = again || (begins(i) && given.share[i] < given.share[last]);
        int8_t first = one(again ? None : last);
        if (first == None) first = one(None);  // It has no other: the same again.
        if (first != None) {
            add(first);
            const uint32_t of   = characters::of(eye).follow_of;
            const bool follows  = of > 0 && dice.next() % of == 0;
            const int8_t second = follows ? one(first) : None;
            if (second != None) add(second);
        }
        // What closes it: the first that throws its number. In an eye that has nothing else it is all there is.
        bool glows = false;
        for (int i = 0; i < program.count; ++i) glows = glows || (*this)[program.parts[i].effect].glows();
        for (int8_t i = 0; i < Count; ++i) {
            const int of = closes(i, given);
            if (of == 0 || !has(i) || dice.next() % uint32_t(of) != 0) continue;
            if (!glows) add(i);
            break;
        }
        return program;
    }

    // One effect of a list, alone: a gesture, or the power that is the answer to shaking. Each comes as often as the list
    // says. None: there is none that this eye can show. Of "every" only those that come alone.
    int8_t one(const EyeDesign& eye, On on, Does does, Dice& dice) const
    {
        const Shares given = listed(eye, on, does);
        const auto share   = [&](int8_t i) {
            const bool alone = !given.every || ((*this)[i].closes() == 0 && !(*this)[i].joins());
            return alone && given.share[i] > 0 && fits(i, eye) ? uint32_t(given.share[i]) : 0u;
        };
        uint32_t shares = 0;
        int8_t which    = None;
        for (int8_t i = 0; i < Count; ++i)
            if (share(i) > 0) shares += share(i), which = i;
        if (which == None || shares == share(which)) return which;
        uint32_t at = dice.next() % shares;
        for (which = 0; at >= share(which); ++which) at -= share(which);
        return which;
    }

    void begin(int which)
    {
        (*this)[which].begin();
    }
    // The power is cut short, or its time is up: see Effect::stop().
    void stop()
    {
        for (Effect* effect : all())
            if (!effect->over()) effect->stop();
    }
    void update(float seconds)
    {
        for (Effect* effect : all())
            if (!effect->over()) effect->update(seconds);
    }
    // Something of the power is still in the picture.
    bool busy() const
    {
        for (const Effect* effect : all())
            if (!effect->over()) return true;
        return false;
    }
    // Seconds until nothing is, if nothing cuts it short.
    float left() const
    {
        float left = 0.0f;
        for (const Effect* effect : all())
            if (!effect->over()) left = std::max(left, effect->left());
        return left;
    }
    void show(Pose& pose) const
    {
        for (const Effect* effect : all())
            if (!effect->over()) effect->show(pose);
    }
    // Whether one of the effects of the build moves the lids or the look: else nobody is asked for it, in no picture.
    // An effect of a file may always do so.
    static constexpr bool Leans = characters::Live || one_leans<Roster>;
    // Whether one of them takes light from the iris: else the iris is not asked for it. One of a file may do that too.
    static constexpr bool Dims = characters::Live || one_dims<Roster>;
    // Whether one of them narrows or opens the pupil: else the shapes of the eye do not know which of them it is.
    static constexpr bool Widens = characters::Live || one_widens<Roster>;
    Lean lean() const
    {
        Lean lean;
        for (const Effect* effect : all())
            if (!effect->over()) effect->lean(lean);
        return held(lean);
    }

private:
    // An effect that is a class of its own, and no description, asks for no word.
    template <typename Kind>
    static void take(const WordLists& lists)
    {
        if constexpr (requires { Kind::Words; }) Kind::take_words(lists);
    }
#ifdef EYES_CHARACTERS_LIVE
    // Those of the build, by their numbers.
    std::array<Effect*, Built> players()
    {
        return std::apply([](auto&... effect) { return std::array<Effect*, Built>{&effect...}; }, _roster);
    }
    std::array<const Effect*, Built> players() const
    {
        return std::apply([](const auto&... effect) { return std::array<const Effect*, Built>{&effect...}; }, _roster);
    }
    // And with them the players of the file: all that can be in the picture.
    static constexpr int Players = Built + play::OwnPlayers::Places;
    std::array<Effect*, Players> all()
    {
        return every<Effect*>(*this);
    }
    std::array<const Effect*, Players> all() const
    {
        return every<const Effect*>(*this);
    }
    template <typename Player, typename All>
    static std::array<Player, Players> every(All& its)
    {
        std::array<Player, Players> all{};
        std::ranges::copy(its.players(), all.begin());
        for (int i = Built; i < Players; ++i) all[i] = its._own.at(i - Built);
        return all;
    }

    play::OwnPlayers _own;
#else
    std::array<Effect*, Count> all()
    {
        return std::apply([](auto&... effect) { return std::array<Effect*, Count>{&effect...}; }, _roster);
    }
    std::array<const Effect*, Count> all() const
    {
        return std::apply([](const auto&... effect) { return std::array<const Effect*, Count>{&effect...}; }, _roster);
    }
#endif

    Roster _roster;
};

}  // namespace eyes
