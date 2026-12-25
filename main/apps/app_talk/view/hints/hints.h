/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../component.h"
#include "../slide_motion.h"
#include "../status/swap.h"
#include "../theme.h"
#include "../visual/dot_sprites.h"
#include <string_view>

namespace talk {

/**
 * @brief What a slide up or down does. The two lines come out of the ends of the slider when the screen is touched, and
 * fade a short time later. The one that the slider moves to stands out.
 */
class Hints : public Component {
public:
    explicit Hints(const DotSprites& dots) : _dots(dots)
    {
    }
    void animateTo(const State& state) override;
    void update(const State& state, uint32_t dtMs) override;
    void draw(mcui::render::Canvas& canvas, const Frame& frame) override;

private:
    // It keeps its colour, that of the mode it leads to, while it fades.
    struct Hint {
        std::string_view text;
        theme::Color color;

        bool operator==(const Hint& other) const
        {
            return text == other.text;
        }
    };

    const DotSprites& _dots;
    SlideMotion _slide;
    mcui::core::SpringState _arrows;  // 0..1, there is something to slide.
    mcui::core::SpringState _shown;   // 0..1, the text.
    Swap<Hint> _down;                 // What a slide down does.
    Mode _mode  = Mode::Starting;
    bool _done  = false;  // The slide has switched the mode, so its hint leaves quickly.
    float _wave = 0.0f;   // Light that runs outwards along the arrows, in turns.

    void drawSide(mcui::render::Canvas& canvas, const Frame& frame, uint32_t id, int side, const Hint& hint,
                  float opacity) const;
};

}  // namespace talk
