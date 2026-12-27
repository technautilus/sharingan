/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/blood.h"
#include "../eye_watch.h"
#include "effect_check.h"
#include <map>
#include <set>
#include <utility>

using namespace eyes;

namespace {

constexpr float Middle = ScreenSize / 2.0f;
constexpr float U = feel::UpperRest, L = feel::LowerRest;

// The numbers of its description.
constexpr const play::Moves& Moves = effects::blood.moves;

// The three colours of a pixel, as the panel gets them: 0..31, 0..63 and 0..31.
struct Colour {
    int r, g, b;
};
Colour colour(uint16_t swapped)
{
    const int c = __builtin_bswap16(swapped);
    return {c >> 11, c >> 5 & 63, c & 31};
}

// The poses in which the eye is looked at here: its lids at rest, wide open, as its power strains them, with the look
// up and down, narrowed, and half shut in a blink.
const Pose Poses[] = {
    {.upper = U, .lower = L, .white = 1.0f},
    {.upper = feel::UpperWide, .lower = feel::LowerWide, .white = 1.0f},
    {.upper = 0.125f, .lower = 0.264f, .white = 1.0f},
    {.look = {0.0f, 0.30f}, .upper = U, .lower = L, .follow = 0.30f, .white = 1.0f},
    {.look = {0.0f, -0.24f}, .upper = U, .lower = L, .follow = -0.24f, .white = 1.0f},
    {.upper = U, .lower = L, .glare = 0.5f, .white = 1.0f},
    {.upper = 0.6f, .lower = L, .white = 1.0f},
};

// The eyes of the watch that have Amaterasu, the black flames that burn what the eye looks at, by the files of their
// drawings: Itachi's, and the two of Sasuke. Only they bleed.
constexpr std::array<std::string_view, 3> Bleeding = {"itachi", "sasuke", "sasuke_eternal"};
void eyes_that_bleed()
{
    Blood blood;
    assert(blood.closes() == effects::blood.closes_of);
    std::set<int> bleeding;
    for (const std::string_view name : Bleeding) bleeding.insert(eye_named(name));
    assert(bleeding.size() == Bleeding.size());
    for (int i = 0; i < int(designs().size()); ++i) assert(blood.fits(designs()[i]) == (bleeding.count(i) != 0));
    for (const int eye : bleeding) check(blood, designs()[eye]);
}

// The blood, picture by picture: it runs down to the rim, hangs, and runs off. Nothing of it ever goes back, and it
// says truly how long it will take.
void way()
{
    Blood blood;
    const EyeDesign& eye = designs()[eye_named("宇智波鼬")];
    float longest = 0.0f, shortest = 100.0f;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(blood, eye, seed, 4.0f);
        Flow last{0.0f, 0.0f};
        int hung = 0;
        for (const Pose& pose : shown.poses) {
            const Flow flow = pose.blood;
            assert(flow.from >= last.from && flow.to >= last.to && flow.from < flow.to && flow.to <= 1.0f);
            // It does not run off before all of it is there, and it goes evenly: no picture jumps.
            assert(flow.from == 0.0f || flow.to == 1.0f);
            assert(flow.to - last.to < 1.1f * Refresh / Moves.out &&
                   flow.from - last.from < 1.1f * Refresh / Moves.back);
            hung += flow.from == 0.0f && flow.to == 1.0f;
            last       = flow;
            Pose rest  = pose;
            rest.blood = {};
            assert(rest == Pose{});  // It changes nothing else.
        }
        assert(hung * Refresh > Moves.held.from - 2.0f * Refresh && hung * Refresh < Moves.held.to + 2.0f * Refresh);
        assert(std::fabs(shown.took() - shown.times.over) < 2.5f * Refresh);
        assert(std::fabs(shown.times.held - (shown.times.over - Moves.back)) < 1e-4f);
        longest = std::max(longest, shown.took()), shortest = std::min(shortest, shown.took());
    }
    std::printf("the blood takes %.2f to %.2f s\n", shortest, longest);
    assert(shortest > 3.5f && longest < 5.0f && longest > shortest + 0.8f);
    // Cut short at any moment, it runs off: what is under way runs on, and its end comes after it. And it knows how
    // long that will take.
    for (const float after : {-1.0f, 0.0f, 0.1f, 0.4f, 1.0f, 1.7f, 2.5f}) {
        Dice dice(11);
        blood.plan({eye, 4.0f}, dice);
        blood.begin();
        std::vector<float> left;
        std::vector<Flow> flows;
        bool stopped = false;
        for (int i = 0; i < 900; ++i) {
            if (after >= 0.0f && !stopped && i * Refresh >= after) blood.stop(), stopped = true;
            blood.update(Refresh);
            if (blood.over()) break;
            Pose pose;
            blood.show(pose);
            left.push_back(blood.left()), flows.push_back(pose.blood);
        }
        assert(blood.over() && (after == 0.0f) == flows.empty());  // Stopped as it begins, nothing of it is seen.
        for (size_t i = 0; i < left.size(); ++i) {
            // Before it is cut short it cannot know that.
            if (after < 0.0f || i * Refresh >= after)
                assert(std::fabs(left[i] - (left.size() - i) * Refresh) < 2.5f * Refresh);
            if (i > 0) assert(flows[i].from >= flows[i - 1].from && flows[i].to >= flows[i - 1].to);
        }
        if (after >= 0.0f) assert(left.size() * Refresh <= after + Moves.back + 2.0f * Refresh);
    }
}

