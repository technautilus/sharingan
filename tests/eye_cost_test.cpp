/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What the choice of this build costs: the largest number of everything that the drawing is asked for in one picture
// (eye_cost.h), and the tables that lie in the fast memory of the watch, beside those of the watch as it comes. That
// one has been measured, and no picture of it is late: cost_measured.txt holds its numbers.
//
//   build/eyes_preview/eye_cost_test              the sheet
//   build/eyes_preview/eye_cost_test scenes       and the same for each kind of scene
//   build/eyes_preview/eye_cost_test write        makes cost_measured.txt anew: only for a default that a watch has
//   measured
//
// The default fails if it goes beyond the numbers of that file. Another choice does not fail: it is told.
#if defined(EYES_PACK) || defined(EYES_BUILD_STYLE) || defined(EYES_BUILD_CHARACTER) || defined(EYES_STYLE) ||       \
    defined(EYES_CHARACTER) || defined(EYES_EFFECTS) || defined(EYES_CHANGES)
#define COST_GIVEN true  // The compiler was given a pack or a name: this is not the watch as it comes.
#else
#define COST_GIVEN false
#endif
#include "eye_cost.h"
#include "eye_pictures.h"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#define COST_QUOTE(...) #__VA_ARGS__
#define COST_TEXT(...)  COST_QUOTE(__VA_ARGS__)

using namespace eyes;

namespace {

// So much more than the default is still the same: another compiler rounds a few pixels the other way.
constexpr double Same = 1.01;
// Another choice throws the dice in another order, and other things happen to meet in one picture: with other dice the
// default itself goes up to 8 % beyond these numbers. So another choice is told what goes beyond them by more than
// this. A default that has got one more eye, effect or character is another choice in this: the first eye opens out of
// the last one, the dice pick among more, and an eye with a character of its own lives another life.
constexpr double Told = 1.10;

std::string with_commas(long long number)
{
    std::string text = std::to_string(number);
    for (int at = int(text.size()) - 3; at > 0; at -= 3) text.insert(at, ",");
    return text;
}

std::vector<std::string> names_in(const std::string& list)
{
    std::vector<std::string> names;
    std::string name;
    for (const char c : list + ",") {
        if (c == ',' || c == ' ') {
            if (!name.empty()) names.push_back(name);
            name.clear();
        } else {
            name += c;
        }
    }
    return names;
}
std::string joined(const std::vector<std::string>& names, const char* between = ", ")
{
    std::string text;
    for (const std::string& name : names) text += (text.empty() ? "" : between) + name;
    return text;
}

// The files of a line such as EYES_CHARACTERS, (a file, an eye, an eye), (a file, an eye): what stands behind each
// bracket.
std::vector<std::string> files_in(const std::string& list)
{
    std::vector<std::string> files;
    for (std::size_t at = list.find('('); at != std::string::npos; at = list.find('(', at + 1))
        files.push_back(list.substr(at + 1, list.find(',', at) - at - 1));
    return files;
}

// What was chosen for this build. This is the one place that knows how a choice is made: whatever pack or name the
// build was given, choice.h has made the lists of it by now.
struct Choice {
    std::vector<std::string> style, character, effects, changes, eyes;
    std::vector<std::string> own;  // The characters of single eyes.

