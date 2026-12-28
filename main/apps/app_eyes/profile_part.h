/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Which eyes of the pack a run of the measuring firmware is for: all, or those from one to another one. profile.cmake
// takes the two numbers and says them to this file. How to measure a pack in two runs is in packs/README.md.
#include "choice.h"
#include "engine/model/eye_design.h"
#include "pack_says.h"
#include <cstdio>

#ifdef STOPWATCH_EYES_PROFILE_FROM
// Behind each line that sums up a run: two logs of one pack must not be taken for each other.
#define EYES_ONLY_PART                                                                                                 \
    ", only the eyes " EYES_TEXT(STOPWATCH_EYES_PROFILE_FROM) " to " EYES_TEXT(STOPWATCH_EYES_PROFILE_TO)
#else
#define EYES_ONLY_PART ""
#endif

namespace eyes {

struct ProfilePart {
#ifdef STOPWATCH_EYES_PROFILE_FROM
    static constexpr bool Given = true;
    static constexpr int First  = STOPWATCH_EYES_PROFILE_FROM - 1;  // As a place in designs(),
    static int last()                                               // and this one is measured too.
    {
        return STOPWATCH_EYES_PROFILE_TO - 1;
    }
#else
    static constexpr bool Given = false;
    static constexpr int First  = 0;
    static int last()
    {
        return int(designs().size()) - 1;
    }
#endif
    static int count()
    {
        return last() - First + 1;
    }
    static bool has(int eye)
    {
        return eye >= First && eye <= last();
    }
    // The first line of the log of a part. That of a whole pack has none.
    static void tell()
    {
        std::printf("PART only the eyes %d to %d of %d of the pack %.*s are measured:", First + 1, last() + 1,
                    int(designs().size()), int(Says.pack.size()), Says.pack.data());
        for (int eye = First; eye <= last(); ++eye) std::printf("%s %s", eye > First ? "," : "", designs()[eye].name);
        std::printf("\n");
    }
};

}  // namespace eyes
