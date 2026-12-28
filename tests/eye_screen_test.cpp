/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The whole screen, as the app uses it: presses, the finger, the bounce, the way back and leaving.
//
//   cmake -S tools/eyes_preview -B build/eyes_preview && cmake --build build/eyes_preview && build/eyes_preview/eye_screen_test
#undef NDEBUG
#include "eye_pictures.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <memory>
#include <numbers>

using namespace eyes;

namespace {

constexpr float Pi = std::numbers::pi_v<float>;
const int Eyes = int(designs().size());  // All that the table holds: a new eye is tested by being there.

// The first eye of a kind. The order inside a kind can be any.
int first_of(uint8_t kind)
{
    const auto all = designs();
    return int(std::find_if(all.begin(), all.end(), [&](const EyeDesign& eye) { return eye.kind == kind; }) - all.begin());
}

// The person's own eye before an Eternal Mangekyo: the one whose shapes it begins with. -1 for any other eye.
int own_eye(int eye)
{
    const auto contours = designs()[eye].contours;
    for (int other = 0; other < Eyes && designs()[eye].kind == kinds::Eternal; ++other) {
        const auto theirs = designs()[other].contours;
        if (!theirs.empty() && theirs.size() < contours.size() &&
            std::equal(theirs.begin(), theirs.end(), contours.begin(),
                       [](auto& a, auto& b) { return a.points == b.points; }))
            return other;
    }
    return -1;
}

struct Hand {
    EyeScreen& screen;
    uint32_t now = 1000;

