/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <mooncake_ui/core/animator.h>
#include <mooncake_ui/render/types.h>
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
inline constexpr int VisualY      = 188;  // Centre of the visual and of the microphone icon.
inline constexpr int VisualRadius = 140;  // The visual stays inside this circle.
inline constexpr int IconRadius   = 44;   // The visual leaves this circle to the icon, on one flat colour.
inline constexpr int HeadingY     = 352;  // Vertical centres of the text lines.
inline constexpr int DetailY      = 389;
inline constexpr int BatteryY     = 424;

/* -------------------------------- Commands -------------------------------- */
namespace ids {
inline constexpr uint32_t Stage  = 1;
inline constexpr uint32_t Visual = 100;
inline constexpr uint32_t Status = 400;
}  // namespace ids
inline constexpr std::size_t StageCommands  = 16;
inline constexpr std::size_t VisualCommands = 128;
inline constexpr std::size_t StatusCommands = 48;

}  // namespace talk::theme
