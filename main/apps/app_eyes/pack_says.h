/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <string_view>

namespace eyes {

/**
 * @brief What the pack.h of the build says and its file does not: the names, for the measuring firmware. It names the
 * pack, its styles and the eyes that it measures. The engine of a firmware knows nothing of its pack: only
 * pack_says.cpp reads it, and another pack compiles nothing but that one file and the bytes of the pack.
 */
struct PackSays {
    std::string_view pack;   // Its name: a folder of packs/.
    std::string_view order;  // Its eyes: EYES_ORDER.
    // The eyes in which the scenes of the power are played, if the pack has too many to play them in all: the heaviest
    // to draw first. EYES_MEASURED. A pack may leave this out: then its first and its last eye are measured.
    std::string_view measured;
    std::string_view style;  // The file of its style, and those of single eyes: EYES_STYLE and EYES_STYLES.
    std::string_view styles;
};
extern const PackSays Says;

inline constexpr int MostMeasured = 4;

}  // namespace eyes
