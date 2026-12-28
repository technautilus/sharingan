/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What the drawing is asked for in one picture, counted: so many pixels, so many edges, so many places in a table.
// The clock of the computer says nothing about the watch, but these numbers are the same on both.
//
// Nothing here knows a style, an effect or an eye by its name. The numbers come from the parts of the screen after
// they have made the picture: from what they say of themselves, and by letting the lids, their line, the skin, the
// halo, the blood and the negative draw once more, each alone, into an empty picture, and the paint into a white one. A
// new kind of drawing gets a new number here: until it has one, its light in the night is found as light that nobody
// has asked for (Cost::unknown).
#pragma once
#include "../main/apps/app_eyes/engine/model/night.h"
#include "../main/apps/app_eyes/engine/view/eye_screen.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

namespace eyes {

// The counts of a picture, in the order in which they are told.
enum class Asked : int {
    Strips,      // Strips sent in this picture and the nine before it: one whole screen now and then has room.
    Rows,        // Rows with light in them.
    Lit,         // Pixels that are not the night.
    Filled,      // Pixels that get the colour of the iris or of the white, also where a shape or a lid takes it away.
    Looked,      // Those of them whose colour is asked in the tables. A white far from the iris is one tone.
    Written,     // Places written in the tables of colours, without the one tone in which they end.
    Outlines,    // Outlines drawn: each shape once, or twice for a blur and for a pattern that is seen twice.
    Edges,       // Their edges, each once for every half of a strip that it crosses.
    Crossed,     // Pixels that the outlines run through.
    Red,         // Pixels near the middle where a shape is not black, but has a colour of its own.
    Dimmed,      // Pixels from which the lids and their shadow take light.
    Lined,       // Pixels of the line along the lids.
    Around,      // Pixels of the skin around the eye,
    Tones,       // and how often its tone changed in this picture and the nine before it: then all its strips are sent.
    Painted,     // Pixels of the shade and of the fold, which are painted on the skin.
    Beyond,      // Pixels of the halo in the night beyond the lids.
    Blood,       // Pixels of blood.
    Turned,      // Pixels of the negative.
    SpinPoints,  // In a fast spin: points of the outlines on their way into its table,
    SpinPixels,  // and pixels that are made from that table.
    Lacking,     // Outlines that should be there and are not, as the engine has no room for their edges.
    Count,
};
inline constexpr int AskedCount = int(Asked::Count);

inline constexpr std::array<const char*, AskedCount> AskedNames = {
    "strips sent in ten pictures",
    "lit rows",
    "lit pixels",
    "pixels filled with colour",
    "pixels looked up in the colour tables",
    "places written in the colour tables",
    "outlines drawn",
    "edges of the outlines in the strips",
    "pixels that the outlines run through",
    "pixels in the red middle",
    "pixels dimmed by the lids",
    "pixels of the line along the lids",
    "pixels of the skin around the eye",
    "changes of its tone in ten pictures",
    "pixels painted on the skin",
    "pixels of the halo in the night",
    "pixels of blood",
    "pixels of the negative",
    "points in the table of the fast spin",
    "pixels from the table of the fast spin",
    "outlines left out for want of room",
};

// What is laid over the plain eye. Two of them in one picture are more work than each alone.
enum class Layer : int { Glow, Twice, Negative, Blood, Count };
inline constexpr int LayerCount                                 = int(Layer::Count);
inline constexpr std::array<const char*, LayerCount> LayerNames = {"a glow", "outlines drawn twice", "a negative",
                                                                   "blood"};

struct Cost {
    std::array<int, AskedCount> counts{};
    unsigned layers = 0;  // A bit for each Layer.
    int unknown     = 0;  // Lit pixels that none of the parts above has asked for.

