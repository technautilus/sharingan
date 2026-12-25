/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "visual.h"
#include <cmath>

namespace talk {

void Visual::animateTo(const State& state)
{
    _talking.SetTarget(state.mode == Mode::Talking ? 1.0f : 0.0f);
}

void Visual::update(const State& state, uint32_t dtMs)
{
    _talking.Step(dtMs, theme::PressSpring);
    const float time = state.level > _level ? theme::LevelAttackMs : theme::LevelDecayMs;
    _level += (state.level - _level) * (1.0f - std::exp(-float(dtMs) / time));
}

void Visual::draw(mcui::render::Canvas& canvas, const Frame& frame)
{
    const float radius = (80.0f + 60.0f * _level * _talking.value) * frame.scale;
    const auto color   = theme::Color::Lerp(theme::Ready, theme::Talk, _talking.value);
    const auto r       = int16_t(std::lround(radius));
    canvas.RoundRect(theme::ids::Visual,
                     {int16_t(theme::CenterX + std::lround(frame.dx) - r),
                      int16_t(theme::VisualY + std::lround(frame.dy) - r), int16_t(2 * r), int16_t(2 * r)},
                     r, theme::faded(theme::Background, frame.opacity), 6, theme::faded(color, frame.opacity));
}

}  // namespace talk
