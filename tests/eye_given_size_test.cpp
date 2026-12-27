/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A build that is given its styles while it runs draws the pattern in the size of the style of the pack that is given
// (engine/model/sized.h), and has room for the smallest and for the largest one. Here one program gives itself one pack
// after another. That each size gives the very pictures of a build of that size is asked of real packs: eye_sizes_given
// and the tests beside it in tools/eyes_preview/CMakeLists.txt.
#include "eye_pictures.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <memory>
#include <string_view>
#include <vector>

using namespace eyes;

namespace {
Style given_now = styles::All[0];
}
const Style& styles::given(const EyeDesign&)
{
    return given_now;
}
const Style& styles::given_pack()
{
    return given_now;
}

namespace {

// How far from the middle something is lit, in pixels.
float reach(const Picture& picture)
{
    float most = 0.0f;
    for (int y = 0; y < ScreenSize; ++y)
        for (int x = 0; x < ScreenSize; ++x)
            if (brightness(picture[y * ScreenSize + x]) > 12)
                most = std::max(most, std::hypot(x + 0.5f - Radius, y + 0.5f - Radius));
    return most;
}

// How bright it is on the way from the middle to the rim of an iris of this size: the mean of each piece of the way.
constexpr int Pieces = 12;
using Along          = std::array<float, Pieces>;
Along along(const Picture& picture, float size)
{
    Along sum{}, count{};
    for (int y = 0; y < ScreenSize; ++y) {
        for (int x = 0; x < ScreenSize; ++x) {
            const int piece = int(std::hypot(x + 0.5f - Radius, y + 0.5f - Radius) / (Radius * size) * Pieces);
            if (piece >= Pieces) continue;
            sum[piece] += float(brightness(picture[y * ScreenSize + x]));
            count[piece] += 1.0f;
        }
    }
    for (int i = 0; i < Pieces; ++i) sum[i] /= count[i];
    return sum;
}

struct Drawn {
    float reach;
    Along way;
    int links;
    int copies;
};
// The pattern alone, which turns so fast.
Drawn pattern(const EyeDesign& eye, float speed)
{
    const auto figure = std::make_unique<EyeFigure>();
    const auto iris   = std::make_unique<Iris>();
    const auto raster = std::make_unique<EyeRaster>();
    iris->show(eye);
    iris->set(1.0f, 1.0f, 0.0f);
    for (int half = 0; half < Iris::Halves; ++half) iris->update(half);
    figure->show(eye, 1,
                 {.turn = 0.01f, .pace = 60.0f, .bounce = 0.0f, .morph = 0.9f, .shutter = 1.0f, .spread = 0.9f});
    while (figure->changing()) figure->update(Refresh);
    figure->turn(0.0f, speed, Refresh);
    raster->begin(*figure, 1.0f, speed * Refresh);
    for (int half = 0; half < EyeRaster::Halves; ++half) raster->build(half, *figure, *iris);
    raster->end();
    Picture picture;
    assemble(picture, [&](int strip, uint16_t* pixels) {
        for (int half = 0; half < EyeRaster::Halves; ++half) raster->draw(strip, half, *iris, pixels);
    });
    return {reach(picture), along(picture, pattern_size()), raster->links(), raster->copies()};
}

}  // namespace

// Every size that a pack may have is known, and the tables of the largest one have room.
static_assert(SmallestSize <= styles::PackSizeLeast && LargestSize >= styles::PackSizeMost);
static_assert(EyeRaster::MaxLinks >= int(12000 * styles::PackSizeMost));

// What watches the memory (-fsanitize=address) says what it found, and not in which line: to look for the line can take
// for ever on a Mac.
extern "C" const char* __asan_default_options()
{
    return "symbolize=0";
}

std::vector<std::size_t> asked;  // Of the fast memory, in bytes.

// A watch asks for its tables in the size of the pack that is given, as it says, and leaves the figure out if they
// would take too much.
void tables()
{
    bool fast = false, slow = false;
    for (const float size : {styles::PackSizeLeast, 0.42f, 0.56f, 0.70f, styles::PackSizeMost}) {
        given_now.iris_size = size;
        asked.clear();
        fast_asked        = [](void*, std::size_t bytes) { asked.push_back(bytes); };
        const auto screen = std::make_unique<EyeScreen>(0);
        fast_asked        = nullptr;
        auto said         = EyeScreen::tables_at(size);
        std::size_t taken = 0;
        for (const std::size_t bytes : said) taken += bytes > 0 ? fast_taken(bytes) : 0;
        const bool figure = said[EyeScreen::FigureTable] > 0;
        std::printf("at a size of %.2f the tables take %zu bytes of the fast memory, with the figure in the %s one\n",
                    double(size), taken, figure ? "fast" : "slow");
        (figure ? fast : slow) = true;
        int parts              = 0;
        screen->parts([&](std::string_view, const void*) { ++parts; });
        need(parts == int(asked.size()), "the log asks about the tables that are in the fast memory");
        std::sort(said.begin(), said.end(), std::greater<>());
        std::sort(asked.begin(), asked.end(), std::greater<>());
        asked.resize(said.size());
        need(std::equal(said.begin(), said.end(), asked.begin()),
             "the tables are as large as the size of the pack asks for");
    }
    need(fast && slow, "a small pattern has the figure in the fast memory, and a large one in the slow one");
}

