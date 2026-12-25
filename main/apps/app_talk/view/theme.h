/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <mooncake_ui/core/animator.h>
#include <mooncake_ui/render/types.h>
#include <array>
#include <cstddef>
#include <cstdint>

/**
 * @brief Colours, motion, layout and budgets shared by the Talk components.
 */
namespace talk::theme {

using mcui::core::SpringConfig;
using mcui::render::Color;

/* -------------------------------- Colours --------------------------------- */
inline constexpr Color Background = Color::FromHex(0x000000);
inline constexpr Color Text       = Color::FromHex(0xE8ECF0);
inline constexpr Color Faint      = Color::FromHex(0x808890);
inline constexpr Color Off        = Color::FromHex(0x1C2430);
inline constexpr Color Idle       = Color::FromHex(0x5A6672);
inline constexpr Color Ready      = Color::FromHex(0x20D080);
inline constexpr Color Talk       = Color::FromHex(0xFF4050);
inline constexpr Color TalkWarm   = Color::FromHex(0xFF8A3C);
inline constexpr Color Warning    = Color::FromHex(0xFFB020);

// Listening. Far from both red and green, so that an open microphone is never missed.
inline constexpr Color HandsFree     = Color::FromHex(0x3AA0FF);
inline constexpr Color HandsFreeDeep = Color::FromHex(0x8A6CFF);

// The background is black, so fading a colour towards it equals opacity, and stays on the fast opaque path.
constexpr Color faded(Color color, float opacity)
{
    return Color::Lerp(Background, color, opacity);
}

/* --------------------------------- Motion --------------------------------- */
// Answer to the button, in step with the vibration. Settles in about 150 ms.
inline constexpr SpringConfig PressSpring{.stiffness = 900.0f, .damping = 52.0f, .rest_epsilon = 0.002f};
// Every other change of state. Settles in about 350 ms.
inline constexpr SpringConfig StateSpring{.stiffness = 260.0f, .damping = 30.0f, .rest_epsilon = 0.002f};
// Voice level: comes alive smoothly, and settles gently between words. Time constants of a one-pole filter.
inline constexpr float LevelAttackMs = 70.0f;
inline constexpr float LevelDecayMs  = 420.0f;
inline constexpr uint32_t PressMs    = 200;  // A press is undecided for this long: then it is a hold.
inline constexpr uint32_t OpenMs     = 350;
inline constexpr uint32_t LeaveMs    = 220;
inline constexpr uint32_t MaxStepMs  = 50;

/* --------------------------------- Layout --------------------------------- */
inline constexpr int ScreenSize   = 466;
inline constexpr int CenterX      = 233;
inline constexpr int VisualY      = 184;  // Centre of the visual and of the microphone icon at rest.
inline constexpr int VisualRadius = 104;  // The visual stays inside this circle.
inline constexpr int TravelPx     = 80;   // The icon moves this far up or down with the finger.
inline constexpr int BackPx       = 30;   // Back from an end, this far takes back what it did.
inline constexpr int TextTop      = 330;  // Texts lie below this, except the upper hint.
inline constexpr int HeadingY     = 376;  // Vertical centres of the text lines.
inline constexpr int DetailY      = 407;
inline constexpr int BatteryY     = 436;

// The four rings of dots, from the icon outwards. The outer ones follow the icon less, so they are pressed together
// where it goes, and never cross.
inline constexpr std::array<float, 4> RingRadius{46.0f, 57.0f, 70.0f, 85.0f};
inline constexpr std::array<float, 4> RingSlid{40.0f, 56.0f, 73.0f, 91.0f};    // Radius with the icon at an end.
inline constexpr std::array<float, 4> RingTravel{80.0f, 72.0f, 63.0f, 53.0f};  // How far they move, in pixels.
static_assert(RingTravel[0] == TravelPx);

// How far the outer ring reaches from its middle at rest, on the side that the slider goes to.
constexpr float sliderReach(float lift)
{
    return RingRadius[3] + (RingSlid[3] + RingTravel[3] - RingRadius[3]) * lift;
}
// The scale of a frame is about the centre of the screen.
constexpr float placeY(float y, float scale)
{
    constexpr float Middle = ScreenSize / 2.0f;
    return Middle + (y - Middle) * scale;
}

/* -------------------------------- Commands -------------------------------- */
namespace ids {
inline constexpr uint32_t Stage  = 1;
inline constexpr uint32_t Visual = 100;
inline constexpr uint32_t Hints  = 300;
inline constexpr uint32_t Status = 400;
}  // namespace ids
inline constexpr std::size_t StageCommands  = 16;
inline constexpr std::size_t VisualCommands = 128;
inline constexpr std::size_t HintsCommands  = 24;
inline constexpr std::size_t StatusCommands = 48;

}  // namespace talk::theme
