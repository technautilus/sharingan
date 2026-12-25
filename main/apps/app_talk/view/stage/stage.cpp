/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "stage.h"
#include <algorithm>

namespace talk {

void Stage::animateTo(const State& state)
{
    _leaving = state.leaving;
    _opacity.SetTarget(_leaving ? 0.0f : 1.0f);
}

void Stage::update(const State& state, uint32_t dtMs)
{
    _opacity.Step(dtMs, theme::StateSpring);
    _brightness = state.brightness;
}

void Stage::draw(mcui::render::Canvas&, const Frame&)
{
}

Frame Stage::frame() const
{
    return {.opacity = std::clamp(_opacity.value, 0.0f, 1.0f)};
}

int Stage::brightness() const
{
    return _brightness;
}

bool Stage::closed() const
{
    return _leaving && !_opacity.active;
}

}  // namespace talk