    static Choice built()
    {
        Choice choice{{COST_TEXT(EYES_STYLE)},
                      {COST_TEXT(EYES_CHARACTER)},
                      names_in(COST_TEXT(EYES_EFFECTS)),
                      names_in(COST_TEXT(EYES_CHANGES)),
                      {},
                      {}};
        for (int i = 0; i < int(designs().size()); ++i) choice.eyes.push_back(design_file(i));
#ifdef EYES_CHARACTERS
        choice.own = files_in(COST_TEXT(EYES_CHARACTERS));
#endif
        return choice;
    }
    // The watch as it comes: nothing was given to the compiler, and the pack uchiha names what the file was measured
    // with. Its lists may have grown: who puts something into them puts it on every watch.
    bool is_default(const Choice& measured) const
    {
        return !COST_GIVEN && style == measured.style && character == measured.character;
    }
    // What the default does not have.
    std::string beside(const Choice& measured) const
    {
        std::vector<std::string> parts;
        const auto part = [&](const char* one, const char* many, const auto& mine, const auto& its) {
            std::vector<std::string> more;
            for (const std::string& name : mine)
                if (std::find(its.begin(), its.end(), name) == its.end()) more.push_back(name);
            if (!more.empty()) parts.push_back((more.size() == 1 ? one : many) + (" " + joined(more)));
        };
        part("style", "styles", style, measured.style);
        part("character", "characters", character, measured.character);
        part("character of a single eye", "characters of single eyes", own, measured.own);
        part("effect", "effects", effects, measured.effects);
        part("change", "changes", changes, measured.changes);
        part("eye", "eyes", eyes, measured.eyes);
        return parts.empty() ? "the default" : joined(parts, " with ");
    }
};

struct Table {
    std::string name;
    long long bytes;
};

using Counts = std::array<int, AskedCount>;

// Pictures are compared with their like. A lid that flies open for a moment lights more than anything else, and beside
// that alone an eye that asks for too much all day long would not be seen. So there are three states, and in each of
// them the pictures with something laid over the eye stand apart from those without.
enum class State : int { Rest, Alive, Change, Count };
constexpr std::array<const char*, int(State::Count)> StateNames = {"at rest", "alive", "in a change"};

struct Like {
    State state                         = State::Alive;
    unsigned layers                     = 0;  // A bit for each Layer.
    auto operator<=>(const Like&) const = default;

    std::string text() const;
};

// The numbers of the default.
struct Measured {
    Choice choice;
    std::map<Like, Counts> likes;
    std::vector<Table> tables;
    long long left = 0, piece = 0;  // Of the fast memory of the watch, beside these tables.

    // The largest of all pictures.
    Counts largest() const
    {
        Counts most{};
        for (const auto& [like, counts] : likes)
            for (int i = 0; i < AskedCount; ++i) most[i] = std::max(most[i], counts[i]);
        return most;
    }
    // The largest of the pictures that are like these: in the same state, and with nothing laid over the eye that these
    // do not have. What is laid over it comes when the dice say so, and seldom two at once. So those with less count
    // too: else the eye that happened to be there would decide.
    Counts beside(const Like& mine) const
    {
        Counts most{};
        for (const auto& [like, counts] : likes)
            for (int i = 0; i < AskedCount; ++i)
                if (like.state == mine.state && (like.layers & ~mine.layers) == 0)
                    most[i] = std::max(most[i], counts[i]);
        return most;
    }