    void up(int ms)
    {
        for (int t = 0; t < ms; t += 17, now += 17) screen.touch(false, 0, 0, now);
    }
    void at(float radius, float angle)
    {
        screen.touch(true, 233 + int(std::lround(radius * std::cos(angle))),
                     233 + int(std::lround(radius * std::sin(angle))), now);
        now += 17;
    }
};

void rest(EyeScreen& screen)
{
    // As in the app: without this the raster would keep outlines that it never made.
    for (int i = 0; i < 120; ++i) {
        screen.update(Refresh);
        for (int half = 0; half < EyeScreen::Halves; ++half) screen.prepare(half);
        screen.finish();
    }
    assert(screen.speed() == 0.0f);
}

// Pixels that differ clearly.
int differ(const Picture& a, const Picture& b)
{
    int count = 0;
    for (std::size_t i = 0; i < a.size(); ++i) count += std::abs(brightness(a[i]) - brightness(b[i])) > 40;
    return count;
}

// ---------------------------------------------------------------------------------------------------------------------

struct Press {
    int eye, direction;
    int frame;    // After the first press, or after a flick of the finger.
    float flick;  // 0, or the speed of the finger.
    int pixels = 0;
    float speed = 0.0f;  // How much of it is lost or won.
    float next  = 0.0f;  // And one picture later, against the spring of the change.
};

// The speed that the spring of a change makes after some time, in very small steps.
float spring(const EyeScreen& screen, float seconds)
{
    const Change& change = screen.figure().change();
    const float swing    = std::log(change.bounce);
    const float damping  = -swing / std::sqrt(Pi * Pi + swing * swing);
    double angle = screen.figure().turned(), speed = screen.speed();
    const double most = std::max(30.0, std::fabs(speed));
    constexpr int Steps = 1000;
    for (int i = 0; i < Steps; ++i) {
        speed += (-change.pace * change.pace * angle - 2.0 * change.pace * damping * speed) * seconds / Steps;
        speed = std::clamp(speed, -most, most);
        angle += speed * seconds / Steps;
    }
    return float(speed);
}

// A press at any time takes over what is on the screen: with no time in between, the picture before it and the one
// after it are the same, and so is the speed.
void press(Press& test)
{
    const auto before = std::make_unique<EyeScreen>(test.eye), after = std::make_unique<EyeScreen>(test.eye);
    Picture a, b;
    for (auto [screen, picture] : {std::pair{before.get(), &a}, {after.get(), &b}}) {
        rest(*screen);
        Hand hand{*screen};
        hand.up(17);
        if (test.flick == 0.0f) {
            screen->step(test.direction);
        } else {
            for (int i = 0; i < 8; ++i) {
                hand.at(180, test.flick * i * Refresh);
                screen->update(Refresh);
            }
        }
        hand.up(17);
        for (int i = 0; i < test.frame; ++i) draw(*screen, *picture);
        const float speed = screen->speed();
        if (screen == after.get()) {
            screen->step(test.direction);
            test.speed = std::fabs(screen->speed() - speed);
        }
        // Three times: in a hurry the iris makes only a half of its tables new.
        for (int i = 0; i < 3; ++i) draw(*screen, *picture, 0.0f);
    }
    test.pixels          = differ(a, b);
    const float expected = spring(*after, Refresh);
    after->update(Refresh);
    test.next = std::fabs(after->speed() - expected);
}

void presses()
{
    std::vector<Press> cases;
    for (int eye = 0; eye < Eyes; ++eye) {
        for (const int direction : {1, -1}) {
            for (const int frame : {2, 4, 7, 10, 14, 19, 26}) cases.push_back({eye, direction, frame, 0.0f});
            for (const float flick : {4.0f, -12.0f, 26.0f, -60.0f}) cases.push_back({eye, direction, 5, flick});
        }
    }
    each_case(cases, press);
    int pixels = 0;
    float speed = 0.0f, next = 0.0f;
    for (const Press& c : cases) {
        if (c.pixels > 400 || c.speed > 0.01f || c.next > 1.0f) {
            std::printf("%s by %d, picture %d, flick %.0f: a press changes %d pixels, the speed by %.2f and %.2f\n",
                        design_file(c.eye), c.direction, c.frame, c.flick, c.pixels, c.speed, c.next);
        }
        pixels = std::max(pixels, c.pixels);
        speed  = std::max(speed, c.speed);
        next   = std::max(next, c.next);
    }
    std::printf("%zu presses change at most %d pixels, the speed by %.4f, and one picture later by %.2f\n", cases.size(),
                pixels, speed, next);
    assert(pixels <= 400 && speed <= 0.01f && next <= 1.0f);
}

// A key takes over the speed of the hand, again and again while the finger turns on. What the figure has of its own
// adds up to feel::TopSpeed and no further. The hand that still turns has the same limit in the wheel, so the two
// together stay below twice that: the limit that the long test on the watch has for every picture (soak.h).
void fastest()
{
    float figure = 0.0f, both = 0.0f;
    for (int eye = 0; eye < Eyes; ++eye) {
        for (const float flick : {70.0f, -70.0f}) {
            EyeScreen screen(eye);
            rest(screen);
            Hand hand{screen};
            hand.up(17);
            for (int i = 0; i < 48; ++i) {
                hand.at(180, flick * i * Refresh);
                screen.update(Refresh);
                if (i % 8 == 7) {
                    screen.step(flick > 0.0f ? 1 : -1);
                    figure = std::max(figure, std::fabs(screen.figure().changeSpeed()));
                }
                both = std::max(both, std::fabs(screen.speed()));
            }
        }
    }
    std::printf("keys under a hand that turns on: the figure comes to %.1f of %.0f, with the hand to %.1f\n", figure,
                feel::TopSpeed, both);
    // The first one says that the keys did add up to the limit, and the last one that the hand came on top of it.
    assert(figure > 0.99f * feel::TopSpeed && figure <= feel::TopSpeed);
    assert(both > feel::TopSpeed && both <= 2.0f * feel::TopSpeed);
}

// ---------------------------------------------------------------------------------------------------------------------

// Between three tomoe and the first Mangekyo the pupil covers the gaps that the shapes leave beside it for a moment.
void pupil()
{
    int most = 0, pictures = 0;
    const int mangekyo = first_of(kinds::Mangekyo);
    for (const int eye : {mangekyo - 1, mangekyo}) {
        for (int offset = 0; offset < 8; ++offset) {
            EyeScreen screen(eye);
            Picture picture;
            rest(screen);
            screen.step(eye < mangekyo ? 1 : -1);
            screen.update(Refresh * offset / 8);
            for (int i = 0; i < 25; ++i) {
                draw(screen, picture);
                const float way = eye < mangekyo ? screen.figure().way() : 1.0f - screen.figure().way();
                if (std::fabs(way - 0.6f) > 0.035f) continue;
                ++pictures;
                for (int y = 180; y < 286; ++y) {
                    for (int x = 180; x < 286; ++x)
                        if (std::hypot(x - 232.5f, y - 232.5f) < 47.0f * feel::Size)
                            most = std::max(most, brightness(picture[y * ScreenSize + x]));
                }
            }
        }
    }
    std::printf("beside the pupil: at most %d of 190 in %d pictures\n", most, pictures);
    assert(pictures >= 8 && most <= 6);
}

struct Stop {
    int eye;
    float flick;
    int pixels = 0;
};

// A finger stops a fast eye: the picture at rest is the same as from a raster that has drawn nothing before.
void stop(Stop& test)
{
    const auto iris = std::make_unique<Iris>();
    plain(*iris);
    const auto used = std::make_unique<EyeRaster>(), fresh = std::make_unique<EyeRaster>();
    EyeScreen screen(test.eye);
    Picture a, b;
    const EyeFigure& figure = screen.figure();
    const auto next         = [&] {
        screen.update(Refresh);
        draw(*used, figure, *iris, 1.0f, figure.moved() * feel::Shutter, a);
    };
    rest(screen);
    next();
    Hand hand{screen};
    hand.up(17);
    for (int i = 0; i < 8; ++i) hand.at(180, test.flick * i * Refresh), next();
    for (int i = 0; i < 6; ++i) hand.up(17), next();
    assert(used->copies() == 0);
    for (int i = 0; i < 5; ++i) hand.at(180, 0.0f), next();
    assert(figure.resting());
    draw(*fresh, figure, *iris, 1.0f, 0.0f, b);
    test.pixels = differ(a, b);
}

void stops()
{
    std::vector<Stop> cases;
    for (int eye = 0; eye < Eyes; ++eye) cases.push_back({eye, 12.0f}), cases.push_back({eye, -40.0f});
    each_case(cases, stop);
    int pixels = 0;
    for (const Stop& c : cases) pixels = std::max(pixels, c.pixels);
    std::printf("a finger stops a fast eye: %d pixels are wrong\n", pixels);
    assert(pixels == 0);
}

// ---------------------------------------------------------------------------------------------------------------------

// The turn runs past its end once, by about 4.6 per cent, comes back and stops. A change that asks for another bounce
// than the one of the watch gets that.
void bounce()
{
    float least = 1.0f, most = 0.0f, back = 0.0f;
    for (int eye = 0; eye < Eyes; ++eye) {
        for (const int direction : {1, -1}) {
            EyeScreen screen(eye);
            rest(screen);
            screen.step(direction);
            const float turn = -screen.figure().turned() * direction;
            const float asked = screen.figure().change().bounce;
            // A change that does not turn the eye has nothing to swing over.
            if (screen.figure().change().turn == 0.0f) {
                for (int i = 0; i < 200; ++i) {
                    screen.update(Refresh);
                    assert(screen.figure().turned() == 0.0f);
                }
                continue;
            }
            assert(turn > 0.5f);
            float over = 0.0f, under = 0.0f, last = -turn;
            for (int i = 0; i < 200; ++i) {
                screen.update(Refresh);
                const float way = screen.figure().turned() * direction;
                if (over == 0.0f) assert(way >= last);
                over = std::max(over, way);
                if (over > 0.01f * turn) under = std::min(under, way);
                last = way;
            }
            assert(screen.speed() == 0.0f && last == 0.0f);
            if (asked != feel::Bounce) {
                assert(std::fabs(over / turn - asked) < 0.17f * asked && -under / turn < asked * asked + 0.004f);
                continue;
            }
            least = std::min(least, over / turn), most = std::max(most, over / turn);
            back = std::max(back, -under / turn);
        }
    }
    std::printf("the bounce is %.1f to %.1f %% of the turn, and then %.1f %% back\n", least * 100, most * 100, back * 100);
    assert(least > 0.038f && most < 0.050f && back < 0.006f);
}

// ---------------------------------------------------------------------------------------------------------------------

constexpr int Zones = 24;
struct Moment {
    float place, smear;
    std::array<float, Zones> dark;  // How much of each ring of the eye is covered by shapes.
};

// Where a change is, from 0 at the lesser eye to 1 at the greater one: the way there and the way back go through the
// same places. What follows the way of the spin is at the same place when as much of the way is left as was done on
// the way there. The ripples are not. Their front runs evenly in time, out on the way there and in on the way back,
// while the spin is fast at first both times: so it is the front that says where they are, and all their shapes go
// with it.
float place(const EyeFigure& figure, bool backward)
{
    const Change& change = figure.change();
    if (change.colours == Colours::Ripples)
        return feel::front(change.spread.part(figure.way()), backward) / feel::Reach;
    return backward ? 1.0f - figure.way() : figure.way();
}

std::array<float, Zones> cover(const EyeFigure& figure, const Iris& iris)
{
    static thread_local Picture picture;
    static thread_local std::array<float, Zones> bare{};
    std::array<float, Zones> sum{};
    const auto rings = [&](const EyeFigure& shown) {
        const auto raster = std::make_unique<EyeRaster>();  // A used one keeps an eye at rest.
        sum.fill(0.0f);
        draw(*raster, shown, iris, 1.0f, 0.0f, picture);
        for (int y = 0; y < ScreenSize; ++y) {
            for (int x = 0; x < ScreenSize; ++x) {
                const int zone = int(std::hypot(x - 232.5f, y - 232.5f) * Zones / (228.0f * feel::Size));
                if (zone < Zones) sum[zone] += brightness(picture[y * ScreenSize + x]);
            }
        }
        return sum;
    };
    if (bare[0] == 0.0f) bare = rings(EyeFigure{});
    sum = rings(figure);
    for (int i = 0; i < Zones; ++i) sum[i] = 1.0f - sum[i] / bare[i];
    return sum;
}

std::vector<Moment> moments(int eye, int direction, const Iris& iris)
{
    std::vector<Moment> all;
    EyeScreen screen(eye);
    rest(screen);
    const bool backward = changes::Roster::pick(designs()[eye], designs()[eye + direction]).backward;
    screen.step(direction);
    while (screen.figure().way() < 1.0f) {
        const EyeFigure& figure = screen.figure();
        all.push_back({place(figure, backward), figure.smear(), cover(figure, iris)});
        screen.update(0.004f);
    }
    return all;
}

struct Pair {
    int eye;
    bool ripples = false;
    float smear = 0.0f, dark = 0.0f, place = 0.0f;
};

// Every change back is the change there, seen from its end: at the same place the shapes cover as much of every ring,
// and the blur is as long.
void mirrored(Pair& test)
{
    const auto iris = std::make_unique<Iris>();
    plain(*iris);
    const auto there = moments(test.eye, 1, *iris), back = moments(test.eye + 1, -1, *iris);
    const EyeDesign &one = designs()[test.eye], &next = designs()[test.eye + 1];
    test.ripples = changes::Roster::pick(one, next).change.colours == Colours::Ripples;
    for (const Moment& moment : back) {
        // The two pictures of the way there that it lies between, if they are near enough to each other.
        for (std::size_t i = 1; i < there.size(); ++i) {
            const Moment &a = there[i - 1], &b = there[i];
            const float step = b.place - a.place;
            const float part = step != 0.0f ? (moment.place - a.place) / step : -1.0f;
            if (part < 0.0f || part > 1.0f || std::fabs(step) > 0.05f) continue;
            test.smear = std::max(test.smear, std::fabs(a.smear + (b.smear - a.smear) * part - moment.smear));
            float sum  = 0.0f;
            for (int z = 0; z < Zones; ++z)
                sum += std::fabs(a.dark[z] + (b.dark[z] - a.dark[z]) * part - moment.dark[z]);
            if (sum / Zones > test.dark) test.dark = sum / Zones, test.place = moment.place;
            break;
        }
    }
}

void ways()
{
    std::vector<Pair> cases;
    for (int eye = 0; eye + 1 < Eyes; ++eye) cases.push_back({eye});
    each_case(cases, mirrored);
    // How far the shapes of the way back may be from those of the way there. This is for a way back that is played like
    // a way there. Where a change blurs the shapes, the blur tells that. The ripples do not blur: there the shapes tell
    // it, by 0.07 or more between the neighbours on the watch that have shapes.
    // With ripples no shape turns into another one, all go with the front: so both ways are the same pictures. Every
    // Rinnegan was tried beside each of the other eyes, and the ways differed by 0.006 at most.
    // Elsewhere the two ways are not the same to the last: between Shin and Naori they differ by 0.065, where all is
    // blurred to rings, and between the other neighbours by half of that or less.
    constexpr float WithRipples = 0.03f, Elsewhere = 0.13f;
    float smear = 0.0f, dark = 0.0f, rippled = 0.0f;
    bool right = true;
    for (const Pair& c : cases) {
        if (c.smear >= 0.3f || c.dark >= (c.ripples ? WithRipples : Elsewhere)) {
            std::printf("from %s on and back: blur differs by %.2f, shapes by %.3f at %.2f\n", design_file(c.eye),
                        c.smear, c.dark, c.place);
            right = false;
        }
        smear       = std::max(smear, c.smear);
        float& most = c.ripples ? rippled : dark;
        most        = std::max(most, c.dark);
    }
    std::printf("way back: the blur differs by %.2f, the shapes by %.3f, and with ripples by %.3f\n", smear, dark,
                rippled);
    assert(right);
}

struct Join {
    int eye, direction;  // From the own eye on, or back to it.
    float before;        // The angle by which a finger has turned the eye.
    int again;           // The picture of another press the other way, 0 without one.
    int moved = 0, pictures = 0;
    float over = 0.0f;
    bool ended = false;
};

// Between a Mangekyo and the Eternal one of the same person the own pattern only turns, whatever the angle was: each of
// its outlines is the one at rest, turned by the angle of the whole eye. A press back in the middle changes nothing there.
void join(Join& test)
{
    const int own = own_eye(test.eye);
    EyeScreen screen(test.direction > 0 ? own : test.eye), alone(own);
    rest(screen), rest(alone);
    if (test.before != 0.0f) {
        Hand hand{screen};
        hand.up(17);
        for (int i = 0; i <= 20; ++i) hand.at(180, test.before * i / 20), screen.update(Refresh);
        for (int i = 0; i < 20; ++i) hand.at(180, test.before), screen.update(Refresh);
        hand.up(100);
    }
    const auto place = [](const EyeFigure& figure, int i) {
        std::array<EyeFigure::Point, PointsEach> points;
        figure.outline(i, figure.turned(), 1.0f, points.data());
        return points;
    };
    // The own pattern as it lies in the eye that is still: it may be turned as a whole.
    const auto wrong = [&] {
        const EyeFigure &now = screen.figure(), &still = alone.figure();
        int least = 1 << 30;
        for (int k = 0; k < now.count(); ++k) {
            const auto first = place(now, k), model = place(still, 0);
            const auto angle = [](const auto& p) {
                return std::atan2(p[0].y - 232.5f * 64, p[0].x - 232.5f * 64);
            };
            const float turn = angle(first) - angle(model), c = std::cos(turn), s = std::sin(turn);
            int off = 0;
            for (int i = 0; i < still.count(); ++i) {
                const auto shape = place(still, i);
                int best = 1 << 30;
                for (int j = 0; j < now.count(); ++j) {
                    const auto other = place(now, j);
                    int most = 0;
                    for (int p = 0; p < PointsEach; ++p) {
                        const float x = shape[p].x - 233 * 64, y = shape[p].y - 233 * 64;
                        most = std::max(most, int(std::hypot(x * c - y * s + 233 * 64 - other[p].x,
                                                             x * s + y * c + 233 * 64 - other[p].y)));
                    }
                    best = std::min(best, most);
                }
                off = std::max(off, best);
            }
            least = std::min(least, off);
        }
        return least;
    };
    const float start = screen.figure().turned();
    screen.step(test.direction);
    assert(std::fabs(std::remainder(start - test.before, 2 * Pi)) < 0.01f);
    for (int i = 1; screen.figure().changing() && i < 300; ++i) {
        screen.update(Refresh);
        if (i == test.again) screen.step(-test.direction);
        test.moved = std::max(test.moved, wrong());
        assert(screen.figure().smear() == 0.0f);
        ++test.pictures;
    }
    // It ends as an eye that has always been there.
    EyeScreen fresh(screen.current());
    rest(fresh);
    Picture a, b;
    const auto iris = std::make_unique<Iris>();
    plain(*iris);
    draw(*std::make_unique<EyeRaster>(), screen.figure(), *iris, 1.0f, 0.0f, a);
    draw(*std::make_unique<EyeRaster>(), fresh.figure(), *iris, 1.0f, 0.0f, b);
    test.ended = differ(a, b) == 0 && screen.current() == ((test.direction > 0) == (test.again == 0) ? test.eye : own);
}

void joins()
{
    std::vector<Join> cases;
    for (int eye = 0; eye < Eyes; ++eye) {
        if (own_eye(eye) < 0) continue;
        assert(own_eye(eye) == eye - 1);  // The two are neighbours.
        for (const int direction : {1, -1})
            for (const float before : {0.0f, 0.4f, -1.0f, 2.6f})
                for (const int again : {0, 5, 11}) cases.push_back({eye, direction, before, again});
    }
    assert(cases.size() == 48);  // Two people have such an eye.
    each_case(cases, join);
    int moved = 0;
    for (const Join& c : cases) {
        if (c.moved > 6 || !c.ended)
            std::printf("%s by %d from %.1f, back at %d: the own pattern moves by %d of 64%s\n", design_file(c.eye),
                        c.direction, c.before, c.again, c.moved, c.ended ? "" : ", wrong at the end");
        moved = std::max(moved, c.moved);
    }
    std::printf("a brother's part joins: the own pattern moves by %d/64 of a pixel\n", moved);
    for (const Join& c : cases) assert(c.moved <= 6 && c.ended);
}

// Any other change between two people goes through the rings, with tomoe through the pattern that they make, and with a
// Rinnegan through ripples.
void changes_by_kind()
{
    for (int eye = 0; eye < Eyes; ++eye) {
        const int next = (eye + 1) % Eyes;
        EyeScreen screen(eye);
        rest(screen);
        screen.step(1);
        const Change& change = screen.figure().change();
        const uint8_t a = designs()[eye].kind, b = designs()[next].kind;
        const bool ripples = a == kinds::Rinnegan || b == kinds::Rinnegan;
        const bool tomoe   = a == kinds::Tomoe || b == kinds::Tomoe;
        assert((change.colours == Colours::Ripples) == ripples);
        assert(screen.figure().joining() == (own_eye(next) == eye));
        // Changes that are not on the watch may be in the list of a build, and are as they like.
        const Change* const kind = &changes::Roster::pick(designs()[eye], designs()[next]).change;
        if (kind != &changes::Ripples::How && kind != &changes::Tomoe::How && kind != &changes::Awakening::How &&
            kind != &changes::Eternal::How && kind != &changes::Rings::How)
            continue;
        if (!ripples && !tomoe && !screen.figure().joining()) assert(change.smear == feel::AllRings);
        if (!ripples && tomoe) assert((change.smear > 0.0f) == (a != b) && change.smear < feel::AllRings);
    }
    std::puts("every change is of the kind that the two eyes need");
}

// ---------------------------------------------------------------------------------------------------------------------

// The angle of the dark side of the picture.
float dark_side(const Picture& picture)
{
    double x = 0.0, y = 0.0;
    for (int row = 0; row < ScreenSize; ++row) {
        for (int column = 0; column < ScreenSize; ++column) {
            const float dx = column - 232.5f, dy = row - 232.5f, distance = std::hypot(dx, dy);
            if (distance < 60.0f * feel::Size || distance > 200.0f * feel::Size) continue;
            const float dark = 190 - brightness(picture[row * ScreenSize + column]);
            x += dark * dx / distance, y += dark * dy / distance;
        }
    }
    return float(std::atan2(y, x));
}

// The picture goes with the finger, as far and in the same direction.
void finger()
{
    for (const float way : {1.0f, -1.0f, 2.5f}) {
        EyeScreen screen(0);  // One tomoe: it has a dark side.
        rest(screen);
        Hand hand{screen};
        Picture picture;
        draw(screen, picture);
        const float before = dark_side(picture);
        hand.up(17);
        for (int i = 0; i <= 60; ++i) hand.at(180, way * i / 60), screen.update(Refresh);
        for (int i = 0; i < 20; ++i) hand.at(180, way), draw(screen, picture);
        const float turned = std::remainder(dark_side(picture) - before, 2 * Pi);
        assert(std::fabs(turned - way) < 0.05f);
        hand.up(100);
        for (int i = 0; i < 20; ++i) draw(screen, picture);
        assert(std::fabs(std::remainder(dark_side(picture) - before, 2 * Pi) - way) < 0.05f);
    }
    std::puts("the eye goes with the finger");
}

int brightest(const Picture& picture)
{
    int most = 0;
    for (const uint16_t pixel : picture) most = std::max(most, brightness(pixel));
    return most;
}

// The eye goes dark evenly when the app is left.
void leaving()
{
    for (const int eye : {0, 7, 26}) {
        EyeScreen screen(eye);
        Picture picture;
        rest(screen);
        draw(screen, picture);
        const int full = brightest(picture);
        screen.leave();
        float light = 1.0f;
        int last    = full;
        while (!screen.closed()) {
            draw(screen, picture);
            light          = std::max(light - Refresh / 0.16f, 0.0f);
            const int most = brightest(picture);
            assert(most <= last && std::abs(most - full * light) < 0.12f * full);
            last = most;
        }
        assert(last == 0);
    }
    std::puts("the eye goes dark when the app is left");
}

// ---------------------------------------------------------------------------------------------------------------------

struct Rows {
    int eye, direction;
    float worst = 0.0f;
};

// The two halves of the iris make the even and the odd rows: both must be equally bright, at rest and in the mean of a
// change. In a single picture of a fast spin one of them may be a picture behind.
void rows(Rows& test)
{
    EyeScreen screen(test.eye);
    Picture picture;
    rest(screen);
    constexpr int Pieces = ScreenSize / 16;
    std::array<std::array<double, 2>, Pieces> sums{};
    const auto look = [&](float allowed) {
        // Not near the top and the bottom of the iris, where one row is longer than the next.
        constexpr int First = Pieces / 2 - int((Pieces / 2 - 4) * feel::Size);
        for (int piece = First; piece < Pieces - First; ++piece) {
            const auto [a, b] = sums[piece];
            if (a + b > 60000 * feel::Size) test.worst = std::max(test.worst, float(std::fabs(a - b) / std::max(a, b)) / allowed);
        }
        sums = {};
    };
    const auto next = [&] {
        draw(screen, picture);
        for (int y = 0; y < Pieces * 16; ++y)
            for (int x = 0; x < ScreenSize; ++x) sums[y / 16][y & 1] += brightness(picture[y * ScreenSize + x]);
    };
    next();
    look(0.25f);  // An edge of a shape may lie along a row.
    screen.step(test.direction);
    // A change that is faster than those of the watch is over sooner. With pictures of the eye at rest in the mean, the
    // edges that lie along a row there would count for it.
    const bool faster = screen.figure().change().pace > feel::Pace;
    for (int i = 0; i < 45 && !(faster && screen.figure().formed()); ++i) next();
    look(0.10f);
}

void even()
{
    std::vector<Rows> cases;
    for (int eye = 0; eye < Eyes; ++eye) cases.push_back({eye, 1}), cases.push_back({eye, -1});
    each_case(cases, rows);
    float worst = 0.0f;
    for (const Rows& c : cases) worst = std::max(worst, c.worst);
    std::printf("even and odd rows differ by %.0f %% of what they may\n", worst * 100);
    assert(worst < 1.0f);
}

// ---------------------------------------------------------------------------------------------------------------------

struct Place {
    int eye;
    int inside = 0, outside = 0, wrong = 0;
};

// How often an outline goes round a place.
bool within(const EyeFigure::Point* points, float x, float y)
{
    bool in = false;
    for (int i = 0, j = PointsEach - 1; i < PointsEach; j = i++) {
        const float xi = points[i].x * PointUnit, yi = points[i].y * PointUnit;
        const float xj = points[j].x * PointUnit, yj = points[j].y * PointUnit;
        if ((yi > y) != (yj > y) && x < (xj - xi) * (y - yi) / (yj - yi) + xi) in = !in;
    }
    return in;
}

// The shapes at rest and their holes, against outlines that are looked at point by point.
void holes(Place& test)
{
    const auto iris = std::make_unique<Iris>();
    plain(*iris);
    const auto raster = std::make_unique<EyeRaster>(), empty = std::make_unique<EyeRaster>();
    EyeScreen screen(test.eye);
    rest(screen);
    Picture picture, bare;
    const EyeFigure& figure = screen.figure();
    draw(*empty, EyeFigure{}, *iris, 1.0f, 0.0f, bare);
    draw(*raster, figure, *iris, 1.0f, 0.0f, picture);
    std::vector<std::array<EyeFigure::Point, PointsEach>> shapes(figure.count());
    for (int i = 0; i < figure.count(); ++i) figure.outline(i, 0.0f, feel::Size, shapes[i].data());
    const auto covered = [&](float x, float y) {
        int sum = 0;
        for (int i = 0; i < figure.count(); ++i)
            if (within(shapes[i].data(), x, y)) sum += figure.hole(i) ? -1 : 1;
        return sum > 0;
    };
    constexpr int Step = feel::Size < 0.8f ? 2 : 3;
    for (int y = 6; y < ScreenSize - 6; y += Step) {
        for (int x = 6; x < ScreenSize - 6; x += Step) {
            if (std::hypot(x - 232.5f, y - 232.5f) > 215.0f * feel::Size) continue;
            const bool black = covered(x + 0.5f, y + 0.5f);
            // Not at an edge.
            bool sure = true;
            for (const float dx : {-0.7f, 1.7f})
                for (const float dy : {-0.7f, 1.7f}) sure = sure && covered(x + dx, y + dy) == black;
            if (!sure) continue;
            ++(black ? test.inside : test.outside);
            const int light = brightness(picture[y * ScreenSize + x]);
            test.wrong += black ? light != 0 : light != brightness(bare[y * ScreenSize + x]);
        }
    }
}

void shapes()
{
    std::vector<Place> cases;
    for (int eye = 0; eye < Eyes; ++eye) cases.push_back({eye});
    each_case(cases, holes);
    int wrong = 0, places = 0;
    for (const Place& c : cases) {
        if (c.wrong > 0) std::printf("%s: %d places are wrong\n", design_file(c.eye), c.wrong);
        assert(c.outside > 100 && (c.inside > 100 || !designs()[c.eye].white));
        wrong += c.wrong, places += c.inside + c.outside;
    }
    std::printf("%d of %d places in and around the shapes are wrong\n", wrong, places);
    assert(wrong <= places / 1000);
}

struct Room {
    int eye;
    int most = 0;
};

// The edges of one eye in the bands that they cross: at rest, alive, with taps, in a fight, with every part of its
// power, and in a change there and back.
void room(Room& test)
{
    EyeScreen screen(test.eye, 77 + test.eye);
    uint32_t now = 1000;
    constexpr int Second = 60;
    for (int i = 0; i < 40 * Second; ++i) {
        const float time  = i / float(Second);
        const bool finger = (time > 8.0f && time < 8.07f) || (time > 14.0f && time < 14.07f);
        screen.shake(time > 20.0f && time < 24.0f ? 0.8f : 0.0f);
        if (i == 30 * Second) screen.step(1);
        if (i == 34 * Second) screen.step(-1);
        screen.touch(finger, 233, 60, now += 17);
        if (i % (10 * Second) == 10 * Second - 1 && time < 30.0f) screen.cast(int8_t(i / (10 * Second) % Effects::Count));
        screen.update(1.0f / 59.4f);
        for (int half = 0; half < EyeRaster::Halves; ++half) screen.prepare(half);
        screen.finish();
        test.most = std::max(test.most, screen.links());
    }
}

// An eye with more edges than there is room for would lose its shapes: every one must leave a third free.
void rooms()
{
    std::vector<Room> cases;
    for (int eye = 0; eye < Eyes; ++eye) cases.push_back({eye});
    each_case(cases, room);
    const Room& most = *std::max_element(cases.begin(), cases.end(), [](auto& a, auto& b) { return a.most < b.most; });
    std::printf("the most edges in bands: %d, %s; room for %d\n", most.most, design_file(most.eye),
                EyeRaster::MaxLinks);
    assert(most.most > 0 && 3 * most.most <= 2 * EyeRaster::MaxLinks);
}

struct Nights {
    int eye;
    int pattern = 0;      // Strips that the round pattern alone needs, at most.
    double whole = 0.0;   // Strips of a picture of the whole eye, on the average,
    int most = 0;         // and at most.
    int shut = EyeRaster::Strips;  // The fewest of a picture: of an eye that is shut.
    int healed = 0;       // Pictures until a strip that something else drew in was right again.
};

// What the panel shows when the strips of the night are not sent again: always the same as with every strip sent.
// From the first picture of the app to its last, through the first blink, each part of the power and the halo of a
// glow, a fight with the look far away, a finger that turns the eye, a key while the eye is whole, and back.
void night(Nights& test)
{
    EyeScreen screen(test.eye, 31 + test.eye);
    Panel panel;
    Picture whole;
    uint32_t now = 1000;
    constexpr int Second = 60;
    const auto at        = [](float seconds) { return int(seconds * Second); };
    int pictures = 0, strips = 0;
    bool left = false;
    for (int i = 0; i < at(52.0f) && !screen.closed(); ++i) {
        const float time = i / float(Second);
        // The power, one part of it at a time: the glow has its halo in the night around the lids.
        for (int effect = 0; effect < Effects::Count; ++effect)
            if (i == at(8.0f + 4.0f * effect)) screen.cast(int8_t(effect));
        screen.shake(time > 24.0f && time < 28.0f ? 0.8f : 0.0f);
        const bool finger = time > 33.0f && time < 33.6f;
        const float angle = (time - 33.0f) * 6.0f;
        screen.touch(finger, 233 + int(150 * std::cos(angle)), 233 + int(150 * std::sin(angle)), now += 17);
        if (i == at(36.0f)) screen.step(1);
        if (i == at(40.0f)) screen.step(-1);
        if (i == at(50.0f)) screen.leave(), left = true;
        panel.show(screen, whole);
        if (const auto wrong = panel.wrong(whole); !wrong.empty()) {
            std::printf("%s, picture %d: strip %d of the panel is not that of the picture\n", design_file(test.eye), i,
                        wrong[0]);
            std::exit(1);
        }
        // The first picture finds a panel that may show anything.
        if (i == 0) assert(panel.sent == EyeRaster::Strips);
        // A strip that does not wait for the reading line has brought nothing new.
        assert(panel.seams == 0);
        if (i > 0 && time < 2.0f) test.pattern = std::max(test.pattern, panel.sent);
        if (!screen.life().quiet() && screen.life().pose().white >= 1.0f && !left) {
            ++pictures, strips += panel.sent;
            test.most = std::max(test.most, panel.sent);
            test.shut = std::min(test.shut, panel.sent);
        }
    }
    assert(screen.closed());
    // An eye that is not alive is never whole, and fills the screen: it has no night.
    if (feel::Alive) {
        assert(pictures > 20 * Second);
        test.whole = double(strips) / pictures;
    }

    // Something else draws on the panel, where the eye has its night: a strip is sent again in its turn, and no
    // other one is touched by it. After a pause nothing of the panel is taken for granted.
    EyeScreen again(test.eye, 31 + test.eye);
    for (int i = 0; i < 8 * Second; ++i) panel.show(again, whole);
    constexpr int Strip = 2;
    assert(panel.wrong(whole).empty() && (again.ground(Strip) == Ground::Night) == feel::Alive);
    Panel::each_row(Strip, [&](int y, int from, int width, int) { panel.shown[y * ScreenSize + from + width / 2] = 0xFFFF; });
    for (test.healed = 0; test.healed <= panel.night.Round; ++test.healed) {
        const auto wrong = panel.wrong(whole);
        if (wrong.empty()) break;
        assert(wrong.size() == 1 && wrong[0] == Strip);
        panel.show(again, whole);
    }
    assert(test.healed > 0 && test.healed <= panel.night.Round);
    // Only that strip found something else than its own picture: one of the night, if the eye has a night.
    assert(panel.seams == (feel::Alive ? 1 : 0));
    std::fill(panel.shown.begin(), panel.shown.end(), uint16_t(0x07E0));
    panel.night.forget();
    panel.show(again, whole);
    assert(panel.sent == EyeRaster::Strips && panel.wrong(whole).empty());
}

void nights()
{
    std::vector<Nights> cases;
    for (int eye = 0; eye < Eyes; ++eye) cases.push_back({eye});
    each_case(cases, night);
    int pattern = 0, most = 0, shut = EyeRaster::Strips, healed = 0;
    double whole = 0.0;
    for (const Nights& c : cases) {
        pattern = std::max(pattern, c.pattern), most = std::max(most, c.most), shut = std::min(shut, c.shut);
        whole   = std::max(whole, c.whole), healed = std::max(healed, c.healed);
    }
    std::printf("strips sent of %d: the pattern alone %d at most, a whole eye %.1f on the average and %d at most, shut %d; "
                "a strip that something else drew in is right after %d pictures at most\n",
                EyeRaster::Strips, pattern, whole, most, shut, healed);
    // The night is more than half of the screen at rest, and all of it while the eye is shut, but for the strip
    // that is sent again in its turn.
    if (feel::Alive) assert(pattern <= 14 && whole < 0.6 * EyeRaster::Strips && shut <= 1);
}

// The watch makes a picture in the pieces that its two cores share best: EyeScreen::move() and what follows it. In
// every order in which the cores may come to them, they give the picture that update() and prepare() give.
void pieces()
{
    int pictures = 0, lit = 0, fast = 0;
    for (const uint8_t kind : {kinds::Tomoe, kinds::Eternal, kinds::Rinnegan}) {
        const int eye = first_of(kind);
        assert(eye < Eyes);
        EyeScreen plain(eye), shared(eye);
        std::array<Hand, 2> hands{Hand{plain}, Hand{shared}};
        Dice dice(11 + uint32_t(eye));
        Picture one, other;
        for (int i = 0; i < 1500; ++i) {
            // A life with all that asks much of a picture: taps for the power, a watch that is shaken, a finger that
            // turns the eye fast, and keys, also in the middle of a change.
            const int time = i % 500;
            for (Hand& hand : hands) {
                if (time == 60 || time == 61) hand.at(0.0f, 0.0f);
                else if (time >= 300 && time < 330) hand.at(180.0f, 0.35f * (time - 300));
                else hand.up(17);
                hand.screen.shake(time >= 150 && time < 240 ? 0.9f : 0.0f);
                if (time == 380 || time == 392 || time == 460) hand.screen.step(time == 392 ? -1 : 1);
            }
            draw(plain, one);
            shared.move(Refresh);
            // The other core makes the tables of the colours while this one works out the pose: so many of them are
            // done by then, and any of them may be the first.
            std::array<int, EyeScreen::TintJobs> jobs{};
            for (int job = 0; job < EyeScreen::TintJobs; ++job) {
                const int at = int(dice.next() % uint32_t(job + 1));
                jobs[job]    = jobs[at], jobs[at] = job;
            }
            const int before = int(dice.next() % uint32_t(EyeScreen::TintJobs + 1));
            for (int k = 0; k < before; ++k) shared.tint(jobs[k]);
            shared.pose();
            for (int k = before; k < EyeScreen::TintJobs; ++k) shared.tint(jobs[k]);
            const int first = int(dice.next() % 2);
            for (const int half : {first, 1 - first}) shared.outline(half);
            shared.finish();
            assemble(other, [&](int strip, uint16_t* pixels) {
                for (int half = 0; half < EyeScreen::Halves; ++half) shared.draw(strip, half, pixels);
            });
            if (one != other) {
                std::printf("eye %d, picture %d: the pieces of the watch give another picture\n", eye, i);
                assert(false);
            }
            ++pictures;
            lit += shared.life().pose().glow > 0.0f || shared.life().pose().split != 0.0f;
            fast += shared.figure().changing() && shared.copies() > 1;
        }
    }
    // It must have had what it is for: the fast part of a change, and in an eye that lives pictures with its power.
    assert(fast > 5 && (lit > 30 || !feel::Alive));
    std::printf(
        "the pieces that two cores share give the same %d pictures in any order (%d with the power, %d of a fast "
        "change)\n",
        pictures, lit, fast);
}

}  // namespace

int main()
{
    pieces();
    nights();
    rooms();
    bounce();
    finger();
    leaving();
    shapes();
    even();
    presses();
    fastest();
    stops();
    pupil();
    ways();
    joins();
    changes_by_kind();
    std::puts("ok");
}
