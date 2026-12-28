/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The outlines of the shapes, to the last bit: each picture is compared with one that is worked out here pixel by
// pixel, in the slowest and plainest way. The cover of a pixel is the sum of all that the edges left of it in its row
// have changed, in whole numbers. The pixel lies between two pictures of the drawing itself: that of the iris without
// shapes, and that under one shape which covers everything, black or with the part that stays red.
//
// The shapes are not those of an eye. They are made for the ways through EyeRaster::drawOutlines(): parts of an edge in
// one pixel, in two and in hundreds, at all places of a word of the marks, edges that leave the screen on all sides,
// holes, shapes on top of each other, one copy and two, over the red middle and into the lids.
//
//   cmake -S tools/eyes_preview -B build/eyes_preview && cmake --build build/eyes_preview --target eye_outlines_test &&
//   build/eyes_preview/eye_outlines_test
#include "eye_pictures.h"
#include <array>
#include <cmath>
#include <deque>
#include <functional>
#include <numbers>
#include <optional>
#include <random>

using namespace eyes;

namespace {

constexpr int Sub    = 64;  // Steps in a pixel, as in the points of the figure.
constexpr int Middle = ScreenSize / 2;
constexpr int Points = PointsEach;
constexpr float Turn = 2.0f * std::numbers::pi_v<float>;

// Shapes of the test: they own their points.
struct Shapes {
    std::deque<std::array<int16_t, 2 * Points>> points;
    std::vector<Contour> contours;

    // An outline around a place of the drawing, in pixels, by its reach at each of its points.
    template <typename Reach>
    void add(float x, float y, bool hole, Reach reach)
    {
        auto& its = points.emplace_back();
        for (int k = 0; k < Points; ++k) {
            const auto [u, v] = reach(k * -Turn / Points);  // This way around they cover what is inside.
            its[2 * k]        = int16_t(std::lround((x + u) / PointUnit));
            its[2 * k + 1]    = int16_t(std::lround((y + v) / PointUnit));
        }
        contours.push_back({its.data(), 0.0f, 0.0f, 1, hole});
    }
    void disc(float x, float y, float wide, float high, bool hole = false)
    {
        add(x, y, hole, [=](float at) { return std::pair{wide * std::cos(at), high * std::sin(at)}; });
    }
};

struct Point {
    int x, y;
};
using Outline = std::array<Point, Points>;

// The sums of all pixels, from the edges of all outlines.
struct Cover {
    static constexpr int Wide = ScreenSize + 2;
    std::vector<int> change   = std::vector<int>(Wide * ScreenSize);
    std::vector<bool> touched = std::vector<bool>(Wide * ScreenSize);  // By an edge, also if it changes nothing.

