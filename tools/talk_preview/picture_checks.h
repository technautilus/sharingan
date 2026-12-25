/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace preview {

using Screen = std::vector<uint16_t>;  // 466x466, RGB565.

/**
 * @brief How much of the picture changed at once, from 0 to 1. What a smooth motion explains does not count.
 */
struct Change {
    float region = 0;  // Of the 32x32 pixel region that changed most.
    float whole  = 0;  // Of the light of the whole picture.
    int x        = 0;  // The middle of that region.
    int y        = 0;
};

enum class Part : uint8_t { All, Visual, Text };  // The visual with the icon, and the text below it.

Change find_change(const Screen& before, const Screen& after, Part part);

// Lit pixels closer than 4 pixels to the edge of the round screen, or outside it.
int count_outside(const Screen& screen);

int count_different(const Screen& a, const Screen& b);

// Compares the text area. A slow drift of the whole picture is allowed. Returns the pixels that differ.
int compare_text(const Screen& a, const Screen& b);

// Light of the whole screen, 1 = all white.
float total_light(const Screen& screen);

/**
 * @brief How much light each pixel gave over a long time, which is what ages an AMOLED.
 */
class BurnIn {
public:
    BurnIn();
    void add(const Screen& screen, int brightness, uint32_t ms);

    struct Report {
        float highest    = 0;  // Average of the brightest pixel, 1 = always white at full brightness.
        int x            = 0;
        int y            = 0;
        float average    = 0;  // Of the whole screen.
        float always_lit = 0;  // Share of the round screen.
        int brightness   = 0;  // The lowest of the panel.
    };
    Report report() const;

private:
    std::vector<float> _light;  // Three colours for each pixel.
    std::vector<uint8_t> _always_lit;
    float _ms       = 0;
    int _brightness = 100;
};

}  // namespace preview
