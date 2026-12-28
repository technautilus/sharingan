/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// How the watch takes the eyes of its pack (app_eyes/watch_pack.cpp). With a file that it cannot show the app is told so
// each time it is opened, and closes: nothing is lost by that, however often it is, and nothing stops the watch. The app
// itself does not run here: AppEyes::onOpen() asks before it makes anything.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "apps/app_eyes/pack_file.h"
#include "apps/app_eyes/watch_pack.h"
#include "tools/eyes_pack/compiled.h"
#include <cassert>
#include <cstdio>
#include <esp_heap_caps.h>
#include <mooncake_log.h>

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

int main()
{
    using namespace eyes;
    const pack::Compiled compiled({.title = "one"});
    const std::vector<uint8_t> good = pack::write(compiled.pack);
    assert(designs().empty() && first_eye() == 0);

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
    pack::Pack<pack::Eye> other = compiled.pack;
    other.eyes.eyes = other.eyes.eyes.first(1);
    refused(pack::write(other), "another pack");
#ifdef EYES_STYLES_LIVE
    // A file with other styles and characters is shown with these: the eyes wear what the file says, and not the build.
    // So it is with an iris of another size: the tables of the drawing are made for the one that the file has.
    std::vector<Style> looks(compiled.pack.looks.looks.begin(), compiled.pack.looks.looks.end());
    for (Style& one : looks) one.iris_size = 0.5f;
    looks[0].upper_rest += 0.05f;
    assert(pattern_size() == styles::All[0].iris_size && pattern_size() != 0.5f);
    std::vector<pack::Character> characters(compiled.characters);
    for (pack::Character& one : characters) one.habits.lid_shut += 0.05f;
    const Listed glow[]   = {{"Glow", 3}};
    const Row rows[]       = {{On::Rest, Does::Gesture, glow}, {On::Tap, Does::Power, glow}};
    characters[0].events   = rows;
    const Named own[]      = {{"Kindle"}, {"Rings"}};  // Neither the build nor the file has the first one.
    characters[0].changes  = own;
    other = compiled.pack, other.looks.looks = looks, other.characters.characters = characters;
    other.sizes                        = pack::sizes_of(other);
    const std::vector<uint8_t> dressed = pack::write(other);
#else
    const std::vector<uint8_t>& dressed = good;
#endif
    chip_heap_full = true;
    refused(good, "there is no room for it");
    chip_heap_full = false;

    // The eyes come once, and stay.
    put(dressed);
    assert(open_pack() && int(designs().size()) == names_in(Order) && first_eye() == FirstEye && chip_rooms == 1);
    const EyeDesign* const first = designs().data();
    assert(open_pack() && designs().data() == first && chip_rooms == 1);
    for (std::size_t i = 0; i < designs().size(); ++i)
        assert(std::string_view(designs()[i].name) == compiled.eyes[i].design.name);
#ifdef EYES_STYLES_LIVE
    assert(pattern_size() == 0.5f && &styles::of_pack() == &styles::of(*first));
    for (const EyeDesign& eye : designs()) {
        assert(&styles::of(eye) == &styles::of(*first) && styles::of(eye).upper_rest == looks[0].upper_rest);
        assert(&characters::of(eye) != &characters::built(eye) &&
               characters::of(eye).lid_shut == characters::built(eye).lid_shut + 0.05f);
        // Only the character of the pack has got another list. Those of single eyes have the list that they had.
        // They mean the effects of the file now, and not those of the build with the same names.
        const Shares shares = Effects::listed(eye, On::Tap), moves = Effects::listed(eye, On::Rest, Does::Gesture);
        const auto share_of  = [](const Shares& shares, int place) { return shares.share[std::size_t(place)]; };
        const int first      = Effects::Built;
        if (&characters::built(eye) != &characters::All[0]) {
            const auto built = [&](On on, Does does) {
                return shares_in<Shares>(characters::built_list(eye, on, does), EYES_TEXT(EYES_EFFECTS));
            };
            const Shares was = built(On::Tap, Does::Power), moved = built(On::Rest, Does::Gesture);
            for (int i = 0; i < first; ++i) {
                assert(share_of(shares, i) == 0 && share_of(moves, i) == 0);
                assert(share_of(shares, first + i) == share_of(was, i));
                assert(share_of(moves, first + i) == share_of(moved, i));
            }
            assert(characters::ways_of(eye).at == characters::built_ways(eye).at);
            continue;
        }
        // The file and the build both have it: that of the file is meant.
        assert(given_changes().place("Rings") >= 0 && given_changes().place("Kindle") < 0);
        assert(characters::ways_of(eye).at[0] == changes::Roster::Count + given_changes().place("Rings") &&
               characters::ways_of(eye).at[1] == Places::None);
        const int at = place_in(EYES_TEXT(EYES_EFFECTS), "Glow");
        for (int i = 0; i < Effects::Count; ++i)
            assert(share_of(shares, i) == (i == first + at ? 3 : 0) &&
                   share_of(moves, i) == (i == first + at ? 3 : 0));
    }
    const EyeDesign stranger = *first;
    assert(&styles::of(stranger) == &styles::All[0] && &characters::of(stranger) == &characters::All[0]);
#endif
    std::printf("%zu eyes are there\n", designs().size());
}
