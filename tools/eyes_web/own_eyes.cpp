/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The table of the repository is read here as text, and gets other names for its two functions. So nothing of the
// engine is changed, and the drawings that no pack names can be reached as well.
#define designs baked_designs
#define design_file baked_design_file
#include "packs/eye_designs.cpp"
#undef designs
#undef design_file

namespace eyes {

std::span<const EyeDesign> designs();
const char* design_file(int index);

// EYES_SHELF is the list of the drawings: CMakeLists.txt writes it from the files of tools/eyes/patterns/.
namespace {
namespace drawn {
constexpr EyeDesign Shelf[] = {EYES_SHELF};
}
}  // namespace

}  // namespace eyes

#include "own_character.h"
#include "own_eyes.h"
#include "own_style.h"
#include "engine/kinds/habit_limits.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <utility>
#include <vector>

namespace eyes::changes {
using Every = List<EYES_EVERY_CHANGE>;
}

namespace eyes::own {

namespace {

constexpr float Degree = std::numbers::pi_v<float> / 180.0f;
constexpr float Rim    = Radius * 152.0f / 150.0f;  // As FAST in tools/eyes/bake_eyes.py: no fast turn draws more.
constexpr int Rooms    = 64;                        // For the eyes that are made, one after the other.

std::unique_ptr<Visitor> visitor;
std::span<const EyeDesign> pack_eyes()
{
    return visitor ? visitor->table.eyes() : baked_designs();
}

// The table: the pack, the rooms, and the place for small pictures.
std::vector<EyeDesign> new_table()
{
    std::vector<EyeDesign> eyes(pack_eyes().begin(), pack_eyes().end());
    eyes.resize(eyes.size() + Rooms + 1, pack_eyes().back());
    return eyes;
}
std::vector<EyeDesign>& table()
{
    static std::vector<EyeDesign> all = new_table();
    return all;
}
std::array<Made, Rooms + 1> rooms;
Made making;
// The changes that can be named by their places: those of the file, and behind them one for each room.
std::vector<OwnChange> ways(Rooms + 1);
std::array<std::string, Rooms + 1> way_names;
int next       = 0;
bool pack_only = false;

// The room of an eye that was made here, or -1.
int room_of(int eye)
{
    const int room = eye - pack_size();
    return room >= 0 && room < int(rooms.size()) ? room : -1;
}
int first_way()
{
    return int(ways.size()) - int(rooms.size());
}
// The character of an eye that was made, before anything of it was said to be another: that of its guest or of the eye
// of the file for which it stands, or nobody's.
const Habits& character_of(const Made& made)
{
    static constexpr Habits Engine{};
#ifdef EYES_CHARACTERS_LIVE
    if (const Guest* const like = guest(made.like)) return like->habits;
#endif
    if (!visitor || visitor->table.characters().empty()) return Engine;
    if (made.behaves_as < 0) return visitor->table.characters()[0].habits;
    return visitor->table.character(visitor->table.eyes()[made.behaves_as])->habits;
}
// Its name says whose it is: a file may have one that is called like it.
void put_change(int room, const std::optional<OwnChange>& change)
{
    rooms[room].change       = change;
    way_names[room]          = change ? "#" + std::to_string(room) + " " + std::string(change->name) : "";
    ways[first_way() + room] = change ? OwnChange{way_names[room], change->how} : OwnChange{};
}

int put(int room)
{
    rooms[room]                 = finished();
    rooms[room].style           = drawable(rooms[room].style);
    EyeDesign& eye              = table()[pack_size() + room];
    eye                         = rooms[room].design;
    const Habits& its           = character_of(rooms[room]);
    rooms[room].could           = its.turns != 0;
    rooms[room].habits          = rooms[room].applied(its);
    put_change(room, std::exchange(rooms[room].change, std::nullopt));
    return pack_size() + room;
}

float farthest(const std::vector<std::array<float, 2>>& points, float x, float y)
{
    float most = 0.0f;
    for (const auto& point : points) most = std::max(most, std::hypot(point[0] + x, point[1] + y));
    return most;
}

// The points of a contour around the middle of the eye, in pixels.
std::vector<std::array<float, 2>> spread(const Contour& contour)
{
    std::vector<std::array<float, 2>> points;
    const float c = std::cos(contour.angle), s = std::sin(contour.angle);
    for (int k = 0; k < PointsEach; ++k) {
        const float x = contour.radius + contour.points[2 * k] * PointUnit, y = contour.points[2 * k + 1] * PointUnit;
        points.push_back({x * c - y * s, x * s + y * c});
    }
    return points;
}

// A contour through these points, as contours_of() in tools/eyes/bake_eyes.py makes it.
Contour gather(const std::vector<std::array<float, 2>>& points, Made::Points& to)
{
    double area = 0.0, x = 0.0, y = 0.0;
    for (int k = 0; k < PointsEach; ++k) {
        const auto &a = points[k], &b = points[(k + 1) % PointsEach];
        const double cross = double(a[0]) * b[1] - double(b[0]) * a[1];
        area += cross / 2.0, x += (a[0] + b[0]) * cross, y += (a[1] + b[1]) * cross;
    }
    Contour contour{};
    if (area != 0.0) x /= 6.0 * area, y /= 6.0 * area;
    if (std::hypot(x, y) >= 8.0) contour.radius = float(std::hypot(x, y)), contour.angle = float(std::atan2(y, x));
    const float c = std::cos(contour.angle), s = std::sin(contour.angle);
    for (int k = 0; k < PointsEach; ++k) {
        const auto& p = points[k];
        to[2 * k]     = int16_t(std::lround((p[0] * c + p[1] * s - contour.radius) / PointUnit));
        to[2 * k + 1] = int16_t(std::lround((p[1] * c - p[0] * s) / PointUnit));
    }
    return contour;
}

// As colour_at() in tools/eyes/drawing.py: with the distances as a file writes them, and half a step to the even number.
Rgb mixed(const Stop& a, const Stop& b, double at)
{
    const auto exact  = [](float place) { return std::round(place * 1e4) / 1e4; };
    const double from = exact(a.at), to = exact(b.at);
    if (to <= from) return a.colour;
    const auto way = [&](int one, int other) { return uint8_t(std::nearbyint(one + (other - one) * (at - from) / (to - from))); };
    return {way(a.colour.r, b.colour.r), way(a.colour.g, b.colour.g), way(a.colour.b, b.colour.b)};
}

}  // namespace

#ifdef EYES_STYLES_LIVE
namespace {
// Below zero for an eye that lies before the table, as one of the shelf may.
int place_of(const EyeDesign& eye)
{
    return int((std::intptr_t(&eye) - std::intptr_t(table().data())) / std::intptr_t(sizeof(EyeDesign)));
}
}  // namespace
}  // namespace eyes::own
// What the engine asks for the style and the character of an eye. One of a file has those that the file gives it, or, if
// it has none, those of the engine. An eye that is made has the style of its room: so one that has changed its style wears
// another one than before.
const eyes::Style& eyes::styles::given(const EyeDesign& eye)
{
    using namespace own;
    const int at = place_of(eye), made = at - pack_size();
    if (made >= 0) return made < int(rooms.size()) ? rooms[made].style : pack_style();
    if (!visitor || at < 0) return built(eye);
    const Style* const its = visitor->table.look(visitor->table.eyes()[at]);
    return its ? *its : pack_style();
}
namespace eyes::own {
namespace {
// The place of the character of an eye among those of the file: below zero if the file has none, or shows none.
int character_in_file(const EyeDesign& eye)
{
    if (!visitor || visitor->table.characters().empty()) return -1;
    int at         = place_of(eye);
    const int made = at - pack_size();
    if (made >= 0) at = made < int(rooms.size()) ? rooms[made].behaves_as : -1;
    if (at < 0) return 0;
    return int(visitor->table.character(visitor->table.eyes()[at]) - visitor->table.characters().data());
}
}  // namespace
}  // namespace eyes::own
const eyes::Style& eyes::styles::given_pack()
{
    return own::AsPack::taken ? *own::AsPack::taken : own::pack_style();
}
const eyes::Habits& eyes::characters::given(const EyeDesign& eye)
{
    static constexpr Habits Engine{};
    const int made = own::place_of(eye) - own::pack_size();
    const bool here = made >= 0 && made < int(own::rooms.size());
    if (here) return own::rooms[made].own() ? own::rooms[made].habits : own::character_of(own::rooms[made]);
    if (made >= 0 && !own::visitor) return Engine;
    const int its = own::character_in_file(eye);
    if (its >= 0) return own::visitor->table.characters()[its].habits;
    return own::visitor ? Engine : built(eye);
}
std::span<const eyes::Listed> eyes::characters::given_list(const EyeDesign& eye, On on, Does does)
{
    // Without a character an eye of a file has every effect of it: an empty list would be none at all.
    static constexpr Listed Any[] = {{.effect = EveryEffect}};
    const bool all                = on == On::Tap && does == Does::Power;
    const int at = own::place_of(eye), its = own::character_in_file(eye);
    if (const int made = own::room_of(at); made >= 0) {
        const own::Made& one         = own::rooms[made];
        const own::Guest* const like = own::guest(one.like);
        const own::Guest* const tap  = one.tap ? own::guest(*one.tap) : nullptr;
        if (!like && its < 0 && own::visitor && !one.own()) return all ? std::span<const Listed>(Any) : std::span<const Listed>{};
        static constexpr pack::Character Nobody{};
        const pack::Character& base = like ? like->character() : its >= 0 ? own::visitor->table.characters()[its] : Nobody;
        // The lists stay where they are, in the file of the guest or of the visitor.
        return list_in(one.rows(base, tap ? tap->character().list(On::Tap, Does::Power) : std::span<const Listed>{}), on, does);
    }
    if (its >= 0) return own::visitor->table.characters()[its].list(on, does);
    if (!own::visitor) return built_list(eye, on, does);
    return all ? std::span<const Listed>(Any) : std::span<const Listed>{};
}
const eyes::Places& eyes::characters::given_ways(const EyeDesign& eye)
{
    static constexpr Places Nothing{};
    static Places own_way;
    const int made = own::room_of(own::place_of(eye));
    if (made >= 0 && own::rooms[made].change) {
        own_way       = {};
        own_way.at[0] = int8_t(changes::Roster::Count + own::first_way() + made);
        return own_way;
    }
    if (made >= 0 && !own::visitor) return Nothing;
    const int its = own::character_in_file(eye);
    if (its >= 0) return own::visitor->ways[its];
    return own::visitor ? Nothing : built_ways(eye);
}
bool eyes::stands_before(const EyeDesign& eye, const EyeDesign& other)
{
    const auto order = [](const EyeDesign& eye) {
        const int place = own::place_of(eye), made = own::room_of(place);
        return made >= 0 && own::rooms[made].order >= 0 ? own::rooms[made].order : place;
    };
    const int one = order(eye), two = order(other);
    return one != two ? one < two : &eye < &other;
}
namespace eyes::own {
#endif

void visit(std::unique_ptr<Visitor> next_one)
{
#ifdef EYES_CHARACTERS_LIVE
    forget_guests();
#endif
    std::swap(visitor, next_one);
    // The effects and the changes of the build look their words up in those of the file, which brings effects of its own.
    if (visitor) {
        take_words({visitor->table.words().kinds, visitor->table.words().tags});
        take_effects(visitor->table.effects(), visitor->table.has_effects());
        const auto& its = visitor->table.changes();
        const ChangesOfFile brought{its.changes, its.common};
        take_changes(&brought);
        ways.assign(its.changes.begin(), its.changes.end());
#ifdef EYES_CHARACTERS_LIVE
        for (const pack::Character& one : visitor->table.characters()) {
            visitor->ways.push_back(places_given(one.changes));
        }
#endif
    } else {
        take_words(BuildWords);
        take_effects({}, false);
        take_changes(nullptr);
        ways.clear();
    }
    ways.resize(ways.size() + rooms.size());
    changes::Every::take_words(words_taken());
    meet(0, 0);
    table() = new_table();
    for (Made& made : rooms) made = {};
    making = {};
    next   = 0;
}
int pack_size()
{
    return int(pack_eyes().size());
}
int pack_first()
{
    return visitor ? visitor->table.first() : FirstEye;
}
const Style& pack_style()
{
    static constexpr Style Engine{};
    if (!visitor) return styles::All[0];
    return visitor->table.looks().empty() ? Engine : visitor->table.looks()[0];
}
void only_pack(bool only)
{
    pack_only = only;
}

int shelf_size()
{
    return int(std::size(drawn::Shelf)) + (visitor ? pack_size() : 0);
}
const EyeDesign& shelf(int eye)
{
    const int own = int(std::size(drawn::Shelf));
    return eye < own ? drawn::Shelf[eye] : pack_eyes()[eye - own];
}
const char* shelf_file(int eye)
{
    static constexpr auto Names = [] {
        std::array<FileName, names_in(EYES_TEXT(EYES_SHELF))> names{};
        for (int i = 0; i < int(names.size()); ++i) {
            const std::string_view name = name_in(EYES_TEXT(EYES_SHELF), i);
            std::copy(name.begin(), name.end(), names[i].begin());
        }
        return names;
    }();
    if (eye < int(Names.size())) return Names[eye].data();
    static std::string name;
    return (name = "file/" + visitor->ids[eye - Names.size()]).c_str();
}
int pieces(int eye)
{
    int count = 0;
    for (const Contour& contour : shelf(eye).contours) count += !contour.hole;
    return count;
}
std::span<const Contour> piece(int eye, int number)
{
    const auto all = shelf(eye).contours;
    std::size_t from = 0;
    for (; from < all.size(); ++from)
        if (!all[from].hole && number-- == 0) break;
    std::size_t to = from + 1;
    while (to < all.size() && all[to].hole) ++to;
    return from < all.size() ? all.subspan(from, to - from) : all.first(0);
}

void begin(uint8_t kind, bool white, uint16_t tags, float pupil, float core_in, float core_out)
{
    making = {};
    making.style = pack_style();
    making.points.reserve(MostOutlines);  // The contours point into it.
    making.design.kind = kind, making.design.white = white, making.design.tags = tags;
    making.design.pupil   = pupil * Radius;
    making.design.core_in = core_in * Radius, making.design.core_out = core_out * Radius;
}
void colour(float at, Rgb colour)
{
    making.stops.push_back({at, colour});
}
void ring(float radius, float width, float strength)
{
    making.rings.push_back({radius * Radius, width * Radius, strength});
}
void stand(int upright)
{
    making.design.upright = uint8_t(upright);
}
Style& style()
{
    return making.style;
}
void behave_as(int eye)
{
    making.behaves_as = eye < pack_size() ? eye : -1;
}
void be_like(int guest)
{
    making.like = guest;
}
void stay()
{
    making.stays = true;
}
void behave(int number, double value)
{
    auto& all     = making.numbers;
    const auto at = std::lower_bound(all.begin(), all.end(), std::pair{number, -HUGE_VAL});
    if (at != all.end() && at->first == number)
        at->second = value;
    else
        all.insert(at, {number, value});
}
void answer(On on, Does does)
{
    making.answers[on] = does;
}
void tap_shows(int guest)
{
    making.tap = guest;
}
Habits Made::applied(Habits to) const
{
    if (stays) to.turns = 0;
    for (const auto& [number, value] : numbers) write_number(to, number, value);
    for (const auto& [on, does] : answers) to[on] = does;
#ifdef EYES_CHARACTERS_LIVE
    if (tap) to[On::Tap] = guest(*tap) ? Does::Power : Does::Look;
#endif
    return to;
}
std::vector<Row> Made::rows(const pack::Character& base, std::span<const Listed> shows) const
{
    const std::vector<Row> its = pack::rows_of(base);
    // A list that the character has for this answer at another event, that of the tap before the others.
    const auto other = [&](Does does) {
        std::span<const Listed> list = list_in(its, On::Tap, does);
        for (const Row& row : its)
            if (list.empty() && row.does == does) list = row.effects;
        return list;
    };
    const Habits to = applied(base.habits);
    std::vector<Row> rows;
    for (int i = 0; i < EventCount; ++i) {
        const On on = On(i);
        if (answers.contains(on) || (tap && on == On::Tap)) {
            rows.push_back({on, to[on], other(to[on])});
        } else {
            for (const Row& row : its)
                if (row.on == on) rows.push_back(row);
        }
    }
    if (tap)
        for (Row& row : rows)
            if (row.does == Does::Power) row.effects = shows;
    return rows;
}
Habits behaviour()
{
    return making.applied(character_of(making));
}
const char* behaviour_wrong()
{
    const Habits its = behaviour();
    return broken(its);
}
bool could_turn(int eye)
{
    const int made = eye - pack_size();
    return made >= 0 && made < int(rooms.size()) ? rooms[made].could : characters::of(designs()[eye]).turns != 0;
}
void order(int place)
{
    making.order = place;
}

int every_change()
{
    return changes::Every::Count;
}
const char* change_name(int which)
{
    static std::string name;
    name = name_in(EYES_TEXT(EYES_EVERY_CHANGE), which);
    return name.c_str();
}
const OwnChange& change_of(int which)
{
    static OwnChange change;
    change = {name_in(EYES_TEXT(EYES_EVERY_CHANGE), which), *changes::Every::All[which]};
    return change;
}
void change(int which, const Numbers& numbers)
{
    OwnChange own    = change_of(which);
    const auto other = [](float& number, float value, float unit = 1.0f) {
        if (value >= 0.0f) number = value * unit;
    };
    other(own.how.pace, numbers.pace), other(own.how.turn, numbers.turn, Degree);
    other(own.how.bounce, numbers.bounce), other(own.how.flare, numbers.flare);
    if (numbers.dark > 0.0f && own.how.dark == 0.0f) {
        // It gets dark in the middle of the way, as Kindle does it.
        own.how.darkened = {0.42f, 0.55f};
        if (own.how.dissolve == 0.0f) own.how.dissolve = 0.40f;
    }
    other(own.how.dark, numbers.dark);
    making.change = own;
}
const char* change_wrong()
{
    if (!making.change) return nullptr;
    if (const char* const wrong = limits::wrong(making.change->how)) return wrong;
    return limits::too_long(making.change->how) ? "a change is at rest after 4 seconds at most" : nullptr;
}
float change_seconds()
{
    return making.change ? limits::seconds(making.change->how) : 0.0f;
}
void change_now(int eye)
{
    if (const int room = room_of(eye); room >= 0) put_change(room, making.change);
}
#ifdef EYES_CHARACTERS_LIVE
void meet(int from, int to)
{
    taken::changes.changes = ways;
    taken::changes.given   = visitor || from >= pack_size() || to >= pack_size();
}
Met met(int eye, int other)
{
    meet(eye, other);
    const EyeDesign &one = table()[eye], &two = table()[other];
    const std::string_view name = changes::name_of(changes::between(one, two).change);
    const auto named            = [&](const EyeDesign& by) {
        const auto& at = characters::ways_of(by).at;
        return !name.empty() && std::any_of(at.begin(), at.end(), [&](int place) {
            if (place == Places::None) return false;
            const int own = place - changes::Roster::Count;
            return name == (own < 0 ? name_in(EYES_TEXT(EYES_CHANGES), place) : ways[own].name);
        });
    };
    const std::size_t plain = !name.empty() && name[0] == '#' ? name.find(' ') + 1 : 0;
    return {std::string(name.substr(plain)), named(one) ? Met::Mine : named(two) ? Met::Theirs : Met::Nobody};
}
#else
void meet(int, int)
{
}
Met met(int, int)
{
    return {};
}
#endif
bool can_change(int which, int eye, int other)
{
    const EyeDesign &one = table()[eye], &two = table()[other];
    return changes::Every::named(which, one, two, characters::both_turn(one, two)) != Way::None;
}
std::string changes_of(int eye)
{
    std::string all;
    if constexpr (characters::NameWays)
        for (const int place : characters::ways_of(table()[eye]).at) {
            if (place == Places::None) break;
            const int own = place - changes::Roster::Count;
            all += (all.empty() ? "" : " ") +
                   std::string(own < 0 ? name_in(EYES_TEXT(EYES_CHANGES), place) : ways[own].name);
        }
    return all;
}

float shape(int eye, int number, int times, float out, float turn, bool pupil)
{
    const auto contours = piece(eye, number);
    int used            = 0;
    for (const Contour& contour : making.contours) used += contour.repeat;
    times = contours.empty() ? 0 : std::min(times, (MostOutlines - used) / int(contours.size()));
    if (times < 1) return 0.0f;
    // A piece that is the pupil is one outline, or has it as its only hole.
    const auto opens = [&](std::size_t i) {
        return pupil && times == 1 && contours.size() <= 2 && i + 1 == contours.size();
    };
    if (out == 0.0f && turn == 0.0f) {
        // The same outline as that of the eye it comes from: by that the engine knows eyes that belong together.
        for (std::size_t i = 0; i < contours.size(); ++i) {
            Contour contour = contours[i];
            contour.repeat  = uint8_t(times);
            contour.pupil   = opens(i);
            contour.ink     = 0;  // The editor has no inks yet: every shape of an own eye is black.
            making.contours.push_back(contour);
        }
        return 0.0f;
    }
    std::vector<std::vector<std::array<float, 2>>> outlines;
    for (const Contour& contour : contours) outlines.push_back(spread(contour));
    // Outward is where the middle of the piece lies.
    const float x = std::cos(contours[0].angle) * Radius, y = std::sin(contours[0].angle) * Radius;
    const float most = std::max(Rim, farthest(outlines[0], 0.0f, 0.0f));
    if (farthest(outlines[0], out * x, out * y) > most) {
        float in = 0.0f;
        for (int i = 0; i < 20; ++i) {
            const float middle = (in + out) / 2.0f;
            (farthest(outlines[0], middle * x, middle * y) > most ? out : in) = middle;
        }
        out = std::trunc(in * 1000.0f) / 1000.0f;  // As fine as the page and the files write it.
    }
    const float c = std::cos(turn * Degree), s = std::sin(turn * Degree);
    for (std::size_t i = 0; i < outlines.size(); ++i) {
        for (auto& point : outlines[i]) {
            const float px = point[0] + out * x, py = point[1] + out * y;
            point = {px * c - py * s, px * s + py * c};
        }
        Contour contour = gather(outlines[i], making.points.emplace_back());
        contour.points  = making.points.back().data();
        contour.repeat  = uint8_t(times);
        contour.hole    = contours[i].hole;
        contour.pupil   = opens(i);
        making.contours.push_back(contour);
    }
    return out;
}

namespace {
// The three colours that an eye has at the distances where the engine wants them. With just these it has no stops.
void finish()
{
    auto& stops = making.stops;
    std::stable_sort(stops.begin(), stops.end(), [](const Stop& a, const Stop& b) { return a.at < b.at; });
    if (stops.empty()) stops.push_back({0.0f, {}});
    const auto at = [&](double place) {
        if (place <= stops.front().at) return stops.front().colour;
        for (std::size_t i = 1; i < stops.size(); ++i)
            if (float(place) <= stops[i].at) return mixed(stops[i - 1], stops[i], place);
        return stops.back().colour;
    };
    constexpr double Middle = 0.55;  // MIDDLE_AT in tools/eyes/drawing.py.
    making.design.inner = at(0.0), making.design.middle = at(Middle), making.design.outer = at(1.0);
    if (stops.size() == 3 && stops[0].at == 0.0f && stops[1].at == float(Middle) && stops[2].at == 1.0f) stops.clear();
}
}  // namespace

Made finished()
{
    finish();
    Made made     = std::move(making);
    making        = {};
    EyeDesign& to = made.design;
    to.name       = "own";
    to.contours   = made.contours;
    to.rings      = made.rings;
    to.stops      = made.stops;
    return made;
}
int place()
{
    const int room = next;
    next           = (next + 1) % Rooms;
    // What was shown long ago is no eye of this table any more.
    table()[pack_size() + (room + Rooms - 2) % Rooms] = pack_eyes().back();
    return put(room);
}
int place_still()
{
    return put(Rooms);
}

}  // namespace eyes::own

namespace eyes {

std::span<const EyeDesign> designs()
{
    return std::span<const EyeDesign>(own::table()).first(own::pack_only ? own::pack_size() : own::table().size());
}
const char* design_file(int index)
{
    if (index >= own::pack_size()) return "own";
    return own::visitor ? own::visitor->ids[index].c_str() : baked_design_file(index);
}

}  // namespace eyes
