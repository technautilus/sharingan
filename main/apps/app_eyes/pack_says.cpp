/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "pack_says.h"
#include "engine/model/names.h"
// The build tells this file alone which pack it is, and which style it has in place of that of the pack
// (main/CMakeLists.txt). The rest of a firmware is built for the file of any pack.
#undef EYES_OF_A_FILE
#undef EYES_CHANGES
#ifndef EYES_PACK
#define EYES_PACK uchiha
#endif
#include "choice.h"

namespace eyes {

const PackSays Says = {
    .pack  = EYES_TEXT(EYES_PACK),
    .order = EYES_TEXT(EYES_ORDER),
#ifdef EYES_MEASURED
    .measured = EYES_TEXT(EYES_MEASURED),
#else
    .measured = "",
#endif
    .style = EYES_TEXT(EYES_STYLE),
#ifdef EYES_STYLES
    .styles = EYES_TEXT(EYES_STYLES),
#else
    .styles = "",
#endif
};

#ifdef EYES_MEASURED
static_assert(names_in(EYES_TEXT(EYES_MEASURED)) <= MostMeasured, "EYES_MEASURED names more than four eyes");
#endif
#ifdef STOPWATCH_EYES_PROFILE_TO
static_assert(STOPWATCH_EYES_PROFILE_FROM > 0 && STOPWATCH_EYES_PROFILE_FROM <= STOPWATCH_EYES_PROFILE_TO &&
                  STOPWATCH_EYES_PROFILE_TO <= names_in(EYES_TEXT(EYES_ORDER)),
              "The pack does not have these eyes");
#endif

}  // namespace eyes
