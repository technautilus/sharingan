/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "hints.h"
#include <TalkDetailFont.h>
#include <algorithm>
#include <cmath>

namespace talk {

namespace {

constexpr float TextAt        = 143.0f;  // From the middle of the slider at rest.
constexpr float TextLast      = 153.0f;  // The slider pushes the text ahead of it as far as this, and then swallows it.
constexpr float TextSwallowed = 142.0f;  // It is gone when the slider reaches this far.
constexpr float TextGap       = 19.0f;
constexpr float TextTravel    = 14.0f;  // The text comes this far out of the slider.
constexpr float TextLight     = 0.78f;

}  // namespace

void Hints::animateTo(const State& state)
{
    if (state.mode != _mode) {
        _done = true;
        // The slider has swallowed this one. It must not come out again behind it.
        if (std::fabs(_lift) > 0.75f) (_lift > 0.0f ? _up : _below).SnapTo(0.0f);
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
    if (shows) _done = false;
    const auto step = [&](mcui::core::SpringState& side, bool shown) {
        side.SetTarget(shown ? 1.0f : 0.0f);
        side.Step(dtMs, shown || _done ? theme::PressSpring : theme::StateSpring);
    };
    step(_up, shows);
    step(_below, shows || talking);
    _below_hint.update(dtMs, theme::PressSpring);
}

void Hints::draw(mcui::render::Canvas& canvas, const Frame& frame)
{
    _lift = frame.pose.lift;
    drawSide(canvas, frame, theme::ids::Hints, 1, _up, {"Hold to talk", theme::Talk}, 1.0f);
    drawSide(canvas, frame, theme::ids::Hints + 1, -1, _below, _below_hint.shown(), _below_hint.opacity());
}

void Hints::drawSide(mcui::render::Canvas& canvas, const Frame& frame, uint32_t id, int direction,
                     const mcui::core::SpringState& side, const Hint& hint, float opacity) const
{
    const auto& [text, color] = hint;
    const float cx            = theme::CenterX + frame.dx;
    const float cy            = theme::placeY(theme::VisualY, frame.scale) + frame.dy;
    const float lift          = frame.pose.lift * direction;
    const float shown         = std::clamp(side.value, 0.0f, 1.0f);
    // Under push-to-talk, the way back begins at the upper end and is short.
    const bool back    = _mode == Mode::Talking && direction < 0;
    const float toward = std::clamp(back ? (1.0f + lift) * theme::TravelPx / theme::BackPx : lift * 2.2f, 0.0f, 1.0f);
    const float away   = back ? 0.45f * (1.0f - toward) : std::clamp(-lift * 1.6f, 0.0f, 1.0f);
    const float choice = 1.0f + 0.28f * toward - 0.75f * away;
    const auto paint   = theme::Color::Lerp(theme::Text, color, toward);

    const float reach = theme::sliderReach(lift, frame.pose.room);
    const float left  = std::clamp((TextSwallowed - reach) / 14.0f, 0.0f, 1.0f);
    const float seen  = std::clamp(TextLight * choice, 0.0f, 1.0f) * shown * left * opacity * frame.opacity;
    if (seen <= 0.004f || text.empty()) return;
    const auto size = TalkDetailFont.MeasureText(text.data(), text.size());
    const float at  = std::clamp(reach + TextGap, TextAt, TextLast) - TextTravel * (1.0f - shown);
    canvas.Text(
        id,
        {int16_t(std::lround(cx - size.width / 2.0f)), int16_t(std::lround(cy - direction * at - size.height / 2.0f))},
        text.data(), TalkDetailFont, theme::faded(paint, seen));
}

}  // namespace talk
