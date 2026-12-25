/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "status.h"
#include <TalkDetailFont.h>
#include <TalkHeadingFont.h>
#include <UiMontserrat16.h>
#include <mooncake_ui/render/compositor.h>
#include <mooncake_ui/render/software_rasterizer.h>
#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace mcui::render;

namespace talk {

namespace {

// The fonts hold only the characters used here: see TALK_HEADING and TALK_DETAIL in bake_montserrat.py.
struct Look {
    std::string_view heading;
    std::string_view detail  = "";
    std::string_view detail2 = "";
    Color icon;
    Color text  = theme::Text;
    bool strike = false;
    bool waves  = false;
};

constexpr Look Starting{.heading = "Starting", .icon = theme::Idle};
constexpr Look Failed{.heading = "Mic failed",
                      .detail  = "Hold both buttons",
                      .detail2 = "and open it again",
                      .icon    = theme::Warning,
                      .text    = theme::Warning,
                      .strike  = true};
constexpr Look NotConnected{.heading = "Not connected", .detail = "Plug into a computer", .icon = theme::Idle};
constexpr Look Muted{.heading = "Muted", .icon = theme::Muted, .strike = true};
constexpr Look Unused{.heading = "Muted", .detail = "No app is recording", .icon = theme::Faint, .strike = true};
constexpr Look Blocked{.heading = "Not started",
                       .detail  = "No app is recording",
                       .icon    = theme::Warning,
                       .text    = theme::Warning,
                       .strike  = true};
// No detail: the finger is down, and letting go is the only thing to do.
constexpr Look Talking{.heading = "Talking", .icon = theme::Talk, .text = theme::Talk};
constexpr Look HandsFree{.heading = "Listening", .icon = theme::HandsFree, .text = theme::HandsFree, .waves = true};
constexpr Look LetGo{.heading = "Mic is off",
                     .detail  = "Let go, then try again",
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
        case Mode::Muted:
            if (state.blocked) return Blocked;
            return state.listening ? Muted : Unused;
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

// While the last sound is sent, the text only begins to leave. Muted completes it, or a new press brings it back.
constexpr float TailLean = 0.4f;

// How far a text moves until it is invisible, in pixels.
constexpr int HeadingTravel = 10;
constexpr int DetailTravel  = 7;
constexpr int Detail2Travel = 4;  // More would touch the battery level.
constexpr int BatteryTravel = 5;
// With a detail line, the heading moves up by this much. The second line is this far below the first.
constexpr int HeadingRise = 32;
constexpr int Detail2Drop = 25;
constexpr int SecondRise  = 9;  // With two of them, everything moves up by this much more.

constexpr float GatherDip = 0.09f;  // Of the icon, under a press that may become a tap or a hold.
constexpr float IconScale = 1.65f;  // Of the drawing in distance_to_microphone().
constexpr int StrikeReach = 43;     // The line runs from (-43, -43) to (43, 43) about the centre of the icon.
constexpr int StrikeWidth = 8;
constexpr int StrikeGap   = 22;     // Width of the dark line below it, which cuts the microphone.
constexpr float LineFade  = 0.15f;  // A line fades in over the first part of its length, so no dot pops up.
constexpr int WaveY       = -6;     // Centre of the sound waves, level with the cup of the microphone.
constexpr int WaveRadius  = 55;
constexpr int WaveStroke  = 7;
constexpr int WaveInset   = 41;   // From the centre of the icon to the picture of a wave.
constexpr int WaveAngle   = 330;  // Half the length of a wave, in tenths of a degree.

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

// Where the icon is and how large.
struct Shape {
    float x, y;
    float width, height;
};

// Draws a picture of width x height, with its corner at (left, top) from the centre before scaling.
void draw_mask(Canvas& canvas, uint32_t id, const uint8_t* mask, int width, int height, const Shape& shape, int left,
               int top, Color color)
{
    canvas.AlphaMaskTransform(
        id, SurfaceView::FromAlpha8(mask, width, height, width),
        {.a = shape.width, .d = shape.height, .tx = shape.x + shape.width * left, .ty = shape.y + shape.height * top},
        color);
}

// Uses id, and id + 1 for a long text: a command holds only 24 characters.
void draw_text(Canvas& canvas, uint32_t id, std::string_view text, const BitmapFont& font, Color color, int x, int y)
{
    constexpr std::size_t PartLength = 24;

    const auto size = font.MeasureText(text.data(), text.size());
    x -= size.width / 2;
    y -= size.height / 2;
    while (!text.empty()) {
        const auto length = text.size() > PartLength ? text.rfind(' ', PartLength - 1) + 1 : text.size();
        char part[PartLength + 1]{};
        text.copy(part, length);
        canvas.Text(id++, {int16_t(x), int16_t(y)}, part, font, color);
        x += font.MeasureText(part, length).width;
        text.remove_prefix(length);
    }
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
Status::Status() : _icon(IconWidth * IconHeight)
{
    for (int y = 0; y < IconHeight; ++y) {
        for (int x = 0; x < IconWidth; ++x) {
            const float left         = (x + 0.5f - IconWidth / 2) / IconScale;
            const float top          = (y + 0.5f - IconHeight / 2) / IconScale;
            const float distance     = distance_to_microphone(left, top) * IconScale;
            _icon[y * IconWidth + x] = uint8_t(std::clamp(0.5f - distance, 0.0f, 1.0f) * 255.0f + 0.5f);
        }
    }

    const auto draw_wave = [](Wave& wave, int center_x, int middle) {
        DrawCmd command;
        DisplayList list(&command, 1);
        Canvas canvas(list, {0, 0, WaveWidth, WaveHeight});
        canvas.Arc(1, {int16_t(center_x), WaveHeight / 2}, WaveRadius, WaveStroke, middle - WaveAngle,
                   middle + WaveAngle, Color::FromHex(0xFFFFFF));
        SoftwareRasterizer rasterizer;
        RenderToSurface(rasterizer, Surface::FromAlpha8(wave.data(), WaveWidth, WaveHeight, WaveWidth), list,
                        {0, 0, 0, 0});
    };
    draw_wave(_left_wave, WaveInset + WaveWidth, 1800);
    draw_wave(_right_wave, -WaveInset, 0);
}

void Status::animateTo(const State& state)
{
    // The microphone closes as the app leaves. The picture fades as it is, without announcing that.
    if (state.leaving) return;

    const bool open     = state.mode == Mode::Talking || state.mode == Mode::HandsFree;
    const bool was_open = _mode == Mode::Talking || _mode == Mode::HandsFree;
    const bool push     = (open && !was_open) || (state.blocked && !_blocked) || state.mode == Mode::LetGo;
    _mode               = state.mode;
    _blocked            = state.blocked;

    _spring = push ? theme::PressSpring : theme::StateSpring;
    _heading.lean(state.mode == Mode::Tail ? TailLean : 0.0f);
    _detail.lean(state.mode == Mode::Tail ? TailLean : 0.0f);
    // The tail keeps the look of what it ends.
    if (state.mode == Mode::Tail) return;

    const Look& look = look_of(state);
    const bool more  = !look.detail.empty();
    const int rise   = look.detail2.empty() ? 0 : SecondRise;
    _heading.show({look.heading, look.text, theme::HeadingY - (more ? HeadingRise : 0) - rise});
    _detail.show({look.detail, theme::Faint, theme::DetailY - rise});
    _detail2.show({look.detail2, theme::Faint, theme::DetailY + Detail2Drop - rise});
    _icon_color.setTarget(look.icon);
    _strike.SetTarget(look.strike ? 1.0f : 0.0f);
    _waves.SetTarget(look.waves ? 1.0f : 0.0f);
    // The light along the edge needs its place then, and so does a second line.
    _power.SetTarget(open || !look.detail.empty() ? 0.0f : 1.0f);
}

void Status::update(const State& state, uint32_t dtMs)
{
    _heading.update(dtMs, _spring);
    _detail.update(dtMs, _spring);
    _detail2.update(dtMs, _spring);
    _icon_color.update(dtMs, _spring);
    _strike.Step(dtMs, theme::StateSpring);
    _waves.Step(dtMs, theme::StateSpring);
    _power.Step(dtMs, theme::StateSpring);
    _gather.update(state, dtMs);

    _battery.show(state.battery);
    _battery.update(dtMs, theme::StateSpring);
}

void Status::draw(Canvas& canvas, const Frame& frame)
{
    drawIcon(canvas, frame);

    const int x          = theme::CenterX + std::lround(frame.dx);
    const int dy         = std::lround(frame.dy);
    const auto draw_swap = [&](uint32_t id, const auto& swap, std::string_view text, const BitmapFont& font,
                               Color color, int y, int travel) {
        const float opacity = swap.opacity() * frame.opacity;
        if (opacity <= 0.0f) return;
        draw_text(canvas, id, text, font, theme::faded(color, opacity), x, y + dy + std::lround(swap.place() * travel));
    };
    const auto draw_line = [&](uint32_t id, const Swap<Line>& swap, const BitmapFont& font, int travel) {
        const Line& line = swap.shown();
        draw_swap(id, swap, line.text, font, line.color, line.y, travel);
    };
    draw_line(theme::ids::Status + 5, _heading, TalkHeadingFont, HeadingTravel);
    draw_line(theme::ids::Status + 6, _detail, TalkDetailFont, DetailTravel);
    draw_line(theme::ids::Status + 8, _detail2, TalkDetailFont, Detail2Travel);

    const float power = std::clamp(_power.value, 0.0f, 1.0f);
    if (power <= 0.0f) return;
    char battery[8];
    std::snprintf(battery, sizeof(battery), "%d%%", _battery.shown());
    draw_swap(theme::ids::Status + 10, _battery, battery, UiMontserrat16, theme::faded(theme::Faint, power),
              theme::BatteryY, BatteryTravel);
}

void Status::drawIcon(Canvas& canvas, const Frame& frame) const
{
    const Pose& pose   = frame.pose;
    const float shrink = (1.0f - GatherDip * _gather.value()) * frame.scale;
    const Shape shape{
        .x      = theme::CenterX + frame.dx,
        .y      = theme::placeY(theme::VisualY - theme::TravelPx * pose.lift, frame.scale) + frame.dy,
        .width  = pose.width * shrink,
        .height = pose.height * shrink,
    };
    const Color color = theme::faded(_icon_color.value(), frame.opacity);

    draw_mask(canvas, theme::ids::Status, _icon.data(), IconWidth, IconHeight, shape, -IconWidth / 2, -IconHeight / 2,
              color);

    if (_waves.value > 0.0f) {
        const Color wave = theme::faded(color, _waves.value / LineFade);
        // The waves grow from their middle.
        const float middle = shape.y + WaveY * shape.height;
        const int reach    = std::lround(WaveHeight / 2 * shape.height * std::min(_waves.value, 1.0f)) + 1;
        canvas.SetClip({0, int16_t(std::lround(middle) - reach), theme::ScreenSize, int16_t(2 * reach)});
        draw_mask(canvas, theme::ids::Status + 1, _right_wave.data(), WaveWidth, WaveHeight, shape, WaveInset,
                  WaveY - WaveHeight / 2, wave);
        draw_mask(canvas, theme::ids::Status + 2, _left_wave.data(), WaveWidth, WaveHeight, shape,
                  -WaveInset - WaveWidth, WaveY - WaveHeight / 2, wave);
        canvas.ResetClip();
    }

    if (_strike.value <= 0.0f) return;
    // Whole pixels along 45 degrees lie exactly on the line, so it grows without wobbling.
    const int x      = std::lround(shape.x);
    const int y      = std::lround(shape.y);
    const int reach  = std::lround(StrikeReach * std::min(shape.width, shape.height));
    const int length = std::lround(2 * reach * std::min(_strike.value, 1.0f));
    const Point from{int16_t(x - reach), int16_t(y - reach)};
    const Point to{int16_t(from.x + length), int16_t(from.y + length)};
    canvas.Line(theme::ids::Status + 3, from, to, StrikeGap, theme::Background);
    canvas.Line(theme::ids::Status + 4, from, to, StrikeWidth, theme::faded(color, _strike.value / LineFade));
}

}  // namespace talk
