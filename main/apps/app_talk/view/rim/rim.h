/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../body.h"
#include "../state.h"
#include "../theme.h"
#include <mooncake_ui/render/surface.h>
#include <array>
#include <cstdint>
#include <vector>

namespace talk {

/**
 * @brief How the light along the edge looks in one state. Every field eases on its own.
 */
struct RimLook {
    float red = 0, green = 0, blue = 0;                 // Main colour, 0..1.
    float crestRed = 0, crestGreen = 0, crestBlue = 0;  // On top of the waves.
    float light      = 0;                               // 0..1
    float depth      = 0;                               // From the edge inwards, in pixels.
    float wave       = 0;                               // Height of the waves that run along it, in pixels.
    float voiceLight = 0;                               // What a loud voice adds.
    float voiceDepth = 0;
    float breath     = 0;  // Part of the light that comes and goes.
    float from       = 0;  // Where the voice enters: 0 at the top, 1 at the bottom.
};

/**
 * @brief The ring of light around the whole screen. It shines only while the computer gets sound: blue waves while
 * listening, a strong red-orange one while talking. The light runs along the edge from the side the slider goes to, and
 * runs back there when it ends.
 *
 * It covers too many pixels for drawing commands, so it is drawn straight into the strips, below everything else.
 */
class Rim {
public:
    static constexpr int MaxDepth = 32;

    Rim();
    void update(const State& state, const Pose& pose, float opacity, uint32_t dtMs);
    void draw(const mcui::render::Surface& target, mcui::render::Point origin, const mcui::render::Rect& area) const;

    // Whether it looks different from the last frame, and how deep it reaches now, in pixels.
    bool changed() const
    {
        return _changed;
    }
    int depth() const
    {
        return _depth;
    }

private:
    static constexpr int Half     = theme::ScreenSize / 2;
    static constexpr int Quarter  = 128;
    static constexpr int Angles   = 4 * Quarter;  // Clockwise from the top.
    static constexpr int Nodes    = 33;           // From the top to the bottom, the same on both sides.
    static constexpr int Steps    = 64;           // Of the recorded voice,
    static constexpr float StepMs = 20.0f;        // each this long.

    struct Pixel {
        uint8_t depth;  // Distance from the edge in 1/8 pixels.
        uint8_t angle;  // In the quarter.
    };
    struct Row {
        uint16_t first;  // In _pixels.
        uint8_t left;
        uint8_t count;
    };
    struct Angle {
        uint32_t steepness;
        uint8_t red, green, blue;
    };
    struct Node {
        RimLook now;
        const RimLook* target;
    };

    void turnTo(const RimLook& look, Mode mode);
    void record(float level, uint32_t dtMs);
    float levelBefore(float ms) const;
    void light(const Pose& pose, float opacity);
    template <bool Swapped>
    void drawRows(const mcui::render::Surface& target, mcui::render::Point origin,
                  const mcui::render::Rect& area) const;

    std::array<Row, Half> _rows;
    std::vector<Pixel> _pixels;  // One quarter of the screen. The others are its mirror images.
    std::array<uint8_t, 256> _falloff;
    std::array<float, 256> _sine;
    std::array<Angle, Angles> _angles{};

    std::array<Node, Nodes> _nodes;
    const RimLook* _look = nullptr;
    Mode _mode           = Mode::Starting;
    float _front         = 2.0f;   // How far the new look has come, 0..1 of the way.
    bool _from_top       = false;  // Where it started.

    std::array<float, Steps> _track{};
    int _head     = 0;
    float _since  = 0.0f;
    float _level  = 0.0f;
    float _wave_a = 0.0f;  // Phases in turns.
    float _wave_b = 0.0f;
    float _breath = 0.0f;

    float _opacity = 0.0f;
    float _lift    = 0.0f;
    int _skipped   = 0;  // Frames since it was last lit anew.
    bool _changed  = true;
    int _depth     = 0;
};

}  // namespace talk
