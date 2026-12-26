/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A preview of the eye that is alive, for the computer only: the pictures of the watch's own code, made smaller and
// moved here, with the watch's lids over them. The watch cannot draw a smaller eye yet; this shows what it would
// look like. tools/eyes_preview/life_sheets.py makes sheets and moving pictures of what this writes.
//
//   build/eyes_preview/life_preview /tmp/out
#include "../../tests/eye_pictures.h"
#include <apps/app_eyes/model/life.h>
#include <apps/app_eyes/view/lids.h>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <memory>
#include <string>

using namespace eyes;

namespace {

constexpr float Middle = ScreenSize / 2.0f;
constexpr int Copies   = 6;      // Of a jump in one picture: its blur.
constexpr float FullLook = 0.05f;  // With the eye at full size the look goes this part of the way.

struct Colour {
    float r, g, b;
};

// The light of a level of the panel, and back.
float light(int level, int levels)
{
    return std::pow(float(level) / (levels - 1), 2.2f);
}
int level(float light, int levels, float threshold)
{
    const float value = std::pow(std::clamp(light, 0.0f, 1.0f), 1.0f / 2.2f) * (levels - 1);
    return std::min(int(value + threshold), levels - 1);
}

struct View {
    float size = 1.0f;  // Of the iris: part of the screen.
    Life::Look look{0.0f, 0.0f}, before{0.0f, 0.0f};  // Now and a picture ago, in radii.
    float closed = 0.0f;
    float glare  = 0.0f;
    Outline outline = UchihaEye;
};

// The picture of the whole screen as the watch would show it: the eye smaller, where it looks, behind the lids.
void compose(const Picture& eye, const View& view, Picture& out)
{
    static const auto lights5 = [] {
        std::array<float, 32> table{};
        for (int i = 0; i < 32; ++i) table[i] = light(i, 32);
        return table;
    }();
    static const auto lights6 = [] {
        std::array<float, 64> table{};
        for (int i = 0; i < 64; ++i) table[i] = light(i, 64);
        return table;
    }();
    const float radius = view.size * Radius;
    const bool plain   = view.glare == 0.0f && view.size == 1.0f && view.look.x == 0.0f && view.look.y == 0.0f && view.before.x == 0.0f &&
                         view.before.y == 0.0f;
    out = eye;
    if (!plain) {
        std::vector<Colour> source(ScreenSize * ScreenSize);
        for (int i = 0; i < ScreenSize * ScreenSize; ++i) {
            const int c = __builtin_bswap16(eye[i]);
            source[i]   = {lights5[c >> 11], lights6[c >> 5 & 63], lights5[c & 31]};
        }
        std::vector<Colour> sum(ScreenSize * ScreenSize, Colour{0, 0, 0});
        const float moved = std::hypot(view.look.x - view.before.x, view.look.y - view.before.y) * radius;
        const int copies  = moved < 1.0f ? 1 : Copies;
        for (int copy = 0; copy < copies; ++copy) {
            // The blur lies behind the movement, as in the rest of the app.
            const float back = feel::Shutter * (copy + 0.5f) / copies * (copies > 1 ? 1.0f : 0.0f);
            const float lx   = view.look.x + (view.before.x - view.look.x) * back;
            const float ly   = view.look.y + (view.before.y - view.look.y) * back;
            const float far  = std::hypot(lx, ly);
            // A ball that turns: the pattern is narrower in the direction of the look.
            const float narrow = std::sqrt(std::max(1.0f - far * far / (feel::Eyeball * feel::Eyeball), 0.1f));
            const float nx = far > 0.0f ? lx / far : 1.0f, ny = far > 0.0f ? ly / far : 0.0f;
            const float cx = Middle + lx * radius, cy = Middle + ly * radius;
            const int x0 = std::max(int(cx - radius) - 1, 0), x1 = std::min(int(cx + radius) + 2, ScreenSize);
            const int y0 = std::max(int(cy - radius) - 1, 0), y1 = std::min(int(cy + radius) + 2, ScreenSize);
            for (int y = y0; y < y1; ++y) {
                for (int x = x0; x < x1; ++x) {
                    Colour& to = sum[y * ScreenSize + x];
                    for (int sub = 0; sub < 9; ++sub) {
                        const float dx   = x + (sub % 3 + 0.5f) / 3.0f - cx;
                        const float dy   = y + (sub / 3 + 0.5f) / 3.0f - cy;
                        const float along = (dx * nx + dy * ny) * (1.0f / narrow - 1.0f);
                        const int sx = int(std::floor(Middle + (dx + nx * along) / view.size));
                        const int sy = int(std::floor(Middle + (dy + ny * along) / view.size));
                        if (sx < 0 || sy < 0 || sx >= ScreenSize || sy >= ScreenSize) continue;
                        const Colour& from = source[sy * ScreenSize + sx];
                        to.r += from.r, to.g += from.g, to.b += from.b;
                    }
                }
            }
        }
        // In the stare the red comes up.
        const float share = (1.0f + feel::GlareLight * view.glare) / (9.0f * copies);
        constexpr float Thresholds[4] = {0.125f, 0.625f, 0.875f, 0.375f};
        for (int y = 0; y < ScreenSize; ++y) {
            for (int x = 0; x < ScreenSize; ++x) {
                const Colour& c = sum[y * ScreenSize + x];
                const float t   = Thresholds[(y & 1) * 2 + (x & 1)];
                const bool on   = (x - Middle + 0.5f) * (x - Middle + 0.5f) + (y - Middle + 0.5f) * (y - Middle + 0.5f) <
                                  Radius * Radius;
                const int pixel = !on ? 0
                                      : level(c.r * share, 32, t) << 11 | level(c.g * share, 64, t) << 5 |
                                                level(c.b * share, 32, t);
                out[y * ScreenSize + x] = __builtin_bswap16(uint16_t(pixel));
            }
        }
    }
    // The lids, strip by strip and half by half as on the watch.
    Lids lids;
    lids.set(radius, view.closed, view.glare, view.look.y, view.outline);
    std::vector<uint16_t> pixels(ScreenSize * EyeRaster::StripRows);
    for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
        const int left = EyeRaster::border(strip), width = ScreenSize - 2 * left;
        for (int half = 0; half < EyeRaster::Halves; ++half) {
            const int top  = strip * EyeRaster::StripRows + half * EyeRaster::HalfRows;
            const int rows = std::min(EyeRaster::HalfRows, ScreenSize - top);
            if (rows <= 0) continue;
            for (int row = 0; row < rows; ++row) std::copy_n(&out[(top + row) * ScreenSize + left], width, &pixels[row * width]);
            lids.draw(top, rows, left, width, pixels.data());
            for (int row = 0; row < rows; ++row) std::copy_n(&pixels[row * width], width, &out[(top + row) * ScreenSize + left]);
        }
    }
}

