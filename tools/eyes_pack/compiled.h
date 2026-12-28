/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eyes of the pack of this build as the compiler knows them, ready to be written as bytes: those of the table that
// tools/eyes/bake_eyes.py writes, with the names of their files, and all styles, characters, effects and changes of the
// pack.
//
// The table is read here as text, and its two functions get other names. So whoever includes this can have the eyes
// that the engine shows beside them, wherever those come from.
#pragma once
#include "apps/app_eyes/choice.h"
#include "apps/app_eyes/characters/characters.h"
#include "apps/app_eyes/engine/model/words.h"
#include "apps/app_eyes/engine/pack/writer.h"
#include "apps/app_eyes/styles/styles.h"
#include "changes.h"
#include "effects.h"
#define designs compiled_designs
#define design_file compiled_design_file
#ifndef EYES_TABLE
#define EYES_TABLE "apps/app_eyes/packs/eye_designs.cpp"
#endif
#include EYES_TABLE
#undef designs
#undef design_file

namespace eyes::pack {

static_assert(NoWord == NoKind && pack::MostKinds == eyes::MostKinds && pack::MostTags == eyes::MostTags);

// A list of words as the file has it: "tomoe mangekyo" for "tomoe, mangekyo".
inline std::string with_spaces(std::string_view list)
{
    std::string all;
    for (int i = 0; i < names_in(list); ++i) all += (i > 0 ? " " : "") + std::string(name_in(list, i));
    return all;
}

struct Compiled {
    std::string kinds = with_spaces(KindWords), tags = with_spaces(TagWords);
    std::vector<Eye> eyes;
    std::vector<int16_t> points;
    std::vector<std::vector<Character::Word>> never;  // Of each character.
    std::vector<Character> characters;
    EffectsOfBuild effects;
    ChangesOfBuild changes;
    Pack<Eye> pack;

    explicit Compiled(const About& about = {})
    {
        const auto all = compiled_designs();
        for (std::size_t i = 0; i < all.size(); ++i) {
            Eye eye;
            eye.design    = all[i];
            eye.id        = compiled_design_file(int(i));
            eye.look      = styles::Worn_by.of[i];
            eye.character = characters::Worn_by.of[i];
            eyes.push_back(eye);
        }
        for (std::size_t i = 0; i < characters::All.size(); ++i) {
            const characters::Lists& lists = characters::AllLists[i];
            never.emplace_back();
            for (const std::string_view word : lists.never)
                if (!word.empty()) never.back().push_back({word});  // A list with an empty word says nothing.
            characters.push_back({.habits  = characters::All[i],
                                  .never   = never.back(),
                                  .changes = lists.changes,
                                  .events  = lists.events});
        }
        points          = outlines_of(eyes);
        pack.about      = about;
        pack.words      = {kinds, tags};
        pack.outlines   = {points};
        pack.eyes       = {uint16_t(FirstEye), eyes};
        pack.looks      = {styles::All};
        pack.characters = {characters};
        pack.effects    = effects.record();
        pack.changes    = changes.record();
        pack.sizes      = sizes_of(pack);
    }
    Compiled(const Compiled&) = delete;  // The pack points into it.
};

}  // namespace eyes::pack
