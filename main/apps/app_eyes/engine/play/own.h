/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../kinds/listed.h"
#include "../model/rhythm.h"
#include "moved.h"
#include "played.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <span>
#include <string_view>

// The effects that come in the file of a pack, while the engine runs. An effect of the build is a class of its own,
// made from its description when the code is compiled (PlayedAs in played.h). For one of a file nothing is known before
// the file is read, so it is played here: by the same players, which get its description then.
//
// Only a build that is given its characters has this (EYES_CHARACTERS_LIVE). In any other one nobody includes it.

namespace eyes::play {

// Those of the file that is shown, and its word for the heavy scenes. A file from before there were effects in it has
// none to give, and then the build shows its own.
struct OwnEffects {
    std::span<const OwnEffect> effects;
    At30 at_30 = At30::EYES_AT_30;
    bool given = false;

    // The place of the one with this name, or -1.
    int place(std::string_view name) const
    {
        for (std::size_t i = 0; i < effects.size(); ++i)
            if (name == effects[i].effect.name) return int(i);
        return -1;
    }
};
namespace taken {
inline constinit OwnEffects own;
}
inline const OwnEffects& own_effects()
{
    return taken::own;
}

// The list of a character of the file, in the numbers of this build: first those of EYES_EFFECTS, then those of the
// file. Of two effects with one name that of the file is meant, so that a file shows the same in every build. A name
// that only the build has is that of its effect. And "every" is every effect of the file.
inline Shares shares_given(std::span<const Listed> list)
{
    constexpr std::string_view Built = EYES_TEXT(EYES_EFFECTS);
    constexpr int First              = names_in(Built);
    const OwnEffects& own            = own_effects();
    if (!own.given) return shares_in<Shares>(list, Built);
    return shares_by<Shares>(list, First, int(own.effects.size()), [&](std::string_view name) {
        const int place = own.place(name);
        return place >= 0 ? First + place : place_in(Built, name);
    });
}

/**
 * @brief The players of the effects of a file. There are fewer than a file may have effects, as a life is copied when
 * an eye begins anew: one is given to an effect when it is planned, and is its own until another effect needs it.
 *
 * At most five are needed at once. A use of the power has four parts, which are all planned before the first of them
 * begins, and the power comes only when nothing of it is left in the picture. Beside it there may be the gesture that
 * it cuts short.
 */
class OwnPlayers {
public:
    static constexpr int Places = 5;

    OwnPlayers()
    {
        for (int i = 0; i < Places; ++i) _order[i] = uint8_t(i);
    }
    // The player of this effect if it has one, else null.
    eyes::Effect* of(int which)
    {
        for (Player& one : _players)
            if (one.which == which) return &one.effect();
        return nullptr;
    }
    const eyes::Effect* of(int which) const
    {
        return const_cast<OwnPlayers*>(this)->of(which);
    }
    Times plan(int which, const Cue& cue, Dice& dice)
    {
        Player& its = given_to(which);
        its.asked   = ++_asked;
        return its.effect().plan(cue, dice);
    }
    // Each of them, in the order of their effects: as the effects of a build are, so that a pose is the same sum. One
    // that plays nothing is over.
    eyes::Effect* at(int place)
    {
        return &_players[_order[place]].effect();
    }
    const eyes::Effect* at(int place) const
    {
        return const_cast<OwnPlayers*>(this)->at(place);
    }

private:
    // An effect is asked whether it fits by its description, before it has a player.
    template <typename Plays>
    struct Playing final : Plays {
        using Plays::Plays;
        bool fits(const EyeDesign&) const override
        {
            return false;
        }
    };
    static constexpr Effect Nothing{};
    struct Player {
        int which      = -1;
        uint32_t asked = 0;  // When it was planned the last time: the later, the greater.
        Playing<PlayedWith<MostTracks>> tracks{Nothing};
        Playing<Moved> motion{Nothing};
        bool moves = false;

        eyes::Effect& effect()
        {
            return moves ? static_cast<eyes::Effect&>(motion) : tracks;
        }
    };
    // The one that it has. Else, of those that are over, the one that has not been asked for the longest: what is
    // planned and has not begun is over too, and was asked just now.
    Player& given_to(int which)
    {
        Player* its = nullptr;
        for (Player& one : _players) {
            if (one.which == which) return one;
            const auto rather = [](Player& one, Player& other) {
                const bool over = one.effect().over();
                return over != other.effect().over() ? over : one.asked < other.asked;
            };
            if (!its || rather(one, *its)) its = &one;
        }
        const Effect& described = own_effects().effects[std::size_t(which)].effect;
        *its                    = {};
        its->which              = which;
        its->tracks             = Playing<PlayedWith<MostTracks>>(described);
        its->motion             = Playing<Moved>(described);
        its->moves              = described.moves.motion != Motion::None;
        std::sort(_order.begin(), _order.end(),
                  [&](uint8_t one, uint8_t other) { return _players[one].which < _players[other].which; });
        return *its;
    }

    std::array<Player, Places> _players;
    std::array<uint8_t, Places> _order{};
    uint32_t _asked = 0;
};

}  // namespace eyes::play
