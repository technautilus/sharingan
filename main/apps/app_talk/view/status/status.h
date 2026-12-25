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
 * @brief The microphone icon, the text lines and the battery level.
 */
class Status : public Component {
public:
    void animateTo(const State& state) override;
    void update(const State& state, uint32_t dtMs) override;
    void draw(mcui::render::Canvas& canvas, const Frame& frame) override;

private:
    const char* _heading = "";
};

}  // namespace talk
