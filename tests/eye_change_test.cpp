/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Every change, in both directions and with a second press in the middle: each blurred picture is compared with the
// exact outlines, smeared along circles pixel by pixel. No block of 2 by 2 pixels may be darker or lighter than all
// that lies around it there.
//
// All of it is drawn with an iris that is light up to the middle. The changes of the watch pass like that. In others,
// blades that meet in the middle may move apart so slowly there that a tip has no exact angle, and the fast picture may
// be wrong beside it. Where the iris itself is black in that picture, under its pupil, that does not count.
//
//   cmake -S tools/eyes_preview -B build/eyes_preview && cmake --build build/eyes_preview &&
//   build/eyes_preview/eye_change_test
//
// With the names of eyes behind it, by their files in tools/eyes/patterns/, only the changes to and from these are
// looked at: that takes a few seconds. Every pack has the same test for its own eyes, eye_change_test_<pack>.
#undef NDEBUG
#include "eye_pictures.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <memory>

using namespace eyes;

namespace {

constexpr int Blocks  = ScreenSize / 2;  // Of 2 by 2 pixels, as in the table of the fast spin.
constexpr int Near    = 2;               // Blocks to all sides in which the exact picture may have the same cover.
constexpr int Middle  = 5;               // Blocks from the middle in which there is no exact angle: 10 pixels.
constexpr int Allowed = 55;              // Per cent of the light. Fine lines beside the middle reach 39, a wrong block 95.
constexpr float Black = 4.0f;            // Of 190: no light at all to the eye.

struct Case {
    int eye, direction, second;  // The picture with the second press, or 0.
    int most = 0, picture = 0, x = 0, y = 0;
    int pictures = 0, unseen = 0;  // Blocks that are wrong under the pupil.
};

using Light = std::vector<float>;  // Of every block. Then as a part of the light of the iris there.

void blocks(const Picture& picture, Light& light)
{
    light.assign(Blocks * Blocks, 0.0f);
    for (int y = 0; y < ScreenSize; ++y)
        for (int x = 0; x < ScreenSize; ++x)
            light[y / 2 * Blocks + x / 2] += brightness(picture[y * ScreenSize + x]) * 0.25f;
}

// Each block gets the mean of those that pass it while the eye turns by the arc.
void smear(const Light& sharp, float arc, Light& smeared)
{
    constexpr float Centre = (Blocks - 1) / 2.0f;
    smeared.assign(Blocks * Blocks, 0.0f);
    for (int y = 0; y < Blocks; ++y) {
        for (int x = 0; x < Blocks; ++x) {
            float dx = x - Centre, dy = y - Centre;
            const float distance = std::hypot(dx, dy);
            if (distance > Centre) continue;
            const int steps = int(std::fabs(arc) * distance) + 1;
            const float c = std::cos(arc / steps), s = std::sin(arc / steps);
            float sum     = 0.0f;
            const float c2 = std::cos(arc / steps / 2), s2 = std::sin(arc / steps / 2);
            float px = dx * c2 - dy * s2, py = dx * s2 + dy * c2;
            for (int i = 0; i < steps; ++i) {
                sum += sharp[int(py + Centre + 0.5f) * Blocks + int(px + Centre + 0.5f)];
                const float next = px * c - py * s;
                py = px * s + py * c, px = next;
            }
            smeared[y * Blocks + x] = sum / steps;
        }
    }
}

bool on_the_watch(const Change& change)
{
    for (const Change* one : {&changes::Ripples::How, &changes::Tomoe::How, &changes::Awakening::How,
                              &changes::Eternal::How, &changes::Rings::How})
        if (one == &change) return true;
    return false;
}

void run(Case& test)
{
    const auto iris = std::make_unique<Iris>();
    plain(*iris);
    // The figure is that of the screen, but one raster draws all of its pictures with these colours.
    const auto screen = std::make_unique<EyeScreen>(test.eye);
    const auto raster = std::make_unique<EyeRaster>(), exact = std::make_unique<EyeRaster>();
    Picture picture, other;
    Light light, sharp, smeared, bare;
    EyeFigure nothing;
    draw(*exact, nothing, *iris, 1.0f, 0.0f, other);
    blocks(other, bare);
    // The iris in its own colours as they come over those of the last eye, and its light at each block, without shapes.
    const auto own = std::make_unique<Iris>();
    Light seen;
    own->show(designs()[test.eye]);
    own->set(1.0f, 1.0f, 0.0f);
    const auto step = [&] {
        screen->step(test.direction);
        const int eyes = int(designs().size());
        own->show(designs()[(screen->current() % eyes + eyes) % eyes], screen->figure().change().colours);
    };
    const auto black = [&](int at) {
        if (seen.empty()) {
            for (int half = 0; half < Iris::Halves; ++half) own->update(half);
            draw(*exact, nothing, *own, 1.0f, 0.0f, other);
            blocks(other, seen);
        }
        return seen[at] < Black;
    };
    for (int i = 0; i < 90; ++i) screen->update(Refresh);
    step();
    float pull = 0.0f;
    for (int number = 1; number < 45; ++number) {
        if (number == test.second) step();
        screen->update(Refresh);
        const EyeFigure& figure = screen->figure();
        const Change& change    = figure.change();
        // A pupil that opens is black too. On the screen it is even wider, by the pupil that some eyes have.
        const float swollen = figure.changing() ? change.around(change.swollen, figure.way()) : 0.0f;
        own->swell(change.swell * swollen, std::min(3.0f * swollen, 1.0f));
        own->set(figure.changing() ? change.spread.part(figure.way()) : 1.0f, 1.0f, 0.0f);
        seen.clear();
        // As the screen does it.
        const float speed  = figure.changing() ? std::fabs(figure.changeSpeed()) : 0.0f;
        const float strain = std::min(speed / feel::FullSpeed, 1.0f);
        const float aim    = figure.waiting() ? 0.0f : change.pull * strain;
        pull += (aim - pull) * Refresh / feel::StrainTime;
        if (aim == 0.0f && pull < 0.001f) pull = 0.0f;
        const float moved = figure.moved();
        const float arc   = std::copysign(std::fabs(moved) * change.shutter + figure.smear(), moved);
        draw(*raster, figure, *iris, 1.0f - pull, arc, picture);
        if (raster->copies() != 0) continue;
        ++test.pictures;

        draw(*exact, figure, *iris, 1.0f - pull, 0.0f, other);
        blocks(other, sharp);
        blocks(picture, light);
        smear(sharp, std::copysign(std::min(std::fabs(arc), feel::AllRings), arc), smeared);
        for (int at = 0; at < Blocks * Blocks; ++at) {
            light[at] /= std::max(bare[at], 1.0f);
            smeared[at] /= std::max(bare[at], 1.0f);
        }
        for (int y = Near; y + Near < Blocks; ++y) {
            for (int x = Near; x + Near < Blocks; ++x) {
                if (std::hypot(x - Blocks / 2.0f, y - Blocks / 2.0f) < Middle) continue;
                const int at = y * Blocks + x;
                if (bare[at] < 100.0f) continue;  // At the dark rim one distance is not enough for a whole block.
                float low = 1e9f, high = 0.0f;
                for (int dy = -Near; dy <= Near; ++dy) {
                    for (int dx = -Near; dx <= Near; ++dx) {
                        const int beside = at + dy * Blocks + dx;
                        if (bare[beside] < 20.0f) continue;
                        low  = std::min(low, smeared[beside]);
                        high = std::max(high, smeared[beside]);
                    }
                }
                const int out = int(100.0f * std::max(low - light[at], light[at] - high));
                if (out > Allowed && !on_the_watch(change) && black(at)) {
                    ++test.unseen;
                    continue;
                }
                if (out > test.most) test.most = out, test.picture = number, test.x = 2 * x, test.y = 2 * y;
            }
        }
    }
}

}  // namespace

