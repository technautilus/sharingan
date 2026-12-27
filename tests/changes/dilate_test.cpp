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

namespace {

// The most pixels in a picture that are far from the rows above and below, while those two agree: where the even and
// the odd rows show the edge of the pupil at different places. The second key comes five pictures after the first.
int combed(int from, int to, int then)
{
    const auto screen = std::make_unique<EyeScreen>(from);
    Picture picture;
    for (int i = 0; i < 100; ++i) screen->update(Refresh);
    int most = 0;
    for (int i = 0; i < 30; ++i) {
        if (i == 0) screen->step(to - from);
        if (i == 5) screen->step(then - to);
        draw(*screen, picture);
        int count = 0;
        for (int at = ScreenSize; at < ScreenSize * (ScreenSize - 1); ++at) {
            const int above = brightness(picture[at - ScreenSize]), below = brightness(picture[at + ScreenSize]);
            const int here = brightness(picture[at]);
            count += std::abs(above - below) < 12 && std::abs(here - above) > 40 && std::abs(here - below) > 40;
        }
        most = std::max(most, count);
    }
    return most;
}

}  // namespace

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

    // The pupil has one edge, not one for the even rows and one for the odd ones: also when it opens in the middle of
    // another change, and when another change comes while it is open.
    const int most = std::max(combed(eye_named("three_tomoe"), itachi, sasuke),
                              combed(eye_named("fugaku"), eye_named("shisui"), eye_named("obito_kakashi")));
    std::printf("at most %d pixels are apart from the rows beside them\n", most);
    assert(most < 500);
    std::puts("ok");
}
