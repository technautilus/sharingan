/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "../kinds/change_limits.h"
#include "eye_figure.h"
#include "fast_math.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>

namespace eyes {

namespace {

// The spring of a spin, which says how long a change takes.
using limits::MaxSpeed, limits::RestAngle, limits::RestSpeed, limits::SteadyEnd, limits::StepTime;

constexpr float Pi          = std::numbers::pi_v<float>;
constexpr float AngleWeight = 40.0f;  // Pixels for one radian, when looking for the nearest shape.
constexpr float Bias        = 0.2f;   // Makes the same choice all around where two are equally near.
constexpr float Inside      = 0.92f;  // A second copy hides inside the first, so that edges stay thin.
constexpr float SamePlace = 0.02f;   // Pixels, and with AngleWeight radians: so near two shapes are in the same place.
constexpr float Nearby      = 3.0f;  // Pixels, and with AngleWeight radians: one shape stands where another one stood.

float wrap(float angle)
{
    return angle - 2.0f * Pi * std::round((angle - Bias) / (2.0f * Pi));
}

float smooth(float part)
{
    return part * part * (3.0f - 2.0f * part);
}

float mix(float a, float b, float part)
{
    return a + (b - a) * part;
}

}  // namespace

EyeFigure::Now EyeFigure::now(int index) const
{
    const Shape& shape = _shapes[index];
    switch (shape.motion) {
        case Motion::Rim: {
            // How far it is out: with the front of the ripples, or in its own piece of the way.
            const bool pushed = _change.colours == Colours::Ripples;
            float out         = std::min(_front, feel::Reach) * (1.0f / feel::Reach);
            if (!pushed) {
                const float done = smooth(_change.guests.part(_way));
                out              = shape.ends ? done : 1.0f - done;
            }
            // One that leaves turns ahead, and one that comes catches up from behind.
            const float twist = (shape.ends ? out : -out) * _side * _change.swing;
            const bool gone   = shape.ends && out >= 1.0f;
            return pushed ? Now{1.0f, out * feel::Reach, 0.0f, twist, gone}
                          : Now{1.0f, 0.0f, out * shape.travel, twist, gone};
        }
        case Motion::Ride: {
            // With the front, and slower over the last piece: it has no kink where it stops. It is in its place
            // when the front is that much further, or at the rim.
            const float place = std::max(shape.ends ? shape.from.radius : shape.to.radius, 1.0f);
            const float along = _front / place;
            const float end   = std::min(2.0f - feel::Landing, feel::Reach / place);
            const float left  = (end - along) / (end - feel::Landing);
            const float there = along >= end              ? 1.0f
                                : along <= feel::Landing ? along
                                                         : 1.0f - (1.0f - feel::Landing) * left * left;
            const float part  = shape.ends ? 1.0f - there : there;
            return {part, 0.0f, 0.0f, 0.0f, shape.ends && part >= 1.0f};
        }
        case Motion::Morph: break;
    }
    float part = smooth((shape.sinks ? _change.sink : _change.morph).part(_way));
    // What grows from nothing or shrinks to nothing does so by its area, so that the eye gets darker evenly.
    if (shape.bare) part = shape.ends ? 1.0f - std::sqrt(1.0f - part) : std::sqrt(part);
    return {part, 0.0f, 0.0f, 0.0f, shape.ends && part >= 1.0f};
}

// What follows the way of the change: the front of the ripples and the blur.
void EyeFigure::follow()
{
    _front = feel::front(_change.spread.part(_way), _inward);

    float more = 0.0f;
    if (_change.smear > 0.0f) {
        // The eye sees a blur get longer by a part of itself, not by so many degrees: so it grows slowly at first.
        const float part = _change.around(_change.rings, _way);
        more             = _change.smear * part * part * part;
    }
    // The blur that the last change left goes in the same way, while this one makes its own: together they stay
    // even.
    const float gone = Span(_change.smear > 0.0f ? _change.rings.from : feel::SmearLeft).part(_way);
    const float left = _smeared * (1.0f - gone * gone);
    _smear           = std::min(more + left, feel::AllRings);
}

// How much of an ink is there now.
float EyeFigure::shown(int ink) const
{
    const Shown& one = (*_inks)[ink];
    return _changing ? mix(one.from, one.to, smooth(_change.morph.part(_way))) : one.to;
}

float EyeFigure::reach_of(const EyeDesign& design, int ink)
{
    float sum = 0.0f;
    int count = 0;
    for (const auto& shapes : {design.contours, design.lights})
        for (const Contour& contour : shapes)
            if (contour.ink == ink) sum += contour.radius * contour.repeat, count += contour.repeat;
    return count > 0 ? sum / (Radius * count) : 0.0f;
}

// Whether an ink that is on the screen is the same as one of this eye, and has nothing but the same lights: between two
// eyes with one highlight it stays, and neither fades nor comes anew.
bool EyeFigure::same_lights(const EyeDesign& design, int ink, const Ink& other, int shown, int olds) const
{
    const Ink& one = design.inks[ink - 1];
    const auto same = [](Rgb a, Rgb b) { return a.r == b.r && a.g == b.g && a.b == b.b; };
    if (!same(one.colour, other.colour) || one.strength != other.strength || !same(one.lit, other.lit) ||
        one.lit_strength != other.lit_strength || one.wave != other.wave)
        return false;
    for (const Contour& contour : design.contours)
        if (contour.ink == ink) return false;
    int left = 0;
    for (int i = 0; i < olds; ++i) {
        if (_shapes[i].ink != shown) continue;
        if (!_shapes[i].still) return false;
        ++left;
    }
    if (left == 0) return false;
    for (const Contour& contour : design.lights) {
        if (contour.ink != ink) continue;
        for (int k = 0; k < contour.repeat; ++k, --left) {
            const float angle = contour.angle + 2.0f * Pi * k / contour.repeat;
            const bool there  = std::any_of(_shapes.begin(), _shapes.begin() + olds, [&](const Shape& shape) {
                return shape.ink == shown && shape.hole == contour.hole && shape.from.radius == contour.radius &&
                       std::fabs(std::remainder(shape.from.angle - angle, 2.0f * Pi)) < 1e-4f &&
                       std::equal(shape.from.points.begin(), shape.from.points.end(), contour.points);
            });
            if (!there) return false;
        }
    }
    return left == 0;
}

// The same for the inks. There is room for so many of an eye beside those of the next one: after very quick presses the
// faintest are gone at once, with their shapes.
void EyeFigure::freezeInks()
{
    std::array<int8_t, MaxInks + 1> place{};  // Where an ink is now, counted from 1. 0: it is gone.
    for (int i = 0; i < _ink_count; ++i) (*_inks)[i].from = (*_inks)[i].to = shown(i);
    const auto fainter = [&](int i) {
        int count = 0;
        for (int k = 0; k < _ink_count; ++k)
            count += (*_inks)[k].from > (*_inks)[i].from || ((*_inks)[k].from == (*_inks)[i].from && k < i);
        return count;
    };
    std::array<bool, MaxInks> stays{};
    for (int i = 0; i < _ink_count; ++i) stays[i] = (*_inks)[i].from > 0.0f && fainter(i) < MostInks;
    int kept = 0;
    for (int i = 0; i < _ink_count; ++i) {
        if (!stays[i]) continue;
        (*_inks)[kept] = (*_inks)[i];
        place[i + 1]   = int8_t(++kept);
    }
    _ink_count = kept;
    int left   = 0;
    for (int i = 0; i < _count; ++i) {
        const int now = place[_shapes[i].ink];
        if (_shapes[i].ink > 0 && now == 0) continue;
        _shapes[i].ink = uint8_t(now);
        if (left != i) _shapes[left] = _shapes[i];
        ++left;
    }
    _count = left;
}

// Makes what is on the screen the start of the next change.
void EyeFigure::freeze()
{
    int kept = 0;
    for (int i = 0; i < _count; ++i) {
        Shape& shape  = _shapes[i];
        const Now now = this->now(i);
        if (now.gone) continue;
        const float part = now.part;
        if (now.push > 0.0f || now.slide > 0.0f) {
            // On its way to the rim it has another outline. Its new middle is the middle of that.
            const float keep  = 1.0f - now.push / feel::Reach;
            const float push  = now.push / PointUnit;
            const float reach = feel::Reach / PointUnit;
            std::array<float, 2 * PointsEach> pushed;
            float sum_x = 0.0f, sum_y = 0.0f;
            for (int k = 0; k < PointsEach; ++k) {
                float x            = (shape.to.radius + now.slide) / PointUnit + shape.to.points[2 * k];
                float y            = shape.to.points[2 * k + 1];
                const float length = std::hypot(x, y);
                float factor       = length >= 1.0f ? keep + push / length : 0.0f;
                if (length * factor > reach) factor = reach / length;
                x = length >= 1.0f ? x * factor : push;
                y *= factor;
                pushed[2 * k] = x, pushed[2 * k + 1] = y;
                sum_x += x, sum_y += y;
            }
            const float length = std::hypot(sum_x, sum_y);
            const float c      = length > 0.0f ? sum_x / length : 1.0f;
            const float s      = length > 0.0f ? sum_y / length : 0.0f;
            shape.from.radius  = length / PointsEach * PointUnit;
            shape.from.angle   = shape.to.angle + now.twist + std::atan2(s, c);
            for (int k = 0; k < PointsEach; ++k) {
                const float x = pushed[2 * k], y = pushed[2 * k + 1];
                shape.from.points[2 * k]     = int16_t(std::lround(x * c + y * s - length / PointsEach));
                shape.from.points[2 * k + 1] = int16_t(std::lround(y * c - x * s));
            }
        } else if (part >= 1.0f) {
            shape.from = shape.to;
        } else {
            shape.from.radius = mix(shape.from.radius, shape.to.radius, part);
            shape.from.angle  = mix(shape.from.angle, shape.to.angle, part);
            go(shape.from, shape.to, part);
            for (int k = 0; k < 2 * PointsEach; ++k)
                shape.from.points[k] = int16_t(std::lround(mix(shape.from.points[k], shape.to.points[k], part)));
        }
        // The same place: after many changes the angle would be too large to be exact.
        shape.from.angle = std::remainder(shape.from.angle, 2.0f * Pi);
        shape.ends       = false;
        shape.bare       = false;
        shape.motion     = Motion::Morph;
        if (kept != i) _shapes[kept] = shape;
        ++kept;
    }
    _count = kept;
    if (_ink_count > 0) freezeInks();
}

// Chooses the point where the old outline begins, so that every point has a short way.
void EyeFigure::align(Pose& from, const Pose& to)
{
    const auto cost = [&](int offset, int step) {
        float sum = 0.0f;
        for (int k = 0; k < PointsEach; k += step) {
            const int j    = (k + offset) % PointsEach;
            const float dx = from.points[2 * j] - to.points[2 * k];
            const float dy = from.points[2 * j + 1] - to.points[2 * k + 1];
            sum += dx * dx + dy * dy;
        }
        return sum;
    };
    int best        = 0;
    float best_cost = std::numeric_limits<float>::max();
    const auto look = [&](int offset) {
        const float c = cost(offset, 4);
        if (c < best_cost) best_cost = c, best = offset;
    };
    for (int offset = 0; offset < PointsEach; offset += 4) look(offset);
    const int middle = best;
    for (int offset = middle + PointsEach - 3; offset <= middle + PointsEach + 3; ++offset) look(offset % PointsEach);
    std::rotate(from.points.begin(), from.points.begin() + 2 * best, from.points.end());
}

std::optional<float> EyeFigure::landing(std::span<const Contour> pattern, int direction, float turn) const
{
    // Where a shape is, if it is just this contour.
    const auto angle_of = [&](int index, const Contour& contour) -> std::optional<float> {
        const Shape& shape = _shapes[index];
        const Now now      = this->now(index);
        if (now.gone || shape.ink > 0 || now.push > 0.0f || now.slide > 0.0f || shape.hole != contour.hole) return {};
        const bool moves = now.part < 1.0f && (shape.from.radius != shape.to.radius || shape.from.angle != shape.to.angle ||
                                               shape.from.points != shape.to.points);
        if (moves || std::fabs(shape.to.radius - contour.radius) > SamePlace) return {};
        if (!std::equal(shape.to.points.begin(), shape.to.points.end(), contour.points)) return {};
        return shape.to.angle + turned();
    };
    // The whole pattern, turned by this angle.
    const auto lies = [&](float turned) {
        for (const Contour& contour : pattern) {
            if (contour.ink > 0) continue;  // It comes and goes in its place.
            for (int k = 0; k < contour.repeat; ++k) {
                const float angle = contour.angle + 2.0f * Pi * k / contour.repeat + turned;
                bool found        = false;
                for (int i = 0; i < _count && !found; ++i) {
                    const auto at = angle_of(i, contour);
                    found         = at && std::fabs(std::remainder(*at - angle, 2.0f * Pi)) * AngleWeight < SamePlace;
                }
                if (!found) return false;
            }
        }
        return true;
    };
    std::optional<float> best;
    const auto first = std::find_if(pattern.begin(), pattern.end(), [](const Contour& one) { return one.ink == 0; });
    if (first == pattern.end()) return best;
    // It is the same after a part of a turn, so there are several ways.
    for (int i = 0; i < _count; ++i) {
        const auto at = angle_of(i, *first);
        if (!at || !lies(*at - first->angle)) continue;
        const float way = turn + std::remainder(-direction * (*at - first->angle) - turn, 2.0f * Pi);
        if (!best || std::fabs(way - turn) < std::fabs(*best - turn)) best = way;
    }
    return best;
}

void EyeFigure::show(const EyeDesign& design, int direction, const Change& change, bool backward, int own)
{
    const auto pattern = design.contours.first(std::min(design.contours.size(), std::size_t(own)));
    const bool joins   = change.guests.to > change.guests.from;
    const float turn   = joins ? landing(pattern, direction, change.turn).value_or(change.turn) : change.turn;
    // The change takes over what the hand has done, and what is left of a change before it.
    _smeared = _changing ? _smear : 0.0f;
    _angle += _hand;
    _speed = std::clamp(_speed + _hand_speed, -feel::TopSpeed, feel::TopSpeed);
    _hand = _hand_speed = 0.0f;
    freeze();
    _change            = backward ? change.reversed() : change;
    _inward            = backward;
    _change.turn       = turn;
    _joins             = joins;
    const bool ripples = change.colours == Colours::Ripples;
    // The old shapes sink where they stand, and the new ones come out there. The lesser eye is the new one backward.
    const bool sinks    = change.sinks();
    const bool old_stay = change.in_place || (sinks && !backward), new_stay = change.in_place || (sinks && backward);
    const bool apart = change.in_place || sinks;

    // Where the new shapes are, without their outlines.
    struct Place {
        const Contour* contour;
        float radius, angle;
        int8_t old;
        bool guest, still;
        uint8_t order;
    };
    std::array<Place, MaxShapes> news;
    int count = 0;
    const auto add = [&](const Contour& contour, bool guest, bool still) {
        for (int k = 0; k < contour.repeat && count < MaxShapes; ++k) {
            news[count++] = {&contour,
                             contour.radius,
                             contour.angle + 2.0f * Pi * k / contour.repeat,
                             -1,
                             guest,
                             still,
                             order_of(k, contour.repeat)};
        }
    };
    int index = 0;
    for (const Contour& contour : design.contours) add(contour, index++ >= own, false);
    for (const Contour& contour : design.lights) add(contour, false, true);
    // There must be room for every new shape. Only very quick presses leave so many old ones.
    _count         = std::min(_count, MaxShapes - count);
    const int olds = _count;
    for (int i = 0; i < olds; ++i)
        if (!_shapes[i].still) _shapes[i].from.angle += _angle + direction * turn;
    _angle = -direction * turn;

    const auto distance = [&](int old, const Place& place) {
        const Shape& shape = _shapes[old];
        // What has an ink turns into nothing else.
        if (shape.hole != place.contour->hole || shape.ink > 0 || place.contour->ink > 0)
            return std::numeric_limits<float>::max();
        if (joins && shape.guest != place.guest) return std::numeric_limits<float>::max();
        const float turn = wrap(place.angle - shape.from.angle) * AngleWeight;
        const float way  = place.radius - shape.from.radius;
        const float far  = turn * turn + way * way;
        // Where none turns into another one, a shape stays if the new eye has it too.
        const bool same = far <= Nearby * Nearby &&
                          std::equal(shape.from.points.begin(), shape.from.points.end(), place.contour->points);
        return apart && !same ? std::numeric_limits<float>::max() : far;
    };

    // First one to one, always the nearest two that are left. With ripples no shape turns into another one: all go with
    // the front.
    std::array<int8_t, MaxShapes> taken;
    taken.fill(-1);
    while (!ripples) {
        float best = std::numeric_limits<float>::max();
        int o = -1, n = -1;
        for (int i = 0; i < count; ++i) {
            if (news[i].old >= 0) continue;
            for (int j = 0; j < olds; ++j) {
                if (taken[j] >= 0) continue;
                const float d = distance(j, news[i]);
                if (d < best) best = d, o = j, n = i;
            }
        }
        if (n < 0) break;
        news[n].old = int8_t(o);
        taken[o]    = int8_t(n);
    }

    // The inks of the old eye go, and those of the new one come, each with its shapes in their places. Lights that both
    // eyes have stay. Of both eyes a later ink lies above an earlier one.
    const int inks = int(std::min(design.inks.size(), std::size_t(MostInks)));
    std::array<uint8_t, MaxInks + 1> old_at{};  // Where an ink is now, counted from 1.
    std::array<uint8_t, MostInks + 1> new_at{};
    if (inks > 0 || _ink_count > 0) {
        const Inks were = *_inks;
        const int had   = _ink_count;
        _ink_count      = 0;
        int went = 0, came = 0;
        const auto all_up_to = [&](int old, int now) {
            while (went < old) {
                (*_inks)[_ink_count]    = were[went];
                (*_inks)[_ink_count].to = 0.0f;
                old_at[++went]          = uint8_t(++_ink_count);
            }
            while (came < now) {
                (*_inks)[_ink_count] = {design.inks[came], reach_of(design, came + 1), 0.0f, 1.0f, came + 1};
                new_at[++came]       = uint8_t(++_ink_count);
            }
        };
        for (int ink = 1; ink <= inks; ++ink) {
            for (int old = went + 1; old <= had; ++old) {
                if (!same_lights(design, ink, were[old - 1].ink, old, olds)) continue;
                all_up_to(old - 1, ink - 1);
                for (int j = 0, n = 0; j < olds; ++j) {
                    if (_shapes[j].ink != old) continue;
                    while (news[n].contour->ink != ink) ++n;
                    _shapes[j].order = news[n].order;
                    taken[j] = int8_t(n), news[n++].old = int8_t(j);
                }
                (*_inks)[_ink_count]    = were[old - 1];
                (*_inks)[_ink_count].to = 1.0f;
                (*_inks)[_ink_count].number = ink;
                old_at[old] = new_at[ink] = uint8_t(++_ink_count);
                went = old, came = ink;
                break;
            }
        }
        all_up_to(had, inks);
    }

    // How far a shape has to slide out along its own direction until its last point is at the rim.
    const auto travel = [](const Pose& pose) {
        float nearest = feel::Reach;
        for (int k = 0; k < PointsEach; ++k) {
            const float x = pose.radius + pose.points[2 * k] * PointUnit;
            nearest       = std::min(nearest, std::hypot(x, pose.points[2 * k + 1] * PointUnit));
        }
        return feel::Reach - nearest;
    };

    for (int j = 0; j < olds; ++j) {
        Shape& shape = _shapes[j];
        shape.ends   = taken[j] < 0;
        take(shape.to, shape.from);
        shape.sinks  = shape.ends && sinks && !backward;
        shape.bare   = false;
        shape.stays  = false;
        shape.motion = Motion::Morph;
        if (shape.ink > 0) {
            shape.ink   = old_at[shape.ink];
            shape.to    = shape.from;
            shape.sinks = false;
            continue;
        }
        if (ripples || (joins && shape.guest && shape.ends)) {
            shape.to = shape.from;
            if (ripples && backward) {
                // Into the pupil, on the front.
                shape.motion = Motion::Ride;
                if (!shape.hole) shape.to.radius = 0.0f;
                shape.to.angle += direction * change.swing;
                shape.to.points.fill(0);
            } else {
                shape.motion = Motion::Rim;
                shape.travel = travel(shape.to);
            }
            continue;
        }
        // Old shapes that are left melt into the nearest new one, or shrink away. Nothing may be left of them when
        // the change is over: anything that sticks out or covers a hole would suddenly be gone at the end.
        int n = taken[j];
        if (n < 0) {
            float best = std::numeric_limits<float>::max();
            for (int i = 0; i < count; ++i) {
                if (const float d = distance(j, news[i]); d < best) best = d, n = i;
            }
        }
        if (n >= 0 && !(shape.hole && shape.ends)) {
            const Place& place = news[n];
            shape.to.radius    = place.radius;
            shape.to.angle     = shape.from.angle + wrap(place.angle - shape.from.angle);
            const bool same = std::equal(shape.from.points.begin(), shape.from.points.end(), place.contour->points);
            if (shape.ends && same) {
                // Two shapes melt into one: this one is hidden in the other when it is gone.
                for (int k = 0; k < 2 * PointsEach; ++k) shape.to.points[k] = int16_t(shape.from.points[k] * Inside);
            } else if (shape.ends) {
                shape.to.points.fill(0);
                shape.bare = true;
            } else {
                std::copy_n(place.contour->points, 2 * PointsEach, shape.to.points.begin());
                mark(shape.to, *place.contour);
                lead(shape.from, shape.to);
                shape.guest = place.guest;
                shape.stays = joins && !place.guest;
                if (shape.stays) {
                    shape.from = shape.to;  // It is there already.
                } else {
                    align(shape.from, shape.to);
                }
            }
        } else {
            shape.to.radius = shape.hole || old_stay ? shape.from.radius : 0.0f;
            shape.to.angle  = shape.from.angle;
            shape.to.points.fill(0);
            shape.bare = true;
        }
    }
    for (int i = 0; i < count && _count < MaxShapes; ++i) {
        if (news[i].old >= 0) continue;
        const Place& place = news[i];
        Shape& shape       = _shapes[_count++];
        shape.hole         = place.contour->hole;
        shape.ends         = false;
        shape.sinks        = sinks && backward;
        shape.guest        = place.guest;
        shape.bare         = false;
        shape.stays        = false;
        shape.motion       = Motion::Morph;
        shape.to.radius    = place.radius;
        shape.to.angle     = place.angle;
        std::copy_n(place.contour->points, 2 * PointsEach, shape.to.points.begin());
        mark(shape.to, *place.contour);
        take(shape.from, shape.to);
        shape.still = place.still;
        shape.order = place.order;
        shape.ink   = place.contour->ink <= inks ? new_at[place.contour->ink] : 0;
        if (shape.ink > 0) {
            shape.from  = shape.to;
            shape.sinks = false;
            continue;
        }
        if (ripples || (joins && place.guest)) {
            shape.from = shape.to;
            if (ripples && !backward) {
                // Out of the pupil, on the front.
                shape.motion = Motion::Ride;
                if (!shape.hole) shape.from.radius = 0.0f;
                shape.from.angle -= direction * change.swing;
                shape.from.points.fill(0);
            } else {
                shape.motion = Motion::Rim;
                shape.travel = travel(shape.to);
            }
            continue;
        }
        // New shapes that are left split off from the nearest old one, or grow out of the middle.
        int o      = -1;
        float best = std::numeric_limits<float>::max();
        for (int j = 0; j < olds && !shape.hole; ++j)
            if (const float d = distance(j, place); d < best) best = d, o = j;
        shape.from.points.fill(0);
        shape.bare = true;
        if (o >= 0) {
            const Pose& old   = _shapes[o].from;
            shape.from.radius = old.radius;
            shape.from.angle  = place.angle - wrap(place.angle - old.angle);
            // A shape that stays the same splits in two of its size. Any other has to grow, as it would cover what is around the
            // old one from the first picture on.
            if (std::equal(old.points.begin(), old.points.end(), place.contour->points)) {
                for (int k = 0; k < 2 * PointsEach; ++k) shape.from.points[k] = int16_t(old.points[k] * Inside);
                shape.bare = false;
            }
        } else {
            shape.from.radius = shape.hole || new_stay ? place.radius : 0.0f;
            shape.from.angle  = place.angle;
        }
    }
    _way          = 0.0f;
    _steady       = -1.0f;
    _steady_speed = 0.0f;
    _side         = float(direction);
    // The damping of a spring that swings over by this much.
    const float swing = std::log(std::max(change.bounce, 1e-4f));
    _damping          = -swing / std::sqrt(Pi * Pi + swing * swing);
    _changing = true;
    _shown    = ++_version;
    follow();
}

void EyeFigure::update(float seconds)
{
    _moved = 0.0f;
    if (!_changing) return;
    // A spring: the speed builds up, has one peak and dies away. It swings over once that can be seen.
    const float stiffness = _change.pace * _change.pace;
    const float damping   = 2.0f * _change.pace * _damping;
    const float before    = _angle;
    for (float left = seconds; left > 0.0f; left -= StepTime) {
        // What the hand has made faster than that gets slower, but not at once.
        const float most = std::max(MaxSpeed, std::fabs(_speed));
        const float step = std::min(left, StepTime);
        _speed += (-stiffness * _angle - damping * _speed) * step;
        _speed = std::clamp(_speed, -most, most);
        _angle += _speed * step;
        _steady_speed += (-stiffness * _steady - damping * _steady_speed) * step;
        _steady += _steady_speed * step;
    }
    _moved = _angle - before;
    if (_steady > -SteadyEnd) _steady = _steady_speed = 0.0f;
    // The change follows the spin, but a spin that was fast already does not make it shorter. The shapes never go
    // back, also when the spin does.
    // A change without a turn has no spin to follow: what still turns then is left of the hand or of the last change.
    const bool arrived = _change.turn <= 0.0f || _angle * _side >= 0.0f;
    const float spun   = arrived ? 1.0f : 1.0f - std::fabs(_angle) / _change.turn;
    _way               = std::max(_way, std::min(spun, 1.0f + _steady));
    if (_steady == 0.0f && std::fabs(_angle) < RestAngle && std::fabs(_speed) < RestSpeed) {
        _way     = 1.0f;
        _smeared = 0.0f;
        follow();
        freeze();
        _angle    = 0.0f;
        _speed    = 0.0f;
        _smear    = 0.0f;
        _changing = false;
        ++_version;
        return;
    }
    if (!waiting()) ++_version;
    follow();
}

void EyeFigure::turn(float angle, float speed, float seconds)
{
    _hand       = std::remainder(_hand + angle, 2.0f * Pi);
    _hand_speed = speed;
    _turning    = angle != 0.0f || speed != 0.0f;
    _moved += speed * seconds;
}

void EyeFigure::outline(int index, float back, float scale, Point* points) const
{
    const Shape& shape = _shapes[index];
    const Now now      = this->now(index);
    if (now.gone) {
        std::fill_n(points, PointsEach, Point{0, 0});
        return;
    }
    const float part   = now.part;
    float turned       = mix(shape.from.angle, shape.to.angle, part) + now.twist;
    if (!shape.still) turned = turned + this->turned() - back;
    const float c      = std::cos(turned) * scale;
    const float s      = std::sin(turned) * scale;
    const float radius = (mix(shape.from.radius, shape.to.radius, part) + now.slide) / PointUnit;
    const float middle = Radius / PointUnit;
    const float keep   = 1.0f - now.push / feel::Reach;
    const float push   = now.push / PointUnit;
    const float reach  = feel::Reach / PointUnit;
    const bool moved   = now.push > 0.0f || now.slide > 0.0f;
    const int16_t* a   = shape.from.points.data();
    const int16_t* b   = shape.to.points.data();
    // It keeps the two pointers as they are here: the loop goes on with them.
    const auto drawn = [&, a, b](int k) {
        return PupilPoint{radius + mix(a[2 * k], b[2 * k], part), mix(a[2 * k + 1], b[2 * k + 1], part)};
    };
    const auto pupil = opening(*this, shape.from, shape.to, part, drawn);
    for (int k = 0; k < PointsEach; ++k, a += 2, b += 2) {
        const PupilPoint at =
            pupil.moves ? pupil.at(k, drawn) : PupilPoint{radius + mix(a[0], b[0], part), mix(a[1], b[1], part)};
        float x = at.x;
        float y = at.y;
        if (moved) {
            // Pushed away from the middle of the eye, the nearer to the rim the flatter. Nothing goes beyond it.
            const float square  = x * x + y * y;
            const float inverse = square >= 1.0f ? inverse_root(square) : 0.0f;
            const float factor  = std::min(keep + push * inverse, reach * inverse);
            x = square >= 1.0f ? x * factor : push;
            y *= factor;
        }
        points[k].x = int16_t(middle + x * c - y * s + 0.5f);
        points[k].y = int16_t(middle + x * s + y * c + 0.5f);
    }
}

int EyeFigure::polar(int index, float scale, Polar* points) const
{
    constexpr float Unit    = FullTurn / (2.0f * Pi);
    constexpr float Quarter = FullTurn / 4.0f;
    constexpr int Fine      = FullTurn / 64;  // An edge that turns further is not straight enough by angle.
    const Shape& shape      = _shapes[index];
    const Now now           = this->now(index);
    if (now.gone) return 0;
    const float part        = now.part;
    const float keep        = 1.0f - now.push / feel::Reach;
    const float push        = now.push / PointUnit;
    // Far above zero, so that the rounding below is the same everywhere.
    const float whole = mix(shape.from.angle, shape.to.angle, part) + now.twist + (shape.still ? 0.0f : this->turned());
    const float turned = whole * Unit + 64.0f * FullTurn + 0.5f;
    const float radius = (mix(shape.from.radius, shape.to.radius, part) + now.slide) / PointUnit;
    const float reach  = feel::Reach / PointUnit;

    using Place      = PupilPoint;
    const auto drawn = [&](int k) {
        const int16_t* a = &shape.from.points[2 * k];
        const int16_t* b = &shape.to.points[2 * k];
        return Place{radius + mix(a[0], b[0], part), mix(a[1], b[1], part)};
    };
    const auto pupil   = opening(*this, shape.from, shape.to, part, drawn);
    const auto place   = [&](int k) { return pupil.moves ? pupil.at(k, drawn) : drawn(k); };
    const auto convert = [&](const Place& at) {
        const float square = at.x * at.x + at.y * at.y;
        if (square < 1.0f) return Polar{int16_t(int(turned) & (FullTurn - 1)), int16_t(push * scale)};
        const float inverse = inverse_root(square);
        // The angle from the nearer axis has a sine below 0.7072, where a short series is exact enough.
        const float ax = std::fabs(at.x), ay = std::fabs(at.y);
        const float sine = std::min(ax, ay) * inverse;
        const float s2   = sine * sine;
        float angle = (((0.11462660f * s2 + 0.04345841f) * s2 + 0.17133196f) * s2 + 0.99983009f) * sine * Unit;
        if (ay > ax) angle = Quarter - angle;
        if (at.x < 0.0f) angle = 2.0f * Quarter - angle;
        if (at.y < 0.0f) angle = -angle;
        // What the front has pushed out is nearer to the rim, and the flatter the nearer. Nothing goes beyond it.
        const float distance = std::min(push + square * inverse * keep, reach);
        return Polar{int16_t(int(turned + angle) & (FullTurn - 1)), int16_t(distance * scale)};
    };

    int count         = 0;
    const Place first = place(0);
    Place here        = first;
    Polar polar       = convert(here);
    for (int k = 0; k < PointsEach; ++k) {
        const Place next       = k + 1 < PointsEach ? place(k + 1) : first;
        const Polar next_polar = convert(next);
        points[count++]        = polar;
        // Near the middle of the screen an edge is cut into pieces.
        const int way    = std::abs(((next_polar.angle - polar.angle + FullTurn / 2) & (FullTurn - 1)) - FullTurn / 2);
        const int pieces = std::min(way / Fine + 1, PolarPieces);
        for (int piece = 1; piece < pieces; ++piece) {
            const float t   = float(piece) / pieces;
            points[count++] = convert({mix(here.x, next.x, t), mix(here.y, next.y, t)});
        }
        here  = next;
        polar = next_polar;
    }
    return count;
}

}  // namespace eyes