    int& operator[](Asked which)
    {
        return counts[int(which)];
    }
    bool has(Layer layer) const
    {
        return (layers >> int(layer) & 1) != 0;
    }
};

/**
 * @brief Draws the pictures of a screen, one after the other, and counts what each was asked for.
 */
class CostMeter {
public:
    // The next picture.
    Cost picture(EyeScreen& screen, float seconds)
    {
        const Parts parts = parts_of(screen);
        const Iris& iris  = *parts.iris;
        const Lids& lids  = *parts.lids;
        Cost cost;
        screen.update(seconds);
        cost[Asked::Written] = written(iris);
        for (int half = 0; half < EyeScreen::Halves; ++half) screen.prepare(half);
        screen.finish();
        cost[Asked::Strips] = draw(screen);

        const Pose pose   = screen.life().pose();
        const bool lidded = !screen.life().quiet();
        const bool whole  = lids.style().whole_eye && lidded && pose.white > 0.0f;
        // The disc of the iris on its ball: a pixel has a squared distance from the middle of the pattern.
        Disc disc;
        Eyeball::Pose look{pose.look.x, pose.look.y, pose.near, pose.tight, pose.press};
        // A whole eye with a size of its own is drawn that much smaller, as EyeScreen::place() tells its ball.
        if (whole) enlarge(look, styles::larger(lids.style()) * pose.sized);
        if (whole) heighten(look, styles::taller(lids.style()) * taller_of(pose));
        disc.set(look, lids);
        const float Rim     = Radius * pattern_size();
        const float looked  = whole && iris.even() ? iris.evenFrom() : float(Iris::MostSquare);
        const float red     = float(iris.coreRadius() * iris.coreRadius());
        std::array<Span, ScreenSize> filled;
        for (int y = 0; y < ScreenSize; ++y) {
            Span& row = filled[y];
            row       = lidded ? Span{lids.from(y), lids.to(y)} : Span{0, ScreenSize};
            if (!whole) row = row.cut(disc.row(y, Rim * Rim));
            cost[Asked::Filled] += row.size();
            cost[Asked::Looked] += row.cut(disc.row(y, looked)).size();
            if (red > 0.0f) cost[Asked::Red] += row.cut(disc.row(y, red)).size();
        }

        cost[Asked::Lacking]    = screen.lacking();
        const EyeFigure& figure = screen.figure();
        if (screen.copies() > 0) {
            cost[Asked::Outlines] = figure.count() * screen.copies();
            cost[Asked::Edges]    = screen.links();
            cost[Asked::Crossed]  = crossed(parts.points, cost[Asked::Outlines], lidded ? &lids : nullptr);
        } else {
            std::array<EyeFigure::Polar, EyeFigure::MaxPolar> points;
            for (int i = 0; i < figure.count(); ++i) cost[Asked::SpinPoints] += figure.polar(i, 1.0f, points.data());
            cost[Asked::SpinPixels] = cost[Asked::Filled];
        }

        // The parts that draw over the eye, each alone.
        if (lidded) {
            _over.assign(_over.size(), 0xFFFF);
            strips(
                [&](int top, int rows, uint16_t* pixels) {
                    if (!lids.covers(top, rows)) lids.draw(top, rows, 0, ScreenSize, pixels);
                },
                _over);
            cost[Asked::Dimmed] = int(_over.size() - std::count(_over.begin(), _over.end(), uint16_t(0xFFFF)));
        }
        _night.assign(_night.size(), 0);
        _tears->set(lids, whole ? pose.blood : Flow{});
        if (lidded) {
            strips([&](int top, int rows, uint16_t* pixels) { parts.halo->draw(top, rows, 0, ScreenSize, pixels); },
                   _night);
            cost[Asked::Beyond] = lit(_night);
            _over.assign(_over.size(), 0);
            strips([&](int top, int rows, uint16_t* pixels) { _tears->draw(top, rows, 0, ScreenSize, pixels); }, _over);
            cost[Asked::Blood] = lit(_over);
            for (std::size_t i = 0; i < _night.size(); ++i) _night[i] |= _over[i];
            _over.assign(_over.size(), 0);
            strips([&](int top, int rows, uint16_t* pixels) { lids.drawLine(top, rows, 0, ScreenSize, pixels); },
                   _over);
            cost[Asked::Lined] = lit(_over);
            for (std::size_t i = 0; i < _night.size(); ++i) _night[i] |= _over[i];
        }
        if constexpr (styles::Skinned) {
            const Skin& skin = *parts.skin;
            _over.assign(_over.size(), 0);
            if (lidded)
                strips([&](int top, int rows,
                           uint16_t* pixels) { if (skin.in(top, rows)) skin.lay(lids, false, top, rows, 0, ScreenSize, pixels); },
                       _over);
            cost[Asked::Around] = lit(_over);
            for (std::size_t i = 0; i < _night.size(); ++i) _night[i] |= _over[i];
            _toned[_drawn % Pictures] = std::exchange(_tone, skin.step()) != skin.step();
            cost[Asked::Tones]        = int(std::count(_toned.begin(), _toned.end(), true));
        }
        if constexpr (styles::Painted) {
            // It takes light away: so it is seen on a white screen.
            _over.assign(_over.size(), 0xFFFF);
            strips(
                [&](int top, int rows, uint16_t* pixels) {
                    screen.paint()->draw(lids, *parts.skin, true, top, rows, 0, ScreenSize, pixels);
                },
                _over);
            cost[Asked::Painted] = int(_over.size() - std::count(_over.begin(), _over.end(), uint16_t(0xFFFF)));
        }
        _over.assign(_over.size(), 0);
        _inversion.set(lidded ? pose.negative : Zone{});
        strips([&](int top, int rows, uint16_t* pixels) { _inversion.draw(top, rows, 0, ScreenSize, pixels); }, _over);
        cost[Asked::Turned] = lit(_over);

        // The finished picture. In the negative the night is grey: only what differs from it is light. All of it
        // lies between the lids, or is known to lie in the night.
        for (int y = 0; y < ScreenSize; ++y) {
            const uint16_t *const pixel = &_picture[y * ScreenSize], *const night = &_over[y * ScreenSize];
            int count = 0, unknown = 0;
            for (int x = 0; x < ScreenSize; ++x) {
                const bool on = pixel[x] != night[x];
                count += on;
                // The edge of the iris is a pixel wide.
                unknown += on && _night[y * ScreenSize + x] == 0 && (x < filled[y].from - 2 || x >= filled[y].to + 2);
            }
            cost[Asked::Lit] += count;
            cost[Asked::Rows] += count > 0;
            cost.unknown += unknown;
        }
        const auto layer = [&](Layer which, bool there) { cost.layers |= unsigned(there) << int(which); };
        layer(Layer::Glow, pose.glow > 0.0f || cost[Asked::Beyond] > 0);
        layer(Layer::Twice, screen.copies() > 1);
        layer(Layer::Negative, cost[Asked::Turned] > 0);
        layer(Layer::Blood, cost[Asked::Blood] > 0);
        return cost;
    }

private:
    struct Span {
        int from = 0, to = 0;
        int size() const
        {
            return std::max(to - from, 0);
        }
        Span cut(Span other) const
        {
            return {std::max(from, other.from), std::min(to, other.to)};
        }
    };
    // Where the ball shows the flat pattern, as EyeRaster finds it beside the iris.
    class Disc {
    public:
        void set(const Eyeball::Pose& pose, const Lids& whose)
        {
            const float Rim = Radius * pattern_size();
            _ball.wear(whose);
            _ball.set(pose);
            _form = _ball.form();
            _x = Radius + _ball.middleX() * Rim, _y = Radius + _ball.middleY() * Rim;
        }
        // The pixels of a row that are nearer to the middle of the pattern than this, squared.
        Span row(int y, float square) const
        {
            const float down = y + 0.5f - _y, lean = _form.xy * down;
            const float room = lean * lean - _form.xx * (_form.yy * down * down - square);
            if (room <= 0.0f) return {};
            const float reach = std::sqrt(room) / _form.xx, middle = _x - lean / _form.xx;
            return Span{int(std::ceil(middle - reach - 0.5f)), int(std::ceil(middle + reach - 0.5f))}.cut(
                {0, ScreenSize});
        }

