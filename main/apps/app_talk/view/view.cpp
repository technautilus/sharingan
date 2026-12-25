/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "view.h"
#include <cmath>
#include <cstdio>

namespace view {
namespace {

constexpr int RingOuter     = 229;
constexpr int RingInner     = 217;
constexpr int MeterSegments = 14;
constexpr int SegmentWidth  = 14;
constexpr int SegmentGap    = 6;
constexpr int SegmentHeight = 44;
constexpr int MeterDy       = 72;
constexpr float MeterMinDb  = -48.0f;
constexpr float MeterMaxDb  = -6.0f;

constexpr uint32_t Background  = 0x000000U;
constexpr uint32_t TextColor   = 0xd8d8d8U;
constexpr uint32_t FaintColor  = 0x808890U;
constexpr uint32_t OffColor    = 0x1c2430U;
constexpr uint32_t IdleColor   = 0x5a6672U;
constexpr uint32_t ReadyColor  = 0x20d080U;
constexpr uint32_t TalkColor   = 0xff4050U;
constexpr uint32_t YellowColor = 0xffb020U;

}  // namespace

TalkView::TalkView(lgfx::LovyanGFX& display) : _display(display), _cx(display.width() / 2), _cy(display.height() / 2)
{
}

void TalkView::drawScreen(TalkScreen screen, bool listening, int battery)
{
    const char* app_text       = listening ? "Mac is listening" : "No app is using the mic";
    const uint32_t app_color   = listening ? ReadyColor : FaintColor;
    const lgfx::IFont& heading = fonts::FreeSansBold24pt7b;
    const lgfx::IFont& body    = fonts::FreeSans12pt7b;

    _display.fillScreen(Background);
    switch (screen) {
        case TalkScreen::Starting:
            drawMicrophone(-80, IdleColor);
            drawText("Starting", 30, heading, FaintColor);
            break;
        case TalkScreen::Failed:
            drawMicrophone(-80, IdleColor);
            drawText("Mic failed", 30, heading, TalkColor);
            drawText("Hold both buttons to leave,", 76, body, TextColor);
            drawText("then open Talk again", 106, body, TextColor);
            break;
        case TalkScreen::NotConnected:
            drawRing(OffColor);
            drawMicrophone(-80, IdleColor);
            drawText("Not connected", 30, heading, TextColor);
            drawText("Plug the USB cable into the Mac", 80, body, FaintColor);
            break;
        case TalkScreen::Ready:
            drawRing(ReadyColor);
            drawMicrophone(-80, ReadyColor);
            drawText("Ready", 30, heading, TextColor);
            drawText("Hold the yellow button to talk", 80, body, YellowColor);
            drawText(app_text, 114, body, app_color);
            break;
        case TalkScreen::Talking:
            _display.fillArc(_cx, _cy, RingOuter, RingInner - 14, 0.0f, 360.0f, TalkColor);
            drawMicrophone(-100, TalkColor);
            drawText("Talking", 10, heading, TalkColor);
            drawText(app_text, 126, body, app_color);
            drawMeter(0);
            break;
        case TalkScreen::LetGo:
            drawRing(YellowColor);
            drawMicrophone(-80, IdleColor);
            drawText("Mic is off", 30, heading, YellowColor);
            drawText("Let go, then press again", 80, body, TextColor);
            break;
    }

    char text[24];
    std::snprintf(text, sizeof(text), "Battery %d%%", battery);
    drawText(text, 164, fonts::FreeSans9pt7b, FaintColor);
}

void TalkView::drawMeter(int level)
{
    const float db = level > 0 ? 20.0f * std::log10(level / 32768.0f) : MeterMinDb;
    const int lit  = std::lround((db - MeterMinDb) / (MeterMaxDb - MeterMinDb) * MeterSegments);

    constexpr int pitch = SegmentWidth + SegmentGap;
    const int left      = _cx - (MeterSegments * pitch - SegmentGap) / 2;
    const int top       = _cy + MeterDy - SegmentHeight / 2;
    for (int i = 0; i < MeterSegments; ++i) {
        const uint32_t on = i >= MeterSegments - 2 ? TalkColor : i >= MeterSegments - 5 ? YellowColor : ReadyColor;
        _display.fillRoundRect(left + i * pitch, top, SegmentWidth, SegmentHeight, 4, i < lit ? on : OffColor);
    }
}

void TalkView::drawRing(uint32_t color)
{
    _display.fillArc(_cx, _cy, RingOuter, RingInner, 0.0f, 360.0f, color);
}

void TalkView::drawMicrophone(int dy, uint32_t color)
{
    const int y = _cy + dy;
    _display.fillRoundRect(_cx - 20, y - 52, 40, 72, 20, color);
    _display.fillArc(_cx, y, 36, 30, 0.0f, 180.0f, color);
    _display.fillRect(_cx - 3, y + 34, 6, 14, color);
    _display.fillRoundRect(_cx - 20, y + 46, 40, 6, 3, color);
}

void TalkView::drawText(const char* text, int dy, const lgfx::IFont& font, uint32_t color)
{
    _display.setTextDatum(lgfx::middle_center);
    _display.setFont(&font);
    _display.setTextSize(1.0f);
    _display.setTextColor(color);
    _display.drawString(text, _cx, _cy + dy);
}

}  // namespace view
