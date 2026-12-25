/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "model/sweep_game.h"
#include "view/view.h"
#include <apps/common/key_manager/key_manager.h>
#include <mooncake.h>
#include <cstdint>
#include <memory>

/**
 * @brief One-button timing game: stop the needle inside the arc.
 *
 */
class AppSweep : public mooncake::AppAbility {
public:
    AppSweep();

    void onCreate() override;
    void onOpen() override;
    void onRunning() override;
    void onClose() override;

private:
    std::unique_ptr<input::KeyManager> _key_manager;
    std::unique_ptr<model::SweepGame> _game;
    std::unique_ptr<view::SweepView> _view;
    int _best            = 0;
    bool _touch_down     = false;
    bool _dimmed         = false;
    int _brightness      = 0;
    uint32_t _last_tick  = 0;
    uint32_t _last_press = 0;
    uint32_t _last_frame = 0;
    uint32_t _state_time = 0;
    uint32_t _fps_time   = 0;
    uint32_t _fps_frames = 0;

    bool wasPressed(uint32_t now);
    void handlePress(uint32_t now);
    void handleEvent(model::SweepGame::Event event, uint32_t now);
    void showScreen(uint32_t now, bool new_best = false);
    bool saveBest();
    void setDimmed(bool dimmed);
    void logFps(uint32_t now);
};
