/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/glow.h"
#include "../../main/apps/app_eyes/engine/view/eyeball.h"
#include "effect_check.h"

using namespace eyes;

namespace {

constexpr float Middle     = ScreenSize / 2.0f;
constexpr float IrisRadius = Radius * feel::Size;

// What the description of the glow says: it has one track, with a key that lights it and one that lets it go out.
constexpr const play::Track& Light = effects::glow.tracks[0];
constexpr float MostFrom           = Light.keys[0].to.of.from;                               // So much at least,
constexpr float HeldFrom           = Light.keys[1].at.times * Light.keys[1].at.varies.from;  // for so many seconds,
constexpr float Gone               = Light.gone;                                             // and then nothing.

// How much the eye glows, picture by picture: the light comes fast, stays, and goes out without coming again. The
// slower the eye, the more slowly it goes out.
void way()
{
    Glow glow;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    float before = 0.0f;
    for (const feel::Power& power : feel::Powers) {
        float longest = 0.0f;
        for (uint32_t seed = 1; seed <= 200; ++seed) {
            const Shown shown = show(glow, eye, seed, power.pace);
            float most = 0.0f, last = 0.0f;
            bool fading = false;
            int bright = 0;
            for (const Pose& pose : shown.poses) {
                fading = fading || pose.glow < last;
                if (fading) assert(pose.glow <= last);
                most = std::max(most, pose.glow), last = pose.glow;
                bright += pose.glow > 0.9f * MostFrom;
                Pose rest = pose;
                rest.glow = 0.0f;
                assert(pose.glow > 0.0f && rest == Pose{});  // It changes nothing else.
            }
            assert(most >= MostFrom * 0.99f && most <= 1.0f);
            // There within a third of a second, for as long as it says, and then gone.
            assert(shown.poses[20].glow > 0.9f * most && bright * Refresh > HeldFrom - 0.35f);
            assert(last < 2.0f * Gone);
            // When something else may follow, little of it is left.
            assert(shown.poses[std::min(int(shown.times.over / Refresh), int(shown.poses.size()) - 1)].glow < 0.15f);
            longest = std::max(longest, shown.took());
        }
        std::printf("glow at pace %.1f: at most %.2f s\n", power.pace, longest);
        assert(longest > before && longest < 5.8f);
        before = longest;
    }
    // Cut short at its brightest, it is out within a moment.
    const Shown cut = show(glow, eye, 5, 3.2f, 0.6f);
    assert(cut.took() < 0.6f + 0.45f && cut.poses.back().glow < 2.0f * Gone);
}

// Where the iris is on the screen in a pose, and how far a place is from its middle: on the turned disc, as the eye
// has it in its colours.
struct Round {
    Eyeball::Form form;
    float x, y;

