/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The tables that a build puts into the fast memory of the watch: those that EyeScreen says are the ones that it asks
// for, and a build whose tables would take too much of it keeps the figure in the slow memory. The watch as it comes
// does not. What a table takes there is what the addresses in the logs of a watch say.
//
//   cmake --build build/eyes_preview --target eye_tables_test && build/eyes_preview/eye_tables_test
#undef NDEBUG
#include "apps/app_eyes/engine/view/eye_screen.h"
#include <cassert>
#include <cstdio>
#include <memory>
#include <string_view>
#include <vector>
#ifdef EYES_OF_A_FILE
#include "apps/app_eyes/pack_file.h"
#include "apps/app_eyes/pack_sizes.h"
#endif

using namespace eyes;

namespace {

struct Asked {
    const void* memory;
    std::size_t bytes;
};
std::vector<Asked> asked;

constexpr std::string_view Names[] = {"iris", "outlines", "places", "shades", "figure", "lids", "halo", "skin"};
static_assert(std::size(Names) == EyeScreen::Tables);

// From the logs of a watch of 28 December 2026: a table, and the way from it to the next one.
static_assert(fast_taken(40808) == 0xA004 && fast_taken(43488) == 0xB004 && fast_taken(2756) == 0xB04);
static_assert(fast_taken(7004) == 0x1C04 && fast_taken(19628) == 0x5004 && fast_taken(47328) == 0xC004);
static_assert(fast_taken(5112) == 0x1404 && fast_taken(9588) == 0x2604 && fast_taken(3040) == 0xC04);
static_assert(fast_taken(4096) == 4100 && fast_taken(4097) == 4356);  // A piece that fits takes no more than itself.

}  // namespace

int main()
{
    fast_asked        = [](void* memory, std::size_t bytes) { asked.push_back({memory, bytes}); };
    const auto screen = std::make_unique<EyeScreen>(0);
    fast_asked        = nullptr;

    // Every table that is asked for is one that the build says it has, under the name that the log has for it, and the
    // other way round.
    const auto Sizes = EyeScreen::tables_at(pattern_size());
#ifdef EYES_OF_A_FILE
    // A firmware works them out when it is built, from the bytes of its file (app_eyes/pack_bytes.cpp).
    assert(pack::iris_said(pack_bytes()) == pattern_size());
#endif
    const bool figure_in_fast = Sizes[EyeScreen::FigureTable] > 0;
    std::size_t said = 0, taken = 0;
    for (const std::size_t size : Sizes) said += size > 0, taken += size > 0 ? fast_taken(size) : 0;
    assert(asked.size() == said);
    std::size_t shown = 0;
    screen->parts([&](std::string_view name, const void* part) {
        std::size_t table = 0;
        while (table < EyeScreen::Tables && Names[table] != name) ++table;
        assert(table < EyeScreen::Tables && Sizes[table] > 0);
        std::size_t found = 0;
        for (const Asked& one : asked)
            if (one.memory == part) ++found, assert(one.bytes == Sizes[table]);
        assert(found == 1);  // It lies in the fast memory, and "parts outside" is asked about nothing else.
        ++shown;
    });
    assert(shown == said);
    for (std::size_t table = 0; table < EyeScreen::Tables; ++table)
        assert(Sizes[table] > 0 || table == EyeScreen::FigureTable ||
               (table == EyeScreen::SkinTable && !styles::Skinned));

    // The figure goes when there is too little room for it, and only then.
    const std::size_t rest = taken - (figure_in_fast ? fast_taken(sizeof(EyeFigure)) : 0);
    assert(figure_in_fast == (rest + fast_taken(sizeof(EyeFigure)) <= EyeScreen::MostTaken));
#ifdef FIGURE_IN_FAST
    assert(figure_in_fast == FIGURE_IN_FAST);
#endif
    std::printf("%zu tables take %zu bytes of the fast memory, and the figure lies in the %s one\n", said, taken,
                figure_in_fast ? "fast" : "slow");
}
