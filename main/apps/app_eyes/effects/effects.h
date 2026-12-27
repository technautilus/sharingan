/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "afterimage.h"
#include "blood.h"
#include "clench.h"
#include "effect.h"
#include "glow.h"
#include "heartbeat.h"
#include "negative.h"
#include "ring_push.h"
#include "turn.h"
#include <array>
#include <cstdint>
#include <string_view>
#include <tuple>
#include <type_traits>

// All effects of the watch, in the order in which the dice pick them: the one list that knows them all. A new effect
// goes to its end, so that those before it keep their places.
//
// A build may give another list to the compiler, as it may give another style or character (choice.h):
// -DEYES_EFFECTS=Turn,Glow. The test of the life is built that way, with the effects that it is written for: so it
// stays as it is when this list grows.
#ifndef EYES_EFFECTS
#define EYES_EFFECTS Turn, Afterimage, RingPush, Glow, Negative, Blood
#endif

namespace eyes {

// The place of a kind of effect in a roster, or -1.
template <typename Kind, typename... All>
constexpr int8_t place_of(const std::tuple<All...>*)
{
    const bool is[] = {std::is_same_v<Kind, All>...};
    for (int8_t i = 0; i < int8_t(sizeof...(All)); ++i)
        if (is[i]) return i;
    return -1;
}

/**
 * @brief All effects of the power, and the one place that knows them all. A new effect is its file in this folder,
 * its #include above and its name in EYES_EFFECTS above: nothing else changes for it.
 *
 * Here is also decided what one use of the power shows. One effect that the eye can show, and not the same as the
 * last time; one time in FollowOf another one follows it. They never run on top of each other. Only in the last eyes
 * two belong together: what turns in them turns when their rings are pushed out, and never alone. And now and then
 * an effect that closes the power comes at the very end: each of them that the eye can show throws the dice for it,
 * in their order here, and says itself how often it comes: see Effect::closes(). Not after a glow, of which a tenth
 * is still in the picture when the next effect begins: the two would be seen at once, in the heaviest picture that
 * there is.
 *
 * The life keeps one of these, says when the power is used, and asks for the pose. An effect has a number here: its
 * place in the roster.
 */
class Effects {
public:
    using Roster = std::tuple<EYES_EFFECTS>;

    static constexpr int Count    = std::tuple_size_v<Roster>;
    static constexpr int8_t None  = -1;
    static constexpr int FollowOf = 4;  // One of so many times a second effect follows the first.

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

    // What this eye shows this time. `last` is what it showed first the last time, and `wish` an effect that is
    // asked for by its number: it is shown alone, if the eye can show it.
    Program pick(const EyeDesign& eye, int8_t last, Dice& dice, int8_t wish = None) const
    {
        Program program;
        const auto fits = [&](int8_t which) { return which != None && (*this)[which].fits(eye); };
        if (fits(wish)) {
            program.add(wish);
            return program;
        }
        // In the last eyes a turn alone would hardly be seen: it goes with the push of their rings.
        constexpr int8_t Rings = place_of<RingPush>(static_cast<Roster*>(nullptr));
        constexpr int8_t Turns = place_of<Turn>(static_cast<Roster*>(nullptr));
        constexpr int8_t Glows = place_of<Glow>(static_cast<Roster*>(nullptr));
        const bool ringed      = fits(Rings);
        // One of those that the eye can show, but not `avoid`: the dice say which, if there is a choice. None of
        // those that close the power.
        const auto one = [&](int8_t avoid) {
            std::array<int8_t, Count> can{};
            int count = 0;
            for (int8_t i = 0; i < Count; ++i)
                if (i != avoid && (*this)[i].closes() == 0 && !(ringed && i == Turns) && fits(i)) can[count++] = i;
            return count == 0 ? None : can[count > 1 ? dice.next() % count : 0];
        };
        const auto add = [&](int8_t effect) {
            program.add(effect);
            if (effect == Rings && fits(Turns)) program.add(Turns, true);
        };
        const int8_t first = one(fits(last) ? last : None);
        if (first == None) return program;
        add(first);
        const bool follows  = dice.next() % FollowOf == 0;
        const int8_t second = follows ? one(first) : None;
        if (second != None) add(second);
        // What closes it: the first that throws its number.
        const bool glows = first == Glows || second == Glows;
        for (int8_t i = 0; i < Count; ++i) {
            const int of = (*this)[i].closes();
            if (of == 0 || !fits(i) || dice.next() % uint32_t(of) != 0) continue;
            if (!glows) add(i);
            break;
        }
        return program;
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

private:
    std::array<Effect*, Count> all()
    {
        return std::apply([](auto&... effect) { return std::array<Effect*, Count>{&effect...}; }, _roster);
    }
    std::array<const Effect*, Count> all() const
    {
        return std::apply([](const auto&... effect) { return std::array<const Effect*, Count>{&effect...}; }, _roster);
    }

    Roster _roster;
};

}  // namespace eyes
