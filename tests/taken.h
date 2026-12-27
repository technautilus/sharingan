/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The eyes of the build with the numbers of another file of words, as the reader of a pack file makes them: each has the
// words that it was drawn with, and a word that the file does not have is none.
#include "../main/apps/app_eyes/take_words.h"
#include <span>
#include <vector>

namespace eyes {

inline std::vector<EyeDesign> as_in_a_file(std::span<const EyeDesign> built, const WordLists& lists)
{
    std::vector<EyeDesign> taken(built.begin(), built.end());
    for (EyeDesign& eye : taken) {
        const uint16_t tags = eye.tags;
        eye.kind            = eye.kind == NoKind ? NoKind : kind_in(lists.kinds, word_in(KindWords, eye.kind));
        eye.tags            = 0;
        for (int i = 0; i < words_in(TagWords); ++i)
            if (tags >> i & 1) eye.tags |= tags_in(lists.tags, word_in(TagWords, i));
    }
    return taken;
}

}  // namespace eyes
