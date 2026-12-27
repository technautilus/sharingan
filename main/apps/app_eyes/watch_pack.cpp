/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "watch_pack.h"
#include "characters/characters.h"
#include "pack_file.h"
#include "styles/styles.h"
#include <array>
#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <mooncake_log.h>

namespace eyes {

namespace {

pack::Table table;

// A build with STOPWATCH_EYES_FROM_FILE: the styles and the characters are those of the file, too.
#ifdef EYES_CHARACTERS_LIVE
// The lists of its characters, as numbers of this build: their effects, asked for once in a use of the power, and their
// gestures, asked for when one is due.
std::array<Shares, pack::MostCharacters> shares, moves;
#endif

}  // namespace

std::span<const EyeDesign> designs()
{
    return table.eyes();
}

#ifdef EYES_STYLES_LIVE
const Style& styles::given(const EyeDesign& eye)
{
    const Style* const its = table.look(eye);
    return its ? *its : built(eye);
}
#endif
#ifdef EYES_CHARACTERS_LIVE
const Habits& characters::given(const EyeDesign& eye)
{
    const auto* const its = table.character(eye);
    return its ? its->habits : built(eye);
}
const Shares& characters::given_shares(const EyeDesign& eye)
{
    const auto* const its = table.character(eye);
    return its ? shares[std::size_t(its - table.characters().data())] : built_shares(eye);
}
const Shares& characters::given_moves(const EyeDesign& eye)
{
    const auto* const its = table.character(eye);
    return its ? moves[std::size_t(its - table.characters().data())] : built_moves(eye);
}
#endif

int first_eye()
{
    return table.first();
}

bool open_pack()
{
    if (!table.eyes().empty()) return true;
    const int64_t begin = esp_timer_get_time();
    // The table is small and is read once for a picture. The fast memory has no room to give away: it lies in the other one.
    void* room       = nullptr;
    const auto place = [&](std::size_t size) {
        room = heap_caps_malloc(size, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        return static_cast<std::byte*>(room);
    };
    char why[200];
    bool taken = pack::take(pack_bytes(), place, table, why, sizeof why);
#ifdef EYES_STYLES_LIVE
    // The tables of the drawing are made for the one size of the iris that the build has.
    if (taken && !table.looks().empty() && table.iris() != styles::All[0].iris_size) {
        std::snprintf(why, sizeof why, "its iris has another size than that of this build");
        table = {}, taken = false;
    }
#endif
    if (!taken) {
        heap_caps_free(room);
        mclog::tagError("Irisling", "the eyes of this pack cannot be shown: {}", why);
        return false;
    }
#ifdef EYES_CHARACTERS_LIVE
    for (std::size_t i = 0; i < table.characters().size(); ++i) {
        shares[i] = shares_in<Shares>(table.characters()[i].effects, EYES_TEXT(EYES_EFFECTS));
        moves[i]  = shares_in<Shares>(table.characters()[i].gestures, EYES_TEXT(EYES_EFFECTS));
    }
#endif
    mclog::tagInfo("Irisling", "{} eyes from a pack of {} bytes: a table of {} bytes at {}, in {} us", table.eyes().size(),
                   pack_bytes().size(), table.size(), room, esp_timer_get_time() - begin);
    return true;
}

}  // namespace eyes