    private:
        Eyeball _ball;
        Eyeball::Form _form{};
        float _x = 0.0f, _y = 0.0f;
    };

    static constexpr int Pictures = 10;  // That the strips are counted over.

    Night<EyeRaster::Strips> _panel;
    std::array<int, Pictures> _sent{};
    int _drawn                     = 0;
    std::array<bool, Pictures> _toned{};  // Whether the skin got another tone,
    int _tone                      = 0;   // and the one that it has.
    std::vector<uint16_t> _picture = std::vector<uint16_t>(ScreenSize * ScreenSize);
    std::vector<uint16_t> _night = _picture, _over = _picture,
                          _strip  = std::vector<uint16_t>(ScreenSize * EyeRaster::StripRows);
    std::unique_ptr<Tears> _tears = std::make_unique<Tears>();
    std::unique_ptr<Iris> _copy   = std::make_unique<Iris>();
    Inversion _inversion;

    // The parts of the screen that it shows to its log of the fast memory, here by what they are.
    struct Parts {
        const Iris* iris               = nullptr;
        const Lids* lids               = nullptr;
        const Halo* halo               = nullptr;
        const Skin* skin               = nullptr;  // In a build that has one.
        const EyeFigure::Point* points = nullptr;  // Of the outlines, as the ball shows them: not in a fast spin.
    };
    static Parts parts_of(const EyeScreen& screen)
    {
        Parts parts;
        screen.parts([&](const char*, auto* part) {
            using Part = std::remove_cv_t<std::remove_pointer_t<decltype(part)>>;
            if constexpr (std::is_same_v<Part, Iris>) {
                parts.iris = part;
            } else if constexpr (std::is_same_v<Part, Lids>) {
                parts.lids = part;
            } else if constexpr (std::is_same_v<Part, Halo>) {
                parts.halo = part;
            } else if constexpr (std::is_same_v<Part, Skin>) {
                parts.skin = part;
            } else if constexpr (requires { part->outlines.points; }) {
                parts.points = part->outlines.points.data();
            }
        });
        if (!parts.iris || !parts.lids || !parts.halo || !parts.points) std::abort();
        return parts;
    }

