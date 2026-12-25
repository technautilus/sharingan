/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../component.h"
#include "../press_gather.h"
#include "../theme.h"
#include "swap.h"
#include <array>
#include <string_view>
#include <vector>

namespace talk {

/**
 * @brief The microphone icon, the text lines and the battery level.
 */
class Status : public Component {
public:
    Status();

    void animateTo(const State& state) override;
    void update(const State& state, uint32_t dtMs) override;
    void draw(mcui::render::Canvas& canvas, const Frame& frame) override;

private:
    // Even, so that the middle of the mask can lie on a whole pixel.
    static constexpr int IconWidth  = 70;
    static constexpr int IconHeight = 102;
    static constexpr int WaveWidth  = 16;
    static constexpr int WaveHeight = 56;
    using Wave                      = std::array<uint8_t, WaveWidth * WaveHeight>;

    // A colour that eases, one spring for each channel, 0..1.
    class EasedColor {
    public:
        void setTarget(theme::Color color);
        void update(uint32_t dtMs, const theme::SpringConfig& spring);
        theme::Color value() const;

    private:
        std::array<mcui::core::SpringState, 3> _channels;
    };

    // Each line keeps its colour and place while it fades, so the next one does not arrive with those of the old one.
    struct Line {
        std::string_view text;
        theme::Color color;
        int y = 0;

        bool operator==(const Line& other) const
        {
            return text == other.text && y == other.y;
        }
    };

    void drawIcon(mcui::render::Canvas& canvas, const Frame& frame) const;

    // Drawn once, because the visual moves around the icon and makes it repaint on every frame.
    // Apart from the rest, so that one block of fast memory need not be larger for it.
    std::vector<uint8_t> _icon;
    Wave _left_wave{};  // The waves at rest.
    Wave _right_wave{};
    EasedColor _icon_color;
    mcui::core::SpringState _strike;                                // Length of the line through the icon, 0..1.
    mcui::core::SpringState _waves;                                 // Length of the sound waves beside the icon, 0..1.
    mcui::core::SpringState _power{.value = 1.0f, .target = 1.0f};  // Of the battery level. Away while listening.

    PressGather _gather{0.0f};  // Not while listening: the waves are beside the icon.

    Swap<Line> _heading;
    Swap<Line> _detail;
    Swap<Line> _detail2;
    Swap<int> _battery;
    theme::SpringConfig _spring = theme::StateSpring;
    Mode _mode                  = Mode::Starting;
    bool _blocked               = false;
};

}  // namespace talk
