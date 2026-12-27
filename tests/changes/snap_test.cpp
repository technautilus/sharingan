/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The change between two Mangekyo of three blades (changes/snap.h).
#undef NDEBUG
#include "change_film.h"

using namespace eyes;
using changes::Snap;

int main()
{
    assert(gets("shin", "naori", Snap::How) && gets("rai", "baru", Snap::How));
    // Eight points, a spiral of many shapes, holes: no blades. And the tomoe keep their own changes.
    for (const char* eye : {"sarada", "indra", "madara", "three_tomoe", "sasuke_rinnegan"})
        assert(!Snap::blades(designs()[eye_named(eye)]) || designs()[eye_named(eye)].kind != kind_of("mangekyo"));

    int pairs = 0;
    for (int eye = 0; eye + 1 < int(designs().size()); ++eye) {
        const EyeDesign &one = designs()[eye], &next = designs()[eye + 1];
        if (&changes::Roster::pick(one, next).change != &Snap::How) continue;
        ++pairs;
        for (const auto& [from, to] : {std::pair{eye, eye + 1}, {eye + 1, eye}}) {
            const auto seen = film(from, {{0, to}});
            // The new pattern is there after 14 pictures, a quarter of a second. Nothing is smeared on the way.
            assert(seen[14].way >= Snap::How.morph.to);
            for (const Seen& one : seen) assert(one.smear == 0.0f);
            assert(!seen.back().changing);
        }
    }
    std::printf("%d pairs of neighbours snap\n", pairs);
    assert(pairs > 0);
    std::puts("ok");
}
