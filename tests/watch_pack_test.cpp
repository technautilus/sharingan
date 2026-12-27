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
    chip_heap_full = true;
    refused(good, "there is no room for it");
    chip_heap_full = false;

    // The eyes come once, and stay.
    put(good);
    assert(open_pack() && int(designs().size()) == names_in(Order) && first_eye() == FirstEye && chip_rooms == 1);
    const EyeDesign* const first = designs().data();
    assert(open_pack() && designs().data() == first && chip_rooms == 1);
    for (std::size_t i = 0; i < designs().size(); ++i)
        assert(std::string_view(designs()[i].name) == compiled.eyes[i].design.name);
    std::printf("%zu eyes are there\n", designs().size());
}
