/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// How the watch takes the eyes of its pack (app_eyes/watch_pack.cpp). With a file that it cannot show the app is told
// so each time it is opened, and closes: nothing is lost by that, however often it is, and nothing stops the watch. The
// app itself does not run here: AppEyes::onOpen() asks before it makes anything. The argument is the file of a pack.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "apps/app_eyes/pack_file.h"
#include "apps/app_eyes/watch_pack.h"
#include "apps/app_eyes/engine/pack/writer.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <esp_heap_caps.h>
#include <fstream>
#include <iterator>
#include <mooncake_log.h>
#include <vector>

namespace {

std::vector<uint32_t> flash;  // What the build has put into the firmware.

void put(const std::vector<uint8_t>& bytes)
{
    flash.assign(bytes.size() / 4, 0);
    std::memcpy(flash.data(), bytes.data(), flash.size() * 4);
}

}  // namespace

namespace eyes {
std::span<const uint8_t> pack_bytes()
{
    return {reinterpret_cast<const uint8_t*>(flash.data()), flash.size() * 4};
}
}  // namespace eyes

int main(int count, char** arguments)
{
    using namespace eyes;
    assert(count == 2);
    std::ifstream file(arguments[1], std::ios::binary);
    const std::vector<uint8_t> good{std::istreambuf_iterator<char>(file), {}};
    assert(!good.empty() && designs().empty() && first_eye() == 0);
    // What is in it, to be changed.
    std::vector<uint32_t> numbers(good.size() / 4);
    std::memcpy(numbers.data(), good.data(), good.size());
    std::vector<pack::Eye> room(400);
    pack::Pack<pack::Eye> meant;
    assert(!pack::read({reinterpret_cast<const uint8_t*>(numbers.data()), good.size()},
                       std::as_writable_bytes(std::span(room)), meant));

    const auto refused = [&](const std::vector<uint8_t>& bytes, const char* why) {
        put(bytes);
        for (int i = 0; i < 100; ++i) {
            chip_errors = 0;
            assert(!open_pack() && designs().empty());
            assert(chip_errors == 1 && chip_said.find(why) != std::string::npos);
            assert(chip_rooms == 0);
        }
    };
    refused({}, "a length is not what is there");
    refused(std::vector<uint8_t>(4096, 0xFF), "this is no pack");
    std::vector<uint8_t> bad = good;
    bad[bad.size() / 2] ^= 1;
    refused(bad, "the checksum is another one");
    chip_heap_full = true;
    refused(good, "there is no room for it");
    chip_heap_full = false;

    // A file with other styles and characters is shown with these: this engine has none but those that are nobody's. So
    // it is with an iris of another size: the tables of the drawing are made for the one that the file has.
    std::vector<Style> looks(meant.looks.looks.begin(), meant.looks.looks.end());
    for (Style& one : looks) one.iris_size = 0.5f;
    looks[0].upper_rest += 0.05f;
    assert(pattern_size() == styles::All[0].iris_size && pattern_size() != 0.5f);
    std::vector<pack::Character> characters(meant.characters.characters.begin(), meant.characters.characters.end());
    for (pack::Character& one : characters) one.habits.lid_shut += 0.05f;
    const Listed glow[]    = {{"Glow", 3}};
    const Row rows[]       = {{On::Rest, Does::Gesture, glow}, {On::Tap, Does::Power, glow}};
    characters[0].events   = rows;
    characters[0].settle();
    // The file has the first one, and the engine too: that of the file is meant. Only the engine has the second one,
    // and nobody the third.
    const Named own[]           = {{"Rings"}, {"Kindle"}, {"Nowhere"}};
    characters[0].changes  = own;
    pack::Pack<pack::Eye> other = meant;
    other.looks.looks = looks, other.characters.characters = characters;
    other.sizes = pack::sizes_of(other);

    // The eyes come once, and stay.
    put(pack::write(other));
    assert(open_pack() && designs().size() == meant.eyes.eyes.size() && first_eye() == meant.eyes.first &&
           chip_rooms == 1);
    const EyeDesign* const first = designs().data();
    assert(open_pack() && designs().data() == first && chip_rooms == 1);
    assert(pattern_size() == 0.5f && &styles::of_pack() == &styles::of(*first));
    assert(Effects::Built == 0 && play::own_effects().effects.size() == meant.effects.effects.size());
    assert(given_changes().place("Rings") >= 0 && given_changes().place("Kindle") < 0);
    int with_own = 0;
    for (std::size_t i = 0; i < designs().size(); ++i) {
        const EyeDesign& eye      = designs()[i];
        const pack::Eye& its      = meant.eyes.eyes[i];
        const pack::Character& is = characters[its.character];
        assert(std::string_view(eye.name) == its.design.name);
        assert(styles::of(eye).upper_rest == looks[its.look].upper_rest &&
               characters::of(eye).lid_shut == is.habits.lid_shut);
        assert(characters::shares_of(eye).share == play::shares_given(is.effects).share);
        if (its.character > 0) continue;
        // The names on its lists are those of the file.
        const int at = play::own_effects().place("Glow");
        assert(at >= 0);
        for (int k = 0; k < Effects::Count; ++k)
            assert(characters::shares_of(eye).share[std::size_t(k)] == (k == at ? 3 : 0) &&
                   characters::moves_of(eye).share[std::size_t(k)] == (k == at ? 3 : 0));
        assert(characters::ways_of(eye).at[0] == changes::Roster::Count + given_changes().place("Rings") &&
               characters::ways_of(eye).at[1] == place_in(EYES_TEXT(EYES_CHANGES), "Kindle") &&
               characters::ways_of(eye).at[2] == Places::None);
        ++with_own;
    }
    assert(with_own > 0);
    // An eye that is not of the file has what is nobody's.
    const EyeDesign stranger = *first;
    assert(&styles::of(stranger) == &styles::All[0] && &characters::of(stranger) == &characters::All[0]);
    std::printf("%zu eyes are there\n", designs().size());
}