// In the picture. The blood lies in the night below the lower lid and nowhere else: it covers nothing of the eye, and
// a line of the night stays between the lid and the blood. It is one flat dark red, at most half as red as the iris,
// with a pixel of less at an edge. Nothing of it is beyond the round screen.
void picture()
{
    Picture plain, bled, moved;
    long most = 0;
    for (const std::string_view name : Bleeding) {
        PosedEye eye(eye_named(name));
        // This one bleeds in every picture, with all of its blood, while its lids go from pose to pose.
        PosedEye bleeding(eye_named(name));
        for (const Pose& pose : Poses) {
            eye.draw(pose, plain);
            for (const Flow flow :
                 {Flow{0.0f, 1.0f}, Flow{0.0f, 0.08f}, Flow{0.0f, 0.3f}, Flow{0.0f, 0.6f}, Flow{0.05f, 1.0f},
                  Flow{0.3f, 1.0f}, Flow{0.7f, 1.0f}, Flow{0.2f, 0.5f}, Flow{0.4f, 0.4f}, Flow{0.0f, 0.0f}}) {
                Pose with  = pose;
                with.blood = flow;
                eye.draw(with, bled);
                long pixels = 0, whole = 0;
                for (int x = 0; x < ScreenSize; ++x) {
                    const Lids::Edges edges = eye.lids->at(x);
                    for (int y = 0; y < ScreenSize; ++y) {
                        const uint16_t was = plain[y * ScreenSize + x], is = bled[y * ScreenSize + x];
                        if (is == was) continue;
                        assert(was == 0 && y * Lids::Sub >= edges.lower + Lids::Sub);
                        assert(std::hypot(x + 0.5f - Middle, y + 0.5f - Middle) < Middle + 0.5f);
                        const Colour red = colour(is);
                        assert(red.r > 0 && red.r <= 15 && red.g <= 2 && red.b <= 1);
                        ++pixels, whole += red.r == 15;
                    }
                }
                // Most of its pixels have all of the colour: it is flat. Those at an edge have less.
                if (flow.to > flow.from)
                    assert(pixels > 1000 && whole > 0.6 * pixels && pixels - whole > pixels / 60);
                else
                    assert(pixels == 0);
                most = std::max(most, pixels);
                // The blood that hangs goes with the lids: it is where it would be if it had run down under them.
                if (flow == Flow{0.0f, 1.0f}) {
                    bleeding.draw(with, moved);
                    assert(moved == bled);
                }
            }
        }
        // An eye that is only its round pattern does not bleed, nor one that is not lit to its corners yet: nothing
        // gives it away before its first blink.
        eye.draw({}, plain, false);
        eye.draw({.blood = {0.0f, 1.0f}}, bled, false);
        assert(bled == plain);
        eye.draw({.upper = U, .lower = L}, plain);
        eye.draw({.upper = U, .lower = L, .blood = {0.0f, 1.0f}}, bled);
        assert(bled == plain);
    }
    std::printf("the blood is %ld pixels at most\n", most);
    assert(most > 8000 && most < 20000);

    // All of it: two streaks from the lid to the rim of the screen, the one nearer to the inner corner thinner than
    // the other, and blood along the lid between them.
    PosedEye eye(eye_named("佐助 · 永恒"));
    eye.draw({.upper = U, .lower = L, .white = 1.0f, .blood = {0.0f, 1.0f}}, bled);
    const auto runs = [&](int y) {
        std::vector<std::pair<int, int>> found;  // Each from a column and before another.
        for (int x = 0; x < ScreenSize; ++x) {
            if (bled[y * ScreenSize + x] == 0) continue;
            if (!found.empty() && found.back().second == x)
                ++found.back().second;
            else
                found.push_back({x, x + 1});
        }
        return found;
    };
    int lowest = 0;
    for (int x = 0; x < ScreenSize; ++x) lowest = std::max(lowest, eye.lids->at(x).lower / Lids::Sub);
    std::array<int, 2> ends{};
    for (int y = lowest + 50; y < ScreenSize; ++y) {
        const auto found = runs(y);
        // Below the eye there is nothing but the streaks, and each stays in its columns until the rim cuts it.
        assert(found.size() <= 2);
        for (const auto& [from, to] : found) {
            const int streak = from > ScreenSize / 2;
            assert(to - from <= 40 && (streak == 1 || to <= ScreenSize / 2));
            ends[streak] = y;
        }
    }
    const auto below = runs(lowest + 50);
    assert(below.size() == 2 && below[0].second - below[0].first < below[1].second - below[1].first);
    std::printf("the streaks are %d and %d pixels wide, and end %d and %d rows above the bottom\n",
                below[0].second - below[0].first, below[1].second - below[1].first, ScreenSize - 1 - ends[0],
                ScreenSize - 1 - ends[1]);
    for (int streak = 0; streak < 2; ++streak) {
        const float aside = (below[streak].first + below[streak].second) * 0.5f - Middle;
        // Its last row is at the rim, in the column where the rim is furthest down.
        const float inner =
            std::min(std::fabs(below[streak].first + 0.5f - Middle), std::fabs(below[streak].second - 0.5f - Middle));
        assert(std::fabs(ends[streak] + 0.5f - (Middle + std::sqrt(Middle * Middle - inner * inner))) < 2.0f &&
               std::fabs(aside) > 50.0f);
    }
    // Between them every column has some blood right below the lid, and nothing further down.
    for (int x = below[0].second; x < below[1].first; ++x) {
        const int lid = eye.lids->at(x).lower / Lids::Sub;
        int near = 0, far = 0;
        for (int y = lid; y < ScreenSize; ++y) (y < lid + 12 ? near : far) += bled[y * ScreenSize + x] != 0;
        assert(near >= 4 && (far == 0 || x < below[0].second + 40 || x >= below[1].first - 40));
    }
}

