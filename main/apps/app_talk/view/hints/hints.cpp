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

constexpr int Arrows       = 1;      // On each side,
constexpr int ArrowDots    = 5;      // of so many dots.
constexpr float ArrowGap   = 19.0f;  // From the outer ring to the tip.
constexpr float ArrowDotX  = 7.5f;
constexpr float ArrowDotY  = 3.5f;
constexpr float DotSize    = 4.5f;
constexpr float TextAt     = 143.0f;  // From the middle of the slider at rest.
constexpr float TextLast   = 153.0f;  // The slider pushes the text ahead of it as far as this, and then swallows it.
constexpr float TextGap    = 19.0f;
constexpr float TextTravel = 14.0f;  // The text comes this far out of the slider.
constexpr float WaveMs     = 1800.0f;

constexpr float ArrowRest = 0.20f;  // Light of the arrows without the text.
constexpr float ArrowHint = 0.62f;
constexpr float TextLight = 0.78f;

}  // namespace

void Hints::animateTo(const State& state)
{
    if (state.mode != _mode) {
        _done = true;
        if (state.mode == Mode::Talking) {
            _back = {"Slide back to stop", _mode == Mode::HandsFree ? theme::HandsFree : theme::Muted};
        }
    }
    _mode = state.mode;
    if (state.mode == Mode::Muted) _below_hint.show({"Listen", theme::HandsFree});
    if (state.mode == Mode::HandsFree) _below_hint.show({"Mute", theme::Muted});
    if (state.mode == Mode::Talking) _below_hint.show(_back);
}

void Hints::update(const State& state, uint32_t dtMs)
{
    const bool slides  = (state.mode == Mode::Muted && !state.blocked) || state.mode == Mode::HandsFree;
    const bool talking = state.mode == Mode::Talking && state.slide.follows;
    const bool shows   = state.slide.hints && slides;
    _up.arrows.SetTarget(slides ? 1.0f : 0.0f);
    _below.arrows.SetTarget(slides || talking ? 1.0f : 0.0f);
    if (shows) _done = false;
    const auto step = [&](Side& side, bool shown) {
        side.arrows.Step(dtMs, theme::StateSpring);
        side.text.SetTarget(shown ? 1.0f : 0.0f);
        side.text.Step(dtMs, shown || _done ? theme::PressSpring : theme::StateSpring);
    };
    step(_up, shows);
    step(_below, shows || talking);
    _below_hint.update(dtMs, theme::PressSpring);
    _wave += dtMs / WaveMs;
    _wave -= std::floor(_wave);
}

void Hints::draw(mcui::render::Canvas& canvas, const Frame& frame)
{
    drawSide(canvas, frame, theme::ids::Hints, 1, _up, {"Hold to talk", theme::Talk}, 1.0f);
    drawSide(canvas, frame, theme::ids::Hints + 16, -1, _below, _below_hint.shown(), _below_hint.opacity());
}

void Hints::drawSide(mcui::render::Canvas& canvas, const Frame& frame, uint32_t id, int direction, const Side& side,
                     const Hint& hint, float opacity) const
{
    const auto& [text, color] = hint;
    const float cx            = theme::CenterX + frame.dx;
    const float cy            = theme::placeY(theme::VisualY, frame.scale) + frame.dy;
    const float lift          = frame.pose.lift * direction;
    const float shown         = std::clamp(side.text.value, 0.0f, 1.0f);
    // Under push-to-talk, the way back begins at the upper end and is short.
    const bool back    = _mode == Mode::Talking && direction < 0;
    const float toward = std::clamp(back ? (1.0f + lift) * theme::TravelPx / theme::BackPx : lift * 1.6f, 0.0f, 1.0f);
    const float away   = back ? 0.45f * (1.0f - toward) : std::clamp(-lift * 1.6f, 0.0f, 1.0f);
    const float choice = 1.0f + 0.28f * toward - 0.75f * away;
    const auto paint   = theme::Color::Lerp(theme::Text, color, toward);

    const float reach = theme::sliderReach(lift, frame.pose.room);
    for (int arrow = 0; arrow < Arrows; ++arrow) {
        const float tip  = theme::sliderReach(0.0f, frame.pose.room) + ArrowGap;
        const float wave = 0.5f + 0.5f * std::cos((_wave - 0.18f * arrow) * 2.0f * std::numbers::pi_v<float>);
        // The slider swallows the arrow on its way.
        const float left  = std::clamp((tip - 8.0f - reach) / 10.0f, 0.0f, 1.0f);
        const float light = (ArrowRest + (ArrowHint - ArrowRest) * shown) * (0.45f + 0.55f * wave) * choice;
        const float seen  = std::clamp(light, 0.0f, 1.0f) * left * side.arrows.value * frame.pose.room * frame.opacity;
        for (int dot = 0; dot < ArrowDots; ++dot) {
            const int from_tip = dot - ArrowDots / 2;
            if (seen <= 0.004f) break;
            _dots.draw(canvas, id + arrow * ArrowDots + dot, cx + from_tip * ArrowDotX * frame.scale,
                       cy - direction * (tip - std::abs(from_tip) * ArrowDotY) * frame.scale, DotSize * frame.scale,
                       theme::faded(paint, seen));
        }
    }

    const float left = std::clamp((TextLast + 4.0f - reach) / 14.0f, 0.0f, 1.0f);
    const float seen = std::clamp(TextLight * choice, 0.0f, 1.0f) * shown * left * opacity * frame.opacity;
    if (seen <= 0.004f || text.empty()) return;
    const auto size = TalkDetailFont.MeasureText(text.data(), text.size());
    const float at  = std::clamp(reach + TextGap, TextAt, TextLast) - TextTravel * (1.0f - shown);
    canvas.Text(
        id + Arrows * ArrowDots,
        {int16_t(std::lround(cx - size.width / 2.0f)), int16_t(std::lround(cy - direction * at - size.height / 2.0f))},
        text.data(), TalkDetailFont, theme::faded(paint, seen));
}

}  // namespace talk
