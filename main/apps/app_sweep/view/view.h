/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/sweep_game.h"
#include <M5GFX.h>
#include <cstdint>

namespace view {

/**
 * @brief Draws the game into the display framebuffer.
 *
 * The caller brackets every call with Hal::beginDisplayFrame() and presentDisplayFrame(), so only finished
 * frames, and only their changed area, reach the panel.
 */
class SweepView {
public:
    explicit SweepView(lgfx::LovyanGFX& display);

    // Repaints everything for the current state.
    void drawScreen(const model::SweepGame& game, int best, bool new_best);
    // Repaints the ring and score after a hit.
    void drawHit(const model::SweepGame& game);
    // Repaints only the small area around the old and new needle.
    void moveNeedle(const model::SweepGame& game);

private:
    lgfx::LovyanGFX& _display;
    const int _cx;
    const int _cy;
    float _needle = 270.0f;

    void drawRing(const model::SweepGame& game);
    void drawScore(int score, int dy);
    void drawText(const char* text, int dy, const lgfx::IFont& font, uint32_t color, float size = 1.0f);
};

}  // namespace view
