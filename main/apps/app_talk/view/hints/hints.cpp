/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "hints.h"
#include <TalkDetailFont.h>
#include <algorithm>
#include <cmath>
#include <numbers>

namespace talk {

namespace {

constexpr int Arrows       = 2;       // On each side,
constexpr int ArrowDots    = 5;       // of so many dots.
constexpr float ArrowNear  = 109.0f;  // From the middle of the slider to the tip of the first arrow.
constexpr float ArrowStep  = 14.0f;
constexpr float ArrowDotX  = 7.0f;
constexpr float ArrowDotY  = 4.0f;
constexpr float DotSize    = 4.0f;
constexpr float TextAt     = 147.0f;
constexpr float TextGap    = 14.0f;  // The slider pushes the text ahead of it.
constexpr float TextTravel = 16.0f;  // The text comes this far out of the slider.
constexpr float WaveMs     = 1800.0f;

constexpr float ArrowRest = 0.20f;  // Light of the arrows without the text.
constexpr float ArrowHint = 0.62f;
constexpr float TextLight = 0.78f;

}  // namespace

void Hints::animateTo(const State& state)
{
    const bool slides = (state.mode == Mode::Ready && !state.blocked) || state.mode == Mode::HandsFree;
    _arrows.SetTarget(slides ? 1.0f : 0.0f);
    if (state.mode != _mode) _done = true;
    _mode = state.mode;
    if (!slides) return;
    _down.show(state.mode == Mode::HandsFree ? Hint{"Stop", theme::Ready} : Hint{"Listen", theme::HandsFree});
}

void Hints::update(const State& state, uint32_t dtMs)
{
    _slide.update(state, dtMs);
    _arrows.Step(dtMs, theme::StateSpring);
    const bool shows = state.slide.hints && _arrows.target > 0.0f;
    if (shows) _done = false;
    _shown.SetTarget(shows ? 1.0f : 0.0f);
    _shown.Step(dtMs, shows || _done ? theme::PressSpring : theme::StateSpring);
    _down.update(dtMs, theme::StateSpring);
    _wave += dtMs / WaveMs;
    _wave -= std::floor(_wave);
}

void Hints::draw(mcui::render::Canvas& canvas, const Frame& frame)
{
    drawSide(canvas, frame, theme::ids::Hints, 1, {"Hold to talk", theme::Talk}, 1.0f);
    drawSide(canvas, frame, theme::ids::Hints + 16, -1, _down.shown(), _down.opacity());
}

void Hints::drawSide(mcui::render::Canvas& canvas, const Frame& frame, uint32_t id, int side, const Hint& hint,
                     float opacity) const
{
    const auto& [text, color] = hint;
    const float cx            = theme::CenterX + frame.dx;
    const float cy            = theme::placeY(theme::VisualY, frame.scale) + frame.dy;
    const float lift          = _slide.value() * side;
    const float toward        = std::clamp(lift * 1.6f, 0.0f, 1.0f);
    const float away          = std::clamp(-lift * 1.6f, 0.0f, 1.0f);
    const float shown         = std::clamp(_shown.value, 0.0f, 1.0f);
    const float choice        = 1.0f + 0.28f * toward - 0.75f * away;
    const auto paint          = theme::Color::Lerp(theme::Text, color, toward);

    for (int arrow = 0; arrow < Arrows; ++arrow) {
        const float tip  = ArrowNear + ArrowStep * arrow;
        const float wave = 0.5f + 0.5f * std::cos((_wave - 0.18f * arrow) * 2.0f * std::numbers::pi_v<float>);
        // The slider swallows the arrows on its way.
        const float room  = std::clamp((tip - theme::sliderReach(std::max(lift, 0.0f))) / 10.0f, 0.0f, 1.0f);
        const float light = (ArrowRest + (ArrowHint - ArrowRest) * shown) * (0.45f + 0.55f * wave) * choice;
        const float seen  = std::clamp(light, 0.0f, 1.0f) * room * _arrows.value * frame.opacity;
        for (int dot = 0; dot < ArrowDots; ++dot) {
            const int from_tip = dot - ArrowDots / 2;
            if (seen <= 0.004f) break;
            _dots.draw(canvas, id + arrow * ArrowDots + dot, cx + from_tip * ArrowDotX * frame.scale,
                       cy - side * (tip - std::abs(from_tip) * ArrowDotY) * frame.scale, DotSize * frame.scale,
                       theme::faded(paint, seen));
        }
    }

    const float seen = std::clamp(TextLight * choice, 0.0f, 1.0f) * shown * opacity * frame.opacity;
    if (seen <= 0.004f || text.empty()) return;
    const auto size = TalkDetailFont.MeasureText(text.data(), text.size());
    // It does not go back into a slider that has come close.
    const float at = std::max(TextAt - TextTravel * (1.0f - shown), theme::sliderReach(lift) + TextGap);
    canvas.Text(
        id + Arrows * ArrowDots,
        {int16_t(std::lround(cx - size.width / 2.0f)), int16_t(std::lround(cy - side * at - size.height / 2.0f))},
        text.data(), TalkDetailFont, theme::faded(paint, seen));
}

}  // namespace talk
