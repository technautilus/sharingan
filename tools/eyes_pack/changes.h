/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The changes of the pack of this build, ready to be written into a file: the record `changes`.
#pragma once
#include "apps/app_eyes/changes/changes.h"
#include "apps/app_eyes/choice.h"
#include "apps/app_eyes/engine/pack/fields.h"
#include <string>
#include <vector>

namespace eyes::pack {

// They have the names of the list EYES_CHANGES, as the characters say them, and its order. Which eyes get one is still
// said by its code: so a file asks the engine for that. The last of the list is for all eyes that no other one takes.
struct ChangesOfBuild {
    std::vector<std::string> names;
    std::vector<OwnChange> said;

    ChangesOfBuild()
    {
        for (int i = 0; i < changes::Roster::Count; ++i) names.emplace_back(name_in(EYES_TEXT(EYES_CHANGES), i));
        for (int i = 0; i < changes::Roster::Count; ++i) said.push_back({names[i], *changes::Roster::All[i], true});
    }
    ChangesOfBuild(const ChangesOfBuild&) = delete;  // What is said points into it.

    // They were measured at the pace that their cost gives them, and keep it.
    OwnChanges record() const
    {
        return {.at_30 = 0, .common = names.back(), .changes = said};
    }
};

}  // namespace eyes::pack
