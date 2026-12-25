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
    static constexpr int IconWidth  = 52;
    static constexpr int IconHeight = 76;
    static constexpr int WaveWidth  = 14;
    static constexpr int WaveHeight = 48;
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

    // Each heading keeps its colour while it fades, so the next one does not arrive in the old colour.
    struct Heading {
        std::string_view text;
        theme::Color color;

        bool operator==(const Heading& other) const
        {
            return text == other.text;
        }
    };

    void drawIcon(mcui::render::Canvas& canvas, const Frame& frame) const;

    // Drawn once, because the visual moves around the icon and makes it repaint on every frame.
    std::array<uint8_t, IconWidth * IconHeight> _icon;
    Wave _left_wave{};  // The waves at rest.
    Wave _right_wave{};
    EasedColor _icon_color;
    mcui::core::SpringState _strike;                               // Length of the line through the icon, 0..1.
    mcui::core::SpringState _waves;                                // Length of the sound waves beside the icon, 0..1.
    mcui::core::SpringState _push{.value = 1.0f, .target = 1.0f};  // Scale of the icon. Answers the owner.

    PressGather _gather{0.0f};  // Not while listening: the waves are beside the icon.

    Swap<Heading> _heading;
    Swap<std::string_view> _detail;
    Swap<std::string_view> _detail2;
    Swap<int> _battery;
    mcui::core::SpringState _rise;  // The heading and the detail make room for a second detail line, 0..1.
    theme::SpringConfig _spring = theme::StateSpring;
    Mode _mode                  = Mode::Starting;
    bool _blocked               = false;
};

}  // namespace talk