    // An edge in one row: it covers what is right of it.
    void part(int row, int from, int to, int height)
    {
        from = std::clamp(from, 0, ScreenSize * Sub), to = std::clamp(to, 0, ScreenSize * Sub);
        if (from > to) std::swap(from, to);
        int* const cells = &change[row * Wide];
        int done = 0, last = to / Sub;
        for (int x = from / Sub; x <= last; ++x) {
            // How much of the height lies in this pixel, and where in it, in two times 32 parts.
            const int left = std::max(from, x * Sub) - x * Sub, right = std::min(to, (x + 1) * Sub) - x * Sub;
            int until = height;
            if (x < last) until = ((((x + 1) * Sub - from) * (height * 65536 / (to - from))) + 32768) >> 16;
            const int places = (left + right) / 4;
            cells[x] += (until - done) * (32 - places);
            cells[x + 1] += (until - done) * places;
            touched[row * Wide + x] = touched[row * Wide + x + 1] = true;
            done = until;
        }
    }
    void edge(Point a, Point b, bool hole)
    {
        if (a.y == b.y) return;
        int sign = hole ? -1 : 1;
        if (a.y > b.y) std::swap(a, b), sign = -sign;
        const auto row_of = [](int y) { return y >> 6; };
        if (row_of(a.y) == row_of(b.y - 1)) {
            if (a.y >= 0 && b.y <= ScreenSize * Sub) part(row_of(a.y), a.x, b.x, (b.y - a.y) * sign);
            return;
        }
        const int slope = (b.x - a.x) * 4096 / (b.y - a.y);
        for (int y = std::max(a.y, 0); y < std::min(b.y, ScreenSize * Sub);) {
            const int next = std::min({(row_of(y) + 1) * Sub, b.y, ScreenSize * Sub});
            part(row_of(y), (a.x * 4096 + slope * (y - a.y)) >> 12, (a.x * 4096 + slope * (next - a.y)) >> 12,
                 (next - y) * sign);
            y = next;
        }
    }
    void add(const std::vector<Outline>& outlines, const std::vector<bool>& holes)
    {
        for (std::size_t c = 0; c < outlines.size(); ++c)
            for (int k = 0; k < Points; ++k)
                edge(outlines[c][(k + Points - 1) % Points], outlines[c][k], holes[c % holes.size()]);
    }
};

uint32_t mixed(uint16_t one, uint16_t other, int part, int shift, int bits)
{
    const auto of = [&](uint16_t pixel) { return uint32_t(__builtin_bswap16(pixel) >> shift) & ((1u << bits) - 1); };
    return (of(one) * part + of(other) * (32 - part)) >> 5 << shift;
}

// How often each way was gone in all pictures: a test that does not come there proves nothing.
struct Ways {
    long one = 0, two = 0, many = 0, words = 0, off = 0, clipped = 0, red = 0, whole = 0, edge = 0;
    long hair  = 0;  // Pixels in the red middle that would have another colour if a row did not count on from the edge.
    long twice = 0, behind = 0;  // Pictures with two copies, and with one instead of them.
    long halved = 0;             // And with two that have half of their edges.
    // One half of the work has more edges than its half of the room, with one copy and with two.
    std::array<long, 2> uneven{};
} ways;

void count(const Outline& points)
{
    for (int k = 0; k < Points; ++k) {
        const Point a = points[(k + Points - 1) % Points], b = points[k];
        for (const Point& p : {a, b})
            ways.off += p.x < 0 || p.x > ScreenSize * Sub || p.y < 0 || p.y > ScreenSize * Sub;
        const int rows = std::max(std::abs(a.y - b.y) / Sub, 1), cells = std::abs(a.x - b.x) / Sub / rows;
        if (a.y == b.y) continue;
        ways.one += cells == 0, ways.two += cells == 1, ways.many += cells > 1, ways.words += cells > 40;
    }
}

// The edges in all bands that they cross. The shapes go to the halves of the work in turn: for each half its own.
std::array<int, EyeRaster::Halves> in_bands(const std::vector<Outline>& outlines)
{
    std::array<int, EyeRaster::Halves> links{};
    for (std::size_t c = 0; c < outlines.size(); ++c) {
        for (int k = 0; k < Points; ++k) {
            const auto [low, high] = std::minmax(outlines[c][(k + Points - 1) % Points].y, outlines[c][k].y);
            constexpr int Height   = Sub * EyeRaster::HalfRows;
            constexpr int Last     = EyeRaster::Strips * EyeRaster::Halves - 1;  // The bands go on below the screen.
            if (low != high && high > 0)
                links[c % 2] += std::max(std::min((high - 1) / Height, Last) - std::max(low, 0) / Height + 1, 0);
        }
    }
    return links;
}

// On the ball the place of a pixel in the round pattern comes from that of the pixels before it, from the last edge on.
// So in the red middle the picture under everything may be one step of the table of colours away from it. There this is
// the colour of a pixel in a row that counts from another one, and nothing everywhere else.
using Reds = std::function<std::optional<uint16_t>(int x, int y, int from)>;

void compare(const std::string& what, const std::vector<Outline>& outlines, const std::vector<bool>& holes, int copies,
             int its, const Picture& bare, const Picture& under, const Picture& drawn, const Reds& red = {})
{
    Cover cover;
    cover.add(outlines, holes);
    for (const Outline& its : outlines) count(its);
    // Each half of the work needs room for its edges.
    const auto links = in_bands(outlines);
    need(links[0] + links[1] == its, what + ": there are " + std::to_string(links[0]) + " and " +
                                         std::to_string(links[1]) + " edges in the bands, and not " +
                                         std::to_string(its));
    ways.uneven[copies - 1] += std::max(links[0], links[1]) > EyeRaster::MaxLinks / 2 && its <= EyeRaster::MaxLinks;
    const int full = 64 * copies;
    for (int y = 0; y < ScreenSize; ++y) {
        int sum = 0, last = 0;  // Where the last edge was.
        for (int x = 0; x < ScreenSize; ++x) {
            const int at = y * ScreenSize + x;
            sum += cover.change[y * Cover::Wide + x];
            if (cover.touched[y * Cover::Wide + x]) last = x;
            const int part = std::clamp((sum + full / 2) >> (copies == 2 ? 7 : 6), 0, 32);
            ways.clipped += part > 0 && bare[at] == under[at] && bare[at] != 0;
            ways.red += part > 0 && under[at] != 0 && bare[at] != under[at];
            (part == 32 ? ways.whole : ways.edge) += part > 0;
            const auto asked = [&](uint16_t below) {
                return int(mixed(below, bare[at], part, 11, 5) | mixed(below, bare[at], part, 5, 6) |
                           mixed(below, bare[at], part, 0, 5));
            };
            const int is         = __builtin_bswap16(drawn[at]);
            const uint16_t below = part > 0 && red ? red(x, y, last).value_or(under[at]) : under[at];
            need(is == asked(below), what + ": the pixel " + std::to_string(x) + ", " + std::to_string(y) + " under " +
                                         std::to_string(part) + " of 32 parts is " + std::to_string(is) + " and not " +
                                         std::to_string(asked(below)));
        }
    }
}

// An eye with these shapes instead of its own.
EyeDesign with(const EyeDesign& eye, const Shapes& shapes)
{
    EyeDesign design = eye;
    design.contours  = shapes.contours;
    return design;
}

std::vector<bool> holes_of(const EyeFigure& figure)
{
    std::vector<bool> holes;
    for (int c = 0; c < figure.count(); ++c) holes.push_back(figure.hole(c));
    return holes;
}

// The flat round pattern, at any size, and turning a little in the time of the picture.
void flat(const std::string& name, const EyeDesign& eye, const Shapes& shapes, float scale, float arc)
{
    Shapes everything;
    everything.disc(0.0f, 0.0f, 430.0f, 430.0f);  // It is drawn at its own size, and more has no room in the points.
    const Shapes nothing;
    const EyeDesign own = with(eye, shapes), covered = with(eye, everything), empty = with(eye, nothing);
    PosedEye it(own), all(covered), none(empty);
    Picture drawn, under, bare;
    for (auto* one : {&it, &all, &none}) {
        one->iris->set(1.0f, 1.0f, 0.0f);
        for (int half = 0; half < Iris::Halves; ++half) one->iris->update(half);
    }
    if (arc != 0.0f)
        it.figure.turn(0.0f, arc / Refresh, Refresh);  // An eye that rests is drawn once, whatever its blur.
    draw(*it.raster, it.figure, *it.iris, scale, arc, drawn);
    draw(*all.raster, all.figure, *all.iris, 1.0f, 0.0f, under);
    draw(*none.raster, none.figure, *none.iris, 1.0f, 0.0f, bare);
    // An eye with too many edges is drawn once, where the first of the two copies would be.
    const int copies = it.raster->copies(), meant = arc != 0.0f ? 2 : 1;
    need(copies == meant || copies == 1, name + ": it is drawn in as many copies as the test means");
    (copies < meant ? ways.behind : ways.twice) += meant == 2;
    std::vector<Outline> outlines;
    for (int c = 0; c < copies * it.figure.count(); ++c) {
        std::array<EyeFigure::Point, Points> points;
        it.figure.outline(c % it.figure.count(), arc * (c / it.figure.count() + 0.5f) / meant, scale * feel::Size,
                          points.data());
        Outline& its = outlines.emplace_back();
        for (int k = 0; k < Points; ++k) its[k] = {points[k].x, points[k].y};
    }
    compare(name, outlines, holes_of(it.figure), copies, it.raster->links(), bare, under, drawn);
}

// The shapes of an eye where they are seen on the ball.
std::vector<Outline> on_ball(const PosedEye& it, const Life::Pose& pose, int copies)
{
    Eyeball seen;
    seen.wear(*it.lids);
    seen.set({pose.look.x, pose.look.y, pose.near, pose.tight, pose.press});
    constexpr float Centre = Middle * Sub, Unit = Radius * feel::Size * Sub;
    std::vector<Outline> outlines;
    for (int c = 0; c < copies * it.figure.count(); ++c) {
        std::array<EyeFigure::Point, Points> points;
        it.figure.outline(c % it.figure.count(), copies == 2 ? pose.split * (c / it.figure.count() - 0.5f) : 0.0f,
                          feel::Size, points.data());
        Outline& its = outlines.emplace_back();
        for (int k = 0; k < Points; ++k) {
            const Eyeball::Place place =
                seen.project((points[k].x - Centre) * (1.0f / Unit), (points[k].y - Centre) * (1.0f / Unit));
            its[k] = {int16_t(Centre + place.x * Unit + 0.5f), int16_t(Centre + place.y * Unit + 0.5f)};
        }
    }
    return outlines;
}

std::optional<uint16_t> red_of(const PosedEye& it, int x, int y, int from)
{
    if (x < it.lids->from(y) || x >= it.lids->to(y)) return {};
    const auto of   = [&](int place) { return place >= 0 && place < Iris::CoreCount ? it.iris->core(y, x)[place] : 0; };
    const int place = std::max(int(it.raster->seenAt(x, y, from)), 0) >> Iris::CoreShift;
    if (of(place - 1) == 0 && of(place) == 0 && of(place + 1) == 0) return {};
    return of(place);
}

// The pattern on the ball, between the lids.
void ball(const std::string& name, const EyeDesign& eye, const Shapes& shapes, const Life::Pose& pose)
{
    Shapes everything;
    everything.disc(0.0f, 0.0f, 1.3f * Radius, 1.3f * Radius);
    const Shapes nothing;
    const EyeDesign own = with(eye, shapes), covered = with(eye, everything), empty = with(eye, nothing);
    PosedEye it(own), all(covered), none(empty);
    Picture drawn, under, bare;
    for (auto* one : {&it, &all, &none}) one->bare = true;
    it.draw(pose, drawn), all.draw(pose, under), none.draw(pose, bare);
    const int copies = it.raster->copies();
    need(copies == (pose.split != 0.0f ? 2 : 1), name + ": it is drawn in as many copies as the test means");
    std::vector<Outline> outlines = on_ball(it, pose, copies);
    // Two copies that have no room have half of their edges: those between every second point.
    const auto links = in_bands(outlines);
    if (copies == 2 && links[0] + links[1] > EyeRaster::MaxLinks) {
        ++ways.halved;
        for (Outline& its : outlines)
            for (int k = 0; k < Points; k += 2) its[k] = its[k + 1];
    }
    need(it.raster->lacking() == 0, name + ": nothing is left out");
    compare(name, outlines, holes_of(it.figure), copies, it.raster->links(), bare, under, drawn,
            [&](int x, int y, int from) { return red_of(it, x, y, from); });
}

// So many edges that even half of them have no room in two copies: the pattern stays whole and in its place, and the
// engine says what it leaves out. With more it is not there at all, and that is said too.
void left_out(const EyeDesign& eye)
{
    // Every edge between two points with odd numbers is a long one, so half of the points have as many as all.
    const auto stars = [](int count) {
        Shapes shapes;
        for (int i = 0; i < count; ++i) {
            int k = 0;
            shapes.add(0.0f, 0.0f, false, [&](float at) {
                const float r = k++ / 2 % 2 != 0 ? 190.0f - 2.0f * i : 20.0f + i;
                return std::pair{r * std::cos(at), r * std::sin(at)};
            });
        }
        return shapes;
    };
    constexpr Life::Pose Whole{.white = 1.0f}, Split{.white = 1.0f, .split = 0.3f};
    Picture whole, drawn;
    const Shapes some = stars(15), most = stars(36), nothing;
    PosedEye it(with(eye, some));
    it.draw(Whole, whole);
    need(it.raster->lacking() == 0 && it.raster->links() > EyeRaster::MaxLinks / 2,
         "once they have room, and not much is left: " + std::to_string(it.raster->links()) + " edges");
    for (int i = 0; i < 4; ++i) {
        it.draw(Split, drawn);
        need(it.raster->copies() == 1 && it.raster->lacking() == int(some.contours.size()),
             "what cannot be seen twice is told in picture " + std::to_string(i));
    }
    need(drawn == whole, "and it stays whole and in its place");
    it.draw(Whole, drawn);
    need(it.raster->lacking() == 0 && drawn == whole, "then nothing is left out any more");

    PosedEye full(with(eye, most)), none(with(eye, nothing));
    full.draw(Whole, drawn), none.draw(Whole, whole);
    need(full.raster->lacking() == int(most.contours.size()) && drawn == whole,
         "a pattern that has no room at all is not drawn, and that is told");
}

// How many pixels of the red middle would have another colour if the row under a shape counted from its own first pixel
// and not from the edge before it. Nothing is drawn for this: it is one pixel in some hundred poses.
int by_a_hair(PosedEye& it, const Life::Pose& pose)
{
    it.pose(pose);
    it.raster->begin(it.figure, 1.0f, 0.0f, 0.0f);
    for (int half = 0; half < EyeRaster::Halves; ++half) it.raster->build(half, it.figure, *it.iris);
    it.raster->end();
    Cover cover;
    cover.add(on_ball(it, pose, 1), holes_of(it.figure));
    int found = 0;
    for (int y = 0; y < ScreenSize; ++y) {
        int sum = 0, last = -1;
        for (int x = 0; x < ScreenSize; ++x) {
            sum += cover.change[y * Cover::Wide + x];
            if (cover.touched[y * Cover::Wide + x]) last = x;
            if (sum < 64 || last < 0 || last == x) continue;
            found += red_of(it, x, y, last) != red_of(it, x, y, last + 1);
        }
    }
    return found;
}

}  // namespace

