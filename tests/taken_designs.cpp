/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The table of the eyes for a build that takes the words of a file: TAKEN_KINDS and TAKEN_TAGS, with a space between two
// words. They are taken when the eyes are asked for the first time, as a front end does it. The build has other lists, and
// what it shows must be what the watch as it comes shows (tools/eyes_preview/CMakeLists.txt).
#include "taken.h"
#define designs built_designs  // The table alone: all else that it includes is there already.
#include "../main/apps/app_eyes/packs/eye_designs.cpp"
#undef designs

namespace eyes {

std::span<const EyeDesign> designs()
{
    static const std::vector<EyeDesign> taken = [] {
        constexpr WordLists Lists{TAKEN_KINDS, TAKEN_TAGS};
        take_words(Lists);
        return as_in_a_file(built_designs(), Lists);
    }();
    return taken;
}

}  // namespace eyes
