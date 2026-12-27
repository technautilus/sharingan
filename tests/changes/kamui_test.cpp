/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The change to and from the eye of Obito and Kakashi (changes/kamui.h).
#undef NDEBUG
#include "change_film.h"

using namespace eyes;
using changes::Kamui;

int main()
{
    assert(gets("shisui", "obito_kakashi", Kamui::How) && gets("obito_kakashi", "shin", Kamui::How));
    assert(!gets("shin", "naori", Kamui::How));

    // The old pattern leaves the outer half of the iris, and the new one is back there within a quarter of a second.
    const int shisui = eye_named("shisui"), obito = eye_named("obito_kakashi"), shin = eye_named("shin");
    for (const auto& [from, to] : {std::pair{shisui, obito}, {obito, shisui}, {obito, shin}, {shin, obito}}) {
        const auto seen = film(from, {{0, to}});
        int away        = 0;
        for (const Seen& one : seen) away += one.outer > 0.995f;
        std::printf("from eye %d to %d the outer half of the iris is empty for %d pictures\n", from + 1, to + 1, away);
        assert(away >= 4 && away <= 15);
        assert(seen.front().outer < 0.95f && seen.back().outer < 0.95f && !seen.back().changing);
    }
    // Keys in quick succession hold it there: with a key every fifth picture it hardly comes out in between.
    const auto quick = film(shisui, {{0, obito}, {8, shin}, {13, obito}, {18, shin}});
    for (int i = 9; i < 24; ++i) assert(quick[i].outer > 0.90f);
    assert(!quick.back().changing);
    std::puts("ok");
}