int main()
{
    // An eye whose shapes keep a red ring near the middle, and the same one without it.
    EyeDesign red = eye_of(kinds::Mangekyo);
    red.pupil = 0.0f, red.core_in = 30.0f, red.core_out = 90.0f;
    EyeDesign black = red;
    black.core_out  = 0.0f;

    // Large ones with a hole, on top of each other.
    // None reaches further than 200: more than three times as large they leave the screen, and their points still have
    // room.
    Shapes large;
    large.disc(0.0f, 0.0f, 190.0f, 170.0f);
    large.disc(20.0f, 10.0f, 120.0f, 100.0f, true);
    large.disc(-60.0f, 30.0f, 90.0f, 130.0f);
    // Small ones at all places: a few pixels, and less than one.
    Shapes small;
    std::mt19937 dice(7);
    const auto throws = [&](float from, float to) { return from + (to - from) * float(dice() >> 8) / float(1 << 24); };
    for (int i = 0; i < 16; ++i) {
        const float x    = throws(-150.0f, 150.0f);
        const float y    = throws(-150.0f, 150.0f);
        const float size = i % 4 == 0 ? 0.6f : 3.0f + i;
        small.disc(x, y, size, size * 1.4f);
    }
    // Edges that go through hundreds of pixels in one row, and upright ones that stay in one.
    Shapes flat_ones;
    for (int i = 0; i < 6; ++i) flat_ones.disc(3.0f * i, -140.0f + 50.0f * i, 195.0f - 6.0f * i, 0.3f + 0.3f * i);
    for (int i = 0; i < 6; ++i) flat_ones.disc(-130.0f + 47.3f * i, 0.0f, 0.4f + 0.6f * i, 150.0f);
    // Each corner somewhere: edges of every slope.
    Shapes wild;
    for (int i = 0; i < 4; ++i) {
        std::array<float, Points> reach{};
        for (float& r : reach) r = throws(20.0f, 200.0f);
        int k = 0;
        wild.add(0.0f, 0.0f, i == 3, [&](float at) {
            const float r = reach[k++];
            return std::pair{r * std::cos(at), r * std::sin(at)};
        });
    }
    // Every second one has long edges only, and the others are a few pixels, or none: one half of the work has nearly
    // all of it.
    Shapes uneven;
    for (int i = 0; i < 8; ++i) {
        int k = 0;
        if (i % 2 != 0)
            uneven.disc(-90.0f + 25.0f * i, 40.0f, 5.0f, i == 1 ? 5.0f : 0.0f);
        else
            uneven.add(0.0f, 0.0f, i == 6, [&](float at) {
                const float r = ++k % 2 != 0 ? 195.0f - 8.0f * i : 10.0f + 3.0f * i;
                return std::pair{r * std::cos(at), r * std::sin(at)};
            });
    }
    // Over the edge of the iris on all sides: beside it is the white of the eye, and there is no shape on that. Only
    // for the ball, as they are too large to be drawn three times as large.
    Shapes beyond;
    beyond.disc(-0.6f * Radius, 0.0f, 0.7f * Radius, 0.5f * Radius);
    beyond.disc(0.6f * Radius, 20.0f, 0.7f * Radius, 0.4f * Radius);
    beyond.disc(0.0f, 0.0f, 1.2f * Radius, 0.2f * Radius);
    beyond.disc(10.0f, 0.0f, 0.2f * Radius, 1.2f * Radius);
    // As many edges as the bands have room for once, but not twice.
    Shapes crowd;
    for (int i = 0; i < 36; ++i) crowd.disc(0.0f, 0.0f, 190.0f - 4.0f * i, 180.0f - 3.0f * i, i % 2 != 0);
    const std::pair<const char*, const Shapes*> all[] = {{"large", &large}, {"small", &small},   {"flat", &flat_ones},
                                                         {"wild", &wild},   {"uneven", &uneven}, {"beyond", &beyond},
                                                         {"crowd", &crowd}};
    int pictures = 0;
    for (const auto& [name, shapes] : all) {
        for (const EyeDesign* eye : {&red, &black}) {
            const std::string what = std::string(name) + (eye == &red ? " over red" : "");
            for (const float scale : {1.0f, 0.9f, 3.3f}) {
                if (shapes == &beyond || shapes == &crowd) break;
                for (const float arc : {0.0f, 0.03f}) {
                    flat(what + ", " + std::to_string(scale) + " large, turning " + std::to_string(arc), *eye, *shapes,
                         scale, arc);
                    ++pictures;
                }
            }
            Life::Pose pose;
            for (int i = 0; i < 12; ++i) {
                pose.look   = {throws(-0.35f, 0.35f), 0.0f};
                pose.look.y = throws(-0.25f, 0.25f);
                pose.near   = i % 3 == 0 ? 0.0f : throws(0.0f, 0.2f);
                pose.press  = i % 4 == 1 ? 0.06f : 0.0f;
                pose.upper  = i % 2 == 0 ? 0.0f : throws(0.0f, 0.7f);
                pose.lower  = i % 2 == 0 ? 0.0f : throws(0.0f, 0.7f);
                pose.white  = i % 3 == 1 ? 0.0f : 1.0f;
                pose.split  = i % 4 == 2 ? 0.2f : 0.0f;
                ball(what + " on the ball, pose " + std::to_string(i), *eye, *shapes, pose);
                ++pictures;
            }
        }
    }
    // Upright bars on a disc: nothing is seen of them, but a row has many edges in the red middle. Of all these poses
    // only those are drawn in which it can be seen where a row counts from.
    Shapes bars;
    bars.disc(0.0f, 0.0f, 190.0f, 190.0f);
    for (int i = 0; i < 13; ++i) bars.disc(12.0f * (i - 6), 0.0f, 1.0f, 150.0f);
    PosedEye tried(with(red, bars));
    tried.bare = true;
    tried.iris->set(1.0f, 1.0f, 0.0f);
    for (int half = 0; half < Iris::Halves; ++half) tried.iris->update(half);
    constexpr int Telling = 3;
    int poses = 0, telling = 0;
    for (; poses < 10000 && telling < Telling; ++poses) {
        Life::Pose pose;
        pose.look       = {throws(-0.35f, 0.35f), 0.0f};
        pose.look.y     = throws(-0.25f, 0.25f);
        pose.near       = throws(0.15f, 0.2f);
        pose.white      = 1.0f;
        const int found = by_a_hair(tried, pose);
        if (found == 0) continue;
        ball("where a row counts from, pose " + std::to_string(poses), red, bars, pose);
        ways.hair += found;
        ++telling, ++pictures;
    }
    std::printf("Of %d poses %d show where a row under a shape counts from, in %ld pixels\n", poses, telling,
                ways.hair);
    need(telling == Telling, "some poses show where a row under a shape counts from");
    std::printf(
        "%d pictures of shapes are those of the plain sums. Edges in a row: %ld in one pixel, %ld in two, %ld in more, "
        "%ld in more than a word. Ends off the screen: %ld. Pixels: %ld under all of a shape, %ld under an edge, %ld "
        "cut off, %ld in the red\n",
        pictures, ways.one, ways.two, ways.many, ways.words, ways.off, ways.whole, ways.edge, ways.clipped, ways.red);
    for (const long way :
         {ways.one, ways.two, ways.many, ways.words, ways.off, ways.whole, ways.edge, ways.clipped, ways.red})
        need(way > 50, "every way through the drawing is gone often");
    need(ways.twice > 0 && ways.behind > 0,
         "some of the shapes that turn are drawn twice, and some have too many edges for that");
    need(ways.halved > 0, "and some that are seen twice have room only for half of their edges");
    left_out(red);
    std::printf("One half has more edges than its half of the room: %ld pictures of one copy, %ld of two\n",
                ways.uneven[0], ways.uneven[1]);
    need(ways.uneven[0] > 0 && ways.uneven[1] > 0,
         "one half of the work has nearly all edges, with one copy and with two");
    return 0;
}
