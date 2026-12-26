/*
 * SPDX-FileCopyrightText: 2026 Tech Nautilus
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include <mooncake_ui/render/font.h>
#include <cstdint>

namespace eyes {

/**
 * @brief The name of the eye and the line below it. A switch turns them on and off.
 */
class EyeLabel {
public:
    // Also in the middle of a fade, which then turns round at once.
    void toggle()
    {
        _on = !_on;
    }
    void update(const EyeDesign& design, float seconds);

    // How far the eye behind it is dimmed, 0..1.
    float presence() const
    {
        return _presence;
    }
    // Draws over the rows of a strip, with the light of the whole eye, 0..1. The first pixel is at column left.
    void draw(int top, int rows, int left, int width, float light, uint16_t* pixels) const;

private:
    struct Line {
        const mcui::render::BitmapFont* font;
        int middle;  // Height on the screen.
        uint32_t colour;
    };

    const EyeDesign* _design = nullptr;
    bool _on                 = false;
    float _presence          = 0.0f;
    float _words             = 0.0f;  // How much of the words can be seen: less while they change.

    static void drawLine(const char* text, const Line& line, float opacity, int top, int rows, int left, int width,
                         uint16_t* pixels);
};

}  // namespace eyes
