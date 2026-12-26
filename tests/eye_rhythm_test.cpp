/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// c++ -std=c++20 -Wall -Wextra tests/eye_rhythm_test.cpp -o build/eye_rhythm_test && build/eye_rhythm_test
#undef NDEBUG
#include "../main/apps/app_eyes/model/rhythm.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <utility>

using eyes::Rhythm;

namespace {

constexpr double Period = 16821.65;  // Of the panel, in microseconds, and the time for one of its lines.
constexpr double Line   = 34.9;
constexpr int Strips    = 30;
constexpr double Sending = 16 * 466 * 2 / 40.0;  // For a strip.
constexpr int64_t Hour  = 3600ll * 1000000;

// What a picture costs, in microseconds.
struct Work {
    int before = 2500;  // Before the first strip,
    int strip  = 170;   // and for each strip.
    int stall = 0, at = -1;  // Something holds it up for this long in a strip, or before the first one.
    bool fast = false;       // The next picture belongs to the fast part of a change.
    int behind = 0;     // The strips in the middle fall so far behind the reading line.
    // The strips that change the picture. The others are night that the panel shows already: they are not sent,
    int from = 0, to = Strips;
    int again = -1;  // but for this one, which is sent again in its turn.
};

// A panel that is read all the time, and an app that draws for it as AppEyes does.
struct Watch {
    double now;
    bool signals = true;  // The panel tells when a refresh begins.
    Rhythm rhythm;
    // Pictures that were torn, that came later than the rhythm says, and that came sooner: two for one refresh.
    int torn = 0, late = 0, early = 0, pictures = 0;
    double shown = 0.0;  // The refresh in which the last picture was seen.
    double ended = 0.0;  // So long after its refresh began the last picture was sent, all of it.
    int steps = 0;       // Refreshes that the movement went on in all.
    int least = 100, most = 0;

    explicit Watch(double start = 5e6) : now(start) {}

    uint32_t clock() const
    {
        return uint32_t(int64_t(now));
    }
    uint32_t start() const
    {
        return signals ? uint32_t(int64_t(std::floor(now / Period) * Period)) : 0;
    }
    // As DirectDisplay::waitUntil().
    double wait(uint32_t until)
    {
        const int32_t time = int32_t(until - clock());
        if (time <= 0 || time > 3 * int32_t(Rhythm::Refresh)) return 0;
        now += time;
        return time;
    }
    void picture(const Work& work)
    {
        if (rhythm.inStep()) wait(rhythm.next(clock(), work.fast));
        rhythm.woke(clock());
        now += 200;  // The keys and the finger.
        const int step = rhythm.begin(clock(), start());
        steps += step;
        least = std::min(least, step), most = std::max(most, step);
        now += work.before + (work.at < 0 ? work.stall : 0);
        double low = 1e18, high = -1e18, sending = now, first = 0.0, waiting = 0.0, behind = 0.0;
        uint32_t refresh = 0;
        int sent         = 0;
        for (int strip = 0; strip < Strips; ++strip) {
            const bool change = strip >= work.from && strip < work.to;
            if (!change && strip != work.again) continue;
            // Night is drawn in no time.
            now += (change ? work.strip : 60) + (strip == work.at ? work.stall : 0);
            // Ten strips take longer than the line needs for them. The ten before them were quicker than the line, by all
            // but the time to send them.
            if (work.behind > 0 && strip >= 10 && strip < 20)
                now += 16 * Line - work.strip + work.behind / 10.0 + 16 * Line - Sending;
            if (sent++ == 0) refresh = rhythm.ready(clock(), start()), first = now;
            const int top = strip * 16, bottom = std::min(top + 16, 466);
            // Black over black shows no seam: only a strip that changes the picture waits for the reading line.
            const double line = change ? wait(refresh + uint32_t((bottom + 4) * Line)) : 0.0;
            rhythm.waited(uint32_t(line));
            waiting += line;
            now            = std::max(now, sending);
            const double a = now, b = now + (bottom - top) * 466 * 2 / 40.0;
            sending        = b;
            if (!change) continue;
            // The refresh that first shows what was written.
            low    = std::min({low, (a - top * Line) / Period, (b - (bottom - 1) * Line) / Period});
            high   = std::max({high, (a - top * Line) / Period, (b - (bottom - 1) * Line) / Period});
            behind = std::max(behind, now - first - waiting - top * Line);
        }
        now = sending;
        // A picture that is all night, on a panel that shows it: there was nothing to send.
        if (sent == 0) refresh = rhythm.ready(clock(), start());
        rhythm.sent(int32_t(behind));
        // Its refresh by the clock of the panel, which is what the rhythm has to hit.
        const double began = now - int32_t(clock() - refresh);
        const double seen  = low <= high ? std::ceil(high) : std::round(began / Period) + 1.0;
        torn += low <= high && std::ceil(low) != seen;
        late += pictures > 0 && seen - shown > rhythm.refreshes() + 0.5;
        early += pictures > 0 && seen - shown < rhythm.refreshes() - 0.5;
        shown = seen;
        ended = now - began;
        ++pictures;
    }
    void run(int count, const Work& work)
    {
        for (int i = 0; i < count; ++i) picture(work);
    }
    void reset()
    {
        torn = late = early = steps = 0;
        least = 100, most = 0;
    }
};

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
        watch.signals      = false;
        watch.run(10, {});
        const double begin = watch.now;
        watch.run(900, {});
        const double pace = (watch.now - begin) / 900;
        assert(std::fabs(pace - Rhythm::Refresh) < 40);
    }
}