// As it runs down and runs off, no picture differs much from the one before it: nothing of the blood is there at
// once, or gone at once. And it does not stand on its way; only its last steps are beyond the rim, and not to be
// seen. The lids stand, as they do while the eye bleeds.
void smooth()
{
    Blood blood;
    const int which = eye_named("佐助 · 永恒");
    PosedEye eye(which);
    const Shown shown = show(blood, designs()[which], 5, 4.0f);
    Picture last, now;
    long most = 0, all = 0;
    int still = 0, stillest = 0;
    Flow before;
    for (const Pose& pose : shown.poses) {
        Pose with  = Poses[2];
        with.blood = pose.blood;
        eye.draw(with, now);
        if (!last.empty()) {
            long changed = 0;
            for (int i = 0; i < ScreenSize * ScreenSize; ++i) changed += now[i] != last[i];
            most             = std::max(most, changed), all += changed;
            const bool moved = pose.blood.from != before.from || pose.blood.to != before.to;
            still            = moved && changed == 0 ? still + 1 : 0;
            stillest         = std::max(stillest, still);
        }
        last   = now;
        before = pose.blood;
    }
    std::printf("from one picture of the blood to the next %ld pixels change at most, %.0f on the average\n", most,
                double(all) / (shown.poses.size() - 1));
    assert(most < 450 && all > 20000 && stillest <= 2);
}

