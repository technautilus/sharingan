/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The change that an eye names for itself belongs to its character. A build that is given its characters while it runs,
// from the file of a pack, has eyes of that file at the places where the pack of the build has eyes with such a change:
// they must not take it over. The build is tests/packs/own_changes.
#include "../main/apps/app_eyes/engine/model/life.h"
#include <cstdio>

using namespace eyes;

int main()
{
    int named = 0;
    for (const Places& ways : characters::Ways) named += ways.at[0] != Places::None;
    if (named == 0) return std::puts("No character of this build names a change: the test asks nothing."), 1;
    for (const EyeDesign& eye : designs()) {
        if (characters::ways_of(eye).at[0] == Places::None) continue;
        std::printf("%s has the character of the file, and the change of the build\n", eye.name);
        return 1;
    }
    std::printf("%d characters of the build name a change, and no eye of the file has one\n", named);
}