    explicit Round(const Pose& pose)
    {
        Eyeball ball;
        ball.set({pose.look.x, pose.look.y, pose.near, pose.tight, pose.press});
        form = ball.form();
        x = Middle + ball.middleX() * IrisRadius, y = Middle + ball.middleY() * IrisRadius;
    }
    float from(float at_x, float at_y) const
    {
        const float dx = at_x - x, dy = at_y - y;
        return std::sqrt((form.xx * dx + 2.0f * form.xy * dy) * dx + form.yy * dy * dy);
    }
};
constexpr float HaloEnd = IrisRadius * (1.0f + feel::HaloReach);  // From the middle of the iris.

// Red, green and blue of a pixel, each 0..1.
std::array<double, 3> parts(uint16_t swapped)
{
    const int c = __builtin_bswap16(swapped);
    return {(c >> 11) / 31.0, (c >> 5 & 63) / 63.0, (c & 31) / 31.0};
}

// In the picture. The iris is lighter, and whiter where it is brightest, but what is black in it stays black, and no
// light of the eye is darker. Its halo goes on into the night beyond the lids, in the colour of the iris: bright where
// a lid stands before the iris and well below the tone of the eye there, so that the lid stays a clean line; fading
// out within feel::HaloBeyond; nowhere at a lid that the halo does not reach, and nowhere beyond the rim of the round
// screen. A shut eye has none, nor an eye that is only its pattern.
void picture()
{
    constexpr float U = feel::UpperRest, L = feel::LowerRest;
    const Pose poses[] = {
        {.upper = U, .lower = L, .white = 1.0f},
        {.white = 1.0f, .near = feel::StareNear, .tight = feel::StareTight},
        {.upper = U, .lower = L, .glare = 0.6f, .bright = 0.18f, .white = 1.0f},
        {.look = {0.5f, 0.1f}, .upper = feel::UpperBored, .lower = feel::LowerBored, .follow = 0.1f, .white = 1.0f},
        {.look = {0.85f, 0.0f}, .upper = feel::UpperAlert, .lower = feel::LowerAlert, .white = 1.0f},
    };
    Picture plain, lit;
    for (const int which : {2, eye_named("宇智波鼬"), eye_named("佐助 · 永恒"), eye_named("长门 · 斑"), eye_named("桃式 · 金色")}) {
        PosedEye eye(which);
        const EyeDesign& design = designs()[which];
        const bool ringed       = !design.white;
        // The colours that the iris has most and least of.
        const int colour[3] = {design.middle.r, design.middle.g, design.middle.b};
        const int strong = int(std::max_element(colour, colour + 3) - colour), weak = int(std::min_element(colour, colour + 3) - colour);
        long around = 0, most = 0;
        for (const Pose& pose : poses) {
            const Round round(pose);
            Pose glowing = pose;
            glowing.glow = 1.0f;
            eye.draw(pose, plain);
            eye.draw(glowing, lit);
            long iris[2] = {}, green[2] = {}, ink = 0, lifted = 0, darker = 0, halo = 0, far = 0, stray = 0, off = 0, before = 0;
            long beside[2] = {}, beyond = 0, changed = 0;  // Around the iris, and where its halo has ended.
            std::array<double, 3> sum{};
            int edge = 0, tone = 0;
            for (int x = 0; x < ScreenSize; ++x) {
                const Lids::Edges edges   = eye.lids->at(x);
                const Lids::Across across = eye.lids->across(x);
                const float upper = edges.upper / float(Lids::Sub), lower = edges.lower / float(Lids::Sub);
                const bool open   = lower > upper;
                int nearest = 0, above = 1000;  // The brightest pixel of the halo above the lid, and its row from the lid.
                for (int y = 0; y < ScreenSize; ++y) {
                    const int was = brightness(plain[y * ScreenSize + x]), is = brightness(lit[y * ScreenSize + x]);
                    const float middle = y + 0.5f;
                    // How far outside the nearer lid, across it. Within a pixel and a half is its edge.
                    const float up = (upper - middle) * across.upper / Lids::Sub, down = (middle - lower) * across.lower / Lids::Sub;
                    const float away = !open ? 2.0f : std::max(up, down);
                    if (away < -1.5f) {
                        // Between the lids no light is darker, and what was black is black. (A line that was nearly
                        // black may be quite black now: in a glare the last ring of the last eyes is not all there.)
                        darker += was > 24 && is < was - 6;
                        const float from = round.from(x + 0.5f, middle);
                        if (from > IrisRadius + 4.0f && from < IrisRadius * (1.0f + 0.5f * feel::HaloReach)) {
                            beside[0] += was, beside[1] += is;
                        } else if (from > HaloEnd + 2.0f) {
                            ++beyond, changed += lit[y * ScreenSize + x] != plain[y * ScreenSize + x];
                        }
                        if (from < 0.9f * IrisRadius) {
                            iris[0] += was, iris[1] += is, ink += was < 8, lifted += was < 8 && is > 16;
                            green[0] += __builtin_bswap16(plain[y * ScreenSize + x]) >> 5 & 63;
                            green[1] += __builtin_bswap16(lit[y * ScreenSize + x]) >> 5 & 63;
                        }
                        tone = std::max(tone, is);
                        continue;
                    }
                    if (away < 1.5f) continue;
                    // Outside: the night without the glow, and the halo with it, never beyond its reach.
                    assert(was == 0);
                    if (is == 0) continue;
                    ++halo;
                    edge = std::max(edge, is);
                    far += open && away > feel::HaloBeyond + 1.5f;
                    // It comes from the lid that is nearer, or from the point where the two have met.
                    const float lid = !open ? (upper + lower) / 2 : middle < upper ? upper : lower;
                    stray += round.from(x + 0.5f, lid) > HaloEnd + 2.0f;
                    off += std::hypot(x + 0.5f - Radius, middle - Radius) > Radius;
                    const std::array<double, 3> light = parts(lit[y * ScreenSize + x]);
                    for (int i = 0; i < 3; ++i) sum[i] += light[i];
                    if (open && middle < upper && int(upper - middle) < above) above = int(upper - middle), nearest = is;
                }
                // Where the upper lid stands before the middle of the iris, the halo begins right at the lid, bright.
                if (std::fabs(x + 0.5f - round.x) < 40.0f && round.from(x + 0.5f, upper) < 0.9f * IrisRadius &&
                    lower - upper >= feel::HaloOpen) {
                    assert(above <= 2 && nearest > 20);
                    ++before;
                }
            }
            assert(darker == 0 && lifted == 0 && far == 0 && stray == 0 && off == 0 && halo > 1500);
            // It has the colour of the iris.
            assert(sum[strong] > 1.2 * sum[weak]);
            // The iris is lighter (less so out of a glare, which is light already: the two do not add up), and more so
            // in the colours that it has least of: a red eye is whiter. (The pale colours of the last eyes have little
            // to gain.)
            const double lighter = double(iris[1]) / iris[0], whiter = double(green[1]) / std::max(green[0], 1L);
            if (&pose == &poses[0]) std::printf("    its iris has %.2f times the light, and %.2f times the green\n", lighter, whiter);
            assert(lighter > (pose.glare > 0.0f ? 1.1 : 1.25));
            assert(ringed || whiter > 1.5 * lighter);
            // Around the iris the halo lies on the eye: rings are lighter in it, and a white is no darker (around()
            // looks at its colour). Where it has ended, the eye is as it was, to the pixel. (Not the rings in a glare:
            // the glare does not add to the glow, and what it gave them is taken back in steps of its own.)
            assert(beside[1] > (ringed ? 1.08 : 0.99) * beside[0] && beyond > 1000);
            assert(changed == 0 || (ringed && pose.glare > 0.0f));
            // The lid stays a clean line: the brightest of the halo is far below the tone of the eye.
            assert(edge < 0.55 * tone);
            // At rest the lid stands before the iris; in the stare it stands clear of it, and of most of the halo.
            if (&pose == &poses[0]) assert(before > 60);
            if (&pose == &poses[1]) assert(before == 0 && edge < most);
            around += halo, most = std::max<long>(most, edge);
            // Without the glow again, it is the picture that it was.
            eye.draw(pose, lit);
            assert(lit == plain);
        }
        std::printf("the glow of %s: %ld pixels of halo in the night in %zu poses, the brightest %ld of 190%s\n",
                    design.name, around, std::size(poses), most, ringed ? "; its rings go on, lighter near the iris" : "");
        // A shut eye, and one that is only its pattern between its lids: no light around them.
        for (const Pose& dark : {Pose{.upper = 1.0f, .lower = L, .white = 1.0f, .glow = 1.0f},
                                 Pose{.upper = U, .lower = L, .white = 0.0f, .glow = 1.0f}}) {
            eye.draw(dark, lit);
            for (int x = 0; x < ScreenSize; ++x) {
                const Lids::Edges edges = eye.lids->at(x);
                for (int y = 0; y < ScreenSize; ++y) {
                    const bool between = (y + 2) * Lids::Sub > edges.upper && (y - 1) * Lids::Sub < edges.lower;
                    assert(between || lit[y * ScreenSize + x] == 0);
                }
            }
        }
    }
}

// The halo in the night follows the lids through a blink, and half of its light is half as bright.
void follows()
{
    PosedEye eye(eye_named("宇智波鼬"));
    Picture picture;
    const auto halo = [&](float upper, float glow) {
        eye.draw({.upper = upper, .lower = feel::LowerRest, .white = 1.0f, .glow = glow}, picture);
        double sum = 0.0;
        for (int x = 0; x < ScreenSize; ++x) {
            const Lids::Edges edges = eye.lids->at(x);
            for (int y = 0; y < ScreenSize; ++y) {
                const bool between = (y + 2) * Lids::Sub > edges.upper && (y - 1) * Lids::Sub < edges.lower;
                if (!between) sum += brightness(picture[y * ScreenSize + x]);
            }
        }
        return sum;
    };
    // A lid that comes down stands before more of the iris at first. Then the eye is narrow, and the further the lid
    // comes down, the less light it has to give.
    const double open = halo(feel::UpperRest, 1.0f);
    double most = open, before = open;
    for (float upper = feel::UpperRest + 0.05f; upper <= 1.0f; upper += 0.05f) {
        const double now = halo(upper, 1.0f);
        if (upper > 0.6f) assert(now <= before * 1.02);
        most = std::max(most, now), before = now;
    }
    assert(before == 0.0 && most < 1.5 * open);
    // And the less of it lies around it, also where it is brightest: at the lid, above the middle of the eye.
    const auto brightest = [&](float upper) {
        eye.draw({.upper = upper, .lower = feel::LowerRest, .white = 1.0f, .glow = 1.0f}, picture);
        int most = 0;
        for (int x = ScreenSize / 2 - 30; x < ScreenSize / 2 + 30; ++x) {
            const int edge = eye.lids->at(x).upper / Lids::Sub;
            for (int y = std::max(edge - 6, 0); y < edge - 1; ++y) most = std::max(most, brightness(picture[y * ScreenSize + x]));
        }
        return most;
    };
    const int wide = brightest(feel::UpperRest), narrow = brightest(0.9f);
    const Lids::Edges slit = eye.lids->at(ScreenSize / 2);
    std::printf("the halo at the lid: %d of 190 at rest, %d over an eye that is %d pixels open\n", wide, narrow,
                (slit.lower - slit.upper) / Lids::Sub);
    assert(wide > 25 && narrow > 0 && narrow < wide / 2);
    // It goes with the iris when the eye looks aside under lids that stand still: the middle of its light, by
    // the columns.
    const auto middle = [&](float look) {
        eye.draw({.look = {look, 0.0f}, .upper = feel::UpperRest, .lower = feel::LowerRest, .white = 1.0f, .glow = 1.0f}, picture);
        double sum = 0.0, at = 0.0;
        for (int x = 0; x < ScreenSize; ++x) {
            const Lids::Edges edges = eye.lids->at(x);
            for (int y = 0; y < ScreenSize; ++y) {
                const bool between = (y + 2) * Lids::Sub > edges.upper && (y - 1) * Lids::Sub < edges.lower;
                if (!between) sum += brightness(picture[y * ScreenSize + x]), at += x * brightness(picture[y * ScreenSize + x]);
            }
        }
        return at / sum;
    };
    const double straight = middle(0.0f), aside = middle(0.5f);
    std::printf("the halo in the night: around column %.0f, and around %.0f when the eye looks aside\n", straight, aside);
    assert(std::fabs(straight - ScreenSize / 2) < 25.0 && aside > straight + 30.0);
    // And along a lid it has no steps: from one column to the next its light above the lid changes by a small part
    // of what the brightest column has. (Two columns each time: neighbours have other places in the pattern of
    // thresholds.)
    std::array<int, ScreenSize> above{};
    for (int x = 0; x < ScreenSize; ++x) {
        const int edge = eye.lids->at(x).upper;
        for (int y = 0; (y + 2) * Lids::Sub <= edge; ++y) above[x] += brightness(picture[y * ScreenSize + x]);
    }
    int brightest_pair = 0, step = 0;
    for (int x = 0; x + 3 < ScreenSize; ++x) {
        const int pair = above[x] + above[x + 1], next = above[x + 2] + above[x + 3];
        brightest_pair = std::max(brightest_pair, pair), step = std::max(step, std::abs(next - pair));
    }
    std::printf("the halo above the lid of an eye that looks aside: no more than %.1f %% of its brightest column from one to the next\n",
                50.0 * step / brightest_pair);
    assert(brightest_pair > 0 && 50.0 * step < 8.0 * brightest_pair);
    const double half = halo(feel::UpperRest, 0.5f);
    std::printf("the halo in the night: %.0f of light at rest (%.0f at most as the lid comes down), %.0f with half the glow\n",
                open, most, half);
    assert(half > 0.35 * open && half < 0.6 * open && halo(feel::UpperRest, 0.0f) == 0.0);
}

// From a lid outwards a column has light in every row, as far as its light goes: no piece of rows forgets a column.
// Also not while the lids shut, when the edge of a lid waves and its light lies in more than two runs of columns.
// (Where the light runs out, the pattern of thresholds leaves single rows black: two in a row are a hole.)
void gapless()
{
    PosedEye eye(eye_named("宇智波鼬"));
    Picture picture;
    long columns = 0;
    for (int step = 0; step <= 100; ++step) {
        for (const float lower : {0.0f, feel::LowerRest, 0.8f, 1.0f}) {
            for (const float glare : {0.0f, 1.0f}) {
                eye.draw({.upper  = step / 100.0f,
                          .lower  = lower,
                          .glare  = glare,
                          .bright = 0.3f * glare,
                          .white  = 1.0f,
                          .glow   = 1.0f},
                         picture);
                for (int x = 0; x < ScreenSize; ++x) {
                    const Lids::Edges edges = eye.lids->at(x);
                    // Beyond a corner the lids have met, and the light goes on around the point where they did.
                    const bool open = edges.lower > edges.upper;
                    const int point = (edges.upper + edges.lower) / 2;
                    for (const int outwards : {-1, 1}) {
                        int dark = 0, lit = 0;
                        const int from = (!open ? point : outwards < 0 ? edges.upper : edges.lower) / Lids::Sub;
                        for (int y = from + 2 * outwards; y >= 0 && y < ScreenSize; y += outwards) {
                            const bool light = picture[y * ScreenSize + x] != 0;
                            assert(!light || dark < 2);
                            dark = light ? 0 : dark + 1, lit += light;
                        }
                        columns += lit > 0;
                    }
                }
            }
        }
    }
    std::printf("the halo has no hole in %ld columns of light\n", columns);
    assert(columns > 100000);
}

// The halo in the night ends at the rim of the round screen. The light of an eye as it lives has gone before the
// corners of the eye, which lie near that rim: so this is an eye that has come much nearer than the life ever brings
// it, and looks into its corners. Under lids that are wide open its light comes to the rim on both sides of the
// middle of the screen: where the rim rises from one column to the next, and where it falls.
void rim()
{
    PosedEye eye(eye_named("宇智波鼬"));
    Picture picture;
    std::array<double, 2> nearest = {-1000.0, -1000.0};  // Left of the middle, and right of it.
    long halo = 0;
    for (const float x : {-1.0f, -0.5f, 0.5f, 1.0f}) {
        for (const float y : {-0.5f, 0.0f, 0.5f}) {
            for (const auto& [upper, lower] : {std::pair{feel::UpperWide, feel::LowerWide}, std::pair{feel::UpperWide, feel::LowerRest},
                                               std::pair{feel::UpperRest, feel::LowerRest}}) {
                eye.draw({.look = {x, y}, .upper = upper, .lower = lower, .follow = y, .white = 1.0f, .near = 0.6f, .glow = 1.0f},
                         picture);
                for (int column = 0; column < ScreenSize; ++column) {
                    const Lids::Edges edges = eye.lids->at(column);
                    for (int row = 0; row < ScreenSize; ++row) {
                        const bool between = (row + 2) * Lids::Sub > edges.upper && (row - 1) * Lids::Sub < edges.lower;
                        if (between || picture[row * ScreenSize + column] == 0) continue;
                        const double beyond = std::hypot(column + 0.5 - Radius, row + 0.5 - Radius) - Radius;
                        assert(beyond <= 0.0);
                        double& side = nearest[column >= ScreenSize / 2];
                        side         = std::max(side, beyond), ++halo;
                    }
                }
            }
        }
    }
    std::printf("the halo of an eye that is much nearer: %ld pixels in the night, up to %.2f pixels from the rim of the screen "
                "left of its middle and %.2f right of it\n", halo, -nearest[0], -nearest[1]);
    // A column ends with the last row whose middle lies on the screen: at most a row and a half before the rim.
    assert(halo > 100000 && nearest[0] > -1.5 && nearest[1] > -1.5);
}

// The halo on a white. It is strongest at the rim of the iris: there the white has much more of the colour of the
// iris, and is no darker. From there it falls off without a step, and where it has ended the white is the white that
// it was, to the pixel. While the light comes, the halo only gets stronger.
void around()
{
    PosedEye eye(eye_named("宇智波鼬"));
    const Pose stare{.white = 1.0f, .near = feel::StareNear, .tight = feel::StareTight};
    const Round round(stare);
    Picture plain, picture;
    eye.draw(stare, plain);
    // The white to the right of the iris, in the rows around its middle: by the pixels from the rim, the mean of red,
    // green and blue in a piece of 12 rows by 2 columns, which holds every place of the pattern of thresholds alike.
    constexpr int Rows = 12, Each = 2;
    const int top = int(round.y) - Rows / 2, first = int(round.x + IrisRadius) + 8, pieces = int(IrisRadius * feel::HaloReach) / Each + 6;
    assert(first + pieces * Each < eye.lids->to(top) - 4 && first + pieces * Each < eye.lids->to(top + Rows) - 4);
    const auto white = [&](const Picture& of, int piece) {
        std::array<double, 3> sum{};
        for (int y = top; y < top + Rows; ++y) {
            for (int x = first + piece * Each; x < first + (piece + 1) * Each; ++x) {
                const std::array<double, 3> light = parts(of[y * ScreenSize + x]);
                for (int i = 0; i < 3; ++i) sum[i] += light[i] / (Rows * Each);
            }
        }
        return sum;
    };
    const std::array<double, 3> clear = white(plain, 0);
    double last = 0.0;
    for (int i = 1; i <= 40; ++i) {
        Pose glowing = stare;
        glowing.glow = i / 40.0f;
        eye.draw(glowing, picture);
        // Red is what the iris has most of, and green what it has least of.
        std::array<double, 3> before = white(picture, 0);
        const double red = before[0] - clear[0];
        assert(red >= last - 1e-9 && before[1] <= clear[1] + 1e-9);
        last = red;
        double step = 0.0;
        for (int piece = 1; piece < pieces; ++piece) {
            const std::array<double, 3> now = white(picture, piece);
            assert(now[0] <= before[0] + 0.004 && now[1] >= before[1] - 0.004);
            step   = std::max({step, before[0] - now[0], now[1] - before[1]});
            before = now;
        }
        assert(step < 0.02);
        // Beyond its end nothing has changed, anywhere between the lids.
        long same = 0;
        for (int y = 0; y < ScreenSize; ++y) {
            for (int x = eye.lids->from(y); x < eye.lids->to(y); ++x) {
                if (round.from(x + 0.5f, y + 0.5f) < HaloEnd + 2.0f) continue;
                assert(picture[y * ScreenSize + x] == plain[y * ScreenSize + x]);
                ++same;
            }
        }
        assert(same > 3000);
        if (i < 40) continue;
        const std::array<double, 3> rim = white(picture, 0);
        const double light = 0.30 * rim[0] + 0.59 * rim[1] + 0.11 * rim[2], was = 0.30 * clear[0] + 0.59 * clear[1] + 0.11 * clear[2];
        std::printf("the halo on the white: at the rim %.0f %% more red and %.0f %% less green, %.2f times as light; "
                    "no step above %.1f %% of a colour\n",
                    100.0 * (rim[0] / clear[0] - 1.0), 100.0 * (1.0 - rim[1] / clear[1]), light / was, 100.0 * step);
        assert(rim[0] > 1.12 * clear[0] && rim[1] < 0.97 * clear[1] && light >= 0.99 * was);
    }
}

// The glare and the glow do not add up: an eye that glows in a glare is no lighter than one that only glows.
void glare()
{
    PosedEye eye(2);
    Picture picture;
    const auto light = [&](float glare) {
        eye.draw({.upper  = feel::UpperRest,
                  .lower  = feel::LowerRest,
                  .glare  = glare,
                  .bright = 0.3f * glare,
                  .white  = 1.0f,
                  .glow   = 1.0f},
                 picture);
        long sum = 0;
        // A piece of the iris beside the pupil, far from the lids and their shade.
        for (int y = int(Middle); y < int(Middle) + 24; ++y) {
            for (int x = int(Middle + 0.45f * IrisRadius); x < int(Middle + 0.85f * IrisRadius); ++x) {
                sum += brightness(picture[y * ScreenSize + x]);
            }
        }
        return sum;
    };
    const long alone = light(0.0f), both = light(0.6f);
    std::printf("an eye that glows: %ld of light in a piece of its iris, %ld in a glare\n", alone, both);
    assert(alone > 0 && std::labs(both - alone) < alone / 50);
}

}  // namespace

int main()
{
    Glow glow;
    for (const EyeDesign& eye : designs()) assert(glow.fits(eye));
    check(glow, eye_of(kinds::Mangekyo));
    check(glow, eye_of(kinds::Rinnegan, false));
    way();
    picture();
    follows();
    gapless();
    rim();
    around();
    glare();
    std::puts("ok");
}
