/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include <mooncake_ui/render/font.h>
#include <cstdint>

namespace eyes {

/**
 * @brief The name of the eye and the line below it. They come at a slide and fade after a while.
 */
class EyeLabel {
public:
    static constexpr uint32_t StayMs = 3500;

    void show(uint32_t now)
    {
        _until  = now + StayMs;
        _wanted = true;
    }
    void hide()
    {
        _wanted = false;
    }
    bool wanted() const
    {
        return _wanted;
    }
    void update(const EyeDesign& design, uint32_t now, float seconds);

    // How far the eye behind it is dimmed, 0..1.
    float presence() const
    {
        return _presence;
    }
    // Draws over the rows of a strip. The first pixel is at column left.
    void draw(int top, int rows, int left, int width, uint16_t* pixels) const;

private:
    struct Line {
        const mcui::render::BitmapFont* font;
        int middle;  // Height on the screen.
        uint32_t colour;
    };

    const EyeDesign* _design = nullptr;
    bool _wanted             = false;
    uint32_t _until          = 0;
    float _presence          = 0.0f;
    float _words             = 0.0f;  // How much of the words can be seen: less while they change.

    static void drawLine(const char* text, const Line& line, float opacity, int top, int rows, int left, int width,
                         uint16_t* pixels);
};

}  // namespace eyes