// Raw pictures in a file, one after the other: red, green and blue of every pixel.
class Film {
public:
    Film(const std::filesystem::path& path, int shrink) : _file(std::fopen(path.c_str(), "wb")), _shrink(shrink) {}
    ~Film()
    {
        if (_file) std::fclose(_file);
    }
    void add(const Picture& picture)
    {
        const int size = ScreenSize / _shrink;
        std::vector<uint8_t> bytes(size * size * 3);
        for (int y = 0; y < size; ++y) {
            for (int x = 0; x < size; ++x) {
                float r = 0, g = 0, b = 0;
                for (int i = 0; i < _shrink * _shrink; ++i) {
                    const int c = __builtin_bswap16(picture[(y * _shrink + i / _shrink) * ScreenSize + x * _shrink + i % _shrink]);
                    r += light(c >> 11, 32), g += light(c >> 5 & 63, 64), b += light(c & 31, 32);
                }
                const float share = 1.0f / (_shrink * _shrink);
                uint8_t* to       = &bytes[(y * size + x) * 3];
                to[0] = uint8_t(level(r * share, 256, 0.5f)), to[1] = uint8_t(level(g * share, 256, 0.5f));
                to[2] = uint8_t(level(b * share, 256, 0.5f));
            }
        }
        std::fwrite(bytes.data(), 1, bytes.size(), _file);
        ++_count;
    }
    int count() const
    {
        return _count;
    }

private:
    FILE* _file;
    int _shrink;
    int _count = 0;
};