    // A file that is about to be written anew may be of another build: then only what is written by hand has to be
    // there.
    static Measured read(const std::string& path, bool all)
    {
        Measured file;
        std::ifstream lines(path);
        const auto wrong = [&](const std::string& line) {
            if (!all && lines) return;
            std::printf("%s: what is \"%s\"?\n", path.c_str(), line.c_str());
            std::exit(1);
        };
        if (!lines) wrong("");
        int named = 0;
        for (std::string line; std::getline(lines, line);) {
            std::istringstream words(line);
            std::string kind, rest;
            words >> kind;
            if (kind.empty() || kind[0] == '#') continue;
            if (kind == "most") {
                Counts counts{};
                Like like;
                for (int& count : counts) words >> count;
                words >> like.layers;
                std::getline(words >> std::ws, rest);
                const auto state = std::find_if(StateNames.begin(), StateNames.end(),
                                                [&](const char* name) { return rest.starts_with(name); });
                if (!words || named != AskedCount || state == StateNames.end()) wrong(line);
                like.state       = State(state - StateNames.begin());
                file.likes[like] = counts;
                continue;
            }
            long long number = 0;
            if (kind == "table" || kind == "left" || kind == "piece") words >> number;
            std::getline(words >> std::ws, rest);
            if (kind == "style")
                file.choice.style = names_in(rest);
            else if (kind == "character")
                file.choice.character = names_in(rest);
            else if (kind == "characters")
                file.choice.own = names_in(rest);
            else if (kind == "effects")
                file.choice.effects = names_in(rest);
            else if (kind == "changes")
                file.choice.changes = names_in(rest);
            else if (kind == "eyes")
                file.choice.eyes = names_in(rest);
            else if (kind == "count" && named < AskedCount && rest == AskedNames[named])
                ++named;
            else if (kind == "table")
                file.tables.push_back({rest, number});
            else if (kind == "left")
                file.left = number;
            else if (kind == "piece")
                file.piece = number;
            else
                wrong(line);
        }
        return file;
    }
};

std::string layers_text(unsigned layers)
{
    std::vector<std::string> names;
    for (int i = 0; i < LayerCount; ++i)
        if (layers >> i & 1) names.push_back(LayerNames[i]);
    return joined(names, " and ");
}
std::string Like::text() const
{
    return StateNames[int(state)] + (layers ? ", with " + layers_text(layers) : "");
}

// The largest of each count, and the scene that it comes from.
struct Largest {
    struct One {
        int value = 0;
        std::string where;
    };
    std::array<One, AskedCount> counts;
    One unknown;
    long pictures = 0;

    void add(const Cost& cost, const std::string& where)
    {
        ++pictures;
        for (int i = 0; i < AskedCount; ++i)
            if (cost.counts[i] > counts[i].value) counts[i] = {cost.counts[i], where};
        if (cost.unknown > unknown.value) unknown = {cost.unknown, where};
    }
    void add(const Largest& other)
    {
        pictures += other.pictures;
        for (int i = 0; i < AskedCount; ++i)
            if (other.counts[i].value > counts[i].value) counts[i] = other.counts[i];
        if (other.unknown.value > unknown.value) unknown = other.unknown;
    }
};

// One eye lives through something.
struct Scene {
    enum class Kind { Alive, Power, Effect, Fight, Change } kind;
    int eye;
    int which = 0;  // The effect by its number, or the way of a change: to the next eye or to the one before it.
    std::map<Like, Largest> likes;
    std::map<std::string, Largest> scenes;  // The same pictures, by what is played.
};

class Play {
public:
    explicit Play(Scene& scene)
        : _scene(scene), _screen(std::make_unique<EyeScreen>(scene.eye, feel::LifeSeed + unsigned(scene.eye)))
    {
        switch (scene.kind) {
            case Scene::Kind::Alive:
                // It rests like a pattern, blinks, and is left alone. In so long most eyes glow by themselves once.
                run("alive", 90.0f);
                must(_screen->life().awake(), "it never blinked");
                break;
            case Scene::Kind::Power:
                // Whatever it picks, again and again: so one effect follows another one here.
                for (float time = 0.0f; time < 60.0f; time += 0.5f)
                    _screen->cast(Effects::None), run("its power", 0.5f);
                must(_used, "it never used its power");
                break;
            case Scene::Kind::Effect: {
                // One effect alone, as the measuring firmware asks for it.
                const Effects& effects = _screen->life().effects();
                run("", 1.5f);
                _screen->cast(int8_t(scene.which));
                run(std::string("effect ") + effects[scene.which].name(), 9.0f);
                must(_used, "it never showed the effect");
                break;
            }
            case Scene::Kind::Fight:
                // Or whatever its character does instead: who is not moved by the shaking is counted so.
                run("", 1.5f);
                _screen->shake(Shaken);
                run(fights() ? "a fight" : "shaken", 4.0f);
                must(_screen->life().fighting() || !fights(), "it did not fight");
                _screen->shake(0.0f);
                run(fights() ? "a fight" : "shaken", 6.0f);
                break;
            case Scene::Kind::Change:
                // From an eye at rest, and out of its life, with the lids still there.
                run("", 1.0f);
                change();
                run("", 7.0f);
                change();
                break;
        }
    }

private:
    Scene& _scene;
    std::unique_ptr<EyeScreen> _screen;
    CostMeter _meter;
    uint32_t _now = 0;
    bool _used    = false;  // An effect of the power has been in a picture.