int main(int argc, char** argv)
{
    const int count = int(designs().size());
    std::vector<int> only;
    for (int i = 1; i < argc; ++i) only.push_back(eye_named(argv[i]));
    const auto next   = [&](int eye, int direction) { return ((eye + direction) % count + count) % count; };
    const auto wanted = [&](int eye) { return only.empty() || std::find(only.begin(), only.end(), eye) != only.end(); };
    std::vector<Case> cases;
    for (int eye = 0; eye < count; ++eye) {
        for (const int direction : {1, -1}) {
            if (!wanted(eye) && !wanted(next(eye, direction))) continue;
            for (const int second : {0, 3, 5, 11, 17}) cases.push_back({eye, direction, second});
        }
    }
    each_case(cases, run);
    int most = 0, pictures = 0, unseen = 0;
    bool rim = false;
    for (const Case& c : cases) {
        most = std::max(most, c.most);
        pictures += c.pictures;
        unseen += c.unseen;
        if (c.most > Allowed) {
            // Where it is on the sheet of a drawing, whose middle is at (150, 150).
            const float out = std::hypot(c.x + 1 - Radius, c.y + 1 - Radius) * 150.0f / (Radius * feel::Size);
            rim             = rim || out > 100.0f;
            std::printf("from %s to %s%s", design_file(c.eye), design_file(next(c.eye, c.direction)),
                        c.second ? ", and the same key again" : "");
            if (c.second) std::printf(" before picture %d", c.second);
            std::printf(": picture %d is wrong at %d, %d (%d %%), %.0f units from the middle of the drawing\n",
                        c.picture, c.x, c.y, c.most, out);
        }
    }
    if (most > Allowed) {
        std::printf(
            "There the fast picture of a turn differs from the exact outlines by more than %d %% of the light.\n",
            Allowed);
        if (rim)
            std::printf(
                "Far out it is mostly a shape of one of the two eyes that goes too far beyond the rim, which is at "
                "150: a "
                "fast turn draws nothing\nbeyond 152 units, and a change pulls it inward. Let the shape end at 152, "
                "make the "
                "table again with tools/eyes/bake_eyes.py,\nand try the two eyes alone: name them behind this test.\n");
        else
            std::printf(
                "If a change is new, look at its numbers first: its pull, and the piece of the way in which its "
                "outlines "
                "change. Name the two eyes\nbehind this test to try them alone.\n");
    }
    std::printf("%zu changes, %d blurred pictures, at most %d %% beside the exact ones\n", cases.size(), pictures, most);
    if (unseen > 0) std::printf("under the pupil, where nobody sees it, %d blocks are wrong\n", unseen);
    assert(most <= Allowed);
    std::puts("ok");
}