// The rings of an eye without a white go on to the corners, each as far from the next. A build that is given its size
// asks a ring no more once a table has passed it: so all of them have to be there, in every table.
void rings()
{
    int seen = 0;
    for (const float size : {0.36f, 0.42f, 0.56f}) {
        given_now.iris_size = size;
        for (const EyeDesign& eye : designs()) {
            if (eye.white || eye.rings.size() < 2 || !eye.contours.empty()) continue;  // Shapes lie across the rings.
            const auto whole = std::make_unique<PosedEye>(eye);
            whole->bare      = true;
            Picture picture;
            whole->draw({.white = 1.0f}, picture);
            // How bright it is beside the middle of the eye, so far from it in the pattern: on both sides. The corners
            // of the eye lie at about twice the radius of its iris.
            const auto light = [&](float radius) {
                const int x = int(radius * size), y = int(Radius) * ScreenSize;
                return brightness(picture[y + int(Radius) + x]) + brightness(picture[y + int(Radius) - 1 - x]);
            };
            const float first = eye.rings.front().radius, last = eye.rings.back().radius,
                        gap = (last - first) / float(eye.rings.size() - 1);
            for (int i = 1; first + (i + 0.5f) * gap < 1.7f * Radius; ++i, ++seen) {
                const float at =
                    i < int(eye.rings.size()) ? eye.rings[i].radius : last + float(i + 1 - int(eye.rings.size())) * gap;
                need(2 * light(at) < light(at - 0.5f * gap) && 2 * light(at) < light(at + 0.5f * gap),
                     std::string("ring ") + std::to_string(i + 1) + " of " + eye.name + " is dark at a size of " +
                         std::to_string(size));
            }
        }
    }
    need(seen > 10, "there are rings to look at");
    std::printf("%d rings of the eyes without a white are where they should be\n", seen);
}

int main()
{
    tables();
    rings();
    float most  = 0.0f;  // Of the room for edges, as a part of it.
    float apart = 0.0f;
    // The fast spin of each eye at the size of this build, whose tables no size may leave.
    std::vector<Along> own;
    for (const EyeDesign& eye : designs()) own.push_back(pattern(eye, 1.05f * EyeRaster::turnArc() / Refresh).way);
    for (const float size : {styles::PackSizeLeast, 0.42f, 0.58f, styles::PackSizeMost}) {
        given_now.iris_size  = size;
        const std::string at = "at a size of " + std::to_string(size) + " ";
        need(pattern_size() == size, at + "the pattern has the size of the style that is given");
        float least = Radius, largest = 0.0f;
        for (const EyeDesign& eye : designs()) {
            const Drawn still = pattern(eye, 0.0f);
            const Drawn fast  = pattern(eye, 1.05f * EyeRaster::turnArc() / Refresh);
            const Along& same = own[&eye - designs().data()];
            for (int i = 0; i < Pieces; ++i) apart = std::max(apart, std::fabs(fast.way[i] - same[i]));
            need(fast.copies == 0, at + "a fast eye is drawn from the table");
            // Just too slow for the table, it has the most edges: those of all its copies.
            const Drawn slow = pattern(eye, 0.95f * EyeRaster::turnArc() / Refresh);
            need(slow.copies > 0 && slow.links < EyeRaster::links_at(size),
                 at + "the edges of " + eye.name + " have room");
            most    = std::max(most, float(slow.links) / EyeRaster::links_at(size));
            least   = std::min({least, still.reach, fast.reach});
            largest = std::max({largest, still.reach, fast.reach});
        }
        std::printf("%s the iris ends %.1f to %.1f pixels from the middle, and should at %.1f\n", at.c_str(), least,
                    largest, Radius * size);
        // The last pixels of an iris with a dark rim are too dark to count.
        need(least > Radius * size * 0.9f && largest < Radius * size + 3.0f,
             at + "the iris ends where it should, at rest and in the fast spin");
    }
    std::printf(
        "at most %.0f%% of the room for edges, and a fast eye is as bright as at another size within %.1f of 190\n",
        100.0f * most, apart);
    need(apart < 10.0f, "the table of the fast spin reaches the rim of every size");
}
