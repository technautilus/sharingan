/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The effects of the pack of this build, ready to be written into a file: the record `effects`.
#pragma once
#include "apps/app_eyes/choice.h"
#include "apps/app_eyes/effects/effects.h"
#include "apps/app_eyes/engine/model/rhythm.h"
#include "apps/app_eyes/engine/model/words.h"
#include "apps/app_eyes/engine/pack/fields.h"
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

namespace eyes::pack {

// The effects of the pack, as a file has them. A file calls an effect as the lists of the characters do: by its name in
// EYES_EFFECTS, and not by that in its description, which is for films and tests.
//
// An effect that asks for a tag that the pack does not list is left out: no eye of the pack can show it, and the file
// has no word for it. And one that goes with an effect that the pack does not have goes with none.
struct EffectsOfBuild {
    struct One {
        std::string name;
        const play::Effect* effect;
        std::vector<TrackSaid> tracks;
    };
    std::vector<One> effects;
    std::vector<EffectSaid> said;

    EffectsOfBuild()
    {
        const auto add = [&]<typename Kind>(const Kind*, int place) {
            if constexpr (requires {
                              Kind::Description;
                          }) {  // Else a test has written it by hand: a file cannot say it.
                const play::Effect& effect = Kind::Description;
                if (asked_in(TagWords, effect.fits.tags) & NoTag) return;
                effects.push_back({std::string(name_in(EYES_TEXT(EYES_EFFECTS), place)), &effect, {}});
                for (const play::Track& track : effect.tracks) effects.back().tracks.push_back(said_of(track));
            }
        };
        [&]<typename... Kinds>(const std::tuple<Kinds...>*) {
            int place = 0;
            (add(static_cast<const Kinds*>(nullptr), place++), ...);
        }(static_cast<const Effects::Roster*>(nullptr));
        for (const One& one : effects) {
            const play::Effect& its = *one.effect;
            const char* joins       = "";
            for (const One& other : effects)
                if (its.joins && std::string_view(its.joins) == other.effect->name) joins = other.name.c_str();
            said.push_back({one.name.c_str(), its.fits, asked_in(TagWords, its.fits.tags), its.closes_of, joins,
                            one.tracks, its.moves});
        }
    }
    EffectsOfBuild(const EffectsOfBuild&) = delete;  // What is said points into it.

    static TrackSaid said_of(const play::Track& one)
    {
        TrackSaid track;
        track.keys    = {one.keys.begin(), one.keys.end()};
        track.outs    = {one.outs.begin(), one.outs.end()};
        track.follows = one.follows, track.beats = one.beats, track.every = one.every, track.cut = one.cut;
        track.cut_pace = one.cut_pace, track.gone = one.gone, track.after = one.after;
        return track;
    }

    // With the word of the pack for its heavy scenes.
    OwnEffects<Eye> record() const
    {
        return {uint8_t(At30::EYES_AT_30), said};
    }
};

}  // namespace eyes::pack
