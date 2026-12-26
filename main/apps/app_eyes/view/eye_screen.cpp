/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "eye_screen.h"
#include <algorithm>
#include <cmath>

namespace eyes {

namespace {

constexpr float BreathTime = 5.2f;
constexpr float OpenTime   = 0.35f;
constexpr float LeaveTime  = 0.16f;
constexpr float SpreadTime = 0.50f;
constexpr float Dimmed     = 0.70f;  // The eye behind its name.
constexpr float PullIn     = 0.07f;  // The shapes draw together in a fast spin.
constexpr float FastSpin   = 16.0f;
constexpr float Glow       = 0.12f;  // And the iris lights up.
constexpr float Shutter    = 0.85f;  // Part of a frame in which the movement is blurred.
constexpr float MaxStep    = 0.05f;

}  // namespace

EyeScreen::EyeScreen(int first) : _index(first) {}

void EyeScreen::step(int eyes)
{
    if (eyes == 0 || _leaving) return;
    const int count = int(designs().size());
    _index          = ((_index + eyes) % count + count) % count;
    _figure->show(designs()[_index], eyes > 0 ? 1 : -1);
    _iris->show(designs()[_index]);
    _spread = 0.0f;
}

void EyeScreen::leave()
{
    _leaving = true;
}

void EyeScreen::update(uint32_t now)
{
    if (!_started) {
        _started = true;
        _now     = now;
        _figure->show(designs()[_index], 1);
        _iris->show(designs()[_index]);
        _spread = 0.0f;
    }
    const float seconds = std::min((now - _now) / 1000.0f, MaxStep);
    _now                = now;

    _figure->update(seconds);
    _label.update(designs()[_index], now, seconds);
    _light  = std::clamp(_light + seconds / (_leaving ? -LeaveTime : OpenTime), 0.0f, 1.0f);
    _breath = std::fmod(_breath + seconds / BreathTime, 1.0f);
    _spread = std::min(_spread + seconds / SpreadTime, 1.0f);

    const float fast = std::min(std::fabs(_figure->speed()) / FastSpin, 1.0f);
    const float glow = 1.0f + Glow * fast;
    _iris->update(_spread, _light * glow * (1.0f - Dimmed * _label.presence()), _breath);
    _raster.prepare(*_figure, 1.0f - PullIn * fast, _figure->speed() * seconds * Shutter);
}

int EyeScreen::draw(int strip, uint16_t* pixels)
{
    const int left = _raster.draw(strip, *_iris, pixels);
    const int top  = strip * EyeRaster::StripRows;
    _label.draw(top, std::min(EyeRaster::StripRows, ScreenSize - top), left, ScreenSize - 2 * left, pixels);
    return left;
}

}  // namespace eyes
