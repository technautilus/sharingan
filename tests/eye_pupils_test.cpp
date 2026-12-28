/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Effects that narrow the pupil and open it (Channel::Pupil in engine/play/track.h): in the outlines, in the pictures and
// in the life of an eye. The eyes are those of tests/packs/pupils, and the effects those of eye_pupils.h.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <array>
#include <cmath>
#include <string>

using namespace eyes;

namespace {

static_assert(Effects::Widens && Narrow::Widens && Open::Widens && !Glow::Widens);

using Points = std::array<EyeFigure::Point, PointsEach>;

// How far an outline goes from left to right and from above to below, in pixels, and where its middle is.
struct Extent {
    float left = 1e9f, right = -1e9f, top = 1e9f, bottom = -1e9f;

    void add(float x, float y)
    {
        left = std::min(left, x), right = std::max(right, x), top = std::min(top, y), bottom = std::max(bottom, y);
    }
    float wide() const
    {
        return right - left;
    }
    float high() const
    {
        return bottom - top;
    }
};
Points outline(const EyeFigure& figure, int shape)
{
    Points points;
    figure.outline(shape, 0.0f, 1.0f, points.data());
    return points;
}
Extent extent(const Points& points)
{
    Extent all;
    for (const EyeFigure::Point& point : points) all.add(point.x * PointUnit, point.y * PointUnit);
    return all;
}
bool same(const Points& a, const Points& b)
{
    return std::equal(a.begin(), a.end(), b.begin(), [](auto one, auto other) { return one.x == other.x && one.y == other.y; });
}
bool alike(const Extent& a, const Extent& b, float apart)
{
    return std::fabs(a.left - b.left) < apart && std::fabs(a.right - b.right) < apart && std::fabs(a.top - b.top) < apart &&
           std::fabs(a.bottom - b.bottom) < apart;
}
// The shape that is the pupil of an eye at rest, whose shapes stand in the order of its contours, or -1.
int pupil_of(const EyeDesign& eye)
{
    int shape = 0;
    for (const Contour& contour : eye.contours) {
        if (contour.pupil) return shape;
        shape += contour.repeat;
    }
    return -1;
}

void the_pose_holds_it()
{
    Pose far;
    far.pupil = 3.0f;
    need(held(far).pupil == 1.0f, "two effects together do not open the pupil further than a circle");
    far.pupil = -3.0f;
    need(held(far).pupil == -1.0f, "and do not turn it inside out");
}

void which_eyes_show_it()
{
    const Effects effects;
    const int narrow = effects.named("narrow"), glow = effects.named("glow");
    for (int i = 0; i < int(designs().size()); ++i) {
        const EyeDesign& eye = designs()[i];
        need((pupil_of(eye) >= 0) == (i != eye_named("round")), "the baker marks the pupil of four eyes");
        need(effects.fits(narrow, eye) == (pupil_of(eye) >= 0), std::string(eye.name) + ": only an eye with a pupil shows it");
        need(effects.fits(glow, eye), "and any other effect is for all of them");
    }
}

void the_outline()
{
    for (const EyeDesign& eye : designs()) {
        const std::string who = std::string(eye.name) + ": ";
        PosedEye posed(eye);
        EyeFigure& figure = posed.figure;
        const int pupil   = pupil_of(eye);
        std::vector<Points> drawn;
        for (int i = 0; i < figure.count(); ++i) drawn.push_back(outline(figure, i));
        if (pupil < 0) {
            const uint32_t version = figure.version();
            figure.open(0.7f);
            need(figure.resting() && figure.version() == version, who + "without a pupil nothing moves");
            for (int i = 0; i < figure.count(); ++i) need(same(outline(figure, i), drawn[i]), who + "and nothing changes");
            continue;
        }
        const Extent was = extent(drawn[pupil]);
        // It lies if it is wider than high, and then it gets narrow from above and below.
        const bool lies    = was.wide() > was.high();
        const auto across  = [&](const Extent& e) { return lies ? e.high() : e.wide(); };
        const auto along   = [&](const Extent& e) { return lies ? e.wide() : e.high(); };
        const float middle_x = 0.5f * (was.left + was.right), middle_y = 0.5f * (was.top + was.bottom);
        // Also when the whole eye is turned, it gets narrow in its own frame: that is asked further down.
        float last = 0.0f;
        for (const float opens : {-1.0f, -0.75f, -0.5f, -0.25f, 0.25f, 0.5f, 0.75f, 1.0f}) {
            figure.open(opens);
            need(!figure.resting(), who + "while it moves the eye does not rest");
            const Points points = outline(figure, pupil);
            const Extent now    = extent(points);
            const std::string at = who + "at " + std::to_string(opens) + " ";
            need(std::fabs(along(now) - along(was)) < 0.1f, at + "it is as long as it was");
            need(std::fabs(0.5f * (now.left + now.right) - middle_x) < 0.1f && std::fabs(0.5f * (now.top + now.bottom) - middle_y) < 0.1f,
                 at + "its middle stays");
            if (opens < 0.0f) need(std::fabs(across(now) - (1.0f + opens) * across(was)) < 0.1f, at + "it is so much narrower");
            need(across(now) > last - 0.05f, at + "it is wider than before");
            last = across(now);
            if (opens == 1.0f) {
                const float half = 0.5f * along(was);
                for (int k = 0; k < PointsEach; ++k) {
                    const auto [x, y] = points[k];
                    need(std::fabs(std::hypot(x * PointUnit - middle_x, y * PointUnit - middle_y) - half) < 0.1f, who + "open it is a circle");
                    // The points lie so near that no corner is seen between two: the edge is off by less than a pixel.
                    const auto [next_x, next_y] = points[(k + 1) % PointsEach];
                    const float way = std::hypot(next_x - x, next_y - y) * PointUnit;
                    need(way * way / (8.0f * half) < 1.0f, who + "and a round one");
                }
            }
            for (int i = 0; i < figure.count(); ++i)
                need(i == pupil || same(outline(figure, i), drawn[i]), at + "every other shape is as it was");
            // The fast turn draws the same outline by its angles.
            std::array<EyeFigure::Polar, EyeFigure::MaxPolar> polar;
            const int count = figure.polar(pupil, 1.0f, polar.data());
            Extent by_angle;
            for (int k = 0; k < count; ++k) {
                const float angle = polar[k].angle * (2.0f * std::numbers::pi_v<float> / EyeFigure::FullTurn);
                const float far   = polar[k].distance * PointUnit;
                by_angle.add(Radius + far * std::cos(angle), Radius + far * std::sin(angle));
            }
            need(std::fabs(by_angle.wide() - now.wide()) < 0.3f && std::fabs(by_angle.high() - now.high()) < 0.3f,
                 at + "a fast turn draws it as it is");
            figure.open(opens);
            need(figure.resting(), at + "what stays as it is rests");
        }
        // A finger has turned the eye by a quarter: what stood lies now, and gets narrow from above and below.
        figure.open(-0.5f);
        figure.turn(0.5f * std::numbers::pi_v<float>, 0.0f, Refresh);
        const Extent turned = extent(outline(figure, pupil));
        need(std::fabs((lies ? turned.wide() : turned.high()) - 0.5f * across(was)) < 0.1f, who + "it turns with its eye");
        figure.turn(-0.5f * std::numbers::pi_v<float>, 0.0f, Refresh);
        figure.open(0.0f);
        need(same(outline(figure, pupil), drawn[pupil]), who + "then it is as it was drawn, to the point");
    }
}

// The dark, or the light of a hole, that the pupil has more or less in a picture.
void the_pictures()
{
    for (const EyeDesign& eye : designs()) {
        const std::string who = std::string(eye.name) + ": ";
        const int pupil       = pupil_of(eye);
        if (pupil < 0) continue;
        PosedEye posed(eye);
        const bool hole = posed.figure.hole(pupil);
        posed.bare      = true;
        const auto drawn = [&](float opens) {
            Pose pose{.white = 1.0f};
            pose.pupil = opens;
            Picture picture;
            posed.draw(pose, picture);
            return picture;
        };
        const auto light = [](const Picture& picture) {
            double sum = 0.0;
            for (const uint16_t pixel : picture) sum += brightness(pixel);
            return sum;
        };
        const Picture rest = drawn(0.0f);
        double last        = light(rest);
        // One picture after the other: outlines that were kept from the last one would be seen here.
        for (const float opens : {0.25f, 0.5f, 0.75f, 1.0f}) {
            const double now = light(drawn(opens));
            need(hole ? now > last : now < last, who + "the wider the pupil, the more of it is seen");
            last = now;
        }
        need(drawn(0.0f) == rest, who + "then the picture is the one before");
        need(drawn(0.0f) == rest, who + "and stays so");
        last = light(rest);
        for (const float opens : {-0.25f, -0.5f, -0.75f, -1.0f}) {
            const double now = light(drawn(opens));
            need(hole ? now < last : now > last, who + "the narrower it is, the less");
            last = now;
        }
        // At the end no pixel of it is left: the middle of the eye is that of its iris, or of the shape around the hole.
        const uint16_t middle = drawn(-1.0f)[(ScreenSize / 2) * ScreenSize + ScreenSize / 2];
        need(hole ? brightness(middle) == 0 : brightness(middle) > 20, who + "and nothing of it is left at the end");
        need(drawn(0.0f) == rest, who + "and it is all back");
    }
}

// One use of the power, in the life and on the screen, to its end, or until a finger or a key cuts it short.
enum class End { Itself, Finger, Key };
void in_the_life()
{
    const Effects effects;
    for (const char* name : {"slit", "bar", "wedge", "cap"}) {
        for (const char* power : {"narrow", "open"}) {
            for (const End end : {End::Itself, End::Finger, End::Key}) {
                const int8_t which    = effects.named(power);
                const float to        = which == effects.named("open") ? 1.0f : -0.8f;
                const std::string who = std::string(name) + ", " + power + ": ";
                EyeScreen screen(eye_named(name), 3);
                Picture picture;
                uint32_t now    = 1000;
                const auto step = [&](bool finger = false) {
                    screen.touch(finger, 100, 233, now += 17), screen.update(Refresh), screen.finish();
                    return screen.life().pose().pupil;
                };
                while (screen.life().pose().white < 1.0f) need(step() == 0.0f, who + "nothing by itself");
                for (int i = 0; i < 60; ++i) step();
                while (!screen.cast(which)) step();
                float now_at = 0.0f;
                for (int i = 0; i < 300 && std::fabs(now_at) < 0.97f * std::fabs(to); ++i) now_at = step();
                need(std::fabs(now_at - to) < 0.04f, who + "it goes as far as it says, and not to " + std::to_string(now_at));
                if (end == End::Key) screen.step(1);
                int pictures = 0;
                for (float before = now_at; now_at != 0.0f && pictures < 400; ++pictures, before = now_at) {
                    now_at = step(end == End::Finger);
                    need(std::fabs(now_at - before) < 0.36f, who + "the pupil goes back, and not in one picture");
                }
                need(now_at == 0.0f && (end == End::Itself || pictures < 60), who + "it is back as it was drawn");
            }
        }
    }
}

// Each outline flows into the next one, and nothing turns.
constexpr Change Flows = changes::NewPupil::How;

// A change of eye begins while the pupil is not as it was drawn. No outline jumps, whatever the next eye has for a pupil,
// and neither does one if a second key comes so many pictures later.
void a_key_in_the_middle(int pictures)
{
    const int count = int(designs().size());
    for (int from = 0; from < count; ++from)
        for (int to = 0; to < count; ++to)
            for (const float opens : {-0.8f, 0.6f}) {
                if (from == to || pupil_of(designs()[from]) < 0) continue;
                const std::string who = std::string(designs()[from].name) + " to " + designs()[to].name + ": ";
                PosedEye posed(designs()[from]);
                EyeFigure& figure = posed.figure;
                figure.open(opens);
                const int pupil     = pupil_of(designs()[from]);
                const Extent before = extent(outline(figure, pupil));
                figure.show(designs()[to], 1, Flows);
                const Extent after = extent(outline(figure, pupil));
                need(std::fabs(after.wide() - before.wide()) < 0.3f && std::fabs(after.high() - before.high()) < 0.3f,
                     who + "the key alone moves nothing");
                // A second key in the middle of the way moves nothing either.
                for (int i = 0; i < pictures; ++i) figure.update(Refresh), figure.open(opens);
                std::vector<Extent> way;
                for (int i = 0; i < figure.count(); ++i) way.push_back(extent(outline(figure, i)));
                figure.show(designs()[to], 1, Flows);
                // What had shrunk to nothing is no shape any more, and its place is that of another one.
                for (const Extent& old : way) {
                    bool found = old.wide() < 0.1f && old.high() < 0.1f;
                    for (int i = 0; i < figure.count() && !found; ++i) found = alike(old, extent(outline(figure, i)), 0.5f);
                    need(found, who + "nor does a second key, which comes in the middle of the way");
                }
                // The next pupil is held as open as the last one: at the end it is as an eye of its own would be.
                for (int i = 0; i < 400; ++i) figure.open(opens), figure.update(Refresh);
                need(!figure.changing(), who + "the change ends");
                PosedEye alone(designs()[to]);
                alone.figure.open(opens);
                need(figure.count() == alone.figure.count(), who + "with the shapes of the next eye");
                for (int i = 0; i < figure.count(); ++i) {
                    bool found = false;
                    for (int k = 0; k < figure.count() && !found; ++k)
                        found = alike(extent(outline(figure, i)), extent(outline(alone.figure, k)), 0.3f);
                    need(found, who + "each shape of the next eye is as open as that eye by itself has it");
                }
            }
}

// A slit turns into another slit, and the outline of the first lies in a turned frame: on the whole way it is as narrow
// as the number says, and gets narrow from left to right.
void two_slits_that_stand()
{
    PosedEye posed(eye_named("wedge"));
    EyeFigure& figure = posed.figure;
    figure.open(-0.8f);
    figure.show(designs()[eye_named("slit")], 1, Flows);
    for (int i = 0; i < 200; ++i) {
        figure.open(0.0f);
        const Extent plain = extent(outline(figure, 0));
        figure.open(-0.8f);
        const Extent now = extent(outline(figure, 0));
        need(std::fabs(now.wide() - 0.2f * plain.wide()) < 1.5f && std::fabs(now.high() - plain.high()) < 1.5f,
             "a slit gets narrow in the right direction on its way to another one, and is not " + std::to_string(now.wide()) +
                 " wide and " + std::to_string(now.high()) + " high where it is " + std::to_string(plain.wide()) + " and " +
                 std::to_string(plain.high()));
        figure.update(Refresh);
    }
}

}  // namespace

int main()
{
    the_pose_holds_it();
    which_eyes_show_it();
    the_outline();
    the_pictures();
    in_the_life();
    for (const int pictures : {12, 24, 36}) a_key_in_the_middle(pictures);
    two_slits_that_stand();
    std::puts("ok");
}