int eye_named(const char* name)
{
    const auto all = designs();
    for (int i = 0; i < int(all.size()); ++i) {
        if (std::strcmp(all[i].name, name) == 0) return i;
    }
    std::printf("no eye with the name %s\n", name);
    std::exit(1);
}

// The part of an iris that the open outline hides when the eye looks there. More than 1 if some of what is left
// would be beyond the round edge of the screen: only the outline may cut the iris.
float hidden(float x, float y, const Outline& outline, float size = feel::IrisSize)
{
    const float Edge = 0.985f / size;  // Of the screen, in radii of the iris.
    constexpr float Size = 128.0f;
    Lids lids;
    lids.set(Size, 0.0f, 0.0f, y, outline);
    int all = 0, dark = 0;
    for (int i = -40; i < 40; ++i) {
        const float px = (i + 0.5f) / 40.0f;
        const Lids::Edges edges = lids.at(Middle + (x + px) * Size);
        for (int j = -40; j < 40; ++j) {
            const float py = (j + 0.5f) / 40.0f;
            if (px * px + py * py >= 1.0f) continue;
            const float row = Middle + (y + py) * Size;
            ++all;
            const bool lid = row < edges.upper || row > edges.lower;
            dark += lid;
            if (!lid && std::hypot(x + px, y + py) > Edge) return 2.0f;
        }
    }
    return float(dark) / all;
}

float reach(int eighth, const Outline& outline, float part, float size = feel::IrisSize)
{
    const float angle = eighth * 0.78539816f;
    float low = 0.0f, high = 3.0f;
    for (int i = 0; i < 30; ++i) {
        const float far = 0.5f * (low + high);
        (hidden(far * std::cos(angle), far * std::sin(angle), outline, size) < part ? low : high) = far;
    }
    return low;
}

// One uncut scene as the owner sees it, with a made-up course of shaking: a change to Itachi's eye, the calm rest
// with the first blink, the glances and a later blink; three seconds of shaking that gets harder; the end of the
// fight with the stare; calm; and a shake that begins in the middle of a blink. In pictures of a fiftieth of a second,
// which a GIF can show at their true speed.
void scene(const std::filesystem::path& path, float size)
{
    constexpr float Step = 0.02f;
    const int itachi  = eye_named("宇智波鼬");
    const auto screen = std::make_unique<EyeScreen>(itachi - 1);
    Life life;
    Film film(path, 2);
    Picture eye, out;
    Life::Look before{0.0f, 0.0f};
    float time = 0.0f, calm = 0.0f, since = 0.0f;
    int stage = 0, blinks = 0;
    bool shut = false;
    const auto to = [&](int next, const char* what) {
        std::printf("  %5.2f s: %s\n", time, what);
        stage = next, since = 0.0f, calm = 0.0f;
    };
    while (stage < 7) {
        float shaken = 0.0f;
        if (stage == 0 && time >= 1.0f) screen->step(itachi - screen->current()), to(1, "the change to the eye");
        if (stage == 1 && blinks >= 2 && calm >= 1.5f) to(2, "the watch is shaken, harder and harder");
        if (stage == 2) shaken = 0.25f + 0.25f * since;
        if (stage == 2 && since >= 3.0f) shaken = 0.0f, to(3, "the shaking stops");
        if (stage == 3 && calm >= 2.5f) to(4, "calm again");
        if (stage == 4 && life.pose().closed > 0.3f) to(5, "shaken in the middle of a blink");
        if (stage == 5) shaken = 0.8f;
        if (stage == 5 && since >= 1.5f) shaken = 0.0f, to(6, "the shaking stops");
        if (stage == 6 && calm >= 2.0f) to(7, "the end");
        draw(*screen, eye, Step);
        life.update(Step, time > 0.4f && screen->figure().resting(), shaken);
        const Life::Pose pose = life.pose();
        compose(eye, {.size = size, .look = pose.look, .before = before, .closed = pose.closed, .glare = pose.glare}, out);
        film.add(out);
        before = pose.look;
        if (pose.closed == 1.0f && !shut) ++blinks;
        shut = pose.closed == 1.0f;
        calm = life.quiet() ? calm + Step : 0.0f;
        time += Step, since += Step;
    }
    std::printf("%s: %d pictures, %.1f s\n", path.filename().c_str(), film.count(), time);
}