// The strips. What a strip says of itself is true: one that says the night is black, and two strips that say the same
// of their blood are the same, pixel for pixel, whatever the lids do and however far the rest of the blood has run.
// So the night keeps them on the panel. When all of the blood hangs, only the strips at the lid are work.
void strips()
{
    PosedEye eye(eye_named("佐助 · 永恒"));
    Picture picture;
    std::map<std::pair<int, Ground>, std::vector<uint16_t>> seen;
    std::set<Ground> kinds;
    const auto look = [&](const Pose& pose) {
        eye.draw(pose, picture);
        int work = 0;
        for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
            const Ground ground = eye.ground(strip);
            std::vector<uint16_t> pixels;
            Panel::each_row(strip, [&](int y, int left, int width, int) {
                pixels.insert(pixels.end(), &picture[y * ScreenSize + left], &picture[y * ScreenSize + left] + width);
            });
            const bool black = std::all_of(pixels.begin(), pixels.end(), [](uint16_t pixel) { return pixel == 0; });
            if (ground == Ground::None) {
                ++work;
                continue;
            }
            assert((ground == Ground::Night) == black);
            kinds.insert(ground);
            const auto [found, fresh] = seen.try_emplace({strip, ground}, pixels);
            assert(fresh || found->second == pixels);
        }
        return work;
    };
    for (const Pose& pose : Poses) {
        const int alone = look(pose);
        for (int step = 0; step <= 60; ++step) {
            Pose with  = pose;
            with.blood = {0.0f, step / 60.0f};
            look(with);
            with.blood = {step / 60.0f, 1.0f};
            look(with);
            with.blood = {0.5f * step / 60.0f, 0.5f + 0.5f * step / 60.0f};
            look(with);
        }
        Pose all       = pose;
        all.blood      = {0.0f, 1.0f};
        const int hung = look(all);
        assert(hung >= alone && hung <= alone + 3);
        // Under a negative a strip of the blood is none of these, and what the other strips say is still true.
        for (const Zone zone : {Zone{0.0f, 0.4f}, Zone{0.0f, 2.0f}, Zone{0.5f, 2.0f}}) {
            all.negative = zone;
            look(all);
        }
    }
    // One streak alone, the other alone, and both.
    assert(kinds.count(bled(1)) && kinds.count(bled(2)) && kinds.count(bled(3)) && kinds.count(Ground::Night));
    const auto standing =
        std::count_if(seen.begin(), seen.end(), [](const auto& strip) { return strip.first.second >= Ground::Bled; });
    std::printf("%td strips of the night with blood that stands in them\n", standing);
}

