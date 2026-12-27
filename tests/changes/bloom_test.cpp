/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The change in which an eye grows out of the pupil without a turn (changes/bloom.h).
#undef NDEBUG
#include "change_film.h"

using namespace eyes;
using changes::Bloom;

namespace {

// A key while the eye still spins: how far the change has gone after so many pictures. The spin that is left may go
// the way of the new key or against it.
float gone(int direction, int pictures)
{
    const EyeDesign &low = designs()[eye_named("three_tomoe")], &high = designs()[eye_named("itachi")];
    EyeFigure figure;
    figure.show(low, direction, changes::Rings::How);
    for (int i = 0; i < 6; ++i) figure.update(Refresh);
    assert(std::fabs(figure.speed()) > 5.0f);
    figure.show(high, 1, Bloom::How);
    for (int i = 0; i < pictures; ++i) figure.update(Refresh);
    return figure.way();
}

}  // namespace

int main()
{
    assert(gets("three_tomoe", "itachi", Bloom::How) && gets("itachi", "sasuke_eternal", Bloom::How));
    assert(!gets("one_tomoe", "two_tomoe", Bloom::How) && !gets("itachi", "sasuke", Bloom::How));  // Of one kind.

    const int low = eye_named("three_tomoe"), high = eye_named("itachi");
    for (const auto& [from, to] : {std::pair{low, high}, {high, low}}) {
        const auto seen = film(from, {{0, to}}, 200);
        for (const Seen& one : seen) assert(one.turned == 0.0f && one.smear == 0.0f);
        // It is slow: half a second is not enough for it, and three seconds are.
        assert(seen[30].way < 0.9f && !seen[180].changing);
        for (int i = 1; i < int(seen.size()); ++i) assert(std::fabs(seen[i].lit - seen[i - 1].lit) < 0.1f);
    }
    // What is left of a spin does not hold it up: it takes the time that it takes from rest.
    for (const int pictures : {15, 30, 60}) {
        const float with = gone(1, pictures), against = gone(-1, pictures);
        std::printf("a key in a spin: after %d pictures %.2f of the way is gone, and %.2f against the spin\n", pictures,
                    with, against);
        assert(with > 0.0f && std::fabs(with - against) < 0.001f);
    }
    std::puts("ok");
}