// The stills, in pictures of the watch: the first blink and the first glance, one for each refresh.
void stills(const std::filesystem::path& out, float size, const char* name)
{
    const auto screen = std::make_unique<EyeScreen>(eye_named("宇智波鼬"));
    Life life;
    Picture eye, picture, last;
    for (int i = 0; i < 40; ++i) draw(*screen, eye);
    Film blink(out / (std::string("blink-") + name + ".rgb"), 1), glance(out / (std::string("glance-") + name + ".rgb"), 1);
    Life::Look before{0.0f, 0.0f};
    bool jumped = false, blinked = false, shut = false;
    for (int i = 0; i < 2000; ++i) {
        draw(*screen, eye);
        life.update(Refresh, true);
        const Life::Pose pose = life.pose();
        Life::Look look       = pose.look;
        if (size == 1.0f) look.x *= FullLook, look.y *= FullLook;
        compose(eye, {.size = size, .look = look, .before = before, .closed = pose.closed, .glare = pose.glare}, picture);
        const bool jumps = look.x != before.x || look.y != before.y;
        // The blink with the picture before it and the one after it.
        if (!blinked && pose.closed > 0.0f && !shut) blink.add(last);
        if (!blinked && (pose.closed > 0.0f || shut)) blink.add(picture);
        if (shut && pose.closed == 0.0f) blinked = true;
        shut = pose.closed > 0.0f;
        if (jumps || jumped) glance.add(picture);
        jumped = jumps;
        before = look;
        last   = picture;
        if (blinked && life.quiet() && glance.count() > 0 && !jumps) break;
    }
    std::printf("%s: blink %d pictures, glance %d pictures\n", name, blink.count(), glance.count());
}

