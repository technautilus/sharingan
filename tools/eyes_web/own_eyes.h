/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Eyes that come while the engine runs. The engine asks for its eyes through designs() alone, so the page brings a
// table of its own: first the eyes of the pack as they are, or those of the file of a visitor in their place, then room
// for eyes that somebody makes.
//
// Lengths are in radii of the iris and angles in degrees here, as in the file of an eye (page/own.js), and not in the
// pixels of one screen.
#pragma once
#include "engine.h"
#include "engine/pack/table.h"
#include <array>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace eyes::own {

// The file of a pack that takes the place of the pack of the build. The table reads the bytes, and lies in the room.
struct Visitor {
    std::vector<uint32_t> bytes;
    std::vector<pack::Eye> room;
    pack::Table table;
    std::vector<std::string> ids;
    // The changes that each character names for itself, by their places in this build and in the file: visit() looks them
    // up.
    std::vector<Places> ways;
};
// From here on its eyes are the first of designs(), and with nothing those of the build are. No eye may be on a screen
// while this is called: the one that was there is gone.
void visit(std::unique_ptr<Visitor> visitor);

// How many eyes the pack has, or the file: they are the first of designs(). And which one the watch begins with.
int pack_size();
int pack_first();
// The style that the pack gives its eyes, or the file: its first one, or without any that of the engine. What is said of
// an eye that is made here is said beside it.
const Style& pack_style();
/**
 * @brief While one lives, the engine takes this style for that of the pack, and the pattern has its size. For what is
 * asked of a file before it is shown. No eye is drawn meanwhile.
 */
class AsPack {
public:
    explicit AsPack(const Style& style) : _before(taken)
    {
        taken = &style;
    }
    ~AsPack()
    {
        taken = _before;
    }
    AsPack(const AsPack&)            = delete;
    AsPack& operator=(const AsPack&) = delete;

    static inline const Style* taken = nullptr;

private:
    const Style* _before;
};
// Whether designs() has only these for now.
void only_pack(bool only);

// The shelf: every eye that is drawn in the repository, whatever the pack names, and its black pieces. A piece is one
// outline with the holes in it. Shapes of an eye that consist of several outlines are several pieces. While a file is
// shown its eyes stand behind them, each with "file/" before its id: so an eye of a file can be changed like any other.
int shelf_size();
const EyeDesign& shelf(int eye);
const char* shelf_file(int eye);
int pieces(int eye);
// The contours of a piece.
std::span<const Contour> piece(int eye, int number);

// Makes one eye: begin(), then its parts, then place().
// The first three are what the eye is, as in EyeDesign: its place among the kinds of the pack, whether it has a white, and
// the bits of its tags.
void begin(uint8_t kind, bool white, uint16_t tags, float pupil, float core_in, float core_out);
void colour(float at, Rgb colour);
void ring(float radius, float width, float strength);
// How the pattern stands: the last line of EyeDesign. Without this it is free.
void stand(int upright);
// Its style, to be changed until the eye has its place: begin() gives it that of the pack (own_style.h).
Style& style();
// It stands for this eye of the file, and behaves as that one does.
void behave_as(int eye);
// It has the character of this guest (own_character.h). Without this, and if it stands for no eye of a file, it is
// nobody: it has the numbers of the engine and no effect, as characters/plain.h says.
void be_like(int guest);
// Its character is that one, but for its number Turns: nothing turns its pattern.
void stay();
// And but for this number of it, by its number in the table of engine/kinds/habits.h.
void behave(int number, double value);
// And but for what it does at this event.
void answer(On on, Does does);
// A tap shows what is on the list of this guest and not what is on the one of its character: below zero nothing.
void tap_shows(int guest);
// Its character with all that was said of it here: that of the eye that is being made. And the first rule of the reader
// that it breaks (engine/kinds/habit_limits.h), or nullptr.
Habits behaviour();
const char* behaviour_wrong();
// Whether the character of an eye lets its pattern turn, stay() aside.
bool could_turn(int eye);
// It stands at this place of the list, whatever its place in the table is: of two eyes of one kind the one that stands
// first is the lesser, and its change is asked first. Without this it stands where it is put.
void order(int place);

// Its own change into the next eye and back: one of all that there are in changes/, whatever the pack names, with some
// other numbers. Without one an eye that is made here has the quiet one, as a file that says nothing gives it, and an
// eye of a file has what its character there says.
struct Numbers {
    float pace, turn, bounce, flare, dark;  // As in Change, but for the turn, which is in degrees.
};
int every_change();
const char* change_name(int which);
const OwnChange& change_of(int which);
// Below zero a number stays as it is in that change.
void change(int which, const Numbers& numbers);
// What the check of a file would say of the change of the eye that is being made, or nullptr; and how long it takes.
const char* change_wrong();
float change_seconds();
// Gives that change to an eye that is on the screen already, and nothing else.
void change_now(int eye);
// Two eyes will be shown one after the other. A pack has its changes compiled, with their rules. As soon as one of the
// two was made here, they get what a file would give them.
void meet(int from, int to);
// Whether two eyes can have a change, if one of them names it.
bool can_change(int which, int eye, int other);
// What two eyes get: the name of the change, "" for the quiet one, and whether the first one has named it, or the
// other.
struct Met {
    std::string name;
    enum { Nobody, Mine, Theirs } whose;
};
Met met(int eye, int other);
// The changes that an eye names, in the order in which they are asked.
std::string changes_of(int eye);

// A piece of the shelf, so many times around, moved outward from where it is drawn, and turned clockwise around the
// middle. It never goes further beyond the rim than a fast turn can draw. Returns how far it was moved.
float shape(int eye, int number, int times, float out, float turn, bool pupil);
// All shapes of an eye together have room for so many outlines, each counted as often as it goes around.
inline constexpr int MostOutlines = EyeFigure::MaxShapes;

// The eye that was made, with all that it points to. What it points to stays where it is when this is moved.
struct Made {
    using Points = std::array<int16_t, 2 * PointsEach>;
    std::vector<Points> points;
    std::vector<Contour> contours;
    std::vector<Ring> rings;
    std::vector<Stop> stops;
    EyeDesign design{};
    Style style{};
    int behaves_as = -1;  // This eye of the file.
    int like       = -1;  // This guest.
    bool stays     = false;
    bool could     = false;  // What could_turn() says of it, once it has its place.
    Habits habits{};         // Its own character, if anything of it is not that of the one it is like.
    std::vector<std::pair<int, double>> numbers;  // Those that are others, in the order of the table.
    std::map<On, Does> answers;                   // The same for what it does at an event.
    std::optional<int> tap;                       // This guest has the list of what a tap shows.
    bool own() const
    {
        return stays || !numbers.empty() || !answers.empty() || tap;
    }
    Habits applied(Habits to) const;  // Such a character with what is another here.
    // The rows of such a character with the answers that are others here, and with the list of the tap, if this eye has
    // one of its own: every power that it uses shows that.
    std::vector<Row> rows(const pack::Character& base, std::span<const Listed> shows) const;
    int order = -1;          // Its place in the list, if it is not that in the table.
    std::optional<OwnChange> change;
};
Made finished();

// Puts the eye that was made into the table and returns its place there. Each gets another place, so that the engine
// sees that it is another eye. The two last ones stay as they are.
int place();
// The same in one place that is only for small pictures: nothing on the screen may show it.
int place_still();

}  // namespace eyes::own
