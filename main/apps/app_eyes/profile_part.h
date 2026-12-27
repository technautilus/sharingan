/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Which eyes of the pack a run of the measuring firmware is for: all, or those from one to another one. profile.cmake
// takes the two numbers and says them to this file. How to measure a pack in two runs is in packs/README.md.
#include "engine/model/eye_design.h"
#include "engine/model/eye_order.h"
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
    static constexpr int Last   = STOPWATCH_EYES_PROFILE_TO - 1;    // and this one is measured too.
#else
    static constexpr bool Given = false;
    static constexpr int First  = 0;
    static constexpr int Last   = names_in(Order) - 1;
#endif
    static constexpr int Count = Last - First + 1;
    static_assert(First >= 0 && First <= Last && Last < names_in(Order), "The pack does not have these eyes");

    static constexpr bool has(int eye)
    {
        return eye >= First && eye <= Last;
    }
    // The first line of the log of a part. That of a whole pack has none.
    static void tell()
    {
#ifdef EYES_PACK
        constexpr const char* Pack = EYES_TEXT(EYES_PACK);
#else
        constexpr const char* Pack = "uchiha";
#endif
        std::printf("PART only the eyes %d to %d of %d of the pack %s are measured:", First + 1, Last + 1,
                    names_in(Order), Pack);
        for (int eye = First; eye <= Last; ++eye) std::printf("%s %s", eye > First ? "," : "", designs()[eye].name);
        std::printf("\n");
    }
};

}  // namespace eyes
