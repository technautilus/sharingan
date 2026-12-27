/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "changes/changes.h"
#include "effects/effects.h"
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

}  // namespace eyes