    // Whether the eye fights when it is shaken so hard, for weak shaking and for hard.
    static constexpr float Shaken = 0.8f;
    bool fights() const
    {
        const Habits& habits = _screen->life().habits();
        const bool hard      = habits.on_shake_hard == Shake::Fight || habits.on_shake_hard == Shake::AsWeak;
        return habits.on_shake == Shake::Fight && hard && habits.fight_from <= Shaken;
    }
    // A scene in which nothing happens would be a cheap one.
    void must(bool happened, const char* what) const
    {
        if (!happened) std::printf("%s: %s\n", design_file(_scene.eye), what), std::exit(1);
    }
    // A scene without a name is only the way to the next one.
    void run(const std::string& name, float seconds)
    {
        for (int i = int(seconds / Refresh); i > 0; --i) {
            _screen->touch(false, 0, 0, _now += 17);  // No finger: the app says so for every picture.
            const Cost cost = _meter.picture(*_screen, Refresh);
            _used           = _used || _screen->life().effects().busy();
            if (name.empty()) continue;
            const Pose pose = _screen->life().pose();
            // At rest its lids stand as its style says, and it looks at you.
            const Style& style      = styles::of(designs()[_screen->current()]);
            const bool rests        = std::fabs(pose.upper - style.upper_rest) < 0.02f &&
                                      std::fabs(pose.lower - style.lower_rest) < 0.02f && pose.glare < 0.02f &&
                                      std::hypot(pose.look.x, pose.look.y) < 0.1f;
            const State state       = _screen->figure().changing() ? State::Change : rests ? State::Rest : State::Alive;
            const std::string where = design_file(_screen->current()) + (", " + name);
            _scene.likes[{state, cost.layers}].add(cost, where);
            _scene.scenes[name].add(cost, where);
        }
    }
    void change()
    {
        static const std::vector<std::string> names = names_in(COST_TEXT(EYES_CHANGES));
        const int count = int(designs().size()), to = (_screen->current() + _scene.which + count) % count;
        const int place = changes::Roster::place(changes::between(designs()[_screen->current()], designs()[to]).change);
        _screen->step(_scene.which);
        run("change " + (place < 0 ? "in place of a turn" : names[place]), 1.3f);
    }
};

std::vector<Table> asked;  // For the fast memory, in the order in which it is asked.
std::vector<const void*> places;

// The tables that a screen puts into the fast memory. All of them are found: also one that EyeScreen::parts() forgets.
std::vector<Table> tables()
{
    fast_asked = [](void* memory, std::size_t bytes) {
        asked.push_back({"", (long long)(bytes)});
        places.push_back(memory);
    };
    const auto screen = std::make_unique<EyeScreen>(0);
    fast_asked        = nullptr;
    screen->parts([](const char* name, const void* part) {
        const auto at = std::find(places.begin(), places.end(), part);
        if (at != places.end()) asked[at - places.begin()].name = name;
    });
    for (Table& table : asked)
        if (table.name.empty()) table.name = "(not named in EyeScreen::parts())";
    return asked;
}

void write(const std::string& path, const Measured& old, const std::map<Like, Largest>& likes,
           const std::vector<Table>& tables)
{
    std::ifstream before(path);
    std::string text;
    // The words at the top stay.
    for (std::string line; std::getline(before, line) && !line.empty() && line[0] == '#';) text += line + "\n";
    before.close();
    std::ofstream file(path);
    const Choice choice = Choice::built();
    file << text << "\nstyle " << joined(choice.style) << "\ncharacter " << joined(choice.character)
         << (choice.own.empty() ? "" : "\ncharacters " + joined(choice.own)) << "\neffects " << joined(choice.effects)
         << "\nchanges " << joined(choice.changes) << "\neyes " << joined(choice.eyes) << "\n\n";
    for (const char* const name : AskedNames) file << "count " << name << "\n";
    file << "\n# The largest of each count in pictures that are alike, in the order of the lines above, and what they "
            "are like.\n";
    for (const auto& [like, largest] : likes) {
        file << "most";
        for (const auto& one : largest.counts) file << " " << one.value;
        file << " " << like.layers << " " << like.text() << "\n";
    }
    file << "\n# Bytes of the fast memory, as the computer counts them: a pointer is larger there than on the watch.\n";
    for (const Table& table : tables) file << "table " << table.bytes << " " << table.name << "\n";
    file << "left " << old.left << "\npiece " << old.piece << "\n";
    std::printf("written: %s\n", path.c_str());
}

std::string percent(double value, double of)
{
    char text[32];
    std::snprintf(text, sizeof text, "%.0f %%", 100.0 * value / of);
    return of > 0.0 ? text : value > 0.0 ? "new" : "-";
}

// The largest of one or more scenes beside those of the default.
void print(const Largest& largest, const Counts& its)
{
    std::printf("%-42s %9s %9s %7s  %s\n", "the largest in one picture", "here", "default", "", "where");
    for (int i = 0; i < AskedCount; ++i) {
        const auto& one = largest.counts[i];
        std::printf("%-42s %9s %9s %7s  %s\n", AskedNames[i], with_commas(one.value).c_str(),
                    with_commas(its[i]).c_str(), percent(one.value, its[i]).c_str(), one.where.c_str());
    }
}

// The tables beside those of the default, and a sentence for each that is larger.
void compare(const std::vector<Table>& tables, const Measured& measured, std::vector<std::string>& beyond)
{
    std::printf("\n%-42s %9s %9s\n", "bytes of the fast memory", "here", "default");
    long long sum = 0, its_sum = 0;
    for (const Table& table : measured.tables) its_sum += table.bytes;
    for (const Table& table : tables) {
        const auto its      = std::find_if(measured.tables.begin(), measured.tables.end(),
                                           [&](const Table& t) { return t.name == table.name; });
        const long long was = its == measured.tables.end() ? 0 : its->bytes;
        sum += table.bytes;
        std::printf("%-42s %9s %9s\n", table.name.c_str(), with_commas(table.bytes).c_str(), with_commas(was).c_str());
        if (was == 0) {
            beyond.push_back("the table \"" + table.name + "\" is new and takes " + with_commas(table.bytes) +
                             " bytes of the fast memory" +
                             (table.bytes > measured.piece ? ": the watch has no free piece as large as that" : ""));
        } else if (table.bytes > was * Same) {
            beyond.push_back("the table \"" + table.name + "\" takes " + with_commas(table.bytes) +
                             " bytes of the fast memory, " + with_commas(table.bytes - was) +
                             " more than that of the default");
        }
    }
    std::printf("%-42s %9s %9s\n", "all of them", with_commas(sum).c_str(), with_commas(its_sum).c_str());
    std::printf("With the tables of the default in it the watch has %s bytes left, the largest piece %s.\n\n",
                with_commas(measured.left).c_str(), with_commas(measured.piece).c_str());
    if (sum <= its_sum * Same) return;
    beyond.push_back(
        "all tables together take " + with_commas(sum - its_sum) +
        " bytes more than those of the default, and the watch has " + with_commas(measured.left) + " left" +
        std::string(sum - its_sum > measured.left ? ": there may be no room for them" : "") +
        ". What stays free the build of the firmware counts: tools/fast_memory.py. Whether each finds a piece that is "
        "large enough, only the log of a watch can say");
}

// A sentence for each count that goes beyond the default: beyond every picture of it, or beyond those that are alike.
void compare(const std::map<Like, Largest>& likes, const Measured& measured, double same,
             std::vector<std::string>& beyond)
{
    struct More {
        Like like;
        const Largest::One* one;
        int was;
        double times() const
        {
            return was > 0 ? double(one->value) / was : 1e9;
        }
        std::string text() const
        {
            return was > 0 ? percent(one->value - was, was) + " more than" : "and none in";
        }
    };
    const Counts most = measured.largest();
    for (int i = 0; i < AskedCount; ++i) {
        std::vector<More> more;
        for (const auto& [like, largest] : likes) {
            const int was = measured.beside(like)[i];
            if (largest.counts[i].value > was * same) more.push_back({like, &largest.counts[i], was});
        }
        if (more.empty()) continue;
        // The one that is furthest beyond its like. But first the heaviest of all, if no picture of the default is as
        // heavy.
        std::stable_sort(more.begin(), more.end(), [](const More& a, const More& b) { return a.times() > b.times(); });
        const auto heaviest = std::max_element(
            more.begin(), more.end(), [](const More& a, const More& b) { return a.one->value < b.one->value; });
        const bool all = heaviest->one->value > most[i] * same;
        if (all) std::rotate(more.begin(), heaviest, heaviest + 1), more[0].was = most[i];
        const More& first = more[0];
        std::string text =
            first.like.text() + " (" + first.one->where + "): " + with_commas(first.one->value) + " " + AskedNames[i] +
            ", " + first.text() +
            (all ? " the heaviest measured picture of the default" : " a picture of the default that is alike") +
            (first.was > 0 ? " (" + with_commas(first.was) + ")" : "");
        std::vector<std::string> others;
        for (std::size_t k = 1; k < more.size() && k < 4; ++k)
            others.push_back(more[k].like.text() +
                             (more[k].was > 0 ? " " + percent(more[k].one->value - more[k].was, more[k].was) : ""));
        if (!others.empty()) text += ". Also more than its like: " + joined(others, "; ");
        beyond.push_back(text);
    }
    Largest::One unknown;
    for (const auto& [like, largest] : likes) {
        // Two things laid over the eye at once, unless the default has a picture with these and maybe more.
        const auto has = [layers = like.layers](const auto& its) { return (its.first.layers & layers) == layers; };
        if ((like.layers & (like.layers - 1)) != 0 && std::none_of(measured.likes.begin(), measured.likes.end(), has))
            beyond.push_back(layers_text(like.layers) + " in one picture (" + largest.counts[int(Asked::Lit)].where +
                             "), which the default never has");
        if (largest.unknown.value > unknown.value) unknown = largest.unknown;
    }
    // This is no matter of the choice: the drawing can do something that is not counted yet.
    if (unknown.value > 0)
        beyond.push_back(unknown.where + ": " + with_commas(unknown.value) +
                         " pixels are lit that no count of this sheet knows. " +
                         "Something new is drawn: give it a count in eye_cost.h");
}

// What an eye asks for while it is calm decides whether it can have 59 pictures a second at all: its heavy scenes may
// have 30 by the line EYES_AT_30 of the pack. The paint on the skin is what makes a calm picture dear. Says which eyes
// have an even 30, and which may need it.
void calm(const std::vector<Scene>& plays)
{
    // So many painted pixels a watch has drawn in time in every calm picture, with 3 ms left: the eye sennin on 28
    // December 2026. The eye muzan, with a third more of them, was late now and then on the same day.
    constexpr int InTime = 24000;
    for (const Scene& play : plays) {
        if (play.kind != Scene::Kind::Alive) continue;
        const char* const eye = design_file(play.eye);
        if (styles::of(designs()[play.eye]).even_30) {
            std::printf("%s has 30 pictures a second in all that it does: its style says Even30.\n", eye);
            continue;
        }
        int painted = 0;
        for (const auto& [like, largest] : play.likes)
            if (like.layers == 0) painted = std::max(painted, largest.counts[int(Asked::Painted)].value);
        if (painted > InTime)
            std::printf(
                "%s has %s painted pixels in a calm picture, and no watch has drawn more than %s in time at 59. If "
                "its calm pictures are late, its style says Even30 = true: \"An eye at an even 30\" in "
                "main/apps/app_eyes/packs/README.md.\n",
                eye, with_commas(painted).c_str(), with_commas(InTime).c_str());
    }
}

}  // namespace

