/*
 * SPDX-FileCopyrightText: 2026 Tech Nautilus
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <driver/gpio.h>
#include <esp_heap_caps.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <mooncake_ui/render/display_backend.h>
#include <M5GFX.h>
#include <array>
#include <functional>
#include <memory>

/**
 * @brief Draws straight to the panel, for full-speed animation. One strip is sent while the next one is drawn, and
 * frames start in step with the refresh of the panel, behind the line it is reading, so that no frame is torn.
 *
 * Get it from Hal::openDirectDisplay(). While it exists, everything drawn through Hal::getDisplay() goes straight to
 * the panel too. The copy of the picture in PSRAM does not see any of it, so the next app must repaint the whole
 * screen.
 */
class DirectDisplay final : public mcui::render::IDisplayBackend {
public:
    static constexpr int16_t StripRows = 16;
    static constexpr int SignalLine    = 40;  // The panel has read this many lines when it gives the signal.
    // Measured on the panel: it reads a line in 34.9 us and begins again every 16 821.65 us.
    static constexpr int LineNs         = 34900;
    static constexpr uint32_t RefreshUs = 16822;

    DirectDisplay(LGFX_Device& device, gpio_num_t tear_pin, std::function<void()> on_close);
    DirectDisplay(const DirectDisplay&)            = delete;
    DirectDisplay& operator=(const DirectDisplay&) = delete;
    ~DirectDisplay() override;

    bool start();

    // The two strips the compositor must draw into.
    std::array<mcui::render::Surface, 2> strips() const;
    // Returns when the panel starts the next refresh, or at once if it did so since the last call.
    void waitForRefresh();
    // When the last signal came, in microseconds.
    uint32_t refreshTime() const
    {
        return _refresh_time;
    }
    // When the panel read its first line in the refresh of the last signal, in microseconds.
    uint32_t refreshStart() const
    {
        return _refresh_time - uint32_t(SignalLine * LineNs / 1000);
    }
    // Returns when the panel has read this many lines in the refresh that began at this time, which may also be a
    // whole number of refreshes after refreshStart(). For a picture that fills the screen: sending is faster than
    // reading, and must not overtake it. Returns how long it has waited, in microseconds.
    uint32_t waitForLine(int line, uint32_t start);
    // Returns at this time, in microseconds, or at once if it is over or more than three refreshes away. A long wait
    // leaves the processor to other tasks for most of the time. Returns how long it has waited.
    uint32_t waitUntil(uint32_t time);

    mcui::render::DisplayCaps Caps() const override;
    void BeginFrame(const mcui::render::Rect& area) override;
    void WaitSurfaceReady(const mcui::render::Surface& surface) override;
    void Present(const mcui::render::Rect& area, const mcui::render::Surface& source) override;
    void EndFrame() override;

private:
    struct Free {
        void operator()(void* memory) const
        {
            heap_caps_free(memory);
        }
    };
    using Strip = std::unique_ptr<uint16_t, Free>;

    LGFX_Device& _device;
    const gpio_num_t _tear_pin;
    const std::function<void()> _on_close;
    std::array<Strip, 2> _strips;
    const uint8_t* _sending = nullptr;
    StaticSemaphore_t _refresh_storage{};
    SemaphoreHandle_t _refresh      = nullptr;
    bool _attached                  = false;
    volatile uint32_t _refresh_time = 0;  // Microseconds.

    static void onRefresh(void* context);
};
