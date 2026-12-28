/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The cost sheet of one eye, for the editor. The scenes, the counts and the judgement are those of the test: its file is
// read here as text. Only what it prints is made into an object for the page. A module of its own, as a sheet takes
// half a minute: the page runs it beside the living eye. With pack_api.cpp it opens the file of a visitor as the page does.
#define main cost_sheet_main
#include "../../tests/eye_cost_test.cpp"
#undef main
#include "eye_api.h"
#include "own_eyes.h"

namespace {

std::vector<Scene> plays;
Measured measured_watch;

std::string in_quotes(const std::string& text)
{
    return "\"" + text + "\"";  // Nothing in these texts needs more.
}

}  // namespace

extern "C" {

// A sheet for this eye, which stands in the place before this one too: a change goes to the same eye, as on a watch that
// has it alone. An eye of a pack or of a file has the ones beside it, and behind the last comes the first. Returns how many scenes there are. The short ones come first: they tell most.
EYE_API int cost_begin(int eye)
{
    if (measured_watch.likes.empty()) measured_watch = Measured::read(COST_MEASURED, true);
    plays.clear();
    own::only_pack(eye < own::pack_size());
    const int eyes = int(designs().size());
    own::meet(eye, eye);
    for (const int way : {-1, 1})
        plays.push_back({Scene::Kind::Change, way < 0 ? eye : (eye - 1 + eyes) % eyes, way, {}, {}});
    plays.push_back({Scene::Kind::Fight, eye, 0, {}, {}});
    // An eye without an effect that it can show has no power, as in the test.
    const std::size_t before = plays.size();
    const Effects effects;
    for (int effect = 0; effect < Effects::Count; ++effect)
        if (effects.shows(effect, designs()[eye])) plays.push_back({Scene::Kind::Effect, eye, effect, {}, {}});
    if (plays.size() > before) plays.push_back({Scene::Kind::Power, eye, 0, {}, {}});
    plays.push_back({Scene::Kind::Alive, eye, 0, {}, {}});
    return int(plays.size());
}

// About how many seconds of the life of the eye a scene is, to tell how far the sheet has come.
EYE_API int cost_seconds(int scene)
{
    switch (plays[scene].kind) {
        case Scene::Kind::Alive: return 90;
        case Scene::Kind::Power: return 60;
        default: return 11;
    }
}

// Plays one of them. The test ends the program if a scene goes by without what it is about. That is no mistake of an eye
// in a file, whose character may never use its power: the page goes on, and the sheet has the pictures up to there.
EYE_API void cost_play(int scene)
{
    Play play(plays[scene]);
}

// What was counted up to now, beside the watch as it comes, as the text of an object of JavaScript. `share` is 1 for as
// much as the largest measured picture that is alike.
EYE_API const char* cost_sheet()
{
    static std::string text;
    std::vector<std::string> beyond;
    std::map<Like, Largest> sheet;
    for (const Scene& scene : plays)
        for (const auto& [like, largest] : scene.likes) sheet[like].add(largest);
    compare(sheet, measured_watch, Told, beyond);
    const Counts most = measured_watch.largest();
    text              = "{\"beyond\": [";
    for (std::size_t i = 0; i < beyond.size(); ++i) text += (i ? ", " : "") + in_quotes(beyond[i]);
    text += "], \"counts\": [";
    for (int i = 0; i < AskedCount; ++i) {
        double share = 0.0;
        int value    = 0;
        for (const auto& [like, largest] : sheet) {
            const int here = largest.counts[i].value, its = measured_watch.beside(like)[i], of = its ? its : most[i];
            if (here == 0) continue;
            value = std::max(value, here);
            share = std::max(share, of ? double(here) / of : 10.0);
        }
        char number[64];
        std::snprintf(number, sizeof number, "%d, \"share\": %.3f}", value, share);
        text += (i ? ", " : "") + ("{\"name\": " + in_quotes(AskedNames[i])) + ", \"value\": " + number;
    }
    text += "]}";
    return text.c_str();
}
}
