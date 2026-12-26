/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "eye_screen.h"
#include <algorithm>
#include <cmath>
#include <numbers>

namespace eyes {

namespace {

constexpr float BreathTime = 5.2f;
constexpr float OpenTime   = 0.35f;
constexpr float LeaveTime  = 0.16f;
constexpr float Pupil      = 38.833f;  // Of the eyes with tomoe.
constexpr float Dimmed     = 0.70f;    // The eye behind its name.

// The eyes come in this order: those with tomoe, the Mangekyo of different people, the Eternal Mangekyo of two of
// them, and the Rinnegan with the Rinne Sharingan as the last one.
constexpr int FirstMangekyo = 3;
constexpr int FirstEternal  = 18;
constexpr int FirstRinnegan = 20;

// The kind of change between two eyes that are neighbours. It runs backward on the way to the lower eye; after the
// last eye the first one is the lower one too.
const Change& change_between(int one, int other)
{
    const int lower = std::min(one, other), higher = std::max(one, other);
    if (higher >= FirstRinnegan) return feel::Ripples;
    if (higher >= FirstEternal) return feel::Eternal;
    if (lower >= FirstMangekyo) return feel::Rings;
    if (higher >= FirstMangekyo) return feel::Awakening;
    return feel::Tomoe;
}

// The contours of an eye that are its own. An Eternal Mangekyo begins with all of the person's Mangekyo, and the rest
// is the brother's.
int own_contours(int index)
{
    const auto& all     = designs();
    const auto contours = all[index].contours;
    if (index < FirstEternal || index >= FirstRinnegan) return int(contours.size());
    for (int other = FirstMangekyo; other < FirstEternal; ++other) {
        const auto theirs = all[other].contours;
        if (theirs.size() >= contours.size()) continue;
        bool same = true;
        for (size_t i = 0; i < theirs.size(); ++i) same = same && theirs[i].points == contours[i].points;
        if (same) return int(theirs.size());
    }
    return int(contours.size());
}

}  // namespace

EyeScreen::EyeScreen(int first) : _index(first) {}

void EyeScreen::show(int direction)
{
    const int count = int(designs().size());
    const int old   = _index;
    _index          = ((_index + direction) % count + count) % count;
    // A change in the middle of another one goes on from what is on the screen. Ripples need a whole eye to push
    // out, so that one goes through the rings.
    const Change& kind   = change_between(old, _index);
    const bool whole     = _figure->formed() || kind.colours != Colours::Ripples;
    const Change& change = whole ? kind : feel::Rings;
    const bool backward  = whole && _index < old;
    _figure->show(designs()[_index], direction > 0 ? 1 : -1, change, backward, own_contours(_index));
    _iris->show(designs()[_index], change.colours, backward);
}

void EyeScreen::step(int eyes)
{
    if (eyes == 0 || _leaving) return;
    _wheel.stop();  // The figure has its speed already and goes on with it.
    show(eyes);
}

void EyeScreen::touch(bool down, int x, int y, uint32_t now)
{
    if (_leaving) return;
    if (_wheel.touch(down, x, y, now)) _label.toggle();
}

void EyeScreen::leave()
{
    _leaving = true;
}

void EyeScreen::update(float seconds)
{
    const bool first = !_started;
    if (first) {
        _started = true;
        _index -= 1;
        show(1);
    }
    seconds = std::min(seconds, LongestStep);

    PartClock clock;
    _figure->update(seconds);
    const float turned = _wheel.advance(seconds);
    _figure->turn(turned, _wheel.speed(), seconds);
    clock.to(_times[0].figure);
    _label.update(designs()[_index], seconds);
    _light  = std::clamp(_light + seconds / (_leaving ? -LeaveTime : OpenTime), 0.0f, 1.0f);
    _breath = std::fmod(_breath + seconds / BreathTime, 1.0f);

    // The colours and the blur follow the change. In a fast spin the shapes draw together, once they change, and the
    // iris lights up, as much as the kind of change says: both follow softly, also from one kind to another.
    const Change& change = _figure->change();
    const bool changing  = _figure->changing();
    const float spread   = changing ? change.spread.part(_figure->way()) : 1.0f;
    const float strain   = changing ? std::min(std::fabs(_figure->changeSpeed()) / feel::FullSpeed, 1.0f) : 0.0f;
    const float follow   = std::min(seconds / feel::StrainTime, 1.0f);
    const float pull = _figure->waiting() ? 0.0f : change.pull * strain;
    _pull += (pull - _pull) * follow;
    _glow += (change.glow * strain - _glow) * follow;
    if (pull == 0.0f && _pull < 0.001f) _pull = 0.0f;
    // The blur lies behind the movement, and is as long as the kind of change makes it.
    const float moved = _figure->moved();
    const float arc   = std::copysign(std::fabs(moved) * change.shutter + _figure->smear(), moved);
    _raster.begin(*_figure, 1.0f - _pull, arc);
    _fast = !_figure->resting() && std::fabs(arc) >= EyeRaster::TurnArc;
    // In the fast part the iris may make half of its tables new. The first time it needs all of them, and with ripples
    // too: they move so far in a frame that every ring would be seen twice.
    const bool hurry    = _fast && !first && (spread >= 1.0f || change.colours != Colours::Ripples);
    const float swollen = changing ? change.around(change.swollen, _figure->way()) : 0.0f;
    _iris->swell(change.swell > 0.0f ? Pupil + change.swell * swollen : 0.0f, std::min(3.0f * swollen, 1.0f));
    _iris->set(spread, _light * (1.0f + _glow) * (1.0f - Dimmed * _label.presence()), _breath, hurry);
}

void EyeScreen::prepare(int half)
{
    PartClock clock;
    _iris->update(half);
    clock.to(_times[half].iris);
    _raster.build(half, *_figure, *_iris);
}

void EyeScreen::finish()
{
    _raster.end();
}

void EyeScreen::draw(int strip, int half, uint16_t* pixels)
{
    _raster.draw(strip, half, *_iris, pixels);
}

void EyeScreen::drawName(int strip, int half, uint16_t* pixels) const
{
    const int left  = border(strip);
    const int width = ScreenSize - 2 * left;
    const int top   = strip * EyeRaster::StripRows + half * EyeRaster::HalfRows;
    const int rows  = std::min(EyeRaster::HalfRows, ScreenSize - top);
    if (rows > 0) _label.draw(top, rows, left, width, _light, pixels + half * EyeRaster::HalfRows * width);
}

}  // namespace eyes
