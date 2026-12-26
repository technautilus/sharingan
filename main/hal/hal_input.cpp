/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */
#include "hal.h"
#include <algorithm>
#include <freertos/task.h>
#include <mooncake_log.h>
#include <sdkconfig.h>

namespace {

constexpr uint32_t TouchMaxAgeMs       = 50;
constexpr uint32_t InputPollIntervalMs = 8;

}  // namespace

void Hal::input_sampler_init()
{
    const auto entry              = [](void* context) { static_cast<Hal*>(context)->input_sampler_loop(); };
    const auto caller_core        = xPortGetCoreID();
    const BaseType_t sampler_core = configNUMBER_OF_CORES == 2 ? 1 - caller_core : tskNO_AFFINITY;
    if (xTaskCreatePinnedToCore(entry, "input_sampler", 4096, this, 2, nullptr, sampler_core) != pdPASS) {
        _input_fallback.store(true, std::memory_order_release);
        mclog::tagError("HAL-Input", "sampler start failed, using synchronous input");
        return;
    }
#ifdef CONFIG_STOPWATCH_INPUT_PROBE
    mclog::tagInfo("HAL-Input", "sampler core={} caller core={}", sampler_core, caller_core);
#endif
}

void Hal::input_sampler_loop()
{
    constexpr auto interval = std::max<TickType_t>(1, pdMS_TO_TICKS(InputPollIntervalMs));
    for (;;) {
        TouchSample sample;
        sample.valid      = sample_touch(sample);
        sample.sampled_at = millis();

        portENTER_CRITICAL(&_input_lock);
        _touch_sample = sample;
        if (sample.valid) {
            _touch_moves[_touch_move_count++ % MaxTouchMoves] = {sample.sampled_at, int16_t(sample.point.x),
                                                                 int16_t(sample.point.y), sample.point.num > 0};
        }
        portEXIT_CRITICAL(&_input_lock);

        if (_imu_requested.exchange(false, std::memory_order_relaxed)) {
            sample_imu();
        }
        vTaskDelay(interval);
    }
}

Hal::TouchSample Hal::touch_snapshot()
{
    portENTER_CRITICAL(&_input_lock);
    const auto sample = _touch_sample;
    portEXIT_CRITICAL(&_input_lock);
    return sample;
}

Hal::TouchPoint Hal::getTouchPoint()
{
    return current_touch_sample().point;
}

int Hal::readTouchMoves(uint32_t& seen, std::array<TouchMove, MaxTouchMoves>& moves)
{
    if (_input_fallback.load(std::memory_order_acquire)) {
        const auto point = getTouchPoint();
        moves[0]         = {static_cast<uint32_t>(millis()), int16_t(point.x), int16_t(point.y), point.num > 0};
        return 1;
    }

    portENTER_CRITICAL(&_input_lock);
    const auto count = std::min<uint32_t>(_touch_move_count - seen, MaxTouchMoves);
    for (uint32_t i = 0; i < count; ++i) moves[i] = _touch_moves[(_touch_move_count - count + i) % MaxTouchMoves];
    seen = _touch_move_count;
    portEXIT_CRITICAL(&_input_lock);
    return static_cast<int>(count);
}

input::TouchContacts Hal::getTouchContacts()
{
    return current_touch_sample().contacts;
}

Hal::TouchSample Hal::current_touch_sample()
{
    if (_input_fallback.load(std::memory_order_acquire)) {
        TouchSample sample;
        return sample_touch(sample) ? sample : TouchSample{};
    }

    const auto sample = touch_snapshot();
    return sample.valid && millis() - sample.sampled_at <= TouchMaxAgeMs ? sample : TouchSample{};
}

void Hal::updateImuData()
{
    if (_input_fallback.load(std::memory_order_acquire)) {
        sample_imu();
    } else {
        _imu_requested.store(true, std::memory_order_relaxed);
    }
}

Hal::ImuData Hal::getImuData() const
{
    portENTER_CRITICAL(&_input_lock);
    const auto sample = _imu_data;
    portEXIT_CRITICAL(&_input_lock);
    return sample;
}

#ifdef CONFIG_STOPWATCH_INPUT_PROBE
void Hal::report_input_probe()
{
    const auto touch = touch_snapshot();
    const auto age   = millis() - touch.sampled_at;
    const auto point = touch.valid && age <= TouchMaxAgeMs ? touch.point : TouchPoint{};
    const auto imu   = getImuData();
    mclog::tagInfo("HAL-Input", "input_probe touch_ok={} age_ms={} num={} x={} y={} ax={:.3f} ay={:.3f} az={:.3f}",
                   touch.valid && age <= TouchMaxAgeMs, age, point.num, point.x, point.y, imu.accelX, imu.accelY,
                   imu.accelZ);
}
#endif
