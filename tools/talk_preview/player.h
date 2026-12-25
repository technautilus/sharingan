/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "scenario.h"
#include "sheet.h"
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace preview {

/**
 * @brief What one frame costs.
 */
struct Cost {
    float commands = 0;
    float painted  = 0;  // Pixels.
    float drawn    = 0;  // Pixels, counted once for every command that touches them.
    float push_ms  = 0;  // To send the one box around everything that changed to the panel of the watch.
    float cpu_us   = 0;  // TalkUi::update on this computer.
    bool steady    = false;
};

struct Result {
    const Scenario* scenario = nullptr;
    std::vector<std::string> failures;
    std::vector<Cost> costs;  // Of the frames at 60 fps.
    std::vector<Shot> shots;
    std::vector<uint16_t> last_screen;
    int stage_commands  = 0;  // Most in one frame.
    int visual_commands = 0;
    int status_commands = 0;
};

// With a directory, every frame at 60 fps is also saved there as <milliseconds>.png.
Result play(const Scenario& scenario, const std::filesystem::path& frames);

}  // namespace preview
