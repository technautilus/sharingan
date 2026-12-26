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
constexpr float Dimmed     = 0.70f;  // The eye behind its name.
constexpr float PullIn     = 0.07f;  // The shapes draw together in a fast spin.
constexpr float FastSpin   = 16.0f;
constexpr float Glow       = 0.12f;  // And the iris lights up.
constexpr float StrainTime = 0.05f;  // From nothing to all of both, at least.
constexpr float MaxStep    = 0.05f;

// Two thirds of a turn: most eyes look the same after a third. The shapes are ready while the spin still slows down.
constexpr Change Spin = {
        .turn    = 240.0f * std::numbers::pi_v<float> / 180.0f,
        .pace    = feel::Pace,
        .bounce  = feel::Bounce,
        .morph   = 0.90f,
        .stagger = 0.0f,
        .shutter = 0.85f,
        .spread  = 0.95f,
};

// Every pair of eyes can have its own kind of change.
const Change& change_between(int, int)
{
    return Spin;
}

}  // namespace

EyeScreen::EyeScreen(int first) : _index(first) {}

void EyeScreen::show(int direction)
{
    const int count = int(designs().size());
    const int old   = _index;
    _index          = ((_index + direction) % count + count) % count;
    _figure->show(designs()[_index], direction > 0 ? 1 : -1, change_between(old, _index));
    _iris->show(designs()[_index]);
}

void EyeScreen::step(int eyes)
{
    if (eyes == 0 || _leaving) return;
    _wheel.take();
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
    if (!_started) {
        _started = true;
        _index -= 1;
        show(1);
    }
    seconds = std::min(seconds, MaxStep);

    PartClock clock;
    _figure->update(seconds);
    const float turned = _wheel.advance(seconds);
    _figure->turn(turned, _wheel.speed(), seconds);
    clock.to(_times[0].figure);
    _label.update(designs()[_index], seconds);
    _light  = std::clamp(_light + seconds / (_leaving ? -LeaveTime : OpenTime), 0.0f, 1.0f);
    _breath = std::fmod(_breath + seconds / BreathTime, 1.0f);

    // The colours and the blur follow the spin.
    const Change& change = _figure->change();
    const float spread   = _figure->changing() ? std::min(_figure->way() / change.spread, 1.0f) : 1.0f;
    const float strain   = _figure->changing() ? std::min(std::fabs(_figure->changeSpeed()) / FastSpin, 1.0f) : 0.0f;
    const float most     = seconds / StrainTime;
    _strain += std::clamp(strain - _strain, -most, most);
    const float glow = 1.0f + Glow * _strain;
    // In the fast part, as it was in the last frame, the iris may make half of its tables new.
    _iris->set(spread, _light * glow * (1.0f - Dimmed * _label.presence()), _breath, _fast);
    _raster.begin(*_figure, 1.0f - PullIn * _strain, _figure->moved() * change.shutter);
    _fast = !_figure->resting() && std::fabs(_figure->speed()) * seconds * change.shutter >= EyeRaster::TurnArc;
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

void EyeScreen::drawName(int strip, uint16_t* pixels) const
{
    const int left = border(strip);
    const int top  = strip * EyeRaster::StripRows;
    _label.draw(top, std::min(EyeRaster::StripRows, ScreenSize - top), left, ScreenSize - 2 * left, pixels);
}

}  // namespace eyes
