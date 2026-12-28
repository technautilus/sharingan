/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Which pack the watch shows when the partition for packs holds something (app_eyes/watch_pack.cpp). The arguments are
// the files of two packs, neither of them that of this build, and what lies in the two places. The watch opens its pack
// once, so each case is a program of its own. All files that cannot be shown come first: they leave nothing behind.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "apps/app_eyes/pack_file.h"
#include "apps/app_eyes/watch_pack.h"
#include "tools/eyes_pack/compiled.h"
#include "pack_tree.h"
#include <cassert>
#include <cstdio>
#include <esp_heap_caps.h>
#include <esp_partition.h>
#include <fstream>
#include <iterator>
#include <mooncake_log.h>

namespace {

constexpr std::size_t Place = 512 * 1024, Sector = 4096;
using Bytes = std::vector<uint8_t>;

std::vector<uint32_t> own;  // What the build has put into the firmware.

Bytes read(const char* path)
{
    std::ifstream file(path, std::ios::binary);
    assert(file);
    return {std::istreambuf_iterator<char>(file), {}};
}
void write(const Bytes& bytes, int place)
{
    assert(bytes.size() <= Place);
    std::memcpy(reinterpret_cast<uint8_t*>(chip_flash.data()) + place * Place, bytes.data(), bytes.size());
}
void erase()
{
    chip_flash.assign(2 * Place / 4, 0xFFFFFFFF);
}
bool said(const char* what)
{
    return chip_all_said.find(what) != std::string::npos;
}

}  // namespace

namespace eyes {
std::span<const uint8_t> pack_bytes()
{
    return {reinterpret_cast<const uint8_t*>(own.data()), own.size() * 4};
}
}  // namespace eyes

// What watches the memory (-fsanitize=address) says what it found, and not in which line: to look for the line can take
// for ever on a Mac.
extern "C" const char* __asan_default_options()
{
    return "symbolize=0";
}

