/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/glow.h"
#include "../../main/apps/app_eyes/view/panel.h"
#include "effect_check.h"

using namespace eyes;

namespace {

constexpr float Middle     = ScreenSize / 2.0f;
constexpr float IrisRadius = Radius * feel::Size;

// How much the eye glows, picture by picture: the light comes fast, stays, and goes out without coming again. The
// slower the eye, the more slowly it goes out.
void way()
{
    Glow glow;
    const EyeDesign& eye = eye_of(Level::Tomoe);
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
                bright += pose.glow > 0.9f * Glow::MostFrom;
                Pose rest = pose;
                rest.glow = 0.0f;
                assert(pose.glow > 0.0f && rest == Pose{});  // It changes nothing else.
            }
            assert(most >= Glow::MostFrom * 0.99f && most <= 1.0f);
            // There within a third of a second, for as long as it says, and then gone.
            assert(shown.poses[20].glow > 0.9f * most && bright * Refresh > Glow::HeldFrom - 0.35f);
            assert(last < 2.0f * Glow::Gone);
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
    assert(cut.took() < 0.6f + 0.45f && cut.poses.back().glow < 2.0f * Glow::Gone);
}

// In the picture. The iris is lighter, and whiter where it is brightest, but what is black in it stays black. What
// lies around it is lighter. And there is light in the night around the lids: brightest at a lid and well below the
// tone of the eye there, so that the lid stays a clean line, fading out within feel::HaloReach, and nowhere else.
// A shut eye has none, nor an eye that is only its pattern.
void picture()
{
    constexpr float U = feel::UpperRest, L = feel::LowerRest;
    const Pose poses[] = {
        {.upper = U, .lower = L, .white = 1.0f},
        {.white = 1.0f, .near = feel::StareNear, .tight = feel::StareTight},
        {.upper = U, .lower = L, .glare = 0.6f, .white = 1.0f},
        {.look = {0.5f, 0.1f}, .upper = feel::UpperBored, .lower = feel::LowerBored, .follow = 0.1f, .white = 1.0f},
    };
    Picture plain, lit;
    for (const int which : {2, eye_named("宇智波鼬"), eye_named("佐助 · 永恒"), eye_named("长门 · 斑"), eye_named("桃式 · 金色")}) {
        PosedEye eye(which);
        const bool ringed = designs()[which].level == Level::Rinnegan;
        long around = 0, most = 0;
        for (const Pose& pose : poses) {
            Pose glowing = pose;
            glowing.glow = 1.0f;
            eye.draw(pose, plain);
            eye.draw(glowing, lit);
            long iris[2] = {}, green[2] = {}, ink = 0, lifted = 0, darker = 0, halo = 0, far = 0;
            int edge = 0, tone = 0;
            for (int x = 0; x < ScreenSize; ++x) {
                const Lids::Edges edges   = eye.lids->at(x);
                const Lids::Across across = eye.lids->across(x);
                const float upper = edges.upper / float(Lids::Sub), lower = edges.lower / float(Lids::Sub);
                int nearest = 0, above = 1000;  // The brightest pixel of the halo above the lid, and its row from the lid.
                for (int y = 0; y < ScreenSize; ++y) {
                    const int was = brightness(plain[y * ScreenSize + x]), is = brightness(lit[y * ScreenSize + x]);
                    const float middle = y + 0.5f;
                    const bool open = lower > upper;
                    // How far outside the nearer lid, across it. Within a pixel and a half is its edge.
                    const float up = (upper - middle) * across.upper / Lids::Sub, down = (middle - lower) * across.lower / Lids::Sub;
                    const float away = !open ? 2.0f : std::max(up, down);
                    if (away < -1.5f) {
                        // Between the lids no light is darker, and what was black is black. (A line that was nearly
                        // black may be quite black now: in a glare the last ring of the last eyes is not all there.)
                        darker += was > 24 && is < was - 6;
                        const float from = std::hypot(x + 0.5f - Middle, middle - Middle);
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
                    far += open && away > feel::HaloReach + 1.5f;
                    if (open && middle < upper && int(upper - middle) < above) above = int(upper - middle), nearest = is;
                }
                // In the middle of the eye the halo begins right at the lid, bright.
                if (std::abs(x - ScreenSize / 2) < 40) assert(above <= 2 && nearest > 20);
            }
            assert(darker == 0 && lifted == 0 && far == 0 && halo > 3000);
            // The iris is lighter (less so out of a glare, which is light already: the two do not add up), and more so
            // in the colours that it has least of: a red eye is whiter. (An eye that looks aside has some of its white in
            // the measured disc, and the pale colours of the last eyes have little to gain.)
            const double lighter = double(iris[1]) / iris[0], whiter = double(green[1]) / std::max(green[0], 1L);
            if (&pose == &poses[0]) std::printf("    its iris has %.2f times the light, and %.2f times the green\n", lighter, whiter);
            assert(lighter > (pose.glare > 0.0f ? 1.1 : 1.25));
            assert(ringed || whiter > (pose.follow > 0.0f ? 1.05 : 1.5) * lighter);
            // The lid stays a clean line: the brightest of the halo is far below the tone of the eye.
            assert(edge < 0.55 * tone);
            around += halo, most = std::max<long>(most, edge);
            // Without the glow again, it is the picture that it was.
            eye.draw(pose, lit);
            assert(lit == plain);
        }
        std::printf("the glow of %s: %ld pixels of halo in %zu poses, the brightest %ld of 190%s\n", designs()[which].name,
                    around, std::size(poses), most, ringed ? "; its rings go on, lighter" : "");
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

// The halo follows the lids through a blink, and half of its light is half as bright.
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
    // The further the lid comes down, the less light the eye has to give.
    double before = halo(feel::UpperRest, 1.0f);
    const double open = before;
    for (float upper = feel::UpperRest + 0.05f; upper <= 1.0f; upper += 0.05f) {
        const double now = halo(upper, 1.0f);
        assert(now <= before * 1.02);
        before = now;
    }
    assert(before == 0.0);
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
    assert(wide > 40 && narrow > 0 && narrow < wide / 2);
    const double half = halo(feel::UpperRest, 0.5f);
    std::printf("the halo: %.0f of light at rest, %.0f with half the glow\n", open, half);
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
                eye.draw({.upper = step / 100.0f, .lower = lower, .glare = glare, .white = 1.0f, .glow = 1.0f}, picture);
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

// A white that glows keeps its tint while the light comes and goes: no tone of it is more red or more blue than the
// white itself. Measured where the white is clear: not in the shade of the lid, and not at an edge.
void tint()
{
    PosedEye eye(eye_named("宇智波鼬"));
    Picture picture;
    const auto draw = [&](float glow) {
        eye.draw({.upper = feel::UpperRest, .lower = feel::LowerRest, .white = 1.0f, .glow = glow}, picture);
    };
    draw(0.0f);
    const uint16_t clear = pack(feel::White.r << 8, feel::White.g << 8, feel::White.b << 8);
    std::vector<int> places;
    for (int i = 0; i < ScreenSize * ScreenSize; ++i) {
        if (picture[i] == clear) places.push_back(i);
    }
    assert(places.size() > 8000);
    const auto white = [&] {
        std::array<double, 3> sum{};
        for (const int i : places) {
            const int c = __builtin_bswap16(picture[i]);
            sum[0] += (c >> 11) / 31.0, sum[1] += (c >> 5 & 63) / 63.0, sum[2] += (c & 31) / 31.0;
        }
        return sum;
    };
    const std::array<double, 3> plain = white();
    double worst = 0.0, before = plain[1];
    for (int i = 1; i <= 40; ++i) {
        draw(i / 40.0f);
        const std::array<double, 3> now = white();
        worst = std::max({worst, std::fabs(now[0] / now[1] / (plain[0] / plain[1]) - 1.0),
                          std::fabs(now[2] / now[1] / (plain[2] / plain[1]) - 1.0)});
        assert(now[1] >= before);  // And it only gets lighter.
        before = now[1];
    }
    std::printf("the white that glows: its tint is off by %.2f %% at most, and it is %.2f times as light\n", 100.0 * worst,
                before / plain[1]);
    assert(worst < 0.008 && before > (1.0 + 0.8 * feel::GlowWhite) * plain[1]);
}

// The glare and the glow do not add up: an eye that glows in a glare is no lighter than one that only glows.
void glare()
{
    PosedEye eye(2);
    Picture picture;
    const auto light = [&](float glare) {
        eye.draw({.upper = feel::UpperRest, .lower = feel::LowerRest, .glare = glare, .white = 1.0f, .glow = 1.0f}, picture);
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
    check(glow, eye_of(Level::Mangekyo));
    check(glow, eye_of(Level::Rinnegan, false));
    way();
    picture();
    follows();
    gapless();
    tint();
    glare();
    std::puts("ok");
}
