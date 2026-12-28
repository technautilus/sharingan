/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What the measuring firmware plays, on the computer: profile.h with the real eyes, and a clock that this test turns
// on. It is built for a whole pack and for its parts (STOPWATCH_EYES_PROFILE_FROM and _TO), and asks each of them for
// exactly its share of the changes and of the scenes: so the logs of the parts together are that of the whole pack.
// In a pack whose eyes have several styles it must measure one eye of each, and say so. Which eyes those are is written
// down for each such build (PICKED, in tools/eyes_preview/CMakeLists.txt). The engine is that of the watch, for the
// file of any pack, or one into which the pack is compiled. The keys are played with pictures at both paces, two of
// them late: the log must count those two and no other. The times in such a log mean nothing here: nothing is drawn,
// and only a watch can measure.
#undef NDEBUG
#include "../main/apps/app_eyes/engine/view/eye_screen.h"
// From here on only: the library of the eyes is built without it.
#define STOPWATCH_EYES_PROFILE 1
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wformat"  // On the chip an uint32_t is an unsigned long.
#include "../main/apps/app_eyes/profile.h"
#pragma GCC diagnostic pop
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using eyes::Effects;
using eyes::EyeScreen;
using eyes::ProfilePart;

namespace {

constexpr int Refresh = 16822;  // Microseconds.
constexpr int Longest = 300;    // Seconds that a run on the watch may take.

using Changes = std::vector<std::pair<int, int>>;
struct Log {
    std::vector<std::string> lines;
    Changes changes;  // The eyes before and after each slow key.
    int seconds = 0;
};

// The pace of a picture, and how many refreshes after the one before it it comes: by how many lines PRESS there are
// already, and its place among the pictures since the last of them.
struct Pace {
    int rhythm = 1, refreshes = 1;
};
constexpr int Late = 10, Slower = 20;  // Places.
constexpr Pace pace(int reports, int place)
{
    if (reports == 0) return {1, place == Late ? 2 : 1};                // At 59, and one is late.
    if (reports == 1) return place < Slower ? Pace{1, 1} : Pace{2, 2};  // From 59 to 30 in the middle, none is late.
    if (reports == 2) return {2, place == Late ? 3 : 2};                // At 30, and one is late.
    return {};
}

// As AppEyes does it, but for the drawing: every picture is in time, but for the two above.
Log run(const char* file)
{
    assert(std::freopen(file, "w", stdout));
    Log log;
    if (ProfilePart::Given) ProfilePart::tell();
    auto screen  = std::make_unique<EyeScreen>(ProfilePart::Given ? ProfilePart::First : eyes::FirstEye);
    auto profile = std::make_unique<eyes::Profile>();
    // The last lines are told once, and then the meter does nothing more: a second is enough to see that.
    int reports = 0, place = 0;
    Pace own;
    for (int after = 0; after < 60; own = pace(reports, ++place), chip_time += own.refreshes * Refresh) {
        const uint32_t now = uint32_t(chip_time / 1000);
        assert(now < 1000u * 1000u);  // It comes to an end.
        profile->entered();
        const long said_before = std::ftell(stdout);
        const int from = screen->current(), key = profile->step(now);
        if (std::ftell(stdout) != said_before) ++reports, place = 0;
        screen->step(key);
        if (key != 0 && int(log.changes.size()) < 2 * ProfilePart::count())
            log.changes.push_back({from, screen->current()});
        const long before = std::ftell(stdout);
        profile->done(now, 1234, [] { return 5678; });
        if (after > 0) ++after;
        if (std::ftell(stdout) != before) {
            assert(after == 0);
            after       = 1;
            log.seconds = int(now / 1000);
        }
        int x = 0, y = 0;
        const bool down = profile->finger(now, x, y);
        screen->touch(down, x, y, now);
        screen->shake(0.0f);  // The watch lies still, unless the meter shakes it.
        profile->power(now, *screen);
        profile->frame(uint32_t(chip_time));
        screen->move(own.refreshes * Refresh / 1e6f);
        screen->pose();
        profile->prepared();
        eyes::Meter::Shown shown;
        shown.steps                = own.refreshes;
        shown.rhythm               = own.rhythm;
        shown.start                = uint32_t(chip_time);
        shown.left                 = Refresh;
        profile->finish(shown);
    }
    std::fflush(stdout);
    std::ifstream said(file);
    for (std::string line; std::getline(said, line);) log.lines.push_back(line);
    return log;
}

// The name of the file of an eye: the engine for the file of any pack does not know it.
std::string_view file_of(int eye)
{
    return eyes::name_in(eyes::Says.order, eye);
}

#ifdef PICKED
// "<eye>:<style> <eye>:<style>", by the names of their files, with a * behind the eye whose heaviest scenes are played
// more than once.
struct Picked {
    int eye;
    bool often;
    std::string style;
};
std::vector<Picked> picked()
{
    std::vector<Picked> all;
    std::istringstream words(PICKED);
    for (std::string word; words >> word;) {
        const auto colon  = word.find(':');
        const bool often  = word[colon - 1] == '*';
        const auto file   = word.substr(0, colon - often);
        int eye           = 0;
        while (file != file_of(eye)) assert(++eye < int(eyes::designs().size()));
        all.push_back({eye, often, word.substr(colon + 1)});
    }
    return all;
}
#endif

// "POWER <eye> <effect>[ (<time>)]" for each scene of a run of the whole pack, and which eye it is. With PICKED: for
// each scene of this run.
std::vector<std::pair<int, std::string>> scenes_of_all()
{
    const auto all = eyes::designs();
    std::vector<int> measured;
    int often = -1;  // The eye whose glow and fight are played three times.
#ifdef PICKED
    for (const Picked& one : picked()) {
        measured.push_back(one.eye);
        if (one.often) often = one.eye;
    }
#else
    if (all.size() <= 4) {
        for (int i = 0; i < int(all.size()); ++i) measured.push_back(i);
    } else {
        for (const std::string name : {"sasuke_eternal", "nagato", "indra"})
            for (int i = 0; i < int(all.size()); ++i)
                if (name == file_of(i)) measured.push_back(i);
        assert(measured.size() == 3);
    }
    often = measured[0];
#endif
    // Of these no two uses are the same: the fight, and what glows.
    // An effect of a file is called by its class, as ChakraSurge is.
    const std::set<std::string> heavy{"fight", "glow", "cero",        "chakra_surge", "tide", "omen",
                                      "Glow",  "Cero", "ChakraSurge", "Tide",         "Omen"};
    std::vector<std::pair<int, std::string>> scenes;
    const Effects effects;
    for (const int eye : measured) {
        const auto play = [&](const std::string& what) {
            const int times = eye == often && heavy.count(what) ? 3 : 1;
            for (int i = 1; i <= times; ++i)
                scenes.push_back({eye, std::string("POWER ") + all[eye].name + " " + what +
                                           (i > 1 ? " (" + std::to_string(i) + ")" : "")});
        };
        for (int i = 0; i < Effects::Count; ++i)
            if (effects.shows(i, all[eye])) play(effects[i].name());
        play("fight");
    }
    return scenes;
}

}  // namespace