int main(int count, char** arguments)
{
    using namespace eyes;
    assert(count == 4);
    const Bytes one = read(arguments[1]), other = read(arguments[2]);
    const std::string places = arguments[3];

    // As long as the firmware has no pack either, nothing is shown, and it can be asked for again. `errors` are those
    // of the partition: one more is that of the firmware.
    const auto none = [&](int errors, const char* why = "") {
        for (int i = 0; i < 20; ++i) {
            chip_errors        = 0, chip_all_said.clear();
            const bool is_open = open_pack();
            if (is_open || chip_errors != errors + 1 || !said(why))
                std::printf("%d errors:\n%s", chip_errors, chip_all_said.c_str());
            assert(!is_open && designs().empty() && chip_errors == errors + 1 && said(why));
            assert(chip_rooms == 0 && chip_mapped == 0);
        }
    };
    none(0);  // No partition.
    erase(), none(0);
    write(Bytes(Place, 0), 0), none(0);
    Bytes bad = one;
    bad[bad.size() / 2] ^= 1;
    erase(), write(bad, 0), none(1, "the checksum is another one");
    write(bad, 1), none(2, "place {} of the partition");
    // A length that goes beyond the place, or beyond all numbers. Nothing behind the partition is read.
    for (const uint32_t length : {uint32_t(Place + 4), uint32_t(2 * Place), 0xFFFFFFFCu, 0xFFFFFFFFu, 0u, 4u}) {
        bad = one;
        std::memcpy(&bad[8], &length, 4);
        erase(), write(bad, 1), none(1, "a length is not what is there");
    }
    const pack::Compiled compiled({.title = "one"});
    // A file may leave out how its eyes behave, or how they look too. They would wear what the pack of the build has.
    for (const std::size_t records : {5, 6}) {
        tree::File file(pack::write(compiled.pack));
        file.records.resize(records);
        file.at(2).at(8).data = {0, 0};
        for (tree::Value& eye : file.at(5).at(2).values) eye.at(12).data = {0, 0};
        if (records == 5) file.at(2).at(7).data = {0, 0}, file.at(2).at(9).f32(0.0f);
        erase(), write(file.bytes(), 0), none(1, "in place");
        assert(said("it does not say how its eyes look and behave"));
    }
    erase(), write(one, 0);
    chip_heap_full = true, none(1, "there is no room for it"), chip_heap_full = false;
    chip_no_pages = true, none(2, "cannot be read"), chip_no_pages = false;

    // Now the firmware has a pack.
    const Bytes good = pack::write(compiled.pack);
    own.assign(good.size() / 4, 0);
    std::memcpy(own.data(), good.data(), good.size());
    erase();
    bad = one;
    bad[bad.size() - 1] ^= 1;
    const Bytes* shown = nullptr;
    int errors         = 0;
    if (places == "both") {
        write(one, 0), write(other, 1), shown = &one;
    } else if (places ==
               "erased") {  // The head of the first place, as when a new file has been written into the second.
        write(one, 0), write(Bytes(Sector, 0xFF), 0), write(other, 1), shown = &other;
    } else if (places == "torn") {  // The first place, as when the power went while it was written.
        write(bad, 0), write(other, 1), shown = &other, errors = 1;
    } else if (places == "none") {
        write(bad, 0), write(bad, 1), errors = 2;
    } else if (places == "old") {  // A watch whose table of partitions knows no place for packs.
        chip_flash.clear();
    } else {
        assert(places == "empty");  // As every watch is that nobody has written a pack to. It is no fault.
    }
    chip_errors = 0;
    assert(open_pack() && chip_errors == errors && chip_rooms == 1 && chip_mapped == (shown ? 1 : 0));

    // All that is asked of the pack now is that of the file.
    std::vector<uint32_t> numbers((shown ? shown->size() : good.size()) / 4);
    std::memcpy(numbers.data(), shown ? shown->data() : good.data(), numbers.size() * 4);
    std::vector<pack::Eye> room(400);
    pack::Pack<pack::Eye> meant;
    const std::span<const uint8_t> bytes(reinterpret_cast<const uint8_t*>(numbers.data()), numbers.size() * 4);
    assert(!pack::read(bytes, std::as_writable_bytes(std::span(room)), meant));
    assert(designs().size() == meant.eyes.eyes.size() && first_eye() == meant.eyes.first);
    assert(pattern_size() == meant.looks.looks[0].iris_size);
    assert(!shown || pattern_size() != styles::All[0].iris_size);
    // And its effects are those that are played.
    const auto& effects = play::own_effects();
    assert(effects.given && meant.effects.given);
    assert(effects.effects.size() == meant.effects.effects.size() && !effects.effects.empty());
    for (std::size_t i = 0; i < effects.effects.size(); ++i)
        assert(std::string_view(effects.effects[i].effect.name) == meant.effects.effects[i].name);
    // And so are its changes.
    const GivenChanges& ways = given_changes();
    assert(ways.given && !ways.changes.empty());
    assert(ways.changes.size() == meant.changes.changes.size() && ways.place(meant.changes.common) == ways.common);
    int own_ways = 0;
    for (std::size_t i = 0; i < designs().size(); ++i) {
        const EyeDesign& eye      = designs()[i];
        const pack::Eye& its      = meant.eyes.eyes[i];
        const pack::Character& is = meant.characters.characters[its.character];
        assert(std::string_view(eye.name) == its.design.name);
        assert(std::memcmp(&styles::of(eye), &meant.looks.looks[its.look], sizeof(Style)) == 0);
        assert(characters::of(eye).lid_shut == is.habits.lid_shut && characters::of(eye).turns == is.habits.turns);
        for (const Row& row : is.events) {
            const auto list = characters::list_of(eye, row.on, row.does);
            assert(std::equal(list.begin(), list.end(), row.effects.begin(), row.effects.end(),
                              [](const Listed& one, const Listed& other) { return one.effect == other.effect; }));
        }
        // An eye that names changes means those of its file, whatever the build has.
        for (std::size_t k = 0; k < is.changes.size(); ++k, ++own_ways) {
            const int place = characters::ways_of(eye).at[k] - changes::Roster::Count;
            assert(place >= 0 && meant.changes.changes[std::size_t(place)].name == is.changes[k].change);
        }
        assert(characters::ways_of(eye).at[is.changes.size()] == Places::None);
    }
    assert(shown != &other || own_ways > 0);
    const EyeDesign* const first = designs().data();
    erase();
    assert(open_pack() && designs().data() == first && chip_rooms == 1);
    std::printf("%s: %zu eyes, with an iris of %.3f\n", places.c_str(), meant.eyes.eyes.size(), double(pattern_size()));
}
