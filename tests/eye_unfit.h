/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../main/apps/app_eyes/changes/changes.h"
#include <string>

namespace eyes {

// Whether a pack names a change for every two of its eyes. An eye that does not turn never gets one that lives by its
// turn, so a pack may name none that two eyes can have. They get the plain one then, and this says so, in words for the
// maker. Else it is empty. For the test of a pack and for its sheet.
inline std::string without_a_change()
{
    const auto all = designs();
    int pairs      = 0;
    std::string first;
    for (std::size_t a = 0; a < all.size(); ++a) {
        for (std::size_t b = a; b < all.size(); ++b) {
            if (a == b && all.size() > 1) continue;  // With one eye a key shows that eye again.
            if (changes::Roster::place(changes::between(all[a], all[b]).change) >= 0) continue;
            if (pairs++ == 0)
                first = design_file(int(a)) +
                        (a == b ? std::string(" and itself") : std::string(" and ") + design_file(int(b)));
        }
    }
    if (pairs == 0) return {};
    return "EYES_CHANGES names only changes that live by their turn for " + first +
           (pairs == 1 ? "" : " and for " + std::to_string(pairs - 1) + " more pairs of eyes") +
           ", and one of the two does not turn. They get Dilate without its turn. Write a change that needs none: "
           "Bloom or Dilate, "
           "as the last name, fits every pair.";
}

}  // namespace eyes
