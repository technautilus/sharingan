/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A model of the watch for the tests: a panel that is read all the time, and an app that draws for it in the rhythm
// of AppEyes. It tells which pictures would be late or torn, for work that takes as long as the test says.
#pragma once
#include "../main/apps/app_eyes/engine/model/rhythm.h"
#include "../main/apps/app_eyes/engine/model/room.h"
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace eyes {

// The panel, in microseconds: a refresh, the time for one of its lines, and the time that the bus needs for a strip.
struct PanelTimes {
    static constexpr double Period   = 16821.65;
    static constexpr double Line     = 34.9;
    static constexpr int Strips      = 30;
    static constexpr double SendTime = 16 * 466 * 2 / 40.0;
};

// What a picture costs, in microseconds.
struct Work {
    static constexpr int Strips = PanelTimes::Strips;

    int before = 2500;  // Before the first strip,
    int strip  = 170;   // and for each strip.
    int stall = 0, at = -1;  // Something holds it up for this long in a strip, or before the first one.
    bool scene = false;      // Something goes on: the eye is not calm.
    int behind = 0;     // The strips in the middle fall so far behind the reading line.
    // The strips that change the picture. The others are night that the panel shows already: they are not sent,
    int from = 0, to = Strips;
    uint32_t only = 0;  // Or exactly these strips, each a bit: for pictures whose strips do not lie together.
    int again = -1;     // but for this one, which is sent again in its turn.
    // Of the strips that change the picture, those with the eye in them. The others are of one tone, or nearly: the
    // night, or what a negative makes of it. Such a strip is drawn in next to no time, as one that is sent again.
    int eye_from = 0, eye_to = Strips;
    int plain = 60;
};

// A panel that is read all the time, and an app that draws for it as AppEyes does.
struct Watch : PanelTimes {
    double now;
    bool signals = true;  // The panel tells when a refresh begins.
    Rhythm rhythm;
    // Pictures that were torn, that came later than the rhythm says, and that came sooner: two for one refresh.
    int torn = 0, late = 0, early = 0, pictures = 0;
    double shown = 0.0;  // The refresh in which the last picture was seen.
    double ended = 0.0;  // So long after its refresh began the last picture was sent, all of it.
    int steps = 0;       // Refreshes that the movement went on in all.
    int least = 100, most = 0;
    Room::Picture told;  // What the meter of the app is told about the last picture.
    // The main loop of the firmware, which sleeps until its next tick between two pictures: Hal::feedTheDog(). Either
    // there is none, or it always sleeps, or it goes on at once when the app has asked it to, as AppEyes asks: that
    // is granted so many times in a row.
    enum class Loop { None, Sleeps, Asked };
    static constexpr double Tick = 1000.0;
    static constexpr int Granted = 30;
    Loop loop   = Loop::None;
    int skipped = 0;  // Sleeps of the loop that the app was spared.
    // The pace stays at 59, whatever the pictures cost: to see when one of them would be late.
    bool held = false;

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
        const double ended_at = now;
        if (loop != Loop::None) {
            const bool skip = _asked && _in_a_row < Granted;
            _in_a_row       = skip ? _in_a_row + 1 : 0;
            skipped += skip;
            if (!skip) now = (std::floor(now / Tick) + 1.0) * Tick;
        }
        const double slept = now - ended_at;
        if (held) rhythm.waited(Rhythm::Refresh);  // As if a refresh of its time had been waiting.
        const double slot  = rhythm.inStep() ? wait(rhythm.next(clock(), work.scene)) : 0.0;
        rhythm.woke(clock());
        constexpr int Between = 200;  // The keys and the finger.
        now += Between;
        const double work_began = now;
        const int step          = rhythm.begin(clock(), start());
        steps += step;
        least = std::min(least, step), most = std::max(most, step);
        now += work.before + (work.at < 0 ? work.stall : 0);
        double low = 1e18, high = -1e18, sending = now, first = 0.0, waiting = 0.0, behind = 0.0, spare = 0.0;
        uint32_t refresh = 0;
        int sent         = 0;
        for (int strip = 0; strip < Strips; ++strip) {
            const bool change = work.only != 0 ? (work.only >> strip & 1) != 0 : strip >= work.from && strip < work.to;
            if (!change && strip != work.again) continue;
            const bool eye       = change && strip >= work.eye_from && strip < work.eye_to;
            const double drawing = (eye ? work.strip : work.plain) + (strip == work.at ? work.stall : 0);
            now += drawing;
            // Ten strips take longer than the line needs for them. The ten before them were quicker than the line, by all
            // but the time to send them.
            if (work.behind > 0 && strip >= 10 && strip < 20)
                now += 16 * Line - work.strip + work.behind / 10.0 + 16 * Line - SendTime;
            if (sent++ == 0) refresh = rhythm.ready(clock(), start()), first = now;
            const int top = strip * 16, bottom = std::min(top + 16, 466);
            // A tone over the same tone shows no seam: only a strip that changes the picture waits for the
            // reading line.
            const double ready = now;
            const double line  = change ? wait(refresh + uint32_t((bottom + 4) * Line)) : 0.0;
            rhythm.waited(uint32_t(line));
            waiting += line;
            // While the bus still sends the strip before it, it would have waited for the bus instead.
            spare += line - std::clamp(sending - ready, 0.0, line);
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
        if (sent == 0) refresh = rhythm.ready(clock(), start()), first = now;
        rhythm.sent(int32_t(behind));
        told = {.total     = uint32_t(now - work_began),
                .line      = uint32_t(spare),
                .between   = uint32_t(Between + slept),
                .slot      = uint32_t(slot),
                .left      = int32_t(refresh + Rhythm::Refresh - uint32_t(int64_t(first))),
                .behind    = int32_t(behind),
                .refreshes = rhythm.refreshes()};
        // Its refresh by the clock of the panel, which is what the rhythm has to hit.
        const double began = now - int32_t(clock() - refresh);
        const double seen  = low <= high ? std::ceil(high) : std::round(began / Period) + 1.0;
        torn += low <= high && std::ceil(low) != seen;
        late += pictures > 0 && seen - shown > rhythm.refreshes() + 0.5;
        early += pictures > 0 && seen - shown < rhythm.refreshes() - 0.5;
        shown = seen;
        ended = now - began;
        ++pictures;
        _asked = loop == Loop::Asked && rhythm.due(clock(), uint32_t(Tick));
    }
    void run(int count, const Work& work)
    {
        for (int i = 0; i < count; ++i) picture(work);
    }
    void reset()
    {
        torn = late = early = steps = skipped = 0;
        least = 100, most = 0;
    }

private:
    bool _asked   = false;  // The app has asked the loop to go on without its sleep,
    int _in_a_row = 0;      // which it has done so many times in a row.
};

}  // namespace eyes
