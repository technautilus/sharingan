/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "eye_raster.h"
#include "fast_math.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <numbers>
#include <numeric>

namespace eyes {

namespace {

constexpr float Pi     = std::numbers::pi_v<float>;
constexpr int Sub      = 64;  // Steps in a pixel, as in the points of the figure.
constexpr int SubBits  = 6;
constexpr int Places   = 32;  // Steps for the place of an edge inside a pixel.
constexpr int PlaceBit = 2;   // From twice Sub to Places.
constexpr int Full     = Sub * Places;  // The sum of a covered pixel. 16 outlines may lie on top of each other.
constexpr int Middle   = ScreenSize / 2;

// The place of a block: its angle with 1024 for a full turn, so 4 steps from one angle of the table to the next, and
// above that its distance in half rings.
constexpr int PlaceBits   = 8;
constexpr int PlaceTurn   = 1024;
constexpr int FineTurn    = 65536;  // The table is looked up this fine, so that a slow turn is smooth too.
constexpr int FineShift   = 6;      // From the angle of a place to that.
constexpr int FineBits    = 8;      // Steps from one angle of the table to the next.
constexpr uint32_t Black  = 253;  // A blurred cover from here on is all black.
constexpr uint32_t Clear  = 6;    // And below this it cannot be seen. The colour of a block is coarser than the iris.
// A blur that differs by less than one part in this many from that in the table is left as it is.
constexpr uint32_t BlurNear = 16;
// With the largest wave the last shape of an ink begins to light up when this part of the time is over.
constexpr float Latest = 0.95f;

static_assert(PointUnit * Sub == 1.0f);
static_assert((2 * Sub) >> PlaceBit == Places);
static_assert(EyeFigure::FullTurn == 256 * Sub);
static_assert(PlaceTurn << FineShift == FineTurn && FineTurn >> FineBits == 256);
static_assert(ScreenSize % 2 == 0);

// The three colours of a pixel in the byte order of the panel, with room above each to multiply by up to 32.
constexpr uint32_t Apart = 0x03E0FC1F;

inline uint32_t spread(uint32_t pixel)
{
    return (pixel >> 3 | pixel << 13) & Apart;
}
// And back, from a sum of 32 parts.
inline uint16_t gather(uint32_t sum)
{
    return uint16_t((sum >> 2 & 0xE0F8) | (sum >> 18 & 0x1F07));
}
// The part is 0..32.
inline uint16_t dim(uint16_t pixel, uint32_t part)
{
    return gather(spread(pixel) * part);
}
inline uint16_t blend(uint16_t first, uint16_t second, uint32_t part)
{
    return gather(spread(first) * part + spread(second) * (32 - part));
}

// Pixels right of the middle in a row whose squared distance is below a limit.
int width_within(int y, int limit)
{
    const int dy     = y - Middle;
    const int height = dy * dy + dy;
    if (height >= limit) return 0;
    // The quick root may be a little too small or too large.
    int width = int(quick_root(float(limit - height))) + 2;
    while ((width - 1) * width + height >= limit) --width;
    return width;
}

// Pixels of the round screen right of the middle in a row.
int half_width(int y)
{
    return std::min(width_within(y, 233 * 233), Middle);
}

// Part of an edge inside one row. It covers what is right of it. Tells the cells it has touched.
template <int Width, typename Touch>
inline void add(int16_t* cover, int from, int to, int height, Touch touch)
{
    constexpr int Right = Width * Sub;
    from                = std::clamp(from, 0, Right);
    to                  = std::clamp(to, 0, Right);
    if (from > to) std::swap(from, to);
    int x          = from >> SubBits;
    const int last = to >> SubBits;
    touch(x, last + 1);
    if (x == last) {
        const int places = ((from & (Sub - 1)) + (to & (Sub - 1))) >> PlaceBit;
        cover[x] += height * (Places - places);
        cover[x + 1] += height * places;
        return;
    }
    const auto cell = [&](int at, int part, int places) {
        places >>= PlaceBit;
        cover[at] += part * (Places - places);
        cover[at + 1] += part * places;
    };
    // The heights of all cells must add up exactly, or a line would run to the end of the row.
    const int per_step = height * 65536 / (to - from);
    int sum            = ((x + 1) * Sub - from) * per_step + (1 << 15);
    int done           = sum >> 16;
    cell(x, done, (from & (Sub - 1)) + Sub);
    for (++x; x < last; ++x) {
        sum += per_step * Sub;
        const int until = sum >> 16;
        cell(x, until - done, Sub);
        done = until;
    }
    cell(last, height - done, to & (Sub - 1));
}

// The same for a row of the screen. `touched` gets a bit for each cell that changes: the first cell of a word is its
// highest bit.
[[gnu::noinline]] void cross_far(int16_t* cover, uint32_t* touched, int from, int to, int height)
{
    add<ScreenSize>(cover, from, to, height, [touched](int first, int last) {
        for (int x = first; x <= last; ++x) touched[x >> 5] |= 0x80000000u >> (x & 31);
    });
}

// The same for a part that lies on the screen, in more than one pixel. Here each cell is written once, and the sums are
// those of add() to the last bit.
[[gnu::noinline]] void cross_some(int16_t* cover, uint32_t* touched, int from, int to, int height)
{
    if (from > to) std::swap(from, to);
    const int x = from >> SubBits, bit = x & 31, before = from & (Sub - 1), after = to & (Sub - 1);
    int more           = (to >> SubBits) - x;
    const int per_step = height * 65536 / (to - from);
    int sum            = (Sub - before) * per_step + (1 << 15);
    int done           = sum >> 16;
    int right          = done * ((before + Sub) >> PlaceBit);  // What a pixel gives to the cell after it.
    cover += x;
    touched += x >> 5;
    *cover += done * Places - right;
    ++cover;
    if (more > 1) {
        int bits = bit + more + 2;  // From the highest one of the first word on.
        *touched |= ~0u >> bit & (bits < 32 ? ~(~0u >> bits) : ~0u);
        while ((bits -= 32) > 0) [[unlikely]]
            *++touched |= bits < 32 ? ~(~0u >> bits) : ~0u;
        do {
            sum += per_step * Sub;
            const int until = sum >> 16;
            const int each  = (until - done) * (Places / 2);
            *cover++ += right + each;
            right = each;
            done  = until;
        } while (--more > 1);
    } else {
        *touched |= 0xE0000000u >> bit;
        if (bit >= 30) [[unlikely]]
            touched[1] |= 0xE0000000u << (32 - bit);
    }
    const int rest = height - done, beyond = rest * (after >> PlaceBit);
    cover[0] += right + rest * Places - beyond;
    cover[1] += beyond;
}
// And for every part on the screen: most lie in one pixel.
[[gnu::always_inline]] inline void cross(int16_t* cover, uint32_t* touched, int one, int other, int height)
{
    if (unsigned(one ^ other) >= unsigned(Sub)) return cross_some(cover, touched, one, other, height);
    const int x         = one >> SubBits;
    int16_t* const cell = cover + x;
    const int right     = height * (((one & (Sub - 1)) + (other & (Sub - 1))) >> PlaceBit);
    cell[0] += height * Places - right;
    cell[1] += right;
    touched += x >> 5;
    touched[0] |= 0xC0000000u >> (x & 31);
    if ((x & 31) == 31) [[unlikely]]
        touched[1] |= 0x80000000u;
}

// All rows of an edge from (x0, y0) to (x1, y1) that lie in 0..rows.
template <typename Row>
inline void each_row(int x0, int y0, int x1, int y1, int rows, bool hole, Row use)
{
    if (y0 == y1) return;
    const bool down = y0 < y1;
    if (!down) std::swap(x0, x1), std::swap(y0, y1);
    const int from = std::max(y0, 0);
    const int to   = std::min(y1, rows * Sub);
    if (from >= to) return;
    const int sign = down != hole ? 1 : -1;
    int row        = from >> SubBits;
    if ((to - 1) >> SubBits == row && from == y0 && to == y1) {  // Most are short.
        use(row, x0, x1, (to - from) * sign);
        return;
    }
    const int slope = (x1 - x0) * 4096 / (y1 - y0);
    int place       = x0 * 4096 + slope * (from - y0);
    for (int y = from; y < to; ++row) {
        const int next   = std::min((row + 1) << SubBits, to);
        const int before = place;
        place += slope * (next - y);
        use(row, before >> 12, place >> 12, (next - y) * sign);
        y = next;
    }
}

// Where the blocks of one row of the table of places begin: the row is that of the smaller of the two distances, and
// the larger one goes as far as the table reaches.
constexpr int places_row(int smaller, int reach)
{
    return smaller * (reach + 1) - smaller * (smaller - 1) / 2;
}

// The four pixels of a block, row by row, under a cover that is not all black.
inline std::array<uint16_t, 4> block_of(const uint16_t* shade, uint32_t cover)
{
    const uint32_t light = 256 - cover;
    return {shade[((light + 2) >> 4) * 2], shade[((light + 10) >> 4) * 2 + 1], shade[((light + 14) >> 4) * 2 + 1],
            shade[((light + 6) >> 4) * 2]};
}

}  // namespace

EyeRaster::EyeRaster()
{
    EYES_FROM_SIZE int Reach = reach_at(pattern_size());
    EYES_FROM_SIZE int Rings = rings_at(pattern_size());
    uint16_t* place = _places->data();
    for (int small = 0; small <= Reach; ++small) {
        for (int large = small; large <= Reach; ++large) {
            const int ring  = std::min(int(std::lround(2.0f * std::hypot(float(large), float(small)))), 2 * (Rings - 1));
            const int angle = int(std::lround(std::atan2(float(small), float(large)) * (PlaceTurn / (2.0f * Pi))));
            *place++        = uint16_t(ring << PlaceBits | angle);
        }
    }
    static_assert(PlaceTurn / 8 < 1 << PlaceBits && 2 * MostRings <= 1 << (16 - PlaceBits));
    EYES_FROM_SIZE int within = int(233 * 233 * pattern_size() * pattern_size());  // The iris.
    for (int y = 0; y < ScreenSize; ++y) _half_width[y] = uint8_t(std::min(width_within(y, within), Middle));
    // The ball at rest, in case the first eye is a whole one that looks straight ahead.
    stand();
    for (int half = 0; half < Halves; ++half) curve(half);
    _curved = true;
}

int EyeRaster::border(int strip)
{
    // The widest row of the strip is the one nearest to the middle.
    const int top    = strip * StripRows;
    const int bottom = std::min(top + StripRows, ScreenSize) - 1;
    if (top < Middle && bottom >= Middle) return 0;
    return (Middle - half_width(top < Middle ? bottom : top)) & ~1;
}

// The flat disc at a pixel. A pixel has its middle half a pixel further on.
EyeRaster::Seen::Run EyeRaster::Seen::flat(int x, int y) const
{
    const float dx = x + 0.5f - middle_x, dy = y + 0.5f - middle_y;
    const float lean = 2.0f * xy * dy;
    return {int32_t(((xx * dx + lean) * dx + yy * dy * dy) * float(1 << Bits)),
            int32_t((xx * (2.0f * Block * dx + Block * Block) + Block * lean) * float(1 << StepBits)),
            int32_t(2.0f * Block * Block * xx * float(1 << GrowBits)), 0, 0};
}

// The same run, so many blocks further on in its row.
EyeRaster::Seen::Run EyeRaster::Seen::Run::after(int blocks) const
{
    if (blocks <= 0) return *this;
    const auto times      = [](int count, int32_t number) { return int64_t(count) * number; };
    constexpr int Further = StepBits - Bits, Down = GrowBits - StepBits, Fine = BendBits - GrowBits;
    // As many times as there are ways to pick one, two, three and four of the blocks. They fit into 32 bits, as a row
    // has no more blocks than this.
    static_assert(ScreenSize / Block <= 128);
    const int n = blocks, pairs = n * (n - 1) / 2, threes = pairs * (n - 2) / 3, fours = threes * (n - 3) / 4;
    const int64_t grown = times(pairs, grow) + ((times(threes, bend) + times(fours, more)) >> Fine);
    return {int32_t(square + ((times(n, step) + (grown >> Down)) >> Further)),
            int32_t(step + ((times(n, grow) + ((times(pairs, bend) + times(threes, more)) >> Fine)) >> Down)),
            int32_t(grow + ((times(n, bend) + times(pairs, more)) >> Fine)), int32_t(bend + times(n, more)), more};
}

// The columns of a row in which the flat disc lies within a squared distance: none of them is further out.
void EyeRaster::Seen::within(int y, float square, int& from, int& to) const
{
    const float dy   = y + 0.5f - middle_y;
    const float lean = xy * dy;
    const float room = lean * lean - xx * (yy * dy * dy - square);
    if (room <= 0.0f) {
        to = from;
        return;
    }
    const float reach = quick_root(room) * unxx, centre = middle_x - lean * unxx;
    from = std::max(from, int(centre - reach + 0.5f) + 1);
    to   = std::min(to, int(centre + reach - 0.5f));
}

float EyeRaster::seenAt(int x, int y, int from) const
{
    const Seen::Row& inside = _seen.rows[y];
    constexpr float Unit    = 1.0f / (1 << Seen::Bits);
    if (x < inside.from || x >= inside.to) return _seen.flat(x, y).square * Unit;
    // Nor does it begin before the lid ends, or where nothing can be red.
    if (_opening) from = std::max<int>(from, _opening->from(y));
    from          = std::min(std::max({from, int(inside.from), _seen.core_left}), x);
    int block     = (from - inside.from) / Seen::Block;
    Seen::Run run = inside.run.after(block);
    for (; block < (x - inside.from) / Seen::Block; ++block) run.on();
    return (run.square + (x - inside.from) % Seen::Block * run.each()) * Unit;
}

// The ball in its new position: the form of the turned disc, and the rows and columns of the iris.
void EyeRaster::stand()
{
    EYES_FROM_SIZE float IrisRadius = Radius * pattern_size();
    Seen& seen = _seen;
    if (_opening) seen.ball.wear(*_opening);  // Without lids the eye looks straight ahead, whatever its ball is like.
    seen.ball.set(_pose);
    const Eyeball::Form f = seen.ball.form();
    seen.xx = f.xx, seen.xy = f.xy, seen.yy = f.yy;
    seen.unxx     = 1.0f / f.xx;
    seen.middle_x = Radius + seen.ball.middleX() * IrisRadius;
    seen.middle_y = Radius + seen.ball.middleY() * IrisRadius;
    // The rim is an ellipse: so many rows and columns from its middle.
    const float room = IrisRadius * IrisRadius / (f.xx * f.yy - f.xy * f.xy);
    const float high = std::sqrt(f.xx * room), wide = std::sqrt(f.yy * room);
    seen.top    = std::clamp(int(seen.middle_y - high) - 1, 0, ScreenSize);
    seen.bottom = std::clamp(int(seen.middle_y + high) + 2, seen.top, ScreenSize);
    seen.left   = std::clamp(int(seen.middle_x - wide) - 1, 0, ScreenSize);
    seen.right  = std::clamp(int(seen.middle_x + wide) + 2, seen.left, ScreenSize);
    _curved     = false;
}

// What a row shows more than at the rim is part (1 - part) (a + b part + c part part). Two of its numbers can be too
// large for the places in a run: what they grow by, and what that grows by. This is the part of all that is not the
// flat disc which still has room, at the first pixel of the row and at its last. The flat disc always has
// (Eyeball::Narrowest).
struct EyeRaster::Seen::Bulge {
    float a, b, c;
};
template <typename Any>
float EyeRaster::Seen::part_with_room(const Any& row, float disc, float length, float before, int pixels)
{
    constexpr float Grown = float(1 << GrowBits), Bent = float(1 << BendBits);
    constexpr float Start = 1.999e9f, End = 2.147e9f;  // What a row may begin with (curve()), and what 32 bits hold.
    const auto [a, b, c] = row;
    const float h = Block * quick_inverse(length), at = before * h * (1.0f / Block),
                end = at + pixels * h * (1.0f / Block);
    const float h2 = h * h, h3 = h2 * h;
    const float flat = -2.0f * h2 * disc * Grown;
    const auto grow  = [&](float at) {
        return h2 * Grown *
               (2.0f * (b - a + disc) + 6.0f * (c - b) * (at + h) - c * ((12.0f * at + 24.0f * h) * at + 14.0f * h2));
    };
    const auto bend = [&](float at) { return h3 * Bent * (6.0f * (c - b) - c * (24.0f * at + 36.0f * h)); };
    // Which part of a number has room beside what is there already.
    const auto part_of = [](float room, float there, float number) {
        if (std::fabs(there + number) <= room) return 1.0f;
        return (number > 0.0f ? room - there : room + there) / std::fabs(number);
    };
    return std::min({part_of(Start, flat, grow(at)), part_of(End, flat, grow(end)), part_of(Start, 0.0f, bend(at)),
                     part_of(End, 0.0f, bend(end))});
}

// The curve of each row inside the rim: the upper or the lower half of the rows.
void EyeRaster::curve(int half)
{
    EYES_FROM_SIZE float IrisRadius = Radius * pattern_size();
    EYES_FROM_SIZE float Rim = IrisRadius * IrisRadius, Unit = 1.0f / IrisRadius;
    constexpr float Whole = float(1 << Seen::Bits), Stepped = float(1 << Seen::StepBits), Grown = float(1 << Seen::GrowBits);
    constexpr float Bent = float(1 << Seen::BendBits);
    constexpr float Flat = 16.0f;  // Half the length in pixels of the shortest piece of a row that gets a curve.
    Seen& seen       = _seen;
    const int middle = (seen.top + seen.bottom) / 2;
    for (int y = half == 0 ? 0 : middle; y < (half == 0 ? middle : ScreenSize); ++y) {
        Seen::Row& row = seen.rows[y];
        row.from = row.to = 0;
        if (y < seen.top || y >= seen.bottom) continue;
        // Where the row crosses the rim. A short piece at the top or the bottom is as good as flat: it lies in the
        // dark rim, a pixel from its edge at most.
        const float dy   = y + 0.5f - seen.middle_y;
        const float lean = seen.xy * dy;
        const float room = lean * lean - seen.xx * (seen.yy * dy * dy - Rim);
        if (room <= Flat * Flat * seen.xx * seen.xx) continue;
        const float reach = quick_root(room) * seen.unxx;
        const float first = seen.middle_x - lean * seen.unxx - reach, length = 2.0f * reach;
        // The pixels whose middle is inside. The iris is never at the edge of the screen.
        const int from = int(first + 0.5f), to = int(first + length + 0.5f);
        if (first < 0.0f || to > ScreenSize || to - from < 2) continue;
        // The squared distance along the row is exact at the rim, in the middle and half way to it from both sides.
        // A curve of the fourth degree through these five is right to a part of a pixel everywhere between.
        const float v  = (y + 0.5f - Radius) * Unit;
        const auto more = [&](float part) { return (seen.ball.seen((first + part * length - Radius) * Unit, v) - 1.0f) * Rim; };
        const float w1 = more(0.25f) * (16.0f / 3.0f), w2 = more(0.5f) * 4.0f, w3 = more(0.75f) * (16.0f / 3.0f);
        // What is more than at the rim is part (1 - part) (a + b part + c part part).
        const float c = 8.0f * (w1 - 2.0f * w2 + w3), b = 2.0f * (w3 - w1) - c, a = w2 - 0.5f * b - 0.25f * c;
        // Two of the numbers below can be too large for their places, where an effect makes a small ball and draws its
        // pattern tight as well. The row then bends as much less from the flat disc as it takes, at its first pixel and
        // at its last: it is a little less tight there, and not without its shapes.
        float c1 = a, c2 = b - a, c3 = c - b, c4 = -c;
        if constexpr (Seen::Eased) {
            const float disc = -seen.xx * length * length;
            const float part = Seen::part_with_room(Seen::Bulge{a, b, c}, disc, length, from + 0.5f - first, to - from);
            if (part < 1.0f) c1 = disc + (a - disc) * part, c2 = b * part - c1, c3 *= part, c4 *= part;
        }
        // From the first pixel on, and what a step of one block adds: to the distance, to that, and so on.
        const float h = Seen::Block * quick_inverse(length), at = (from + 0.5f - first) * h * (1.0f / Seen::Block);
        const float h2 = h * h, h3 = h2 * h;
        const float square = Rim + (((c4 * at + c3) * at + c2) * at + c1) * at;
        const float step   = h * (c1 + c2 * (2.0f * at + h) + c3 * (3.0f * at * (at + h) + h2) +
                                  c4 * (((4.0f * at + 6.0f * h) * at + 4.0f * h2) * at + h3));
        const float grow   = h2 * (2.0f * c2 + 6.0f * c3 * (at + h) + c4 * ((12.0f * at + 24.0f * h) * at + 14.0f * h2));
        const float bend   = h3 * (6.0f * c3 + c4 * (24.0f * at + 36.0f * h));
        const float last   = 24.0f * c4 * h3 * h;
        // Numbers that do not fit belong to a row that is too short for its curve, which is flat then.
        constexpr float Most = 2.0e9f;
        if (std::fabs(step * Stepped) >= Most || std::fabs(grow * Grown) >= Most || std::fabs(bend * Bent) >= Most ||
            std::fabs(last * Bent) >= Most) {
            continue;
        }
        row = {int16_t(from), int16_t(to),
               {int32_t(square * Whole), int32_t(step * Stepped), int32_t(grow * Grown), int32_t(bend * Bent), int32_t(last * Bent)}};
    }
}

void EyeRaster::begin(const EyeFigure& figure, float scale, float arc, float split)
{
    const float length = std::fabs(arc);
    EYES_FROM_SIZE float sharp = 0.010f / pattern_size();  // A shorter blur cannot be seen: 2 pixels at the rim.
    _drawn             = figure.version();
    const bool parted          = split != 0.0f && length < sharp;
    const bool twice           = parted && _drawn != _single;
    const bool resting = figure.resting() && scale == 1.0f && !twice;
    const bool tabled  = _turning;  // The table of the last frame is still there.
    // The table is only for the flat round pattern. A key or a finger makes the eye that again within a few
    // pictures, and until then its outlines are drawn, however fast it turns. Lids that stand wide open are clear of
    // the pattern: the white may still go out around it while the table is used.
    const bool flat    = _next_pose.plain();
    const bool plain   = flat && !_next_opening;
    // The table knows no colour of a shape: an eye with inks is drawn by its outlines, as every eye with lids.
    _turning =
        length >= turnArc() && !resting && flat && (!_next_opening || _next_opening->wide()) && figure.inks() == 0;
    const bool moved   = !(_pose == _next_pose);
    // The outlines of a resting eye are kept while they are drawn the same way. Flat on the screen is one way, and on
    // the ball another, with what belongs to it: lids may come before a ball that does not move.
    _fresh             = _turning || !resting || !_kept || moved || plain != _plain;
    _kept              = !_turning && resting;
    _pose    = _next_pose;
    _opening = _next_opening;
    _whole   = _next_whole;
    _plain   = plain;
    if (moved) stand();
    _measure = !_plain && !_curved;
    _curved  = _curved || _measure;
    // With light in the whole opening: is a corner of it beyond the tables of colours? The form is largest there.
    _seen.far = false;
    if (_whole && _opening->last() > _opening->first()) {
        for (const int x : {_opening->left(), _opening->right()}) {
            for (const int y : {_opening->first(), _opening->last()}) {
                const float dx = x - _seen.middle_x, dy = y - _seen.middle_y;
                const float square = (_seen.xx * dx + 2.0f * _seen.xy * dy) * dx + _seen.yy * dy * dy;
                _seen.far = _seen.far || square >= float(Iris::MostSquare - 2 * (1 << Iris::FarShift));
            }
        }
    }
    _alone = parted && !twice;
    if (!_fresh) return;

    scale *= pattern_size();
    _count = figure.count();
    if (_turning) {
        Blur blur;
        blur.arc    = uint32_t(std::min(length * (FineTurn / (2.0f * Pi)) + 0.5f, float(FineTurn)));
        blur.window = arc > 0.0f ? 0 : FineTurn - blur.arc;
        blur.share  = (1u << 24) / blur.arc;
        const float turned   = std::remainder(figure.turned(), 2.0f * Pi);
        const uint32_t angle = uint32_t(int32_t(std::lround(turned * (FineTurn / (2.0f * Pi)))));
        const bool forward   = arc > 0.0f;
        if (tabled && !figure.changing() && figure.version() == _version && scale == _scale && forward == _forward) {
            // Only the whole eye has turned. Each half makes new the class whose blur is furthest from the right one.
            _due.fill(false);
            _store = _stored = _joined = false;
            const auto far = [&](int c) {
                const uint32_t has = _blurs[c].arc;
                return has > blur.arc ? has - blur.arc : blur.arc - has;
            };
            for (int half = 0; half < Halves; ++half) {
                const int c = far(half) >= far(half + Halves) ? half : half + Halves;
                _due[c]     = far(c) * BlurNear > _blurs[c].arc;
            }
        } else {
            _due.fill(true);
            _joined  = figure.joining();
            _stored  = tabled && _store && figure.pattern() == _pattern && scale == _scale;
            _store   = _joined || figure.waiting();
            _version = figure.version();
            _pattern = figure.pattern();
            _forward = forward;
        }
        for (int c = 0; c < Classes; ++c) {
            if (_due[c]) _blurs[c] = blur;
        }
        _even   = std::all_of(_blurs.begin(), _blurs.end(), [](const Blur& b) { return b.arc >= uint32_t(FineTurn); });
        _scale  = scale;
        _zero   = (angle + 2) >> 2;  // Rounded as the figure does it.
        _offset = angle & (FineTurn - 1);
        return;
    }
    _scale = scale;
    _back  = resting ? 0.0f : arc;
    _split = twice ? split : 0.0f;
    _copies = twice ? MaxCopies : length < sharp || resting ? 1 : MaxCopies;
    _layers = 1 + figure.inks();
    for (int curve = 0; curve < _copies * _count; ++curve) {
        _hole[curve]  = figure.hole(curve % _count);
        _layer[curve] = uint8_t(figure.ink(curve % _count));
    }
    _waving = false;
    for (int ink = 1; ink <= figure.inks(); ++ink) _waving = _waving || figure.said(ink).wave > 0.0f;
    for (int shape = 0; _waving && shape < _count; ++shape) _waves->order[shape] = uint8_t(figure.order(shape));
}

void EyeRaster::light(const EyeFigure& figure, float light, float dim, float dark, const Lit& lit)
{
    for (int ink = 1; ink <= figure.inks(); ++ink) {
        // The dark has a soft edge, as wide as that in the iris.
        const float night =
            std::clamp((dark * (1.0f + Iris::Dusk) - figure.reach(ink)) * (1.0f / Iris::Dusk), 0.0f, 1.0f);
        const float shine = light * (1.0f - dim) * (1.0f - night);
        const Ink& said   = figure.said(ink);
        // Its colour when it is so far on the way from the one that is drawn to the one that is lit.
        const auto tint = [&](float way) {
            const auto part = [&](uint8_t rest, uint8_t bright, int most) {
                const float from = float(rest) * shine;
                return unsigned((from + way * (float(bright) * light - from)) * (float(most) / 255.0f) + 0.5f);
            };
            const unsigned pixel = part(said.colour.r, said.lit.r, 31) << 11 |
                                   part(said.colour.g, said.lit.g, 63) << 5 | part(said.colour.b, said.lit.b, 31);
            const float covers   = said.strength + way * (said.lit_strength - said.strength);
            return Tint{uint16_t(pixel << 8 | pixel >> 8), uint8_t(32.0f * covers * figure.there(ink) + 0.5f)};
        };
        const float way = lit[figure.number(ink) - 1];
        _tints[ink - 1] = tint(way);
        if (!_waving) continue;
        const bool on       = said.wave > 0.0f && way > 0.0f && way < 1.0f;
        _waves->on[ink - 1] = on;
        if (!on) continue;
        _waves->rest[ink - 1] = tint(0.0f), _waves->lit[ink - 1] = tint(1.0f);
        // The last shape begins so much later than the first one, and each takes the rest of the time.
        const float later = Latest * said.wave, each = 1.0f / (1.0f - later);
        for (int shape = 0; shape < figure.count(); ++shape) {
            if (figure.ink(shape) != ink) continue;
            const float own     = (way - later * float(figure.order(shape)) * (1.0f / 255.0f)) * each;
            _waves->step[shape] = uint8_t(32.0f * std::clamp(own, 0.0f, 1.0f) + 0.5f);
        }
    }
}

// The colour of one shape of an ink with a wave.
EyeRaster::Tint EyeRaster::waving(int ink, int shape) const
{
    const Tint rest = _waves->rest[ink - 1], lit = _waves->lit[ink - 1];
    const int step = _waves->step[shape];
    return {blend(rest.pixel, lit.pixel, uint32_t(32 - step)),
            uint8_t((rest.part * (32 - step) + lit.part * step + 16) >> 5)};
}

void EyeRaster::build(int half, const EyeFigure& figure, const Iris& iris)
{
    PartClock clock;
    if (_measure) curve(half);
    if (!_fresh) {
        clock.to(_times[half].outlines);
        return;
    }
    if (_turning) {
        turn(half, figure);
        shade(half, iris);
        return;
    }
    if (!_plain && half == 0) boundCore(iris);
    std::memset(&_work->outlines.cover[half], 0, sizeof(_work->outlines.cover[half]));
    // Each copy stands for one part of the way of the blur. Split, one lies before the place and one behind it.
    for (int curve = half; curve < _copies * _count; curve += Halves) {
        const float back = _split != 0.0f ? _split * (curve / _count - 0.5f) : _back * (curve / _count + 0.5f) / _copies;
        EyeFigure::Point* const points = &_work->outlines.points[curve * PointsEach];
        figure.outline(curve % _count, back, _scale, points);
        if (!_plain) project(points);
    }
    clock.to(_times[half].outlines);
}

// The rows and columns in which the part of the shapes that stays red may be seen: around its outer edge on the ball.
void EyeRaster::boundCore(const Iris& iris)
{
    EYES_FROM_SIZE float IrisRadius = Radius * pattern_size();
    Seen& seen         = _seen;
    const float radius = (iris.coreRadius() + 1) * (1.0f / IrisRadius);
    float left = float(ScreenSize), right = 0.0f, top = float(ScreenSize), bottom = 0.0f;
    for (int k = 0; k < 8; ++k) {
        static constexpr float Ways[8][2] = {{1, 0}, {0.7071f, 0.7071f}, {0, 1}, {-0.7071f, 0.7071f},
                                             {-1, 0}, {-0.7071f, -0.7071f}, {0, -1}, {0.7071f, -0.7071f}};
        // An eighth of a turn between two points: the edge bulges that much beyond the line between them.
        const Eyeball::Place place = seen.ball.project(radius * 1.09f * Ways[k][0], radius * 1.09f * Ways[k][1]);
        const float x = Radius + place.x * IrisRadius, y = Radius + place.y * IrisRadius;
        left = std::min(left, x), right = std::max(right, x), top = std::min(top, y), bottom = std::max(bottom, y);
    }
    seen.core_left   = std::clamp(int(left) - 1, 0, ScreenSize);
    seen.core_right  = std::clamp(int(right) + 2, seen.core_left, ScreenSize);
    seen.core_top    = std::clamp(int(top) - 1, 0, ScreenSize);
    seen.core_bottom = std::clamp(int(bottom) + 2, seen.core_top, ScreenSize);
}

// Moves the points of an outline to where they are seen on the ball.
void EyeRaster::project(EyeFigure::Point* points) const
{
    constexpr float Centre = Middle * Sub;
    EYES_FROM_SIZE float Unit = Radius * pattern_size() * Sub;  // A radius of the iris in steps.
    for (int k = 0; k < PointsEach; ++k) {
        const Eyeball::Place place =
            _seen.ball.project((points[k].x - Centre) * (1.0f / Unit), (points[k].y - Centre) * (1.0f / Unit));
        points[k] = {int16_t(Centre + place.x * Unit + 0.5f), int16_t(Centre + place.y * Unit + 0.5f)};
    }
}

void EyeRaster::end()
{
    if (!_fresh) return;
    if (_turning) {
        EYES_FROM_SIZE int Rings = rings_at(pattern_size());
        _busy = {Rings, -1};
        for (const Range& found : _found) _busy = {std::min(_busy.from, found.from), std::max(_busy.to, found.to)};
        // An outline has no angle in the very middle of the screen. The cover there is that of the ring around it.
        constexpr int Around = 2;
        const auto* around   = reinterpret_cast<const uint8_t*>(_work->rings[Around].data());
        int sum              = 0;
        for (int i = 0; i < Angles; ++i) sum += around[i];
        for (int ring = 0; ring < Around; ++ring) std::memset(_work->rings[ring].data(), sum / Angles, Angles + 1);
        if (sum >= Angles) _busy = {0, std::max(_busy.to, Around)};
        if (std::find(_due.begin(), _due.end(), true) == _due.end()) {
            if (_even) flatten();
            return;
        }
        // Half way between two rings the cover is the mean of both. It is kept in the free half of the ring.
        for (int ring = std::max(_busy.from - 1, 0); ring <= std::min(_busy.to, Rings - 2); ++ring) {
            const auto* a = reinterpret_cast<const uint32_t*>(_work->rings[ring].data());
            const auto* b = reinterpret_cast<const uint32_t*>(_work->rings[ring + 1].data());
            auto* mean    = reinterpret_cast<uint32_t*>(_work->rings[ring].data()) + MeanAt / 4;
            for (int i = 0; i < Angles / 4; ++i) mean[i] = (a[i] | b[i]) - ((a[i] ^ b[i]) >> 1 & 0x7F7F7F7F);
            reinterpret_cast<uint8_t*>(mean)[Angles] = uint8_t(mean[0]);
        }
        if (_even) flatten();
        return;
    }
    PartClock clock;
    const int room = links_at(pattern_size());
    if (_split != 0.0f) {
        // Seen twice, as somebody has asked for it: as long as there is room. A pattern with too many edges for that is
        // seen twice with half of them, and one that has too many even then stays whole, from the next frame on.
        if (!sort(_copies * _count, room)) {
            thin();
            if (!sort(_copies * _count, room)) _copies = 1, _single = _drawn, _alone = true;
        }
    } else if (_copies > 1 && !sort(_copies * _count, MostTwice)) {
        // Of a blur nobody misses the second copy: an eye with so many edges is drawn once, a little behind.
        _copies = 1;
    }
    _full = _copies == 1 && !sort(_count, room);
    if (_full) thin(), _full = !sort(_count, room);
    clock.to(_times[0].sort);
}

// One cover for each ring gives the same four pixels for all of its blocks. They take the place of the first shades.
void EyeRaster::flatten()
{
    EYES_FROM_SIZE int Distances = distances_at(pattern_size());
    const auto* table = reinterpret_cast<const uint8_t*>(_work->rings.data());
    const int from    = std::max(2 * _busy.from - 1, 0);
    const int to      = std::min(2 * _busy.to + 1, Distances - 1);
    for (int distance = from; distance <= to; ++distance) {
        const uint32_t cover = table[(distance >> 1) * sizeof(Ring) + (distance & 1) * MeanAt];
        auto& shades         = (*_shades)[distance];
        std::array<uint16_t, 4> pixels{};
        if (cover < Black) pixels = block_of(shades.data(), cover);
        std::copy(pixels.begin(), pixels.end(), shades.begin());
    }
}

// Leaves out every second edge: each point with an even number goes to where the next one is, and an edge without a
// height is none.
void EyeRaster::thin()
{
    static_assert(PointsEach % 2 == 0);
    EyeFigure::Point* const points = _work->outlines.points.data();
    for (int k = 0; k < _copies * _count * PointsEach; k += 2) points[k] = points[k + 1];
}

// Puts every edge into the bands it crosses. False, and nothing to draw, if there are more than so many.
bool EyeRaster::sort(int curves, int most)
{
    constexpr int Height = Sub * HalfRows;
    static_assert(std::has_single_bit(unsigned(Height)));
    constexpr int Shift = std::countr_zero(unsigned(Height));
    std::array<uint16_t, Bands + 1> count;
    if (_waving) {
        std::iota(_waves->curves.begin(), _waves->curves.begin() + curves, uint8_t(0));
        std::sort(_waves->curves.begin(), _waves->curves.begin() + curves, [&](int a, int b) {
            const int one = _waves->order[a % _count], other = _waves->order[b % _count];
            return one != other ? one < other : a < b;
        });
    }
    const auto each = [&](int layer, auto use) {
        for (int at = 0; at < curves; ++at) {
            const int c = _waving ? _waves->curves[at] : at;
            if (_layer[c] != layer) continue;
            const EyeFigure::Point* const points = &_work->outlines.points[c * PointsEach];
            int before = points[PointsEach - 1].y;
            for (int k = 0; k < PointsEach; ++k) {
                const int y    = points[k].y;
                const int low  = std::min(y, before);
                const int high = std::max(y, before);
                before         = y;
                if (low == high || high <= 0) continue;
                const int first = std::max(low, 0) >> Shift;
                const int last  = std::min((high - 1) >> Shift, Bands - 1);
                for (int b = first; b <= last; ++b) use(b, uint16_t(c * PointsEach + k));
            }
        }
    };
    int sum = 0;
    for (int layer = 0; layer < _layers; ++layer) {
        count.fill(0);
        each(layer, [&](int band, uint16_t) { ++count[band]; });
        for (int b = 0; b <= Bands; ++b) {
            _first[layer][b] = uint16_t(std::min(sum, most));
            sum += count[b];
        }
    }
    if (sum > most) {
        for (auto& first : _first) first.fill(0);
        return false;
    }
    for (int layer = 0; layer < _layers; ++layer) {
        count = _first[layer];
        each(layer, [&](int band, uint16_t edge) { _work->outlines.edges[count[band]++] = edge; });
    }
    return true;
}

// Writes the outlines into the rings of this half that are due, as changes from one angle to the next, and blurs
// them. The table leaves out the angle of the whole eye.
void EyeRaster::turn(int half, const EyeFigure& figure)
{
    std::array<bool, Classes> mine{};
    for (int c = half; c < Classes; c += Halves) mine[c] = _due[c];
    if (!mine[half] && !mine[half + Halves]) return;

    EYES_FROM_SIZE int Rings = rings_at(pattern_size());
    PartClock clock;
    if (_store && !_stored) {
        turnOutlines(half, figure, mine, Which::Staying);
        for (int ring = half; ring < Rings; ring += Halves) keep(ring);
    }
    if (!_store || _joined) turnOutlines(half, figure, mine, _store ? Which::Others : Which::All);
    clock.to(_times[half].table);

    for (int c = half; c < Classes; c += Halves) {
        if (!mine[c]) continue;
        Range found{Rings, -1};
        for (int ring = c; ring < Rings; ring += Classes) {
            if (!(_edged[ring] || (_store && _filled[ring])) || !blur(ring)) continue;
            found.from = std::min(found.from, ring);
            found.to   = ring;
        }
        _found[c] = found;
    }
    clock.to(_times[half].blur);
}

void EyeRaster::turnOutlines(int half, const EyeFigure& figure, const std::array<bool, Classes>& mine, Which which)
{
    EYES_FROM_SIZE int Rings = rings_at(pattern_size());
    constexpr int Turn = Angles * Sub;
    auto& rings        = _work->rings;
    for (int ring = half; ring < Rings; ring += Halves) {
        if (!mine[ring % Classes]) continue;
        rings[ring].fill(0);
        _edged[ring] = 0;
    }
    const int zero = int(_zero);

    const auto edge = [&](int a0, int r0, int a1, int r1, bool hole) {
        // The angle takes the place of x: an edge that goes out covers what follows it.
        // By angle and distance the picture is mirrored, and with it the direction of the outlines.
        each_row(a0, r0, a1, r1, Rings - 1, !hole, [&](int row, int from, int to, int height) {
            if (!mine[row % Classes]) return;
            _edged[row] = 1;
            add<Angles>(rings[row].data(), from, to, height, [](int, int) {});
        });
    };
    // Where an outline crosses the end of the table, and which way: 1 if the angle grows.
    struct Crossing {
        int ring, way;
    };
    constexpr int MaxCrossings = 16;
    std::array<Crossing, MaxCrossings> crossings;
    std::array<EyeFigure::Polar, EyeFigure::MaxPolar> points;
    for (int i = 0; i < _count; ++i) {
        if (which != Which::All && figure.stays(i) != (which == Which::Staying)) continue;
        const bool hole = figure.hole(i);
        const int count = figure.polar(i, _scale, points.data());
        for (int k = 0; k < count; ++k) points[k].angle = int16_t((points[k].angle - zero) & (Turn - 1));
        // A ring has the middle of its two pixels at an even distance. In the middle of the screen there is no
        // angle: take that of a neighbour.
        const auto ring_of = [&](int k) { return (points[k].distance + Sub) >> 1; };
        for (int pass = 0; pass < 2; ++pass) {
            for (int k = 0; k < count; ++k) {
                if (points[k].distance < Sub / 2) points[k].angle = points[(k + count - 1) % count].angle;
            }
        }
        int crossed = 0;
        for (int k = 0; k < count; ++k) {
            const int next = k + 1 < count ? k + 1 : 0;
            const int a = points[k].angle, ra = ring_of(k), rb = ring_of(next);
            int way = points[next].angle - a;
            if (way > Turn / 2) way -= Turn;
            if (way < -Turn / 2) way += Turn;
            const int b = a + way;
            // A point just at the end of the table is the first one of the table for the edge after it. So this edge
            // has crossed: without that, all rings inside of it would be black for one picture.
            if (b >= 0 && b < Turn) {
                edge(a, ra, b, rb, hole);
                continue;
            }
            const int seam  = b < 0 ? 0 : Turn;
            const int cross = ra + (rb - ra) * (seam - a) / way;
            edge(a, ra, seam, cross, hole);
            edge(Turn - seam, cross, b < 0 ? b + Turn : b - Turn, rb, hole);
            // Sorted by the ring, for what follows.
            if (crossed == MaxCrossings) {
                b < 0 ? edge(0, cross, 0, 0, hole) : edge(0, 0, 0, cross, hole);
                continue;
            }
            int at = crossed++;
            for (; at > 0 && crossings[at - 1].ring > cross; --at) crossings[at] = crossings[at - 1];
            crossings[at] = {cross, b < 0 ? -1 : 1};
        }
        // Across the end of the table: what is inside of a crossing is covered from the beginning of the ring on.
        // Two crossings of a shape take that back for the rings inside of both, which then need no work at all.
        int ways = 0;
        for (int c = 0; c < crossed; ++c) ways += crossings[c].way;
        for (int c = 0, inner = 0; c < crossed; ++c) {
            const int outer = crossings[c].ring;
            for (int n = ways; n > 0; --n) edge(0, inner, 0, outer, hole);
            for (int n = ways; n < 0; ++n) edge(0, outer, 0, inner, hole);
            ways -= crossings[c].way;
            inner = outer;
        }
    }
}

// Writes one of the two shades of every step, from the colours that this half of the iris has just made.
void EyeRaster::shade(int half, const Iris& iris)
{
    EYES_FROM_SIZE int Distances = distances_at(pattern_size());
    constexpr int Near = Iris::NearRadius * Iris::NearRadius;
    // A step is two parts of 32. One shade is rounded down more often and the other one up.
    constexpr uint32_t Quarter = 8 | 8 << 10 | 8 << 21;
    PartClock clock;
    const uint16_t* const base = iris.base(half, 1);
    const uint32_t rounding    = half == 0 ? Quarter : 3 * Quarter;
    for (int distance = 0; distance < Distances; ++distance) {
        const int square   = distance * distance;
        const int index    = square < Near ? square >> Iris::NearShift : (square >> Iris::FarShift) + Iris::FarOffset;
        const uint32_t two = 2 * spread(base[index]);
        uint16_t* shades   = (*_shades)[distance].data() + half;
        uint32_t sum       = rounding;
        for (int step = 0; step <= ShadeSteps; ++step) {
            shades[step * Halves] = gather(sum);
            sum += two;
        }
    }
    clock.to(_times[half].dim);
}

// Turns the changes of one ring into its cover and keeps that.
void EyeRaster::keep(int ring)
{
    const int16_t* const changes = _work->rings[ring].data();
    auto& cells                  = (*_cells)[ring];
    _filled[ring]                = _edged[ring];
    if (!_edged[ring]) return;
    int cover = 0;
    for (int i = 0; i < Angles; ++i) {
        cover += changes[i];
        cells[i] = uint8_t(std::clamp(cover >> 3, 0, 255));
    }
}

// Turns the changes of one ring into its cover, together with what is kept of it, blurred over the arc. False if nothing
// is covered.
FAST_CODE bool EyeRaster::blur(int ring)
{
    static_assert(Angles == 256 && Full == 8 * Angles);
    int16_t* const changes = _work->rings[ring].data();
    // The cells once around, and then again as far as the longest arc reaches over the end.
    std::array<uint8_t, 2 * Angles + Angles / 2 + 2> cells;
    int cover      = 0;
    uint32_t total = 0;
    const uint8_t* const kept = _store && _filled[ring] ? (*_cells)[ring].data() : nullptr;
    if (kept && !(_joined && _edged[ring])) {
        std::memcpy(cells.data(), kept, Angles);
        for (int i = 0; i < Angles; ++i) total += cells[i];
    } else if (kept) {
        for (int i = 0; i < Angles; ++i) {
            cover += changes[i];
            const int cell = std::clamp((cover >> 3) + kept[i], 0, 255);
            cells[i]       = uint8_t(cell);
            total += cell;
        }
    } else {
        for (int i = 0; i < Angles; ++i) {
            cover += changes[i];
            const int cell = std::clamp(cover >> 3, 0, 255);
            cells[i]       = uint8_t(cell);
            total += cell;
        }
    }
    auto* const blurred = reinterpret_cast<uint8_t*>(changes);
    const Blur& arc     = _blurs[ring % Classes];
    if (total == 0 || arc.arc >= uint32_t(FineTurn)) {
        const bool any = total >= Angles;
        // All of the ring: nobody writes the mean behind an empty one, and the changes must not stay there.
        std::memset(blurred, int(total / Angles), any ? Angles + 1 : sizeof(Ring));
        return any;
    }
    std::memcpy(&cells[Angles], &cells[0], Angles);
    std::memcpy(&cells[2 * Angles], &cells[0], cells.size() - 2 * Angles);

    // The arc begins and ends inside a cell: 256 steps in each.
    const uint32_t first = arc.window >> 8, first_part = arc.window & 255;
    const uint32_t last = (arc.window + arc.arc) >> 8, last_part = (arc.window + arc.arc) & 255;
    const uint32_t share = arc.share;
    uint32_t whole       = 0;
    for (uint32_t cell = first; cell < last; ++cell) whole += cells[cell];
    const uint8_t* leaves = &cells[first];
    const uint8_t* comes  = &cells[last];
    for (int i = 0; i < Angles; ++i) {
        const uint32_t out = leaves[i], in = comes[i];
        const uint32_t sum = (whole << 8) + in * last_part - out * first_part;
        blurred[i]         = uint8_t(std::min<uint32_t>((sum * share + (1u << 23)) >> 24, 255));
        whole += in - out;
    }
    blurred[Angles] = blurred[0];
    return true;
}

void EyeRaster::draw(int strip, int half, const Iris& iris, uint16_t* pixels)
{
    const int top  = strip * StripRows + half * HalfRows;
    const int rows = std::min(HalfRows, ScreenSize - top);
    if (rows <= 0) return;
    const int left  = border(strip);
    const int width = ScreenSize - 2 * left;
    pixels += half * HalfRows * width;

    PartClock clock;
    if (!_plain) {
        fillSeen(top, rows, left, width, iris, pixels);
    } else {
        fill(top, rows, left, width, iris, pixels);
    }
    clock.to(_times[half].fill);
    if (_turning && _even) {
        drawEven(top, rows, half, left, width, iris, pixels);
    } else if (_turning) {
        drawTurned(top, rows, half, left, width, iris, pixels);
    } else {
        drawOutlines(top, rows, half, left, width, iris, pixels);
    }
}

// The iris alone. Left and right of the middle are the same, so that half the work is enough.
FAST_CODE void EyeRaster::fill(int top, int rows, int left, int width, const Iris& iris, uint16_t* pixels) const
{
    constexpr int Near         = Iris::NearRadius * Iris::NearRadius;
    const uint8_t* const widths = _half_width.data();
    for (int row = 0; row < rows; ++row) {
        const int y           = top + row;
        const int dy          = y - Middle;
        const uint16_t* base0 = iris.base(y, 0);
        const uint16_t* base1 = iris.base(y, 1);
        uint16_t* const line  = pixels + row * width - left;  // By the column on the screen.
        const int part        = widths[y] | 1;                // Then the pixels beside the middle come in pairs.
        const int near        = std::min(width_within(y, Near) | 1, part);

        std::memset(line + left, 0, (Middle - part - left) * sizeof(uint16_t));
        std::memset(line + Middle + part, 0, (Middle - part - left) * sizeof(uint16_t));
        // One at a time near the middle, where the table is finer, and always the pixel in the middle itself.
        int square = dy * dy + dy;
        int next   = 2;
        for (int x = 0; x < near; ++x) {
            const int index       = square < Near ? square >> Iris::NearShift
                                                  : (square >> Iris::FarShift) + Iris::FarOffset;
            const uint16_t colour = (x & 1 ? base1 : base0)[index];
            square += next;
            next += 2;
            line[Middle + x]     = colour;
            line[Middle - 1 - x] = colour;
        }
        // Then two pixels at a time, on both sides.
        auto* right      = reinterpret_cast<uint32_t*>(line + Middle + near);
        auto* mirror     = reinterpret_cast<uint32_t*>(line + Middle - near - 2);
        const auto* far0 = base0 + Iris::FarOffset;
        const auto* far1 = base1 + Iris::FarOffset;
        for (int count = (part - near) / 2; count > 0; --count) {
            const uint32_t a = far1[square >> Iris::FarShift];
            square += next;
            const uint32_t b = far0[square >> Iris::FarShift];
            square += next + 2;
            next += 4;
            *right++  = a | b << 16;
            *mirror-- = b | a << 16;
        }
    }
}

// One colour for the pixels from x on and before end: `even` in the even columns and `odd` in the odd ones. Two pixels
// at a time, at places where the memory takes two: the compiler must be told that they are such places, or it copies
// byte by byte. And it must be its own copy: the firmware is built with -fno-builtin-memcpy, where std::memcpy is a
// call of a function, here for every two pixels of the white.
inline void go_on(uint16_t* line, int x, int end, uint16_t even, uint16_t odd)
{
    if (x < end && (reinterpret_cast<uintptr_t>(line + x) & 2) != 0) {
        line[x] = x & 1 ? odd : even;
        ++x;
    }
    const uint16_t first = x & 1 ? odd : even, second = x & 1 ? even : odd;
    const uint32_t both  = first | uint32_t(second) << 16;
    for (; x + 1 < end; x += 2) __builtin_memcpy(std::assume_aligned<sizeof(both)>(line + x), &both, sizeof(both));
    if (x < end) line[x] = first;
}

// The colours of whole blocks of a row: so many, from this pixel on, of a run that stands at the first of them and
// then stands behind the last. The tables are those of that pixel and of the one after it. A block that lies all in
// the coarse part of the tables, or all in the fine one, takes four looks; only one across the border between them is
// asked pixel by pixel.
FAST_CODE void EyeRaster::fillBlocks(uint16_t* pixel, int blocks, Seen::Run& along, const uint16_t* base0,
                                     const uint16_t* base1)
{
    constexpr int Near        = Iris::NearRadius * Iris::NearRadius;
    constexpr int32_t NearEnd = Near << Seen::Bits;
    constexpr int NearBits    = Seen::Bits + Iris::NearShift;
    constexpr int FarBits     = Seen::Bits + Iris::FarShift;
    static_assert(Seen::Block == 4);
    const uint16_t* const far0 = base0 + Iris::FarOffset;
    const uint16_t* const far1 = base1 + Iris::FarOffset;
    Seen::Run run              = along;  // Its numbers stay at hand in the loop.
    for (; blocks > 0; --blocks, pixel += Seen::Block) {
        const int32_t first = run.square, each = run.each();
        run.on();
        // The four pixels lie between the two ends of the block. What a pixel adds is rounded down, so they may be up
        // to 3 below the lower end: from 4 on none of them is below zero.
        const int32_t low = std::min(first, run.square), high = std::max(first, run.square);
        if (low >= NearEnd) {
            pixel[0] = far0[first >> FarBits];
            pixel[1] = far1[(first + each) >> FarBits];
            pixel[2] = far0[(first + 2 * each) >> FarBits];
            pixel[3] = far1[(first + 3 * each) >> FarBits];
        } else if (high < NearEnd && low >= Seen::Block) {
            pixel[0] = base0[first >> NearBits];
            pixel[1] = base1[(first + each) >> NearBits];
            pixel[2] = base0[(first + 2 * each) >> NearBits];
            pixel[3] = base1[(first + 3 * each) >> NearBits];
        } else {
            for (int k = 0; k < Seen::Block; ++k) {
                int32_t distance = (first + k * each) >> Seen::Bits;
                distance &= ~(distance >> 31);  // Never below zero.
                // Two reads to choose from, and not one read of the table that is chosen: with -fsanitize=undefined
                // GCC 13 works out the index of such a read for one of the tables only. The watch has the same code
                // for both.
                pixel[k] = k & 1 ? base1[distance < Near ? distance >> Iris::NearShift
                                                         : (distance >> Iris::FarShift) + Iris::FarOffset]
                                 : base0[distance < Near ? distance >> Iris::NearShift
                                                         : (distance >> Iris::FarShift) + Iris::FarOffset];
            }
        }
    }
    along = run;
}

// The iris as the ball shows it, and the eye around it: the colour of a pixel is that of its place in the round
// pattern. Beside the iris that place follows the flat disc, and inside the rim the curve of the row. Both are asked
// once for a block of pixels and go straight inside it. A white around the iris is one colour, which is not asked at
// all.
FAST_CODE void EyeRaster::fillSeen(int top, int rows, int left, int width, const Iris& iris, uint16_t* pixels) const
{
    constexpr int Near  = Iris::NearRadius * Iris::NearRadius;
    constexpr int Block = Seen::Block;
    static_assert(int64_t(Near) << Seen::Bits < INT32_MAX);
    // The tables of colours end here. A white is all one colour from nearer on.
    constexpr float TablesEnd = float(Iris::MostSquare - 2 * (1 << Iris::FarShift));
    const Seen& seen = _seen;
    const Lids* lids = _opening;
    const bool even  = iris.even();
    const float plain_from = std::min(iris.evenFrom(), TablesEnd);
    for (int row = 0; row < rows; ++row) {
        const int y               = top + row;
        const Seen::Row& inside   = seen.rows[y];
        uint16_t* const line      = pixels + row * width - left;  // By the column on the screen.
        const bool iris_here      = inside.to > inside.from;
        // The iris, and a pixel more on each side for its edge: or, with light in the whole opening, all that lies
        // between the lids in this row. Nothing where a lid is.
        int from = iris_here ? inside.from - 1 : 0, to = iris_here ? inside.to + 1 : 0;
        if (_whole) {
            from = lids->from(y), to = lids->to(y);
        } else if (lids) {
            from = std::max<int>(from, lids->from(y)), to = std::min<int>(to, lids->to(y));
        }
        from = std::max(from, left), to = std::min(to, left + width);
        if (from >= to) {
            std::memset(line + left, 0, sizeof(uint16_t) * width);
            continue;
        }
        std::memset(line + left, 0, sizeof(uint16_t) * (from - left));
        std::memset(line + to, 0, sizeof(uint16_t) * (left + width - to));
        // The pixels whose colour is asked. Further out the colour at the end of the tables goes on.
        if (_whole && (even || seen.far)) {
            const int lit_from = from, lit_to = to;
            seen.within(y, even ? plain_from : TablesEnd, from, to);
            from = std::min(from, lit_to), to = std::max(to, from);
            go_on(line, lit_from, from, iris.beyond(y, 0), iris.beyond(y, 1));
            go_on(line, to, lit_to, iris.beyond(y, 0), iris.beyond(y, 1));
            if (from >= to) continue;
        }
        // The halo of an eye that glows lies further out than the rim and its line. Those are asked as they are
        // without it, from the same pixel on: so they keep their places in the tables, to the pixel.
        int rim_from = from;
        if (even && plain_from > Iris::rim_end(pattern_size())) {
            int rim_to = to;
            seen.within(y, Iris::rim_end(pattern_size()), rim_from, rim_to);
            rim_from = std::min(rim_from, to);
        }
        const int in_from = std::clamp<int>(inside.from, rim_from, to), in_to = std::clamp<int>(inside.to, in_from, to);
        const std::array<const uint16_t*, 2> base = {iris.base(y, 0), iris.base(y, 1)};
        // The pixels from x on and before end, of a run that stands at the pixel `start`: at most a block before x.
        const auto span = [&](int start, int x, int end, Seen::Run&& run) {
            // Some pixels of one block, where the span begins in the middle of a block or ends in one.
            const auto some = [&](int from, int to) {
                const int32_t each = run.each();
                for (int k = from - start; k < to - start; ++k) {
                    int32_t distance = (run.square + k * each) >> Seen::Bits;
                    distance &= ~(distance >> 31);  // Never below zero.
                    line[start + k] = base[(start + k) & 1][distance < Near ? distance >> Iris::NearShift
                                                                            : (distance >> Iris::FarShift) + Iris::FarOffset];
                }
            };
            if (start < x) {
                some(x, std::min(end, start + Block));
                // The numbers of a row have room to its last block, and not beyond it (curve()).
                if (Seen::Eased && start + Block >= end) return;
                run.on();
                start += Block;
            }
            if (start >= end) return;
            // A block is an even number of pixels: each second pixel of all of them has the same table.
            const int whole = (end - start) / Block;
            fillBlocks(line + start, whole, run, base[start & 1], base[~start & 1]);
            start += whole * Block;
            if (start < end) some(start, end);
        };
        if (from < rim_from) span(from, from, rim_from, seen.flat(from, y));
        if (rim_from < in_from) span(rim_from, rim_from, in_from, seen.flat(rim_from, y));
        if (in_from < in_to) {
            const int blocks = (in_from - inside.from) / Block;
            span(inside.from + blocks * Block, in_from, in_to, inside.run.after(blocks));
        }
        if (in_to < to) span(in_to, in_to, to, seen.flat(in_to, y));
    }
}

// Under the edge of a shape a pixel keeps a part of its light. The cover is 1..31 of 32 parts.
inline uint16_t under_edge(uint16_t pixel, int cover)
{
    return dim(pixel, 32 - cover);
}

// The cover of every edge in a band, row by row. The edges and the pixels have a function each, and what is rare has
// more of them: so the processor has a register for nearly every number in the loops that go over all of them.
[[gnu::noinline]] void EyeRaster::crossRows(int top, int rows, int half, const uint16_t* edge, const uint16_t* last)
{
    constexpr int Cells = ScreenSize + 2, Right = ScreenSize * Sub;
    Outlines& work                       = _work->outlines;
    const EyeFigure::Point* const points = work.points.data();
    int16_t* const covers                = work.cover[half][0].data();
    uint32_t* const marks                = _touched[half][0].data();
    static_assert(sizeof(work.cover[0][0]) == Cells * sizeof(int16_t) &&
                  sizeof(_touched[0][0]) == Words * sizeof(uint32_t));
    const int above = top * Sub, limit = rows * Sub;
    for (; edge != last; ++edge) {
        const int k               = *edge;
        const EyeFigure::Point *a = &points[k], *b = a;  // The upper end, and the lower one.
        a += k % PointsEach == 0 ? PointsEach - 1 : -1;
        int sign = _hole[k / PointsEach] ? -1 : 0;  // All bits of it, to turn a number round.
        if (a->y > b->y) std::swap(a, b), sign = ~sign;
        const int upper = a->y - above, lower = b->y - above;
        const int from = std::max(upper, 0), to = std::min(lower, limit);
        if (from >= to) continue;
        const int x0 = a->x, x1 = b->x;
        if (unsigned(x0) > unsigned(Right) || unsigned(x1) > unsigned(Right)) [[unlikely]] {
            each_row(x0, upper, x1, lower, rows, sign != 0, [&](int row, int x0, int x1, int height) {
                cross_far(covers + row * Cells, marks + row * Words, x0, x1, height);
            });
            continue;
        }
        // The same steps as in each_row().
        const int row     = from >> SubBits;
        int16_t* cover    = covers + row * Cells;
        uint32_t* touched = marks + row * Words;
        if ((lower - 1) >> SubBits == upper >> SubBits) {
            cross(cover, touched, x0, x1, ((to - from) ^ sign) - sign);
            continue;
        }
        const int slope = (x1 - x0) * 4096 / (lower - upper);
        int place       = x0 * 4096 + slope * (from - upper);
        int left = to - from, step = Sub - (from & (Sub - 1));
        do {
            step             = std::min(step, left);
            const int before = place;
            place += slope * step;
            cross(cover, touched, before >> 12, place >> 12, (step ^ sign) - sign);
            cover += Cells;
            touched += Words;
            left -= step;
            step = Sub;
        } while (left > 0);
    }
}

// The highest column of the marks: no cell has it.
constexpr int EndMark = (ScreenSize + 2 + 31) / 32 * 32 - 1;
static_assert(EndMark > ScreenSize + 2);

// Where the shapes lie in a row, and what is not simply black there.
struct EyeRaster::Laid {
    int y;
    // What lies under all of a shape. It is a number of the row, or the compiler would make a call of memset() of every
    // two pixels of it.
    uint16_t black;
    // The columns that are drawn, and those among them in which the part of the shapes that stays red may be: if there
    // is none, both of these are `end`.
    int first, end;
    int red_from, red_to;
    // The block of the row that was asked for last, and the run from there on: the next pixel is mostly in it too.
    int block = -1;
    Seen::Run run{};
    // A span between two edges goes on from the pixel before it, the last one of an edge: 1, and 0 for a pixel alone.
    // The run that has come into a block from the one before it may be another by a hair than the one asked for there.
    int after = 0;
};

// The pixels of a row from x on and before `to` under one cover, wherever they lie.
[[gnu::noinline]] void EyeRaster::layAny(uint16_t* line, int x, int to, int cover, Laid& laid, const Iris& iris) const
{
    const auto black = [&](int x, int to) {
        if (cover >= 32)
            go_on(line, x, to, laid.black, laid.black);
        else
            for (; x < to; ++x) line[x] = under_edge(line[x], cover);
    };
    const int start = x;
    x               = std::max(x, laid.first);
    to              = std::min(to, laid.end);
    // Near the middle the shapes are not black.
    const int red_from = std::max(x, laid.red_from), red_to = std::min(to, laid.red_to);
    if (red_from >= red_to) return black(x, to);
    black(x, red_from);
    const int y           = laid.y;
    const uint16_t* core0 = iris.core(y, 0);
    const uint16_t* core1 = iris.core(y, 1);
    const auto red        = [&](int at, uint16_t under) {
        line[at] = cover >= 32 ? under : blend(line[at], under, 32 - cover);
    };
    if (_plain) {
        const int dy = y - Middle, height = dy * dy + dy;
        for (int at = red_from; at < red_to; ++at) {
            const int side = at < Middle ? Middle - 1 - at : at - Middle;
            // Two reads to choose from: see fillBlocks().
            red(at, side & 1 ? core1[(side * side + side + height) >> Iris::CoreShift]
                             : core0[(side * side + side + height) >> Iris::CoreShift]);
        }
    } else {
        // Where each pixel is in the round pattern, as for the iris itself.
        const Seen::Row& inside = _seen.rows[y];
        const int in_at         = std::clamp<int>(inside.from, red_from, red_to);
        const int in_stop       = std::clamp<int>(inside.to, in_at, red_to);
        black(red_from, in_at);
        const int first = std::max({start - laid.after, laid.first, laid.red_from, int(inside.from)});
        const int block = (std::min(first, in_at) - inside.from) / Seen::Block;
        if (in_at < in_stop && block != laid.block) laid.block = block, laid.run = inside.run.after(block);
        Seen::Run run = laid.run;
        if ((in_at - inside.from) / Seen::Block != block) run.on();
        int part       = (in_at - inside.from) % Seen::Block;
        int32_t each   = run.each();
        int32_t square = run.square + part * each;
        for (int at = in_at; at < in_stop; ++at) {
            int32_t distance = square >> Seen::Bits;
            distance &= ~(distance >> 31);
            const int place = distance >> Iris::CoreShift;
            red(at, place < Iris::CoreCount ? (at & 1 ? core1 : core0)[place] : 0);
            square += each;
            if (++part == Seen::Block) {
                run.on();
                part = 0, square = run.square, each = run.each();
            }
        }
        black(in_stop, red_to);
    }
    black(red_to, to);
}

// Lays the shapes over a row and leaves its cover empty. Its first mark lies in this word, and behind the last one it
// has a mark that is none.
[[gnu::noinline]] void EyeRaster::layRow(uint16_t* line, int word, uint32_t* touched, int16_t* sums, int shift,
                                         Laid& laid, const Iris& iris) const
{
    // The columns that are simply black: first those before the red ones, then those behind them.
    int from = laid.first, to = laid.red_from;
    const uint16_t black = laid.black;
    // The cover changes only in the columns that an edge has touched, and they come in runs, mostly of a few: the
    // pixels that the edge crosses. Between two runs it stays as it is.
    int x = from, sum = 1 << (shift - 1), cover = 0;
    touched += word;
    for (int column = word * 32;; column += 32) {
        uint32_t bits = *touched;
        *touched++    = 0;
        for (int at = column; bits != 0;) {
            const int gap = std::countl_zero(bits);
            bits <<= gap;
            const int count = std::countl_one(bits);
            bits            = bits << (count - 1) << 1;
            at += gap;
            const int next = at + count;
            if (((at - from) | (to - next)) < 0) [[unlikely]] {
                laid.after = 1;
                if (cover > 0) layAny(line, x, at, cover, laid, iris);
                if (at == EndMark) return;
                laid.after = 0;
                x          = at;
                if (at >= laid.red_to) from = laid.red_to, to = laid.end;
                if (at < from || next > to) {
                    for (; at < next; ++at) {
                        sum += sums[at];
                        sums[at] = 0;
                        cover    = std::clamp(sum >> shift, 0, 32);
                        if (cover > 0) layAny(line, at, at + 1, cover, laid, iris);
                    }
                    x = std::max(at, from);
                    continue;
                }
            }
            if (cover >= 32) {
                // Most of these are a pixel or two along the edge of a shape: too short for go_on().
                for (; x < at; ++x) line[x] = black;
            } else if (cover > 0 && at > x) [[unlikely]] {
                layAny(line, x, at, cover, laid, iris);
            }
            // The work for every pixel of an edge.
            uint16_t* pixel = line + at;
            int16_t* change = sums + at;
            for (int left = count; left > 0; --left, ++pixel, ++change) {
                sum += *change;
                *change = 0;
                cover   = sum >> shift;
                if (unsigned(cover - 1) < 31) [[likely]] {
                    *pixel = under_edge(*pixel, cover);
                } else if (cover > 0) {
                    *pixel = black;
                }
            }
            x = at = next;
        }
    }
}

void EyeRaster::drawOutlines(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels)
{
    const int band = top / HalfRows;
    const uint16_t* const edges = _work->outlines.edges.data();
    // From a sum to 0..32.
    const int shift = std::countr_zero(unsigned(Full / 32)) + (_copies == 2 ? 1 : 0);
    static_assert(MaxCopies == 2);
    PartClock clock;
    // An eye without shapes, and what lies above and below them.
    if (_first[0][band] != _first[0][band + 1]) {
        crossRows(top, rows, half, edges + _first[0][band], edges + _first[0][band + 1]);
        clock.to(_times[half].edges);
        layBlack(top, rows, half, left, width, shift, iris, pixels);
        clock.to(_times[half].lay);
    }
    for (int layer = 1; layer < _layers; ++layer) {
        const uint16_t *edge = edges + _first[layer][band], *const last = edges + _first[layer][band + 1];
        const bool waves = _waving && _waves->on[layer - 1];
        while (edge != last) {
            // All of them at once, or those that are lit as far as each other.
            const uint16_t* until = last;
            Tint tint             = _tints[layer - 1];
            if (waves) {
                const auto shape = [&](const uint16_t* one) { return *one / PointsEach % _count; };
                const int step   = _waves->step[shape(edge)];
                tint             = waving(layer, shape(edge));
                for (until = edge; until != last && _waves->step[shape(until)] == step;) ++until;
            }
            crossRows(top, rows, half, edge, until);
            clock.to(_times[half].edges);
            for (int row = 0; row < rows; ++row) {
                const auto [first, end] = seenIn(top + row, left, width);
                layInk(pixels + row * width - left, _touched[half][row].data(), _work->outlines.cover[half][row].data(),
                       shift, first, end, tint);
            }
            clock.to(_times[half].lay);
            edge = until;
        }
    }
}

// The columns of a row in which a shape may be seen: from the first, and before the second.
std::pair<int, int> EyeRaster::seenIn(int y, int left, int width) const
{
    const Seen::Row& inside = _seen.rows[y];
    int first = 0, end = 0;
    if (_plain) {
        const int part = _half_width[y];
        first = Middle - part, end = Middle + part;
    } else if (inside.to > inside.from) {
        first = std::max<int>(inside.from - 1, left), end = std::min<int>(inside.to + 1, left + width);
    }
    // Nothing where a lid is: the lids only take light away at their edges.
    if (_opening) first = std::max<int>(first, _opening->from(y)), end = std::min<int>(end, _opening->to(y));
    return {first, end};
}

// Lays the shapes of an ink over a row, and leaves its cover and its marks empty.
void EyeRaster::layInk(uint16_t* line, uint32_t* touched, int16_t* sums, int shift, int first, int end, Tint tint) const
{
    int sum = 1 << (shift - 1), cover = 0, x = 0;
    const auto lay = [&](int to) {
        const int part = std::clamp(cover, 0, 32) * tint.part >> 5;
        if (part == 0) return;
        const int stop = std::min(to, end);
        for (int at = std::max(x, first); at < stop; ++at) line[at] = blend(line[at], tint.pixel, uint32_t(32 - part));
    };
    for (int word = 0; word < Words; ++word) {
        for (uint32_t bits = touched[word]; bits != 0;) {
            const int bit = std::countl_zero(bits), at = word * 32 + bit;
            bits &= ~(0x80000000u >> bit);
            // Up to here the cover stays as it was, and from here on it is another one.
            lay(at);
            sum += sums[at];
            sums[at] = 0;
            cover    = sum >> shift;
            x        = at;
        }
        touched[word] = 0;
    }
    lay(ScreenSize);
}

// Lays the black shapes over some rows whose covers are there.
void EyeRaster::layBlack(int top, int rows, int half, int left, int width, int shift, const Iris& iris,
                         uint16_t* pixels)
{
    const int core_radius = iris.coreRadius();
    const Seen& seen      = _seen;
    for (int row = 0; row < rows; ++row) {
        uint32_t* const touched = _touched[half][row].data();
        int word                = 0;
        while (word < Words && touched[word] == 0) ++word;
        if (word == Words) continue;
        touched[Words - 1] |= 1;  // The mark behind the last one, in the column EndMark.
        const int y             = top + row;
        const auto [first, end] = seenIn(y, left, width);
        Laid laid{.y = y, .black = 0, .first = first, .end = end, .red_from = 0, .red_to = 0};
        // The columns in which the part of the shapes that stays red may be.
        int red_from = 0, red_to = 0;
        if (core_radius > 0 && _plain) {
            const int inner = width_within(y, core_radius * core_radius);
            red_from = Middle - inner, red_to = Middle + inner;
        } else if (core_radius > 0 && y >= seen.core_top && y < seen.core_bottom) {
            red_from = seen.core_left, red_to = seen.core_right;
        }
        red_from = std::max(red_from, laid.first), red_to = std::min(red_to, laid.end);
        laid.red_from = red_from < red_to ? red_from : laid.end;
        laid.red_to   = red_from < red_to ? red_to : laid.end;
        layRow(pixels + row * width - left, word, touched, _work->outlines.cover[half][row].data(), shift, laid, iris);
    }
}

// Even is for a blur that goes once around: then the angle of a block does not matter.
template <bool Even>
[[gnu::always_inline]] inline void EyeRaster::drawBlocks(int top, int rows, int half, int left, int width,
                                                         const Iris& iris, uint16_t* pixels)
{
    PartClock clock;
    static constexpr int Stride = sizeof(Ring);
    const auto* table           = reinterpret_cast<const uint8_t*>(_work->rings.data());
    const uint16_t* shades      = _shades->data()->data();
    if (_busy.from > _busy.to) return;
    EYES_FROM_SIZE int Reach = reach_at(pattern_size());
    // The blocks of every ring with something in it lie between two circles.
    const float inside    = _busy.from - 0.75f;
    const float outside   = _busy.to + 0.75f;
    const int core_radius = iris.coreRadius();
    const int offset      = int(_offset);

    // Two rows of pixels at a time: one row of blocks.
    for (int pair = 0; pair < rows; pair += 2) {
        const int y      = top + pair;
        const int down   = y / 2 - Centre;  // Blocks below the middle.
        const int height = std::abs(down);
        if (height >= outside) continue;
        const int across = std::min(std::max(_half_width[y], _half_width[y + 1]) / 2, Reach);
        // One block more on each side, as the quick root is not exact.
        const float square = float(height * height);
        const int from     = inside > height + 1 ? std::max(int(quick_root(inside * inside - square)) - 1, 0) : 0;
        const int to       = std::min(int(quick_root(outside * outside - square)) + 2, across);
        if (from > to) continue;

        uint16_t* const line = pixels + pair * width - left;  // By the column on the screen.
        // Near the middle the shapes are not black: there each pixel is mixed with the colour below the shape.
        const int reach = core_radius * core_radius;
        const int inner = std::max(width_within(y, reach), width_within(y + 1, reach));
        const int red_from = inner > 0 ? (Middle - inner) / 2 : Blocks;
        const int red_to   = inner > 0 ? (Middle + inner + 1) / 2 : 0;
        const auto red     = [&](int block, uint32_t cover) {
            for (int row = 0; row < 2; ++row) {
                const int dy          = y + row - Middle;
                const uint16_t* core0 = iris.core(y + row, 0);
                const uint16_t* core1 = iris.core(y + row, 1);
                for (int at = 2 * block; at < 2 * block + 2; ++at) {
                    const int side       = at < Middle ? Middle - 1 - at : at - Middle;
                    const int index      = (side * side + side + dy * dy + dy) >> Iris::CoreShift;
                    const uint16_t under = index < Iris::CoreCount ? (side & 1 ? core1 : core0)[index] : 0;
                    const uint32_t step  = row ? (at & 1 ? 3 : 7) : (at & 1 ? 5 : 1);
                    const uint32_t part  = cover >= Black ? 0 : (256 - cover + step) >> 3;
                    uint16_t& pixel      = line[row * width + at];
                    pixel                = blend(pixel, under, part);
                }
            }
        };
        // The four pixels of a block under a cover. The steps of the cover are hidden like those of the colours:
        // each pixel rounds in its own way, and takes one of the two shades, like the fields of a chessboard.
        const auto put = [&](int block, uint32_t cover, const uint16_t* shade) {
            if (cover < Clear) return;
            if (block >= red_from && block < red_to) {
                red(block, cover);
                return;
            }
            uint16_t* const upper = line + 2 * block;
            uint16_t* const lower = upper + width;
            if (cover >= Black) {
                upper[0] = upper[1] = lower[0] = lower[1] = 0;
                return;
            }
            const uint32_t light = 256 - cover;
            upper[0]             = shade[((light + 2) >> 4) * 2];
            upper[1]             = shade[((light + 10) >> 4) * 2 + 1];
            lower[0]             = shade[((light + 14) >> 4) * 2 + 1];
            lower[1]             = shade[((light + 6) >> 4) * 2];
        };
        // The cover of a block comes from the table, for the right half of the row and for the left one.
        const auto look = [&](uint32_t place, bool swapped, int x) {
            const uint32_t distance = place >> PlaceBits;
            const uint8_t* ring     = table + (distance >> 1) * Stride + (distance & 1) * MeanAt;
            if constexpr (Even) {
                const uint32_t cover = ring[0];
                if (cover < Clear) return;
                // Two pixels at a time: both are at an even place.
                const auto* four = reinterpret_cast<const uint32_t*>(shades + distance * ShadeRow);
                for (const int block : {Centre + x, Centre - x}) {
                    if (block >= red_from && block < red_to) {
                        red(block, cover);
                    } else {
                        *reinterpret_cast<uint32_t*>(line + 2 * block)         = four[0];
                        *reinterpret_cast<uint32_t*>(line + 2 * block + width) = four[1];
                    }
                    if (x == 0) break;
                }
                return;
            }
            int angle               = place & ((1 << PlaceBits) - 1);
            if (swapped) angle = PlaceTurn / 4 - angle;
            if (down < 0) angle = -angle;
            angle <<= FineShift;
            const auto at = [ring](uint32_t turned) {
                const uint8_t* cell = ring + (turned >> FineBits);
                const int low       = cell[0];
                return uint32_t(low + ((cell[1] - low) * int(turned & ((1 << FineBits) - 1)) >> FineBits));
            };
            const uint16_t* shade = shades + distance * ShadeRow;
            put(Centre + x, at(uint32_t(angle - offset) & (FineTurn - 1)), shade);
            if (x > 0) put(Centre - x, at(uint32_t(FineTurn / 2 - angle - offset) & (FineTurn - 1)), shade);
        };
        // Left of the diagonal the block is the mirror image of one in another row of the table of places.
        const uint16_t* places = _places->data();
        int x                  = from;
        for (int index = places_row(x, Reach) + height - x; x <= to && x < height; ++x) {
            look(places[index], true, x);
            index += Reach - x;
        }
        for (const uint16_t* place = places + places_row(height, Reach) + x - height; x <= to; ++x) {
            look(*place++, false, x);
        }
    }
    clock.to(_times[half].lookup);
}

FAST_CODE void EyeRaster::drawTurned(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels)
{
    drawBlocks<false>(top, rows, half, left, width, iris, pixels);
}

void EyeRaster::drawEven(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels)
{
    drawBlocks<true>(top, rows, half, left, width, iris, pixels);
}

}  // namespace eyes