// Times on this computer, as a measure for the watch: a picture as it is now, the lids over it, and the black shapes
// of a smaller eye. The colours of a smaller iris cannot be measured yet.
void cost()
{
    using Clock = std::chrono::steady_clock;
    const auto micros = [](Clock::duration time) { return std::chrono::duration<double, std::micro>(time).count(); };
    std::vector<uint16_t> pixels(ScreenSize * EyeRaster::StripRows);
    const auto strips = [&](auto each) {
        for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
            const int left = EyeRaster::border(strip), width = ScreenSize - 2 * left;
            for (int half = 0; half < EyeRaster::Halves; ++half) {
                const int top  = strip * EyeRaster::StripRows + half * EyeRaster::HalfRows;
                const int rows = std::min(EyeRaster::HalfRows, ScreenSize - top);
                if (rows > 0) each(strip, half, top, rows, left, width);
            }
        }
    };
    for (const char* name : {"宇智波鼬", "佐助 · 永恒"}) {
        const int index   = eye_named(name);
        const auto screen = std::make_unique<EyeScreen>(index - 1);
        const auto frame  = [&] {
            const auto from = Clock::now();
            screen->update(Refresh);
            for (int half = 0; half < EyeScreen::Halves; ++half) screen->prepare(half);
            screen->finish();
            strips([&](int strip, int half, int, int, int, int) { screen->draw(strip, half, pixels.data()); });
            return micros(Clock::now() - from);
        };
        for (int i = 0; i < 60; ++i) frame();
        screen->step(1);
        double change = 0.0, most = 0.0;
        int count = 0;
        while (!screen->figure().resting()) {
            const double time = frame();
            change += time, most = std::max(most, time), ++count;
        }
        double rest = 0.0;
        for (int i = 0; i < 300; ++i) rest += frame();
        std::printf("eye %d: at rest %.0f us a picture, in the change %.0f us (most %.0f)\n", index + 1, rest / 300, change / count, most);

        // The lids over the picture at rest.
        Picture eye;
        draw(*screen, eye);
        for (const float size : {feel::IrisSize, 1.0f}) {
            for (const float closed : {0.0f, 0.5f, 1.0f}) {
                Lids lids;
                const auto from = Clock::now();
                int dark = 0;
                for (int i = 0; i < 200; ++i) {
                    lids.set(size * Radius, closed);
                    dark = 0;
                    strips([&](int, int half, int top, int rows, int left, int width) {
                        dark += lids.covers(top, rows);
                        lids.draw(top, rows, left, width, pixels.data() + half * EyeRaster::HalfRows * width);
                    });
                }
                std::printf("  lids, iris %.0f %%, closed %.1f: %.0f us a picture, %d of %d half strips need no drawing\n",
                            size * 100, closed, micros(Clock::now() - from) / 200, dark, 2 * EyeRaster::Strips - 1);
            }
        }
        // The black shapes smaller. Any size but 1 makes the outlines anew for each picture, so 0.999 is the measure.
        const auto figure = std::make_unique<EyeFigure>();
        const auto iris   = std::make_unique<Iris>();
        const auto raster = std::make_unique<EyeRaster>();
        figure->show(designs()[index], 1, feel::Tomoe);
        iris->show(designs()[index]);
        for (int i = 0; i < 300; ++i) figure->update(Refresh);
        iris->set(1.0f, 1.0f, 0.0f);
        for (int half = 0; half < Iris::Halves; ++half) iris->update(half);
        for (const float scale : {1.0f, 0.999f, 0.62f, 0.55f, 0.50f}) {
            const auto from = Clock::now();
            for (int i = 0; i < 200; ++i) {
                raster->begin(*figure, scale, 0.0f);
                for (int half = 0; half < EyeRaster::Halves; ++half) raster->build(half, *figure, *iris);
                raster->end();
                strips([&](int strip, int half, int, int, int, int) { raster->draw(strip, half, *iris, pixels.data()); });
            }
            std::printf("  shapes at %.3f of their size, iris full: %.0f us a picture\n", scale, micros(Clock::now() - from) / 200);
        }
    }
}

}  // namespace