    // What the next prepare() writes into the tables of the iris. A copy of it writes the same into tables that hold
    // nothing but a mark, a pure pink that no eye has.
    int written(const Iris& iris)
    {
        constexpr uint16_t Mark = 0x1FF8;
        *_copy                  = iris;
        const auto each         = [&](auto use) {
            for (int row = 0; row < 2; ++row) {
                for (int column = 0; column < 2; ++column) {
                    use(const_cast<uint16_t*>(_copy->base(row, column)), Iris::Count);
                    use(const_cast<uint16_t*>(_copy->core(row, column)), Iris::CoreCount);
                }
            }
        };
        each([&](uint16_t* table, int count) { std::fill_n(table, count, Mark); });
        for (int half = 0; half < Iris::Halves; ++half) _copy->update(half);
        int places = 0;
        each([&](const uint16_t* table, int count) {
            const uint16_t end = table[count - 1];
            for (int i = 0; i < count; ++i) places += table[i] != Mark && table[i] != end;
        });
        return places;
    }

    // Draws the strips that the panel needs, and the others for the counts. Says how many were sent lately.
    int draw(EyeScreen& screen)
    {
        _panel.begin();
        int sent = 0;
        for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
            sent += _panel.needed(strip, screen.ground(strip)) != Sending::None;
            for (int half = 0; half < EyeScreen::Halves; ++half) screen.draw(strip, half, _strip.data());
            const int left = EyeScreen::border(strip), width = ScreenSize - 2 * left,
                      top = strip * EyeRaster::StripRows;
            for (int row = 0; row < std::min(EyeRaster::StripRows, ScreenSize - top); ++row)
                std::copy_n(&_strip[row * width], width, &_picture[(top + row) * ScreenSize + left]);
        }
        // The first picture of all fills the panel. It is not one of these.
        if (_drawn++ == 0) return 0;
        _sent[_drawn % Pictures] = sent;
        int all                  = 0;
        for (const int count : _sent) all += count;
        return all;
    }

    // Lets something draw all halves of the strips into one whole picture.
    template <typename Draw>
    static void strips(Draw draw, std::vector<uint16_t>& picture)
    {
        for (int top = 0; top < ScreenSize; top += EyeRaster::HalfRows)
            draw(top, std::min(EyeRaster::HalfRows, ScreenSize - top), &picture[top * ScreenSize]);
    }
    static int lit(const std::vector<uint16_t>& picture)
    {
        return int(picture.size() - std::count(picture.begin(), picture.end(), uint16_t(0)));
    }

    // The rows and the columns that the edges cross, each edge for itself, in the strips that are drawn.
    static int crossed(const EyeFigure::Point* points, int outlines, const Lids* lids)
    {
        constexpr int Sub = int(1.0f / PointUnit), Half = EyeRaster::HalfRows;
        int top = 0, bottom = ScreenSize;
        if (lids)
            top = lids->first() / Half * Half, bottom = std::min((lids->last() + Half - 1) / Half * Half, ScreenSize);
        int64_t sum = 0;
        for (int outline = 0; outline < outlines; ++outline, points += PointsEach) {
            for (int k = 0; k < PointsEach; ++k) {
                const auto a = points[(k + PointsEach - 1) % PointsEach], b = points[k];
                const int from = std::max<int>(std::min(a.y, b.y), top * Sub),
                          to   = std::min<int>(std::max(a.y, b.y), bottom * Sub);
                if (from >= to) continue;
                const int64_t wide = std::abs(a.x - b.x), high = std::abs(a.y - b.y);
                sum += (to - 1) / Sub - from / Sub + 1 + wide * (to - from) / (high * Sub);
            }
        }
        return int(sum);
    }
};

}  // namespace eyes
