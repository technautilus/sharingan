/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "status.h"
#include <TalkDetailFont.h>
#include <TalkHeadingFont.h>
#include <UiMontserrat16.h>
#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace mcui::render;

namespace talk {

namespace {

// The fonts hold only the characters used here: see TALK_HEADING and TALK_DETAIL in bake_montserrat.py.
struct Look {
    std::string_view heading;
    std::string_view detail;
    std::string_view detail2;
    Color icon;
    Color text  = theme::Text;
    bool strike = false;
    bool waves  = false;
};

constexpr Look Starting{.heading = "Starting", .icon = theme::Idle};
constexpr Look Failed{.heading = "Mic failed",
                      .detail  = "Hold both buttons to leave,",
                      .detail2 = "then open Talk again",
                      .icon    = theme::Warning,
                      .text    = theme::Warning,
                      .strike  = true};
constexpr Look NotConnected{.heading = "Not connected", .detail = "Plug the cable into the Mac", .icon = theme::Idle};
constexpr Look Ready{.heading = "Ready", .detail = "Tap to listen, hold to talk", .icon = theme::Ready};
constexpr Look Unused{.heading = "Ready",
                      .detail  = "Tap to listen, hold to talk",
                      .detail2 = "No app is using the mic yet",
                      .icon    = theme::Faint};
constexpr Look Blocked{.heading = "Not started",
                       .detail  = "No app is using the mic",
                       .detail2 = "Start recording on the Mac",
                       .icon    = theme::Warning,
                       .text    = theme::Warning,
                       .strike  = true};
// No detail: after a tap this is seen for a moment only, and a third text would make the change nervous.
constexpr Look Talking{.heading = "Talking", .icon = theme::Talk, .text = theme::Talk};
constexpr Look HandsFree{.heading = "Listening",
                         .detail  = "Tap or press to stop",
                         .icon    = theme::HandsFree,
                         .text    = theme::HandsFree,
                         .waves   = true};
constexpr Look LetGo{.heading = "Mic is off",
                     .detail  = "Let go, then press again",
                     .icon    = theme::Warning,
                     .text    = theme::Warning,
                     .strike  = true};

const Look& look_of(const State& state)
{
    switch (state.mode) {
        case Mode::Starting:
            return Starting;
        case Mode::Failed:
            return Failed;
        case Mode::NotConnected:
            return NotConnected;
        case Mode::Ready:
            if (state.blocked) return Blocked;
            return state.listening ? Ready : Unused;
        case Mode::Talking:
        case Mode::Tail:
            return Talking;
        case Mode::HandsFree:
            return HandsFree;
        case Mode::LetGo:
            return LetGo;
    }
    return Starting;
}

// While the last sound is sent, the text only begins to leave. Ready completes it, or a new press brings it back.
constexpr float TailLean = 0.4f;

constexpr int HeadingTravel = 10;  // How far a text moves until it is invisible, in pixels.
constexpr int DetailTravel  = 7;
constexpr int BatteryTravel = 5;
constexpr int DetailRise    = 8;   // With two detail lines, the first is this far above DetailY,
constexpr int Detail2Drop   = 13;  // and the second this far below.

constexpr float PushSpeed  = 7.0f;  // Scale per second at the moment of a press: a dip of about 9 %.
constexpr float LiftSpeed  = 3.0f;  // The same for a release, outwards.
constexpr int StrikeReach  = 26;    // The line runs from (-26, -26) to (26, 26) about the centre of the icon.
constexpr int StrikeWidth  = 5;
constexpr int StrikeGap    = 13;     // Width of the dark line below it, which cuts the microphone.
constexpr float StrikeFade = 0.15f;  // The first part of the line fades in, so no dot pops up.
constexpr int WaveY        = -4;     // Centre of the sound waves, level with the cup of the microphone.
constexpr int WaveRadius   = 37;
constexpr int WaveWidth    = 5;
constexpr int WaveAngle    = 330;  // Half the length of a wave, in tenths of a degree.

// Distance from a point to the line segment a-b.
float distance_to_segment(float x, float y, PointF a, PointF b)
{
    const float dx = b.x - a.x;
    const float dy = b.y - a.y;
    const float t  = std::clamp(((x - a.x) * dx + (y - a.y) * dy) / (dx * dx + dy * dy), 0.0f, 1.0f);
    return std::hypot(x - a.x - t * dx, y - a.y - t * dy);
}

// Distance to the outline of the microphone, negative inside. (0, 0) is the centre of the icon.
float distance_to_microphone(float x, float y)
{
    constexpr float Stroke    = 2.5f;  // Half the line width.
    constexpr float CupY      = -4.0f;
    constexpr float CupRadius = 22.0f;

    const float capsule = distance_to_segment(x, y, {0.0f, -22.0f}, {0.0f, -5.0f}) - 13.0f;
    const float cup =
        y > CupY ? std::fabs(std::hypot(x, y - CupY) - CupRadius) : std::hypot(std::fabs(x) - CupRadius, y - CupY);
    const float stem = distance_to_segment(x, y, {0.0f, CupY + CupRadius}, {0.0f, 33.0f});
    const float foot = distance_to_segment(x, y, {-11.0f, 33.0f}, {11.0f, 33.0f});
    return std::min(capsule, std::min({cup, stem, foot}) - Stroke);
}

void draw_line_of_text(Canvas& canvas, uint32_t id, const char* text, const BitmapFont& font, Color color, int x, int y)
{
    const auto size = font.MeasureText(text, 64);
    canvas.Text(id, {int16_t(x - size.width / 2), int16_t(y - size.height / 2)}, text, font, color);
}

}  // namespace

/* --------------------------------- Colour --------------------------------- */
void Status::EasedColor::setTarget(theme::Color color)
{
    _channels[0].SetTarget(color.r / 255.0f);
    _channels[1].SetTarget(color.g / 255.0f);
    _channels[2].SetTarget(color.b / 255.0f);
}

void Status::EasedColor::update(uint32_t dtMs, const theme::SpringConfig& spring)
{
    for (auto& channel : _channels) channel.Step(dtMs, spring);
}

theme::Color Status::EasedColor::value() const
{
    const auto byte = [](float value) { return uint8_t(std::clamp(value, 0.0f, 1.0f) * 255.0f + 0.5f); };
    return {byte(_channels[0].value), byte(_channels[1].value), byte(_channels[2].value)};
}

/* --------------------------------- Status --------------------------------- */
Status::Status()
{
    for (int y = 0; y < IconHeight; ++y) {
        for (int x = 0; x < IconWidth; ++x) {
            const float distance     = distance_to_microphone(x + 0.5f - IconWidth / 2, y + 0.5f - IconHeight / 2);
            _icon[y * IconWidth + x] = uint8_t(std::clamp(0.5f - distance, 0.0f, 1.0f) * 255.0f + 0.5f);
        }
    }
}

void Status::animateTo(const State& state)
{
    // The microphone closes as the app leaves. The picture fades as it is, without announcing that.
    if (state.leaving) return;

    const bool open      = state.mode == Mode::Talking || state.mode == Mode::HandsFree;
    const bool was_open  = _mode == Mode::Talking || _mode == Mode::HandsFree;
    const bool push      = (open && !was_open) || (state.blocked && !_blocked) || state.mode == Mode::LetGo;
    const bool stop_push = _mode == Mode::HandsFree && state.mode == Mode::Tail;
    if (state.mode != _mode || state.blocked != _blocked) {
        if (push || stop_push) {
            _push.velocity -= PushSpeed;
        } else if (_mode == Mode::Talking) {
            _push.velocity += LiftSpeed;
        }
        _push.active = true;
    }
    _mode    = state.mode;
    _blocked = state.blocked;

    _spring = push ? theme::PressSpring : theme::StateSpring;
    _heading.lean(state.mode == Mode::Tail ? TailLean : 0.0f);
    _detail.lean(state.mode == Mode::Tail ? TailLean : 0.0f);
    // The tail keeps the look of what it ends.
    if (state.mode == Mode::Tail) return;

    const Look& look = look_of(state);
    _heading.show(look.heading);
    _detail.show(look.detail);
    _detail2.show(look.detail2);
    _detail_rise.SetTarget(look.detail2.empty() ? 0.0f : 1.0f);
    _heading_color.setTarget(look.text);
    _icon_color.setTarget(look.icon);
    _strike.SetTarget(look.strike ? 1.0f : 0.0f);
    _waves.SetTarget(look.waves ? 1.0f : 0.0f);
}

void Status::update(const State& state, uint32_t dtMs)
{
    _heading.update(dtMs, _spring);
    _detail.update(dtMs, _spring);
    _detail2.update(dtMs, _spring);
    _detail_rise.Step(dtMs, _spring);
    _heading_color.update(dtMs, _spring);
    _icon_color.update(dtMs, _spring);
    _strike.Step(dtMs, theme::StateSpring);
    _waves.Step(dtMs, theme::StateSpring);
    _push.Step(dtMs, theme::PressSpring);

    _battery.show(state.battery);
    _battery.update(dtMs, theme::StateSpring);
}

void Status::draw(Canvas& canvas, const Frame& frame)
{
    drawIcon(canvas, frame);

    const int x          = theme::CenterX + std::lround(frame.dx);
    const int dy         = std::lround(frame.dy);
    const auto draw_swap = [&](uint32_t id, const auto& swap, const char* text, const BitmapFont& font, Color color,
                               int y, int travel) {
        const float opacity = swap.opacity() * frame.opacity;
        if (opacity <= 0.0f) return;
        draw_line_of_text(canvas, id, text, font, theme::faded(color, opacity), x,
                          y + dy + std::lround(swap.place() * travel));
    };

    draw_swap(theme::ids::Status + 5, _heading, _heading.shown().data(), TalkHeadingFont, _heading_color.value(),
              theme::HeadingY, HeadingTravel);
    draw_swap(theme::ids::Status + 6, _detail, _detail.shown().data(), TalkDetailFont, theme::Faint,
              theme::DetailY - std::lround(DetailRise * _detail_rise.value), DetailTravel);
    draw_swap(theme::ids::Status + 7, _detail2, _detail2.shown().data(), TalkDetailFont, theme::Faint,
              theme::DetailY + Detail2Drop, DetailTravel);

    char battery[8];
    std::snprintf(battery, sizeof(battery), "%d%%", _battery.shown());
    draw_swap(theme::ids::Status + 8, _battery, battery, UiMontserrat16, theme::Faint, theme::BatteryY, BatteryTravel);
}

void Status::drawIcon(Canvas& canvas, const Frame& frame) const
{
    const int x = theme::CenterX + std::lround(frame.dx);
    const int y =
        std::lround(theme::ScreenSize / 2 + (theme::VisualY - theme::ScreenSize / 2) * frame.scale + frame.dy);
    const float scale = _push.value * frame.scale;
    const Color color = theme::faded(_icon_color.value(), frame.opacity);

    canvas.AlphaMaskTransform(
        theme::ids::Status, SurfaceView::FromAlpha8(_icon.data(), IconWidth, IconHeight, IconWidth),
        {.a = scale, .d = scale, .tx = x - scale * (IconWidth / 2), .ty = y - scale * (IconHeight / 2)}, color);

    const int angle = std::lround(WaveAngle * _waves.value);
    if (angle > 0) {
        const Point center{int16_t(x), int16_t(y + std::lround(WaveY * scale))};
        const int16_t radius = std::lround(WaveRadius * scale);
        canvas.Arc(theme::ids::Status + 1, center, radius, WaveWidth, -angle, angle, color);
        canvas.Arc(theme::ids::Status + 2, center, radius, WaveWidth, 1800 - angle, 1800 + angle, color);
    }

    if (_strike.value <= 0.0f) return;
    // Whole pixels along 45 degrees lie exactly on the line, so it grows without wobbling.
    const int reach  = std::lround(StrikeReach * scale);
    const int length = std::lround(2 * reach * std::min(_strike.value, 1.0f));
    const Point from{int16_t(x - reach), int16_t(y - reach)};
    const Point to{int16_t(from.x + length), int16_t(from.y + length)};
    canvas.Line(theme::ids::Status + 3, from, to, StrikeGap, theme::Background);
    canvas.Line(theme::ids::Status + 4, from, to, StrikeWidth, theme::faded(color, _strike.value / StrikeFade));
}

}  // namespace talk