int main(int argc, char** argv)
{
    const std::filesystem::path out = argc > 1 ? argv[1] : "life";
    const std::string what          = argc > 2 ? argv[2] : "all";
    std::filesystem::create_directories(out);

    std::printf("reach:");
    for (int i = 0; i < 8; ++i) std::printf(" %.2ff,", reach(i, UchihaEye, 0.30f));
    std::printf("\nhidden at the points of Life::Reach:");
    for (int i = 0; i < 8; ++i) {
        const float far = Life::Reach[i], angle = i * 0.78539816f;
        std::printf(" %.2f", hidden(far * std::cos(angle), far * std::sin(angle), UchihaEye));
    }
    std::printf(", in the middle %.3f\n", hidden(0.0f, 0.0f, UchihaEye));

    if (what == "cost") cost();
    if (what == "all" || what == "stills") {
        stills(out, feel::IrisSize, "small");
        stills(out, 1.0f, "full");
        // The iris in the middle and at the eight outer points, and in three sizes.
        const int itachi = eye_named("宇智波鼬"), sasuke = eye_named("佐助 · 永恒");
        Picture eye, picture;
        Film points(out / "points.rgb", 1), sizes(out / "sizes.rgb", 1);
        for (const int index : {itachi, sasuke}) {
            const auto screen = std::make_unique<EyeScreen>(index);
            for (int i = 0; i < 60; ++i) draw(*screen, eye);
            if (index == itachi) {
                for (const int place : {5, 6, 7, 4, -1, 0, 3, 2, 1}) {
                    Life::Look look{0.0f, 0.0f};
                    if (place >= 0) look = {Life::Reach[place] * std::cos(place * 0.78539816f), Life::Reach[place] * std::sin(place * 0.78539816f)};
                    compose(eye, {.size = feel::IrisSize, .look = look, .before = look}, picture);
                    points.add(picture);
                }
            }
            for (const float size : {0.50f, 0.55f, 0.62f}) {
                compose(eye, {.size = size}, picture);
                sizes.add(picture);
                const Life::Look look{Life::Reach[7] * 0.7071f, -Life::Reach[7] * 0.7071f};
                compose(eye, {.size = size, .look = look, .before = look}, picture);
                sizes.add(picture);
            }
        }
    }
    for (const Outline& outline : {CalmEye, SharpEye, ColdEye, LongEye, HalfEye}) {
        Lids lids;
        lids.set(100.0f, 0.0f, 0.0f, 0.0f, outline);
        float above = 9.0f, below = 9.0f;
        for (float u = -1.7f; u < 1.7f; u += 0.01f) {
            const Lids::Edges edges = lids.at(Middle + u * 100.0f);
            for (float a = 0.0f; a < 6.2832f; a += 0.01f) {
                const float dx = std::cos(a) - u;
                if (std::fabs(dx) > 0.006f) continue;
                const float y = std::sin(a);
                above = std::min(above, y - (edges.upper - Middle) / 100.0f);
                below = std::min(below, (edges.lower - Middle) / 100.0f - y);
            }
        }
        std::printf("room around the resting iris: %.3f above, %.3f below\n", above, below);
    }
    if (what == "all" || what == "poses") {
        // Three degrees of sharpness: wide open, looking into the outer corner, the stare, and the last slit of light.
        const auto screen = std::make_unique<EyeScreen>(eye_named("宇智波鼬"));
        Picture eye, picture;
        for (int i = 0; i < 60; ++i) draw(*screen, eye);
        Film poses(out / "poses.rgb", 1);
        for (const Outline& outline : {CalmEye, SharpEye, ColdEye}) {
            const float far = std::min(reach(7, outline, 0.30f), 0.80f);
            const Life::Look corner{far * 0.7071f, -far * 0.7071f};
            compose(eye, {.size = feel::IrisSize, .outline = outline}, picture);
            poses.add(picture);
            compose(eye, {.size = feel::IrisSize, .look = corner, .before = corner, .outline = outline}, picture);
            poses.add(picture);
            compose(eye, {.size = feel::IrisSize, .glare = 1.0f, .outline = outline}, picture);
            poses.add(picture);
            compose(eye, {.size = feel::IrisSize, .closed = 0.9f, .outline = outline}, picture);
            poses.add(picture);
        }
    }
    if (what == "all" || what == "corners") {
        // The look into the corners with the corners on the screen, and where they were measured, in two sizes.
        const auto screen = std::make_unique<EyeScreen>(eye_named("宇智波鼬"));
        Picture eye, picture;
        for (int i = 0; i < 60; ++i) draw(*screen, eye);
        Film corners(out / "corners.rgb", 1);
        struct Kind {
            Outline outline;
            float size;
        };
        for (const Kind& kind : {Kind{SharpEye, 0.55f}, Kind{LongEye, 0.55f}, Kind{LongEye, 0.50f}, Kind{HalfEye, 0.50f}}) {
            for (const int place : {0, 7, 4, 3, 6, 2}) {
                const float far = reach(place, kind.outline, 0.30f, kind.size), angle = place * 0.78539816f;
                const Life::Look look{far * std::cos(angle), far * std::sin(angle)};
                std::printf(" %.2f (%.2f hidden)", far, hidden(look.x, look.y, kind.outline, kind.size));
                compose(eye, {.size = kind.size, .look = look, .before = look, .outline = kind.outline}, picture);
                corners.add(picture);
            }
            std::printf("\n");
        }
    }
    if (what == "all" || what == "scene") {
        scene(out / "scene-motion.rgb", feel::IrisSize);
    }
}
