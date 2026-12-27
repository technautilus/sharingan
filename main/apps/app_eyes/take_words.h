/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "changes/changes.h"
#include "effects/effects.h"
#include "engine/model/rhythm.h"
#include "engine/model/words.h"

namespace eyes {

namespace taken {
inline constinit WordLists lists = BuildWords;
}

// The words of the pack that is shown: those of the build, until a file is taken.
inline const WordLists& words_taken()
{
    return taken::lists;
}

// What a front end does with the words of a file, together with its eyes: every word that an effect or a change of the
// build asks for gets the number that it has in this file. Once for a file, between two pictures, and before one of its
// eyes is shown: an eye that is on the screen now is of the pack before, so it is begun anew. The letters of the lists stay
// where they are for as long as the pack is shown.
inline void take_words(const WordLists& lists)
{
    Effects::take_words(lists);
    changes::Roster::take_words(lists);
    taken::lists = lists;
}

// The same for the effects that the file brings itself, after its words. They lie in its table, and stay there for as
// long. A build that has its characters compiled has its effects compiled too, and takes none.
inline void take_effects([[maybe_unused]] std::span<const play::OwnEffect> effects, [[maybe_unused]] bool given,
                         [[maybe_unused]] At30 at_30)
{
#ifdef EYES_CHARACTERS_LIVE
    play::taken::own = given ? play::OwnEffects{effects, at_30, true} : play::OwnEffects{};
#endif
}

// And for the changes that it brings. `common` is the name of the one for every two eyes. A file that says nothing of
// changes gives an empty list, and its eyes get a quiet one: never those of the pack in this build, which belong to the
// eyes of that. nullptr: no file is shown, and the build has its own.
struct ChangesOfFile {
    std::span<const OwnChange> changes;
    std::string_view common;
    bool even = true;
};
inline void take_changes([[maybe_unused]] const ChangesOfFile* file)
{
#ifdef EYES_CHARACTERS_LIVE
    taken::changes = {};
    if (!file) return;
    taken::changes        = {file->changes, -1, file->even, true};
    taken::changes.common = taken::changes.place(file->common);
#endif
}

}  // namespace eyes
