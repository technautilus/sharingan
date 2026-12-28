/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The bytes of the pack of this firmware, which the build writes out as a source file (choice.cmake):
// eyes::pack_bytes().
#include EYES_BYTES
#include "engine/view/eye_screen.h"
#include "pack_sizes.h"

// How large the tables are that the eye puts into the fast memory with this pack, for tools/fast_memory.py: it reads
// the sizes of these in the map file of the build. Nobody uses them, so the linker leaves them out, and the watch has
// nothing of them. One byte stands for a table that this pack does not have there.
namespace {
constexpr float Iris = eyes::pack::iris_said(eyes::PackBytes);
static_assert(Iris > 0.0f, "The file of the pack does not say how large its iris is");
constexpr auto TableSizes = eyes::EyeScreen::tables_at(Iris);
}  // namespace
#define EYES_FAST_TABLE(name, table) \
    char eyes_fast_table_##name[TableSizes[eyes::EyeScreen::table] > 0 ? TableSizes[eyes::EyeScreen::table] : 1]
EYES_FAST_TABLE(iris, IrisTable);
EYES_FAST_TABLE(outlines, OutlinesTable);
EYES_FAST_TABLE(places, PlacesTable);
EYES_FAST_TABLE(shades, ShadesTable);
EYES_FAST_TABLE(figure, FigureTable);
EYES_FAST_TABLE(lids, LidsTable);
EYES_FAST_TABLE(halo, HaloTable);
EYES_FAST_TABLE(skin, SkinTable);
#undef EYES_FAST_TABLE
static_assert(eyes::EyeScreen::Tables == 8, "A new table in the fast memory needs a line above");
