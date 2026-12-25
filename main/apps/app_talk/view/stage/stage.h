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
 * @brief Opening, leaving and error motion of the whole picture, its slow drift, and the panel brightness.
 */
class Stage : public Component {
public:
    void animateTo(const State& state) override;
    void update(const State& state, uint32_t dtMs) override;
    void draw(mcui::render::Canvas& canvas, const Frame& frame) override;

    Frame frame() const;
    int brightness() const;
    bool closed() const;

private:
    mcui::core::SpringState _opacity;
    bool _leaving   = false;
    int _brightness = 0;
};

}  // namespace talk