// On the screen, with a panel that keeps what it was sent and gets only the strips that the night asks for: it
// shows every picture of the blood, and a black night afterwards. A finger ends it in a moment.
// On the watch every strip that is sent costs the bus a third of a millisecond. So it counts how few they are: a
// picture of the blood sends the eye, the strips below it in which the blood hangs from the lid, and those in which a
// streak ends. By the model of the panel no picture of it is late, with an eye that is heavy to draw.
void screen()
{
    const auto screen  = std::make_unique<EyeScreen>(eye_named("佐助 · 永恒"));
    const int8_t blood = screen->life().effects().named("blood");
    Picture picture;
    Panel panel;
    uint32_t now     = 0;
    const auto shown = [&](bool finger, int x) {
        screen->touch(finger, x, 60, now += 17);
        panel.show(*screen, picture);
        assert(panel.wrong(picture).empty());
        return panel.sent;
    };
    for (int i = 0; i < 600 && screen->life().pose().white < 1.0f; ++i) shown(false, 233);
    int rest = 0;
    for (int i = 0; i < 20; ++i) rest = std::max(rest, shown(false, 233));
    const int night = (ScreenSize - 40) * ScreenSize + ScreenSize / 2;  // A place below the eye, between the streaks.
    assert(screen->cast(blood));
    struct Sent {
        int pictures = 0, most = 0;
        long strips = 0;
        std::vector<uint32_t> which;  // The strips of each picture, each a bit.
    };
    Sent bleeding;
    int eye  = 0;  // The strips that the eye fills while it bleeds, at most.
    long red = 0;
    for (int i = 0; i < 900 && (i < 8 || screen->life().casting()); ++i) {
        const int sent  = shown(false, 233);
        const Pose pose = screen->life().pose();
        if (pose.blood.to <= pose.blood.from) continue;
        ++bleeding.pictures, bleeding.strips += sent, bleeding.most = std::max(bleeding.most, sent);
        int lit        = 0;
        uint32_t which = 0;
        for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
            const Ground ground = screen->ground(strip);
            lit += ground == Ground::None;
            which |= uint32_t(ground == Ground::None) << strip;
        }
        // All that is no night and no blood that stands was sent, and one strip more now and then, in its turn.
        assert(sent >= lit);
        bleeding.which.push_back(which);
        eye = std::max(eye, lit);
        if (pose.blood == Flow{0.0f, 1.0f}) red += picture[night] != 0;
        assert(picture[night] == 0);
    }
    std::printf(
        "the blood on the screen: %d pictures; the eye at rest sends %d strips at most, a picture of the blood %.1f "
        "on the average and %d at most\n",
        bleeding.pictures, rest, double(bleeding.strips) / bleeding.pictures, bleeding.most);
    assert(bleeding.pictures > 200 && red == 0 && !screen->life().casting() && panel.seams == 0);
    // Not the whole of the screen below the eye in any picture, and on the average three strips more than the eye.
    assert(bleeding.most <= rest + 8 && bleeding.strips < long(bleeding.pictures) * (rest + 4));
    for (int i = 0; i < int(feel::CastAgain / Refresh) + 8; ++i) shown(false, 233);

    // By the model of the watch: these strips, with an eye that takes so much work for a picture.
    const auto late = [&](int work) {
        constexpr int Before = 5500;
        Watch watch(5e6 + 677.0);
        int filled = 0;
        for (const uint32_t which : bleeding.which) filled = std::max(filled, std::popcount(which));
        for (int round = 0; round < 3; ++round) {
            for (size_t i = 0; i < bleeding.which.size(); ++i) {
                // The strips of the eye lie together: they take the work. The others are the night with a little blood.
                int from = 0, to = 0, run = 0, best = 0;
                for (int strip = 0; strip <= EyeRaster::Strips; ++strip) {
                    if (strip < EyeRaster::Strips && (bleeding.which[i] >> strip & 1)) {
                        if (++run > best) best = run, to = strip + 1, from = to - run;
                    } else {
                        run = 0;
                    }
                }
                watch.picture({.before   = Before,
                               .strip    = (work - Before) / std::max(to - from, 1),
                               .only     = bleeding.which[i],
                               .again    = int(i % (2 * EyeRaster::Strips)) / 2,
                               .eye_from = from,
                               .eye_to   = to,
                               .plain    = 90});
                if (round == 0 && i == 0) watch.reset();
            }
        }
        return watch.late + watch.torn;
    };
    int most = 9000;
    while (most < 20000 && late(most + 250) == 0) most += 250;
    std::printf("by the model no picture of the blood is late while a picture of the eye takes up to %.2f ms of work\n",
                most / 1000.0);
    // The heaviest pictures of the power that the watch has measured without a glow take 12.5 ms.
    assert(late(9000) == 0 && most >= 13500);

    // A finger slides while all of the blood hangs: it is gone within the pictures of the quick end, the panel shows
    // each of them, and then only the pattern is there, in a black night.
    constexpr int Quick = int(feel::QuickEnd / Refresh) + 1;
    assert(screen->cast(blood));
    for (int i = 0; i < 400 && screen->life().pose().blood != Flow{0.0f, 1.0f}; ++i) shown(false, 233);
    for (int i = 0; i < 10; ++i) shown(false, 233);
    assert((screen->life().pose().blood == Flow{0.0f, 1.0f}));
    const auto bloody = [&] {
        long pixels = 0;
        for (int y = ScreenSize * 3 / 4; y < ScreenSize; ++y)
            for (int x = 0; x < ScreenSize; ++x) pixels += picture[y * ScreenSize + x] != 0;
        return pixels;
    };
    assert(bloody() > 1000);
    int left = 0;
    for (int i = 0; i < Quick + 4; ++i) {
        shown(true, 233 + 8 * i);
        left += bloody() != 0;
    }
    std::printf("a finger on the blood: it is there for %d pictures more\n", left);
    assert(left <= 2 + Quick && screen->life().quiet() && !screen->life().casting() && bloody() == 0);
    for (int i = 0; i < 200; ++i) shown(false, 233), assert(bloody() == 0);
    assert(screen->idle() && panel.seams == 0);
}

}  // namespace

int main()
{
    eyes_that_bleed();
    way();
    picture();
    smooth();
    strips();
    screen();
    std::puts("ok");
}
