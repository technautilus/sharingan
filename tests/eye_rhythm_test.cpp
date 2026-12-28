/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// c++ -std=c++20 -Wall -Wextra tests/eye_rhythm_test.cpp -o build/eye_rhythm_test && build/eye_rhythm_test
#undef NDEBUG
#include "eye_watch.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <utility>
#include <vector>

using namespace eyes;

namespace {

constexpr double Period = Watch::Period;
constexpr int Strips    = Watch::Strips;
constexpr int64_t Hour  = 3600ll * 1000000;  // In microseconds.

void counting()
{
    constexpr uint32_t R = Rhythm::Refresh;
    for (const uint32_t from : {0u, 1000u, UINT32_MAX - 5000u, 0x7FFFFF00u}) {
        for (int refreshes = -40; refreshes <= 40; ++refreshes) {
            for (const int off : {-int(R / 2) + 1, -300, 0, 300, int(R / 2) - 1})
                assert(Rhythm::between(from, from + refreshes * int(R) + off) == refreshes);
        }
        for (const uint32_t since : {0u, 1u, R - 1, R, 100 * R + 5, 0x80000000u, 0xC0000000u}) {
            const uint32_t begin = Rhythm::refreshAt(from + since, from);
            assert(from + since - begin < R && (begin - from) % R == 0);
        }
        assert(Rhythm::refreshAt(from - 50, from) == from);
    }
}

// One picture in every refresh, none torn, and the movement goes on as fast as the panel. Also when the clock is
// large, or passes its end, and without a signal of the panel, which only leaves the pace.
void steady()
{
    for (const double start : {5e6, 2147483648.0 - 3e6, 4294967296.0 - 3e6, 3.0 * Hour}) {
        Watch watch(start);
        watch.run(10, {});
        watch.reset();
        watch.run(900, {});
        assert(watch.torn == 0 && watch.late == 0 && watch.early == 0 && watch.steps == 900 && watch.most == 1);
    }
    for (const double start : {60e6, 0.66 * Hour, 1.1 * Hour, 1.19 * Hour}) {
        Watch watch(start);
        watch.signals = false;
        watch.run(10, {});
        const double begin = watch.now;
        watch.run(900, {});
        const double pace = (watch.now - begin) / 900;
        assert(std::fabs(pace - Rhythm::Refresh) < 40);
    }
}

// Work that is too much for a refresh: two for each picture, evenly, from there up to the end of the scene, and none is
// torn, up to nearly two refreshes of work. On the way there a sudden jump makes one picture late at most, and work
// that grows over some pictures none.
void settles()
{
    int runs = 0, late = 0;
    for (const bool grows : {false, true}) {
        for (const int start : {170, 440}) {
            for (const int before : {2000, 4000, 6000, 9000}) {
                for (int strip = 100; before + 30 * strip <= 31000; strip += 10) {
                    Watch watch;
                    const Work light{.strip = start}, heavy{.before = before, .strip = strip, .scene = true};
                    watch.run(20, light);
                    watch.reset();
                    for (int i = 0; i < 100; ++i) {
                        Work work = heavy;
                        if (grows && i < 20) {
                            work.before = light.before + (before - light.before) * i / 20;
                            work.strip  = start + (strip - start) * i / 20;
                        }
                        watch.picture(work);
                    }
                    ++runs, late += watch.late;
                    assert(watch.torn == 0 && watch.late <= !grows && watch.early == 0);
                    const int pace = watch.rhythm.refreshes();
                    // What it costs: the keys, the work, and the bus, which is slower than a quick strip.
                    const double cost = 200 + before + 30 * std::max(double(strip), Watch::SendTime);
                    if (cost < Period - 300) assert(pace == 1);
                    if (cost > Period + 300) assert(pace == 2);
                    // From here to the end of the scene the pace stays, also when a part of it is little work.
                    watch.reset();
                    for (int i = 0; i < 300; ++i) {
                        const bool little = i / 40 % 2 == 1;
                        watch.picture(little ? Work{.scene = true} : heavy);
                        assert(watch.rhythm.refreshes() == pace);
                    }
                    assert(watch.torn == 0 && watch.late == 0 && watch.early == 0);
                    assert(watch.steps == 300 * pace && watch.least == pace && watch.most == pace);
                    // Behind it the pictures come in every refresh again.
                    watch.run(1, {});
                    watch.reset();
                    watch.run(40, {});
                    assert(watch.torn == 0 && watch.late == 0 && watch.early == 0 && watch.steps == 40);
                }
            }
        }
    }
    std::printf("work that is too much for a refresh: %d scenes, %d pictures late on the way to 30, none torn\n", runs,
                late);
    assert(runs > 1000 && late > 0);
}

// What is no reason for the slower pace: one picture that is too much, however long it takes, and heavy pictures that
// light ones make good.
void stays()
{
    for (const bool scene : {false, true}) {
        const Work light{.scene = scene}, much{.before = 6000, .strip = 480, .scene = scene};
        Watch watch;
        watch.run(20, light);
        for (const int ms : {5, 20, 60, 300, 2000}) {
            watch.run(1, {.stall = ms * 1000, .scene = scene});
            assert(watch.rhythm.refreshes() == 1);
            watch.run(20, light);
            assert(watch.rhythm.refreshes() == 1);
        }
        for (int i = 0; i < 200; ++i) watch.picture(i % 2 ? much : light), assert(watch.rhythm.refreshes() == 1);
    }
}

// A calm eye that is too much work settles as well, and does not go to and fro: it has the slower pace until the next
// scene is over, and so has that scene. A dark screen begins anew.
void calm()
{
    const Work much{.before = 6000, .strip = 480}, light{};
    Watch watch;
    watch.run(20, light);
    watch.run(6, much);
    assert(watch.rhythm.refreshes() == 2);
    for (int i = 0; i < 2000; ++i) watch.picture(i / 90 % 3 == 0 ? much : light), assert(watch.rhythm.refreshes() == 2);
    for (int i = 0; i < 50; ++i) watch.picture({.scene = true}), assert(watch.rhythm.refreshes() == 2);
    watch.run(2, light);
    assert(watch.rhythm.refreshes() == 1);
    watch.run(6, much);
    assert(watch.rhythm.refreshes() == 2);
    watch.rhythm.stop();
    assert(watch.rhythm.refreshes() == 1 && !watch.rhythm.inStep());
}

// Something holds the work up once: the picture itself may be torn, and the next ones are in step again, at either
// pace.
void stalls()
{
    const Work light{}, much{.before = 6000, .strip = 480};
    int worst = 0;
    for (const auto& [work, pace] : {std::pair{light, 1}, std::pair{much, 2}})
        for (const int at : {-1, 0, 10, 29}) {
            for (const int ms : {5, 10, 20, 40, 50, 60, 80, 100, 120, 200, 300, 500, 2000}) {
                for (int phase = 0; phase < 5; ++phase) {
                    Watch watch;
                    watch.run(100 + phase, work);
                    assert(watch.rhythm.refreshes() == pace);
                    watch.reset();
                    Work stalled  = work;
                    stalled.stall = ms * 1000 + phase * 3300, stalled.at = at;
                    watch.run(1, stalled);
                    assert(watch.torn <= 1);
                    watch.run(3, work);
                    worst = std::max(worst, watch.torn);
                    assert(watch.torn <= 1 && watch.most <= Rhythm::MaxSteps);
                    watch.reset();
                    const double begin = watch.now;
                    watch.run(400, work);
                    assert(watch.torn == 0 && watch.late == 0 && watch.early == 0 && watch.steps == 400 * pace);
                    assert(std::fabs((watch.now - begin) / 400 - pace * Period) < 60);
                }
            }
        }
    std::printf("after a stall: at most %d torn\n", worst);
}

// A picture that suddenly falls a little further behind the reading line than the one before it: it is not torn,
// however late in its refresh it begins. Nor is one that falls far behind, if the one before it did so too: that one
// has told how far.
void behind()
{
    for (const auto& [last, now] : {std::pair{0, 400}, std::pair{2000, 2000}}) {
        int late = 0;
        // With all of its rows a picture that falls far behind would be too much for 59.
        const int from = last ? 8 : 0, to = last ? 22 : Strips;
        for (int before = 0; before < 40000; before += 50) {
            Watch watch;
            watch.run(20, {.behind = last, .from = from, .to = to});
            assert(watch.rhythm.refreshes() == 1);
            watch.reset();
            watch.run(1, {.stall = before, .behind = now, .from = from, .to = to});
            assert(watch.torn == 0);
            late += watch.late;
            watch.run(5, {});
            assert(watch.torn == 0 && watch.most <= Rhythm::MaxSteps);
        }
        assert(late > 0);
    }
}

// The eye as the app sends it: only the strips with the eye in them, none at all while it is shut, and with every
// second picture one strip of the night again, wherever on the screen that lies. A picture is over with its last
// strip, early or late in its refresh, and still each has its own refresh, the one after that of the picture before
// it: none comes later, and none sooner.
void night()
{
    const Work open{.before = 3700, .strip = 800, .from = 10, .to = 21};
    const Work glow{.before = 5500, .strip = 720, .from = 8, .to = 22};  // Nearly a refresh of work.
    Watch watch;
    watch.run(10, {});
    watch.reset();
    int count = 0, again = 0;
    double soonest = 1e9, latest = -1e9;  // A picture was over so long after its refresh began.
    const auto show = [&](Work work) {
        // As Night does it: with every second picture the next strip.
        work.again = count % 2 == 1 ? (again = (again + 1) % Strips) : -1;
        ++count;
        watch.picture(work);
        assert(watch.torn == 0 && watch.late == 0 && watch.early == 0);
        soonest = std::min(soonest, watch.ended), latest = std::max(latest, watch.ended);
    };
    const double begin = watch.now;
    for (int blink = 0; blink < 60; ++blink) {
        for (int i = 0; i < 31 + blink; ++i) show(blink % 3 == 2 ? glow : open);
        show({.before = 3000,
              .strip  = 60,
              .from   = 10,
              .to     = 21});  // The lids have met: the strips of the eye turn black.
        for (int i = 0; i < 2 + blink % 3; ++i) show({.before = 1800, .from = 0, .to = 0});  // Shut.
        show({.before = 3900, .strip = 150, .from = 14, .to = 17});                          // They part again.
    }
    assert(watch.steps == count && watch.most == 1);
    assert(std::fabs((watch.now - begin) / count - Period) < 20);
    std::printf("pictures of the night were over %.1f ms before their refresh began to %.1f ms after it\n",
                -soonest / 1000, latest / 1000);
    assert(soonest < 0 && latest > 11000);

    // The strip that is sent again does not hold its picture up, wherever it lies: with it the picture is over later
    // only by the time that the bus needs for it.
    Watch plain;
    plain.run(21, open);
    for (int strip = 0; strip < Strips; ++strip) {
        Watch one;
        one.run(20, open);
        Work with  = open;
        with.again = strip;
        one.picture(with);
        assert(one.torn == 0 && one.late == 0 && one.early == 0);
        assert(one.ended >= plain.ended && one.ended < plain.ended + 60 + Watch::SendTime + 1);
    }
}

// What a scene could bear at 59 (engine/model/room.h) is what it bears. Scenes of light and heavy pictures are played,
// and what the meter of the app would be told of them goes into the room. Then each scene is played again with more
// work in every picture, before the first strip or in the strips: with as much as the room says no picture is late or
// torn, and with a little more one is.
struct Played {
    int late = 0, torn = 0;
    int skipped = 0;  // Sleeps of the main loop.
    Room room;
};

Played play(const std::vector<Work>& scene, int before = 0, int in_strips = 0, Watch::Loop loop = Watch::Loop::None)
{
    Watch watch;
    watch.loop = loop, watch.held = true;
    watch.run(30, scene.front());
    watch.reset();
    Played played;
    for (Work work : scene) {
        const int strips = std::max(std::min(work.to, work.eye_to) - std::max(work.from, work.eye_from), 1);
        work.before += before;
        work.strip += in_strips / strips;
        watch.picture(work);
        played.room.add(watch.told);
    }
    played.late = watch.late, played.torn = watch.torn, played.skipped = watch.skipped;
    return played;
}

// The lighter pictures of the scenes below: such a picture is over when the next one should begin, and has its time
// to spare before the reading line. And a picture that also waits for its time to begin.
constexpr Work Open{.before = 3700, .strip = 800, .from = 10, .to = 21};
constexpr Work Light{.before = 2000, .strip = 300, .from = 10, .to = 21};

std::vector<std::vector<Work>> scenes()
{
    std::vector<std::vector<Work>> scenes;
    // A row of heavy pictures between light ones: so many, and each so much work.
    for (const int row : {1, 4, 12, 40, 120}) {
        for (const int strip : {600, 720, 790, 830, 880, 960}) {
            std::vector<Work> scene(40, Open);
            scene.insert(scene.end(), row, Work{.before = 5500, .strip = strip, .from = 8, .to = 22});
            scene.insert(scene.end(), 40, Open);
            scenes.push_back(scene);
        }
    }
    scenes.push_back(std::vector<Work>(200, Open));
    scenes.push_back(std::vector<Work>(200, Light));
    // All of the screen and little work, as a negative over the night: the bus sets its pace.
    scenes.push_back(std::vector<Work>(200, Work{.before = 2300, .strip = 250, .from = 0, .to = Strips}));
    // Heavy and light in turns, and a heavy eye with a negative over it.
    std::vector<Work> turns;
    const Work heavy{.before = 6000, .strip = 850, .from = 8, .to = 22};
    for (int i = 0; i < 200; ++i) turns.push_back(i % 3 == 0 ? Open : heavy);
    scenes.push_back(turns);
    const Work negative{.before = 5200, .strip = 420, .from = 0, .to = Strips, .eye_from = 8, .eye_to = 22};
    scenes.push_back(std::vector<Work>(120, negative));
    return scenes;
}

void room()
{
    int with_room = 0, without = 0, late_as_it_is = 0;
    for (const auto& scene : scenes()) {
        const Played as_it_is = play(scene);
        assert(as_it_is.torn == 0);
        if (as_it_is.late > 0) {
            ++late_as_it_is;
            continue;
        }
        const int bears = as_it_is.room.bears();
        ++(bears >= Room::Limit ? with_room : without);
        // The least work with which a picture is late, in the place where it is worse.
        int too_much = 3 * Room::Limit;
        for (const bool in_strips : {false, true}) {
            const auto fine = [&](int more) {
                const Played with = in_strips ? play(scene, 0, more) : play(scene, more, 0);
                return with.late == 0 && with.torn == 0;
            };
            assert(fine(bears));
            int more = bears + Room::Step;
            while (more < too_much && fine(more)) more += Room::Step;
            too_much = std::min(too_much, more);
        }
        // The room is careful, since it does not know where the work would be, but not by much.
        if (bears < Room::Limit) assert(too_much - bears <= 3 * Room::Step);
    }
    std::printf(
        "the room: %d scenes are late as they are; of the others %d bear %.1f ms more work in every picture or more "
        "and %d less, and none is late with what it is said to bear\n",
        late_as_it_is, with_room, Room::Limit / 1000.0, without);
    assert(late_as_it_is > 2 && with_room > 0 && without > 5);
}

// The main loop of the firmware sleeps until its next tick between two pictures. A picture with time to spare would
// have waited anyway. A picture without time begins late by that sleep, and in a row of them each one adds to it:
// so the app asks the loop to go on at once when its next picture is due, and then a scene bears what it would bear
// without the sleep, but for the one time in so many that the loop sleeps all the same.
void loop()
{
    using Loop = Watch::Loop;
    // With time to spare the loop is never asked, and the pictures are those of a watch without the sleep.
    const std::vector<Work> light(200, Light);
    const Played rested = play(light, 0, 0, Loop::Asked), alone = play(light);
    assert(rested.skipped == 0 && rested.late == 0 && rested.torn == 0);
    assert(rested.room.nearest() == alone.room.nearest() && rested.room.bears() == alone.room.bears());

    int more_room = 0, saved = 0, all = 0;
    for (const auto& scene : scenes()) {
        const Played none = play(scene), sleeps = play(scene, 0, 0, Loop::Sleeps);
        const Played asked = play(scene, 0, 0, Loop::Asked);
        assert(asked.torn == 0 && asked.late <= sleeps.late);
        if (none.late > 0) continue;
        ++all;
        // Asked, the loop costs no picture its refresh, and little of the room: a sleep in every row of Granted.
        assert(asked.late == 0);
        assert(asked.room.bears() >= none.room.bears() - 2 * Room::Step);
        if (sleeps.late > 0) {
            ++saved;
            continue;
        }
        assert(asked.room.bears() >= sleeps.room.bears());
        more_room += asked.room.bears() > sleeps.room.bears();
    }
    std::printf(
        "the sleep of the main loop: of %d scenes that are in time without it, %d are late with it and %d "
        "bear less; asked to go on, none is late and none bears less than with the sleep\n",
        all, saved, more_room);
    assert(saved + more_room > 5);
}

}  // namespace

int main()
{
    counting();
    steady();
    settles();
    stays();
    calm();
    stalls();
    behind();
    night();
    room();
    loop();
    std::puts("ok");
}
