/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The change through a pupil that opens wide (changes/dilate.h).
#undef NDEBUG
#include "change_film.h"
#include <algorithm>

using namespace eyes;
using changes::Dilate;

int main()
{
    assert(gets("itachi", "sasuke", Dilate::How) && gets("indra", "izuna", Dilate::How));
    assert(!gets("nanashi", "indra", Dilate::How));  // Both have a pupil.

    const int itachi = eye_named("itachi"), sasuke = eye_named("sasuke"), izuna = eye_named("izuna"),
              madara   = eye_named("madara");
    const auto darkest = [](const std::vector<Seen>& seen, int from, int to) {
        return std::min_element(seen.begin() + from, seen.begin() + to,
                                [](const Seen& a, const Seen& b) { return a.lit < b.lit; })
            ->lit;
    };
    for (const auto& [from, to] : {std::pair{itachi, sasuke}, {sasuke, itachi}, {izuna, madara}, {madara, izuna}}) {
        const auto seen   = film(from, {{0, to}});
        const float least = darkest(seen, 0, 30);
        std::printf("from eye %d to %d at most %.0f %% of the iris is black\n", from + 1, to + 1,
                    100.0f * (1.0f - least));
        assert(least < 0.13f);  // A thin ring, and the red middle that some eyes have.
        // It is over soon: after 20 pictures as much is lit as at the end.
        assert(std::fabs(seen[20].lit - seen.back().lit) < 0.05f && !seen.back().changing);
        // It opens and closes without a leap that is larger than its own steps.
        for (int i = 1; i < int(seen.size()); ++i) assert(std::fabs(seen[i].lit - seen[i - 1].lit) < 0.35f);
    }
    // A key while the pupil is open: it stays as wide as it is, and the light does not come back in between.
    const auto quick = film(izuna, {{0, madara}, {7, izuna}});
    for (int i = 7; i < 16; ++i) assert(quick[i].lit < quick[6].lit + 0.03f);
    assert(!quick.back().changing);
    std::puts("ok");
}
