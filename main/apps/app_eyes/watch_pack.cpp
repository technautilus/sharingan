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

// A build whose eyes wear all that their file says takes the file of any pack, too: one that lies in the partition
// `packs`. The measuring firmware does not look there, as it names the eyes that it measures by the pack of the build.
#if defined(EYES_STYLES_LIVE) && defined(EYES_CHARACTERS_LIVE) && !defined(STOPWATCH_EYES_PROFILE)
#define EYES_FROM_PARTITION
#include <algorithm>
#include <esp_partition.h>
#endif

namespace eyes {

namespace {

pack::Table table;

// A build with STOPWATCH_EYES_FROM_FILE: the styles and the characters are those of the file, too.
#ifdef EYES_CHARACTERS_LIVE
// The lists of its characters, as numbers of this build: their effects, asked for once in a use of the power, their
// gestures, asked for when one is due, and the changes that they name for themselves, asked for at a key.
std::array<Shares, pack::MostCharacters> shares, moves;
std::array<Places, pack::MostCharacters> ways;
void share_out()
{
    for (std::size_t i = 0; i < table.characters().size(); ++i) {
        shares[i] = shares_in<Shares>(table.characters()[i].effects, EYES_TEXT(EYES_EFFECTS));
        moves[i]  = shares_in<Shares>(table.characters()[i].gestures, EYES_TEXT(EYES_EFFECTS));
        ways[i]   = places_in<Places>(table.characters()[i].changes, EYES_TEXT(EYES_CHANGES));
    }
}
#endif

#ifdef EYES_FROM_PARTITION
// The partition has two places of the same size, and the file in the first of them that holds a sound one is shown. So
// a new file can be written while the other one stays, and at no moment is there none: into the second place, and then
// the head of the first is erased; or into the first, its head last. See "Two places on the watch" in
// engine/pack/FORMAT.md.
constexpr int PlaceCount                     = 2;
constexpr esp_partition_subtype_t OurSubtype = esp_partition_subtype_t(0x40);  // partitions.csv.

// Takes the file of one place, whichever pack it is. False if there is none, or none that can be shown: then the log
// says why, and another file has to be taken.
bool open_place(const esp_partition_t* partition, int place)
{
    const std::size_t most = partition->size / PlaceCount;
    const void* found      = nullptr;
    esp_partition_mmap_handle_t mapped;
    if (esp_partition_mmap(partition, place * most, most, ESP_PARTITION_MMAP_DATA, &found, &mapped) != ESP_OK) {
        mclog::tagError("Irisling", "place {} of the partition for packs cannot be read", place + 1);
        return false;
    }
    const auto* const bytes = static_cast<const uint8_t*>(found);
    // Flash that nobody has written to, or whose head is erased, holds no pack. That is no fault.
    if (!std::equal(pack::Mark.begin(), pack::Mark.end(), bytes)) {
        esp_partition_munmap(mapped);
        return false;
    }
    const std::size_t length = bytes[8] | bytes[9] << 8 | bytes[10] << 16 | std::size_t(bytes[11]) << 24;
    void* room               = nullptr;
    const auto make_room     = [&](std::size_t size) {
        room = heap_caps_malloc(size, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        return static_cast<std::byte*>(room);
    };
    char why[200];
    pack::Table made;
    const bool sound = pack::take_any({bytes, std::min(length, most)}, make_room, made, why, sizeof why);
    if (sound && (made.looks().empty() || made.characters().empty())) {
        // Else its eyes would wear what the pack of the build has, each that of another eye.
        std::snprintf(why, sizeof why, "it does not say how its eyes look and behave");
    } else if (sound) {
        table = made;
        share_out();
        mclog::tagInfo("Irisling", "{} eyes from place {} of the partition for packs, {} bytes: a table of {} bytes",
                       table.eyes().size(), place + 1, length, table.size());
        return true;
    }
    heap_caps_free(room);
    esp_partition_munmap(mapped);
    mclog::tagError("Irisling", "the pack in place {} of the partition cannot be shown: {}", place + 1, why);
    return false;
}
bool open_partition()
{
    const esp_partition_t* const partition = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, OurSubtype, "packs");
    if (!partition) return false;  // A watch with an older table of partitions.
    for (int place = 0; place < PlaceCount; ++place)
        if (open_place(partition, place)) return true;
    return false;
}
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
const Style& styles::given_pack()
{
    return table.looks().empty() ? All[0] : table.looks()[0];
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
const Places& characters::given_ways(const EyeDesign& eye)
{
    const auto* const its = table.character(eye);
    return its ? ways[std::size_t(its - table.characters().data())] : built_ways(eye);
}
#endif

int first_eye()
{
    return table.first();
}

bool open_pack()
{
    if (!table.eyes().empty()) return true;
#ifdef EYES_FROM_PARTITION
    if (open_partition()) return true;
#endif
    const int64_t begin = esp_timer_get_time();
    // The table is small and is read once for a picture. The fast memory has no room to give away: it lies in the other one.
    void* room       = nullptr;
    const auto place = [&](std::size_t size) {
        room = heap_caps_malloc(size, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        return static_cast<std::byte*>(room);
    };
    char why[200];
    const bool taken = pack::take(pack_bytes(), place, table, why, sizeof why);
    if (!taken) {
        heap_caps_free(room);
        mclog::tagError("Irisling", "the eyes of this pack cannot be shown: {}", why);
        return false;
    }
#ifdef EYES_CHARACTERS_LIVE
    share_out();
#endif
    mclog::tagInfo("Irisling", "{} eyes from a pack of {} bytes: a table of {} bytes at {}, in {} us", table.eyes().size(),
                   pack_bytes().size(), table.size(), room, esp_timer_get_time() - begin);
    return true;
}

}  // namespace eyes