int main(int count, char** arguments)
{
    assert(count == 2);  // The file that gets the log.
    const Log log  = run(arguments[1]);
    const int eyes = int(eyes::designs().size());

    // Its share of the scenes, in the order of the whole run, as often as there.
    std::vector<std::string> expected, played;
    for (const auto& [eye, scene] : scenes_of_all())
        if (eye >= ProfilePart::First && eye <= ProfilePart::last()) expected.push_back(scene);
    for (const std::string& line : log.lines)
        if (line.starts_with("POWER ")) played.push_back(line.substr(0, line.find(": frames=")));
    for (const auto& scene : played) std::fprintf(stderr, "%s\n", scene.c_str());
    assert(!expected.empty() && played == expected);

    // The log names the eyes that were measured, and the style of each where they have several.
    std::string named;
#ifdef PICKED
    for (const auto& [eye, often, style] : picked())
        named += std::string(named.empty() ? ": " : ", ") + eyes::designs()[eye].name + " (style " + style + ")";
#endif
    int told = 0;
    for (const std::string& line : log.lines) {
        if (!line.starts_with("SCENES in ")) continue;
        std::fprintf(stderr, "%s\n", line.c_str());
        ++told;
        assert(named.empty() ? line.find("(style ") == std::string::npos : line.ends_with(" eyes" + named));
    }
    assert(told == 1);

    // Its share of the changes: from each of its eyes to the next one of the pack, and all of them back again. A whole
    // run begins with the eye of the watch.
    const int first = ProfilePart::Given ? ProfilePart::First : eyes::FirstEye;
    Changes forward, back;
    for (int i = 0; i < ProfilePart::count(); ++i) {
        const int from = (first + i) % eyes, to = (from + 1) % eyes;
        forward.push_back({from, to});
        back.insert(back.begin(), {to, from});
    }
    forward.insert(forward.end(), back.begin(), back.end());
    assert(log.changes == forward);

    // A log of a part says so at its beginning and in the lines that sum it up, and that of a whole pack does not.
    const auto lines_with = [&](const std::string& words) {
        return std::count_if(log.lines.begin(), log.lines.end(),
                             [&](const std::string& line) { return line.find(words) != std::string::npos; });
    };
    const auto sums = [&](const std::string& begin) {
        std::vector<std::string> found;
        for (const std::string& line : log.lines)
            if (line.starts_with(begin)) found.push_back(line);
        assert(found.size() == 1);
        return found[0];
    };
    const std::string only =
        ", only the eyes " + std::to_string(ProfilePart::First + 1) + " to " + std::to_string(ProfilePart::last() + 1);
    for (const char* line : {"STACK of the other core: 1234 ", "STACK of the main task: 5678 ", "ALL "})
        assert(sums(line).ends_with(only) == ProfilePart::Given);
    assert(lines_with("only the eyes") == (ProfilePart::Given ? 4 : 0));
    if (ProfilePart::Given) {
        assert(log.lines[0].starts_with("PART only the eyes " + std::to_string(ProfilePart::First + 1) + " to " +
                                        std::to_string(ProfilePart::last() + 1) + " of " + std::to_string(eyes) +
                                        " of the pack "));
        assert(log.seconds < Longest);
    }
    // Late is a picture by its own pace. The first one after a line has none before it, and does not count.
    int slows = 0;
    for (int press = 0; press < 3; ++press) {
        const std::string line = sums("PRESS " + std::to_string(press) + " ");
        int number = 0, frames = 0, torn = 0, late = 0, slow = 0;
        assert(std::sscanf(line.c_str(), "PRESS %d frames=%d torn=%d late=%d slow=%d", &number, &frames, &torn, &late,
                           &slow) == 5);
        std::fprintf(stderr, "%s\n", line.c_str());
        assert(frames > Slower + 3 && torn == 0 && late == (press == 1 ? 0 : 1));
        assert(slow == (press == 0 ? 0 : press == 1 ? frames - Slower : frames - 1));
        slows += slow;
        // A late picture is printed with the three before it and the three after it, and nothing else is.
        const auto at    = std::find(log.lines.begin(), log.lines.end(), line) + 1;
        const auto after = std::find_if(at, log.lines.end(), [](const std::string& l) { return !l.starts_with("F "); });
        assert(after - at == (late > 0 ? 7 : 0));
    }
    assert(lines_with(" late=1 ") == 2);
    assert(sums("ALL ").find(" late=2 slow=" + std::to_string(slows) + " ") != std::string::npos);
    std::fprintf(stderr, "%d of %d eyes, %d scenes, about %d seconds on a watch\n", ProfilePart::count(), eyes,
                 int(played.size()), log.seconds);
    return 0;
}
