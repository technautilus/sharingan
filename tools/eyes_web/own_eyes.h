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
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace eyes::own {

// The file of a pack that takes the place of the pack of the build. The table reads the bytes, and lies in the room.
struct Visitor {
    std::vector<uint32_t> bytes;
    std::vector<pack::Eye> room;
    pack::Table table;
    std::vector<std::string> ids;
    // The effects of each character, its gestures and its own changes, by their places in this build and in the file:
    // visit() looks them up. And every effect there is, for a file without a character.
    std::vector<Shares> shares, moves;
    Shares every;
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
// It stands for this eye of the file, and behaves as that one does. Without this it has the character of the pack.
void behave_as(int eye);
// Its character is that one, but for its number Turns: nothing turns its pattern.
void stay();
// Whether the character of an eye lets its pattern turn, stay() aside.
bool could_turn(int eye);
// A piece of the shelf, so many times around, moved outward from where it is drawn, and turned clockwise around the
// middle. It never goes further beyond the rim than a fast turn can draw. Returns how far it was moved.
float shape(int eye, int number, int times, float out, float turn);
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
    int behaves_as = -1;  // This eye of the file, or as the pack says.
    bool stays     = false;
    bool could     = false;  // What could_turn() says of it, once it has its place.
    Habits habits{};         // Its own character, if it stays.
};
Made finished();

// Puts the eye that was made into the table and returns its place there. Each gets another place, so that the engine
// sees that it is another eye. The two last ones stay as they are.
int place();
// The same in one place that is only for small pictures: nothing on the screen may show it.
int place_still();

}  // namespace eyes::own
