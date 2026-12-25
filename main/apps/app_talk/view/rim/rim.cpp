/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "rim.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <numbers>

using namespace mcui::render;

namespace talk {
namespace {

constexpr float Pi = std::numbers::pi_v<float>;

constexpr float OpenMs      = 340.0f;  // The light needs this long for its way around,
constexpr float CloseMs     = 220.0f;  // and this long back.
constexpr float SettleMs    = 70.0f;   // Then each place changes this quickly, so the front is soft.
constexpr float TravelMs    = 420.0f;  // The voice needs this long to run around.
constexpr float LevelUpMs   = 55.0f;
constexpr float LevelDownMs = 330.0f;
constexpr float PushLight = 0.35f;  // While there is light, the slider pushes it into the edge that it comes close to.
constexpr float PushDepth = 9.0f;
constexpr int DepthSteps  = 8;  // Of one pixel.

constexpr RimLook colored(theme::Color color, theme::Color crest, RimLook look)
{
    look.red        = color.r / 255.0f;
    look.green      = color.g / 255.0f;
    look.blue       = color.b / 255.0f;
    look.crestRed   = crest.r / 255.0f;
    look.crestGreen = crest.g / 255.0f;
    look.crestBlue  = crest.b / 255.0f;
    return look;
}

// Hardly visible, and it does not move with the voice: a bright edge always means that the computer hears something.
constexpr RimLook DarkLook =
    colored(theme::Muted, theme::Muted, {.light = 0.09f, .depth = 6.0f, .wave = 1.0f, .breath = 0.5f, .from = 1.0f});
constexpr RimLook ListeningLook = colored(theme::HandsFree, theme::HandsFreeDeep,
                                          {.light      = 0.72f,
                                           .depth      = 13.0f,
                                           .wave       = 7.0f,
                                           .voiceLight = 0.28f,
                                           .voiceDepth = 13.0f,
                                           .breath     = 0.22f,
                                           .from       = 1.0f});
constexpr RimLook TalkingLook   = colored(theme::Talk, theme::TalkWarm,
                                          {.light      = 0.88f,
                                           .depth      = 17.0f,
                                           .wave       = 9.0f,
                                           .voiceLight = 0.12f,
                                           .voiceDepth = 14.0f,
                                           .breath     = 0.12f,
                                           .from       = 0.0f});

const RimLook& look_for(const State& state)
{
    switch (state.mode) {
        case Mode::HandsFree:
            return ListeningLook;
        case Mode::Talking:
        case Mode::Tail:
            return TalkingLook;
        default:
            return DarkLook;
    }
}

float follow(float dtMs, float timeMs)
{
    return 1.0f - std::exp(-dtMs / timeMs);
}

float mix(float from, float to, float part)
{
    return from + (to - from) * part;
}

void advance(float& phase, float turns)
{
    phase += turns;
    phase -= std::floor(phase);
}

}  // namespace

Rim::Rim()
{
    for (auto& node : _nodes) node = {{}, &DarkLook};
    for (std::size_t i = 0; i < _sine.size(); ++i) _sine[i] = std::sin(2.0f * Pi * i / _sine.size());
    // Solid at the edge, then a glow that ends without a border.
    for (std::size_t i = 0; i < _falloff.size(); ++i) {
        const float part = std::clamp((i / 255.0f - 0.22f) / 0.78f, 0.0f, 1.0f);
        _falloff[i]      = std::lround(255.0f * std::pow(1.0f - part, 2.1f));
    }

    _pixels.reserve(12000);
    for (int y = 0; y < Half; ++y) {
        const float down = Half - y - 0.5f;
        Row row{uint16_t(_pixels.size()), 0, 0};
        for (int x = 0; x < Half; ++x) {
            const float across = Half - x - 0.5f;
            const float depth  = Half - std::hypot(across, down);
            if (depth < 0.0f) continue;
            if (depth >= MaxDepth) break;
            if (row.count == 0) row.left = x;
            ++row.count;
            const float angle = std::atan2(across, down) / (Pi / 2.0f) * Quarter;
            _pixels.push_back({uint8_t(depth * DepthSteps), uint8_t(std::min(int(angle), Quarter - 1))});
        }
        _rows[y] = row;
    }
}

void Rim::turnTo(const RimLook& look, Mode mode)
{
    // Talking lives at the top, everything else at the bottom. What ends goes back to where it came from, so the new
    // look starts at the other side.
    const bool opens = mode == Mode::Talking || mode == Mode::HandsFree;
    const Mode side  = opens ? mode : _mode == Mode::Tail ? Mode::Talking : _mode;
    _from_top        = (side == Mode::Talking) == opens;
    // Those that the last front has not reached yet go there at once: the new one comes over them.
    if (_look) {
        for (auto& node : _nodes) node.target = _look;
    }
    _look  = &look;
    _front = 0.0f;
}

void Rim::update(const State& state, const Pose& pose, float opacity, uint32_t dtMs)
{
    if (!state.leaving) {
        if (const RimLook& look = look_for(state); &look != _look) turnTo(look, state.mode);
        _mode = state.mode;
    }

    const bool sweeps = _front < 1.0f;
    _front += dtMs / (_look == &DarkLook ? CloseMs : OpenMs);
    const float settle = follow(dtMs, SettleMs);
    for (int i = 0; i < Nodes; ++i) {
        auto& [now, target] = _nodes[i];
        const float way     = float(i) / (Nodes - 1);
        if ((_from_top ? way : 1.0f - way) <= _front) target = _look;
        auto values   = std::bit_cast<std::array<float, sizeof(RimLook) / sizeof(float)>>(now);
        const auto to = std::bit_cast<std::array<float, sizeof(RimLook) / sizeof(float)>>(*target);
        for (std::size_t field = 0; field < values.size(); ++field) {
            values[field] += (to[field] - values[field]) * settle;
        }
        now = std::bit_cast<RimLook>(values);
    }

    record(_level + (state.level - _level) * follow(dtMs, state.level > _level ? LevelUpMs : LevelDownMs), dtMs);
    const float seconds = dtMs / 1000.0f;
    advance(_wave_a, (0.10f + 0.16f * _level) * seconds);
    advance(_wave_b, (0.14f + 0.12f * _level) * seconds);
    advance(_breath, 0.32f * seconds);

    // It moves slowly enough for every other frame, or every third one while the slider moves. That leaves the time for
    // the figure, which follows the finger.
    const int wait = pose.lift != _lift ? 2 : 1;
    _changed       = sweeps || opacity != _opacity || _skipped >= wait;
    _skipped       = _changed ? 0 : _skipped + 1;
    if (_changed) light(pose, opacity);
    _opacity = opacity;
    _lift    = pose.lift;
}

void Rim::record(float level, uint32_t dtMs)
{
    _level = level;
    _since += dtMs;
    while (_since >= StepMs) {
        _since -= StepMs;
        _head         = (_head + Steps - 1) % Steps;
        _track[_head] = level;
    }
}

float Rim::levelBefore(float ms) const
{
    const float position = std::min((ms + _since) / StepMs, Steps - 2.0f);
    const int step       = int(position);
    const float newer    = step == 0 ? _level : _track[(_head + step - 1) % Steps];
    return mix(newer, _track[(_head + step) % Steps], position - step);
}

void Rim::light(const Pose& pose, float opacity)
{
    const auto sine    = [this](float turns) { return _sine[int(turns * 256.0f + 1024.0f) & 255]; };
    const float breath = 0.5f + 0.5f * sine(_breath);
    float deepest      = 0.0f;
    for (int i = 0; i < Angles; ++i) {
        const float turn  = float(i) / Angles;
        const float way   = 1.0f - std::fabs(1.0f - 2.0f * turn);  // 0 at the top, 1 at the bottom.
        const float place = way * (Nodes - 1);
        const int node    = std::min(int(place), Nodes - 2);
        const auto field  = [&, part = place - node](float RimLook::* member) {
            return mix(_nodes[node].now.*member, _nodes[node + 1].now.*member, part);
        };

        const float voice = levelBefore(TravelMs * std::fabs(way - field(&RimLook::from)));
        // Two sets of waves that run against each other never repeat.
        const float wave =
            0.5f + 0.28f * sine(3.0f * turn - 3.0f * _wave_a) + 0.22f * sine(5.0f * turn + 5.0f * _wave_b);
        const float side = pose.lift > 0.0f ? way : 1.0f - way;
        const float lit  = std::clamp(3.0f * (field(&RimLook::light) - 0.2f), 0.0f, 1.0f);
        const float push = lit * std::fabs(pose.lift) * std::max(0.0f, 1.0f - 2.6f * side);

        const float depth = field(&RimLook::depth) + field(&RimLook::wave) * wave * (0.45f + 0.85f * voice) +
                            field(&RimLook::voiceDepth) * voice * (0.55f + 0.45f * wave) + PushDepth * push;
        const float light = (field(&RimLook::light) + field(&RimLook::voiceLight) * voice) *
                                (1.0f - field(&RimLook::breath) * breath) * (0.80f + 0.20f * wave) +
                            PushLight * push;
        const float crest = std::clamp(1.5f * (wave - 0.35f), 0.0f, 1.0f);

        const float shown = 247.0f * std::clamp(light, 0.0f, 1.0f) * opacity;
        const auto byte   = [shown](float value) { return uint8_t(value * shown + 0.5f); };
        const float solid = std::clamp(depth, 1.0f, float(MaxDepth));
        _angles[i]        = {uint32_t(256.0f * 256.0f / (solid * DepthSteps)),
                             byte(mix(field(&RimLook::red), field(&RimLook::crestRed), crest)),
                             byte(mix(field(&RimLook::green), field(&RimLook::crestGreen), crest)),
                             byte(mix(field(&RimLook::blue), field(&RimLook::crestBlue), crest))};
        deepest           = std::max(deepest, solid);
    }
    _depth = int(std::ceil(deepest));
}

template <bool Swapped>
void Rim::drawRows(const Surface& target, Point origin, const Rect& area) const
{
    // Spreads what 5 and 6 bits cannot show over neighbouring pixels. A dark glow would otherwise have borders.
    static constexpr uint8_t Pattern[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};

    for (int y = area.y; y < area.Bottom(); ++y) {
        const bool upper    = y < Half;
        const Row& row      = _rows[upper ? y : 2 * Half - 1 - y];
        const Pixel* pixels = _pixels.data() + row.first;
        auto* line          = reinterpret_cast<uint16_t*>(target.RowBytes(y - origin.y)) - origin.x;
        const auto& pattern = Pattern[y & 3];
        const int deepest   = std::min(_depth * DepthSteps, 255);

        const auto paint = [&](int x, Pixel pixel, int angle) {
            const Angle& look   = _angles[angle];
            const uint32_t part = pixel.depth * look.steepness >> 8;
            if (part >= 255) return;
            const uint32_t light = _falloff[part];
            const uint32_t noise = pattern[x & 3];
            const uint32_t red   = (look.red * light + noise * 128) >> 11;
            const uint32_t green = (look.green * light + noise * 64) >> 10;
            const uint32_t blue  = (look.blue * light + noise * 128) >> 11;
            const uint16_t mixed = uint16_t(red << 11 | green << 5 | blue);
            line[x]              = Swapped ? uint16_t(mixed << 8 | mixed >> 8) : mixed;
        };

        const int left_end = std::min<int>(row.left + row.count, area.Right());
        for (int x = std::max<int>(row.left, area.x); x < left_end; ++x) {
            const Pixel pixel = pixels[x - row.left];
            if (pixel.depth > deepest) break;
            paint(x, pixel, upper ? Angles - 1 - pixel.angle : 2 * Quarter + pixel.angle);
        }
        const int last       = 2 * Half - 1 - row.left;
        const int right_from = std::max<int>(last + 1 - row.count, area.x);
        for (int x = std::min<int>(last, area.Right() - 1); x >= right_from; --x) {
            const Pixel pixel = pixels[last - x];
            if (pixel.depth > deepest) break;
            paint(x, pixel, upper ? pixel.angle : 2 * Quarter - 1 - pixel.angle);
        }
    }
}

void Rim::draw(const Surface& target, Point origin, const Rect& area) const
{
    if (_opacity <= 0.0f) return;
    if (target.format == PixelFormat::kRgb565Swapped) {
        drawRows<true>(target, origin, area);
    } else {
        drawRows<false>(target, origin, area);
    }
}

}  // namespace talk
