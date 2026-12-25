/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <M5GFX.h>
#include <cstdint>

namespace view {

enum class TalkScreen { Starting, Failed, NotConnected, Ready, Talking, LetGo };

/**
 * @brief Draws the Talk screens into the display framebuffer.
 *
 * The caller brackets every call with Hal::beginDisplayFrame() and presentDisplayFrame().
 */
class TalkView {
public:
    explicit TalkView(lgfx::LovyanGFX& display);

    // Repaints everything.
    void drawScreen(TalkScreen screen, bool listening, int battery);
    // Repaints only the level meter. Level is a sample peak, 0..32768.
    void drawMeter(int level);

private:
    lgfx::LovyanGFX& _display;
    const int _cx;
    const int _cy;

    void drawRing(uint32_t color);
    void drawMicrophone(int dy, uint32_t color);
    void drawText(const char* text, int dy, const lgfx::IFont& font, uint32_t color);
};

}  // namespace view
