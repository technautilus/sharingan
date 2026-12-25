/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "view.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <numbers>

namespace view {
namespace {

using State = model::SweepGame::State;

constexpr int RingOuter   = 226;
constexpr int RingInner   = 200;
constexpr int NeedleOuter = 229;
constexpr int NeedleInner = 176;
constexpr int NeedleWidth = 3;  // Radius of the rounded line.

constexpr uint32_t Background  = 0x000000U;
constexpr uint32_t TrackColor  = 0x1c2430U;
constexpr uint32_t ArcColor    = 0x20d080U;
constexpr uint32_t NeedleColor = 0xffb020U;
constexpr uint32_t TextColor   = 0xd8d8d8U;
constexpr uint32_t FaintColor  = 0x808890U;
constexpr uint32_t OverColor   = 0xf04040U;

struct Needle {
    int x0, y0, x1, y1;

    Needle(int cx, int cy, float degrees)
    {
        const float angle = degrees * std::numbers::pi_v<float> / 180.0f;
        const float c     = std::cos(angle);
        const float s     = std::sin(angle);
        x0                = cx + std::lround(c * NeedleInner);
        y0                = cy + std::lround(s * NeedleInner);
        x1                = cx + std::lround(c * NeedleOuter);
        y1                = cy + std::lround(s * NeedleOuter);
    }
};

}  // namespace

SweepView::SweepView(lgfx::LovyanGFX& display) : _display(display), _cx(display.width() / 2), _cy(display.height() / 2)
{
}

void SweepView::drawScreen(const model::SweepGame& game, int best, bool new_best)
{
    char best_text[24];
    std::snprintf(best_text, sizeof(best_text), "Best %d", best);

    _display.fillScreen(Background);
    switch (game.state()) {
        case State::Ready:
            drawText("SWEEP", -50, fonts::FreeSansBold24pt7b, NeedleColor, 1.4f);
            drawText("Stop the needle in the arc", 14, fonts::FreeSans12pt7b, TextColor);
            drawText("Press a button or tap", 48, fonts::FreeSans12pt7b, FaintColor);
            drawText(best_text, 105, fonts::FreeSansBold18pt7b, ArcColor);
            break;
        case State::Playing:
            drawScore(game.score(), 0);
            break;
        case State::GameOver:
            drawText("GAME OVER", -118, fonts::FreeSansBold18pt7b, OverColor);
            drawScore(game.score(), -10);
            drawText(new_best ? "New best!" : best_text, 100, fonts::FreeSansBold18pt7b, ArcColor);
            drawText("Press to play again", 142, fonts::FreeSans9pt7b, FaintColor);
            break;
    }
    drawRing(game);
    _needle = game.needle();  // The old needle is already gone, so only the new one needs painting.
    moveNeedle(game);
}

void SweepView::drawHit(const model::SweepGame& game)
{
    drawRing(game);
    drawScore(game.score(), 0);
    moveNeedle(game);
}

void SweepView::moveNeedle(const model::SweepGame& game)
{
    const Needle from(_cx, _cy, _needle);
    _needle = game.needle();
    const Needle to(_cx, _cy, _needle);

    constexpr int margin = NeedleWidth + 2;
    const int left       = std::min({from.x0, from.x1, to.x0, to.x1}) - margin;
    const int right      = std::max({from.x0, from.x1, to.x0, to.x1}) + margin;
    const int top        = std::min({from.y0, from.y1, to.y0, to.y1}) - margin;
    const int bottom     = std::max({from.y0, from.y1, to.y0, to.y1}) + margin;

    _display.setClipRect(left, top, right - left + 1, bottom - top + 1);
    _display.fillRect(left, top, right - left + 1, bottom - top + 1, Background);
    drawRing(game);
    _display.drawWideLine(to.x0, to.y0, to.x1, to.y1, NeedleWidth, NeedleColor);
    _display.clearClipRect();
}

void SweepView::drawRing(const model::SweepGame& game)
{
    _display.fillArc(_cx, _cy, RingOuter, RingInner, 0.0f, 360.0f, TrackColor);
    if (game.state() == State::Playing) {
        // M5GFX expects both angles within 0..360 and handles start > end as a wrap.
        const float start = std::fmod(game.arcCenter() - game.arcHalfWidth() + 360.0f, 360.0f);
        const float end   = std::fmod(game.arcCenter() + game.arcHalfWidth(), 360.0f);
        _display.fillArc(_cx, _cy, RingOuter, RingInner, start, end, ArcColor);
    }
}

void SweepView::drawScore(int score, int dy)
{
    char text[12];
    std::snprintf(text, sizeof(text), "%d", score);
    _display.fillRect(_cx - 165, _cy + dy - 78, 330, 156, Background);
    drawText(text, dy, fonts::Font8, TextColor, score < 100 ? 2.0f : 1.4f);
}

void SweepView::drawText(const char* text, int dy, const lgfx::IFont& font, uint32_t color, float size)
{
    _display.setTextDatum(lgfx::middle_center);
    _display.setFont(&font);
    _display.setTextSize(size);
    _display.setTextColor(color);
    _display.drawString(text, _cx, _cy + dy);
}

}  // namespace view