int main(int argc, char** argv)
{
    const std::string path = COST_MEASURED;
    const bool writes      = argc > 1 && std::strcmp(argv[1], "write") == 0,
               by_scene    = argc > 1 && std::strcmp(argv[1], "scenes") == 0;
    if (argc > 1 && !writes && !by_scene) return std::printf("%s [scenes | write]\n", argv[0]), 1;
    const std::vector<Table> tables = ::tables();

    const int eyes = int(designs().size());
    const Effects effects;
    std::vector<Scene> plays;
    for (int eye = 0; eye < eyes; ++eye) {
        plays.push_back({Scene::Kind::Alive, eye, 0, {}, {}});
        // An eye without an effect that it can show has no power: a tap only makes it look, and it is alive for long
        // enough to be seen. The list of a character that is made for one eye may have nothing that another can show.
        const size_t before = plays.size();
        for (int effect = 0; effect < Effects::Count; ++effect)
            if (effects.shows(effect, designs()[eye])) plays.push_back({Scene::Kind::Effect, eye, effect, {}, {}});
        if (plays.size() > before) plays.push_back({Scene::Kind::Power, eye, 0, {}, {}});
        plays.push_back({Scene::Kind::Fight, eye, 0, {}, {}});
        if (eyes > 1)
            plays.push_back({Scene::Kind::Change, eye, 1, {}, {}}),
                plays.push_back({Scene::Kind::Change, eye, -1, {}, {}});
    }
    each_case(plays, [](Scene& scene) { Play play(scene); });
    Largest all;
    std::map<Like, Largest> likes;
    std::map<std::string, Largest> scenes;
    for (const Scene& play : plays) {
        for (const auto& [like, largest] : play.likes) all.add(largest), likes[like].add(largest);
        for (const auto& [name, largest] : play.scenes) scenes[name].add(largest);
    }

    const Measured measured = Measured::read(path, !writes);
    if (writes) return write(path, measured, likes, tables), 0;
    const Choice choice    = Choice::built();
    const bool is_default  = choice.is_default(measured.choice);
    const std::string mine = choice.beside(measured.choice);
    if (by_scene) {
        for (const auto& [name, largest] : scenes)
            std::printf("[%s, beside the largest of all]\n", name.c_str()), print(largest, measured.largest()),
                std::puts("");
        for (const auto& [like, largest] : likes)
            std::printf("[%s, beside its like]\n", like.text().c_str()), print(largest, measured.beside(like)),
                std::puts("");
    }
    std::printf("What %s asks of the drawing, in %s pictures of %d eyes\n\n", mine.c_str(),
                with_commas(all.pictures).c_str(), eyes);
    print(all, measured.largest());
    calm(plays);
    std::vector<std::string> beyond;
    compare(tables, measured, beyond);
    compare(likes, measured, mine == "the default" ? Same : Told, beyond);

    if (beyond.empty()) return std::puts("Nothing here goes beyond the watch as it comes."), 0;
    for (const std::string& sentence : beyond) std::printf("%s, %s.\n", mine.c_str(), sentence.c_str());
    if (is_default) {
        std::puts("\nEvery watch gets this, and no watch has measured it.");
        std::puts("What to do: \"What a part costs\" in main/apps/app_eyes/README.md.");
        return 1;
    }
    std::puts("\nThis is not the default, so nothing fails. But nobody has measured whether its pictures are in time:");
    std::puts("say so in your pull request, and the choice is tried on a watch.");
    return 0;
}
