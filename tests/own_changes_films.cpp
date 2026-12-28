/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The changes between the eyes of a pack, as numbers: the same whether the build has them or the file brings them.
//
//     own_changes_films_kimetsu
//     own_changes_films_given_kimetsu main/apps/app_eyes/packs/kimetsu/pack.bin
//
// The first is the build of a pack. The second is a build that has all changes in another order, and is given the file:
// as on a watch with STOPWATCH_EYES_FROM_FILE. Both print which change every two eyes have, and a line for the pictures
// of each eye: the key to the next one, the key back, and one key in the middle of another. The tests own_changes_*
// compare the lines.
#include "eye_pictures.h"
#include <cinttypes>
#include <cstring>
#ifdef EYES_FILE_BY_NAME
#include "../main/apps/app_eyes/pack_file.h"
#include <fstream>
#include <iterator>
#endif

using namespace eyes;

#ifdef EYES_FILE_BY_NAME
namespace {
std::vector<uint32_t> bytes_of_file;  // At a multiple of 4, as a file has to lie.
}
std::span<const uint8_t> eyes::pack_bytes()
{
    return {reinterpret_cast<const uint8_t*>(bytes_of_file.data()), bytes_of_file.size() * 4};
}
#endif

namespace {

void chosen(int eye)
{
    std::printf("%s:", designs()[eye].name);
    for (const EyeDesign& other : designs()) {
        if (&other == &designs()[eye]) continue;
        const changes::Pick pick    = changes::between(designs()[eye], other);
        const std::string_view name = changes::name_of(pick.change);
        std::printf(" %.*s%s/%d/%g", int(name.size()), name.data(), pick.backward ? "<" : "", int(pick.needs),
                    double(pick.change.turn));
    }
    std::puts("");
}

void pictures(int eye)
{
    const auto screen = std::make_unique<EyeScreen>(eye);
    Picture picture;
    uint64_t sum = 14695981039346656037ull;
    uint32_t now = 1000;
    int slow     = 0;
    // An eye as the watch plays it: before every picture it hears that no finger is on the glass. Every fourth is
    // drawn, and all of them are prepared: the next one builds on that.
    const auto run = [&](int many, bool look = true) {
        for (int i = 0; i < many; ++i) {
            screen->touch(false, 0, 0, now), now += 17;
            slow += look && screen->at30();
            if (!look || i % 4 != 0) {
                screen->update(Refresh);
                for (int half = 0; half < EyeScreen::Halves; ++half) screen->prepare(half);
                screen->finish();
                continue;
            }
            draw(*screen, picture);
            const auto* const bytes = reinterpret_cast<const unsigned char*>(picture.data());
            for (std::size_t k = 0; k < picture.size() * sizeof picture[0]; ++k)
                sum = (sum ^ bytes[k]) * 1099511628211ull;
        }
    };
    run(200, false);  // It opens.
    screen->step(1), run(130);
    screen->step(-1), run(130);
    screen->step(1), run(9);
    screen->step(1), run(5);
    screen->step(-1), run(130);
    need(screen->figure().resting(), "every change is over after two seconds");
    std::printf("%s: pictures %016" PRIx64 ", %d at 30\n", designs()[eye].name, sum, slow);
}

}  // namespace

int main([[maybe_unused]] int count, [[maybe_unused]] char** arguments)
{
#ifdef EYES_FILE_BY_NAME
    need(count == 2, "it is given the file of a pack");
    std::ifstream file(arguments[1], std::ios::binary);
    const std::vector<char> bytes{std::istreambuf_iterator<char>(file), {}};
    need(!bytes.empty(), std::string("there is a file ") + arguments[1]);
    bytes_of_file.resize((bytes.size() + 3) / 4);
    std::memcpy(bytes_of_file.data(), bytes.data(), bytes.size());
#endif
    for (int eye = 0; eye < int(designs().size()); ++eye) chosen(eye), pictures(eye);
}
