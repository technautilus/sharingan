/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "app_sweep.h"
#include <icon_sweep.h>
#include <hal/hal.h>
#include <hal/utils/settings/settings.h>
#include <mooncake_log.h>
#include <algorithm>

using namespace mooncake;
using model::SweepGame;

namespace {

constexpr const char* SettingsNs     = "sweep";
constexpr const char* BestKey        = "best";
constexpr uint32_t FrameMs           = 16;
constexpr uint32_t PressLockoutMs    = 120;  // One press must not count as both a button and a touch.
constexpr uint32_t GameOverLockoutMs = 700;  // A late press must not restart the game.
constexpr uint32_t DimAfterMs        = 20000;
constexpr int DimBrightness          = 10;
constexpr uint32_t FpsLogMs          = 5000;

const char* stateName(SweepGame::State state)
{
    switch (state) {
        case SweepGame::State::Ready:
            return "ready";
        case SweepGame::State::Playing:
            return "playing";
        default:
            return "game over";
    }
}

}  // namespace

AppSweep::AppSweep()
{
    setAppInfo().name = "Sweep";
    setAppInfo().icon = const_cast<mcui::render::SurfaceView*>(&stopwatch_assets::icon_sweep);
}

void AppSweep::onCreate()
{
    mclog::tagInfo(getAppInfo().name, "on create");
}

void AppSweep::onOpen()
{
    mclog::tagInfo(getAppInfo().name, "on open");

    _best        = Settings(SettingsNs).GetInt(BestKey, 0);
    _key_manager = std::make_unique<input::KeyManager>();
    _game        = std::make_unique<SweepGame>();
    _view        = std::make_unique<view::SweepView>(GetHAL().getDisplay());

    const auto now = GetHAL().millis();
    _brightness    = GetHAL().getBackLightBrightness();
    _dimmed        = false;
    _touch_down    = true;  // Ignore the tap that opened the app until it is released.
    _last_tick     = now;
    _last_press    = now;
    showScreen(now);
}

void AppSweep::onRunning()
{
    GetHAL().updateButtonStates();
    if (_key_manager->update(false) == input::KeyEvent::GoHome) {
        close();
        return;
    }

    const auto now     = GetHAL().millis();
    const float passed = std::min<uint32_t>(now - _last_tick, 50) / 1000.0f;
    _last_tick         = now;

    handleEvent(_game->update(passed), now);
    if (wasPressed(now)) handlePress(now);

    if (_game->state() != SweepGame::State::GameOver && now - _last_frame >= FrameMs) {
        _last_frame = now;
        ++_fps_frames;
        GetHAL().beginDisplayFrame();
        _view->moveNeedle(*_game);
        GetHAL().presentDisplayFrame();
    }

    // Protect the AMOLED when the start or game-over screen is left on.
    if (_game->state() != SweepGame::State::Playing && now - _state_time >= DimAfterMs) setDimmed(true);
    logFps(now);
}

void AppSweep::onClose()
{
    mclog::tagInfo(getAppInfo().name, "on close");

    saveBest();
    setDimmed(false);
    _view.reset();
    _game.reset();
    _key_manager.reset();

    // The launcher must repaint the pixels drawn here.
    GetHAL().invalidateMooncakeFrame();
}

bool AppSweep::wasPressed(uint32_t now)
{
    const bool touch_down = GetHAL().getTouchPoint().num > 0;
    const bool tapped     = touch_down && !_touch_down;
    _touch_down           = touch_down;

    if (!tapped && !GetHAL().btnA.wasPressed() && !GetHAL().btnB.wasPressed()) return false;
    if (now - _last_press < PressLockoutMs) return false;
    _last_press = now;
    return true;
}

void AppSweep::handlePress(uint32_t now)
{
    if (_game->state() == SweepGame::State::Playing) {
        handleEvent(_game->press(), now);
        return;
    }
    if (_game->state() == SweepGame::State::GameOver && now - _state_time < GameOverLockoutMs) return;
    _game->start();
    showScreen(now);
}

void AppSweep::handleEvent(SweepGame::Event event, uint32_t now)
{
    if (event == SweepGame::Event::Hit) {
        mclog::tagInfo(getAppInfo().name, "hit, score: {}, speed: {:.0f}, arc: {:.1f}", _game->score(), _game->speed(),
                       _game->arcHalfWidth() * 2);
        GetHAL().vibrate(45, 80);
        GetHAL().beginDisplayFrame();
        _view->drawHit(*_game);
        GetHAL().presentDisplayFrame();
    } else if (event == SweepGame::Event::Miss) {
        mclog::tagInfo(getAppInfo().name, "miss, {:.1f} degrees from the arc center", _game->distance());
        GetHAL().vibrate(350, 100);
        showScreen(now, saveBest());
    }
}

void AppSweep::showScreen(uint32_t now, bool new_best)
{
    mclog::tagInfo(getAppInfo().name, "state: {}, score: {}, best: {}", stateName(_game->state()), _game->score(),
                   _best);
    _state_time = now;
    _fps_time   = now;
    _fps_frames = 0;
    setDimmed(false);
    GetHAL().beginDisplayFrame();
    _view->drawScreen(*_game, _best, new_best);
    GetHAL().presentDisplayFrame();
}

bool AppSweep::saveBest()
{
    if (_game->score() <= _best) return false;
    _best = _game->score();
    Settings(SettingsNs, true).SetInt(BestKey, _best);
    return true;
}

void AppSweep::setDimmed(bool dimmed)
{
    if (_dimmed == dimmed) return;
    _dimmed = dimmed;
    GetHAL().setBackLightBrightness(dimmed ? std::min(DimBrightness, _brightness) : _brightness);
}

void AppSweep::logFps(uint32_t now)
{
    const uint32_t elapsed = now - _fps_time;
    if (elapsed < FpsLogMs) return;
    if (_game->state() == SweepGame::State::Playing) {
        mclog::tagInfo(getAppInfo().name, "fps: {:.1f}", _fps_frames * 1000.0f / elapsed);
    }
    _fps_time   = now;
    _fps_frames = 0;
}
