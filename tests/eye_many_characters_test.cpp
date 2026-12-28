/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack with as many characters as it can name: 32 beside its own (tests/packs/many_characters). Each eye has the one
// that stands with it, also the last one, and the file of the pack gives the same.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <string>

using namespace eyes;

int main()
{
    static_assert(characters::Beside == 32);
    need(designs().size() == 32, "the pack has 32 eyes");
    for (std::size_t eye = 0; eye < designs().size(); ++eye) {
        const EyeDesign& design = designs()[eye];
        need(characters::place_of(design) == eye + 1,
             std::string(design_file(int(eye))) + " has the character that stands with it");
        need(&characters::of(design) == &characters::All[eye + 1], "and that is the one it lives by");
    }
    // The numbers are those of the files: one that only the file at this place says, or that the one of the pack does
    // not have. The first place, the last of the sixteen that there were once, the first after them, and the last of
    // all.
    const auto of      = [](const char* eye) { return characters::of(designs()[eye_named(eye)]); };
    const Habits& pack = characters::All[0];
    need(of("one_tomoe").glance_of > pack.glance_of, "the 1st is that of curious");
    need(of("nanashi")[On::Finger] == Does::Push, "the 16th is that of the finger that pushes");
    need(of("indra").glance_of == 70, "the 17th is that of rengoku");
    need(!of("example").turns && of("example")[On::ShakeLight] == Does::Fight, "the 32nd is that of the last file,");
    need(of("example").glance_of == pack.glance_of && pack.turns, "which has all else of the character of the pack");
}
