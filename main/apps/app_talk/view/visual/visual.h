/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../component.h"
#include "../theme.h"

namespace talk {

/**
 * @brief The living picture around the microphone icon: calm when idle, driven by the voice while talking.
 */
class Visual : public Component {
public:
    void animateTo(const State& state) override;
    void update(const State& state, uint32_t dtMs) override;
    void draw(mcui::render::Canvas& canvas, const Frame& frame) override;

private:
    mcui::core::SpringState _talking;
    float _level = 0.0f;
};

}  // namespace talk
