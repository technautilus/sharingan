/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "player.h"
#include "command_log.h"
#include "display.h"
#include <view/talk_ui.h>
#include <cstdio>
#include <cstdlib>
#include <ctime>

using mcui::render::RenderStatus;

namespace preview {
namespace {

constexpr int ScreenSize        = talk::theme::ScreenSize;
constexpr int ShotSize          = 310;
constexpr uint32_t SteadyMs     = 500;    // Every change of state has settled by then.
constexpr float FullPushMs      = 11.0f;  // Measured on the watch for the full screen; in proportion for less.
constexpr std::size_t ManySteps = 10;

double cpu_us()
{
    timespec time{};
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &time);
    return time.tv_sec * 1e6 + time.tv_nsec / 1e3;
}

std::string format(const char* pattern, auto... values)
{
    char text[200];
    std::snprintf(text, sizeof(text), pattern, values...);
    return text;
}

/**
 * @brief Chooses the frames for the contact sheet: dense around changes, sparse elsewhere.
 */
class ShotTimer {
public:
    explicit ShotTimer(const Scenario& scenario) : _scenario(scenario)
    {
    }

    bool wants(const Script& script, int brightness)
    {
        const uint32_t settled = script.settled_ms();
        const uint32_t now     = script.state().now;
        const bool many        = _scenario.steps.size() > ManySteps;
        // A state on its own also gets a short dense run while it is settled, to show how it moves.
        const bool moving  = _scenario.single() && now >= 1500 && now < 1800;
        const uint32_t gap = settled <= 100 && !many    ? 1
                             : settled <= 400 || moving ? 30
                             : _scenario.is_long() && now > 1000 && now < _scenario.sparse_until
                                 ? (_scenario.sparse_until - _scenario.sparse_from) / 12
                                 : 500;
        if (!script.step_begins() && now - _last < gap && std::abs(brightness - _brightness) < 10) return false;
        _last       = now;
        _brightness = brightness;
        return true;
    }

private:
    const Scenario& _scenario;
    uint32_t _last  = 0;
    int _brightness = 0;
};

Shot label(const std::vector<uint16_t>& screen, const Script& script, int brightness)
{
    const auto& state = script.state();
    std::string title = format("%u ms  %s", unsigned(state.now), mode_name(state.mode));
    std::string detail =
        format("%s%s%slevel %.2f  light %d%%", state.leaving ? "leaving  " : "", state.blocked ? "blocked  " : "",
               state.listening ? "" : "no app  ", state.level, brightness);
    return make_shot(screen, ShotSize, title, detail, script.step_begins());
}

}  // namespace

Result play(const Scenario& scenario, const std::filesystem::path& frames)
{
    Result result{.scenario = &scenario};
    Display display(ScreenSize);
    talk::TalkUi ui(display);
    Script script(scenario);
    ShotTimer shot_timer(scenario);
    command_log = {};

    while (script.next(false)) {
        const auto& state = script.state();
        if (script.step().alarm && script.step_begins()) {
            std::fill(display.pixels().begin(), display.pixels().end(), 0xFFFF);
            ui.compositor().InvalidateAll();
        }

        display.clear_box();
        const double start = cpu_us();
        const auto stats   = ui.update(state);
        const double end   = cpu_us();

        if (stats.status != RenderStatus::kOk && stats.status != RenderStatus::kIdle && result.failures.empty()) {
            result.failures.push_back(format("status %d at %u ms", int(stats.status), unsigned(state.now)));
        }
        const auto* list = command_log.list;
        int stage = 0, visual = 0, status = 0;
        for (std::size_t i = 0; list != nullptr && i < list->Count(); ++i) {
            const uint32_t id = list->Data()[i].id;
            ++(id >= talk::theme::ids::Status ? status : id >= talk::theme::ids::Visual ? visual : stage);
        }
        result.stage_commands  = std::max(result.stage_commands, stage);
        result.visual_commands = std::max(result.visual_commands, visual);
        result.status_commands = std::max(result.status_commands, status);

        if (script.at_60fps()) {
            result.costs.push_back({
                .commands = float(stage + visual + status),
                .painted  = float(stats.dirty_pixels),
                .drawn    = float(stats.replayed_pixels),
                .push_ms  = FullPushMs * display.box().Area() / (ScreenSize * ScreenSize),
                .cpu_us   = float(end - start),
                .steady   = script.settled_ms() >= SteadyMs,
            });
            if (!frames.empty() && !write_png(frames / format("%08u.png", unsigned(state.now)), ScreenSize, ScreenSize,
                                              display.pixels().data())) {
                result.failures.push_back("cannot save " + frames.string());
                return result;
            }
        }
        if (shot_timer.wants(script, ui.brightness())) {
            result.shots.push_back(label(display.pixels(), script, ui.brightness()));
        }
    }
    result.last_screen = display.pixels();
    return result;
}

}  // namespace preview
