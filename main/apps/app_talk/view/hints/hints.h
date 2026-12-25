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
 * fade a short time later. The one that the slider moves to stands out. While the finger holds push-to-talk, the lower
 * one stays and says how to stop.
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
    struct Side {
        mcui::core::SpringState arrows;  // 0..1, there is something to slide to.
        mcui::core::SpringState text;    // 0..1
    };
    Side _up;
    Side _below;
    Swap<Hint> _below_hint;  // What a slide down does.
    Mode _mode = Mode::Starting;
    bool _done = false;  // The slide has switched the mode, so its hint leaves quickly.
    Hint _back;          // Of push-to-talk: it goes back to the mode before.
    float _wave = 0.0f;  // Light that runs outwards along the arrows, in turns.

    void drawSide(mcui::render::Canvas& canvas, const Frame& frame, uint32_t id, int direction, const Side& side,
                  const Hint& hint, float opacity) const;
};

}  // namespace talk