// Work that is too much in the fast part of a change: two refreshes for each picture, evenly, up to its end.
void slower()
{
    Watch watch;
    watch.run(20, {});
    const Work much{.before = 6000, .strip = 480, .fast = true};
    watch.run(4, much);
    watch.reset();
    watch.run(20, much);
    assert(watch.torn == 0 && watch.late == 0 && watch.early == 0 && watch.rhythm.refreshes() == 2);
    assert(watch.steps == 40 && watch.least == 2 && watch.most == 2);
    // It keeps that also when a picture is less work, and goes back at the end of the fast part.
    watch.run(5, {.fast = true});
    assert(watch.rhythm.refreshes() == 2);
    watch.run(2, {});
    assert(watch.rhythm.refreshes() == 1);
    // A single picture that is too much work changes nothing.
    watch.run(10, {.fast = true});
    watch.run(1, much);
    watch.run(5, {.fast = true});
    assert(watch.rhythm.refreshes() == 1);
}

// Something holds the work up once: the picture itself may be torn, and the next ones are in step again.
void stalls()
{
    int worst = 0;
    for (const int at : {-1, 0, 10, 29}) {
        for (const int ms : {5, 10, 20, 40, 50, 60, 80, 100, 120, 200, 300, 500, 2000}) {
            for (int phase = 0; phase < 5; ++phase) {
                Watch watch;
                watch.run(100 + phase, {});
                watch.reset();
                watch.run(1, {.stall = ms * 1000 + phase * 3300, .at = at});
                assert(watch.torn <= 1);
                watch.run(3, {});
                worst = std::max(worst, watch.torn);
                assert(watch.torn <= 1 && watch.most <= Rhythm::MaxSteps);
                watch.reset();
                const double begin = watch.now;
                watch.run(400, {});
                assert(watch.torn == 0 && watch.late == 0 && watch.early == 0 && watch.steps == 400);
                assert(std::fabs((watch.now - begin) / 400 - Period) < 60);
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
        for (int before = 0; before < 40000; before += 50) {
            Watch watch;
            watch.run(20, {.behind = last});
            watch.reset();
            watch.run(1, {.stall = before, .behind = now});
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
        show({.before = 3000, .strip = 60, .from = 10, .to = 21});  // The lids have met: the strips of the eye turn black.
        for (int i = 0; i < 2 + blink % 3; ++i) show({.before = 1800, .from = 0, .to = 0});  // Shut.
        show({.before = 3900, .strip = 150, .from = 14, .to = 17});  // They part again.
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
        assert(one.ended >= plain.ended && one.ended < plain.ended + 60 + Sending + 1);
    }
}

}  // namespace

int main()
{
    counting();
    steady();
    slower();
    stalls();
    behind();
    night();
    std::puts("ok");
}
