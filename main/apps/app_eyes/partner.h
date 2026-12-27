/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <atomic>
#include <cstdint>
#include <type_traits>

namespace eyes {

/**
 * @brief A task on the other core, which does one half of a piece of work while the caller does the other half, or
 * begins with a row of jobs while the caller still has something else to do.
 */
class Partner {
public:
    // Microseconds since the last call of takeTimes(): what each core has worked, and what this one has waited for
    // the other.
    struct Times {
        uint32_t here = 0, there = 0, waiting = 0;
    };

    Partner()                          = default;
    Partner(const Partner&)            = delete;
    Partner& operator=(const Partner&) = delete;
    ~Partner()
    {
        if (!_task) return;
        _stop.store(true, std::memory_order_release);
        xTaskNotifyGive(_task);
        while (!_stopped.load(std::memory_order_acquire)) vTaskDelay(1);
    }

    // Without the task all the work is done by the caller.
    bool start()
    {
        const BaseType_t core = configNUMBER_OF_CORES == 2 ? 1 - xPortGetCoreID() : tskNO_AFFINITY;
        return xTaskCreatePinnedToCore(run, "eyes_partner", StackSize, this, Priority, &_task, core) == pdPASS;
    }

    // Where its stack lies. All that the task does goes through it: in a slow memory every half of it is slow.
    const void* stack() const
    {
        return _task ? pxTaskGetStackStart(_task) : nullptr;
    }

    // Bytes of its stack that the task has never used.
    uint32_t stackLeft() const
    {
        return _task ? uint32_t(uxTaskGetStackHighWaterMark(_task)) : 0;
    }

    // Calls work(0) here and work(1) on the other core at the same time, and returns when both are done.
    template <typename Work>
    void both(Work&& work)
    {
        if (!_task) {
            work(0);
            work(1);
            return;
        }
        _call    = [](Partner&, void* context) { (*static_cast<std::remove_reference_t<Work>*>(context))(1); };
        _context = &work;
        _asked.store(true, std::memory_order_release);
        xTaskNotifyGive(_task);
        const uint32_t begin = clock();
        work(0);
        const uint32_t done = clock();
        // The other half takes about as long, so the rest is short.
        while (_asked.load(std::memory_order_acquire)) {
        }
        _times.here += done - begin;
        _times.waiting += clock() - done;
    }

    // Calls work(job) once for each of so many jobs, from 0 on. The other core begins with them at once, and this
    // call returns: the caller goes on with what only it can do, and then calls join(). The work must stay where it
    // is until then.
    template <typename Work>
    void start(int jobs, Work& work)
    {
        _jobs = jobs;
        _next.store(0, std::memory_order_relaxed);
        _call    = [](Partner& self, void* context) { self.take(*static_cast<Work*>(context)); };
        _context = const_cast<void*>(static_cast<const void*>(&work));  // The work may be a constant.
        if (!_task) return;
        _asked.store(true, std::memory_order_release);
        xTaskNotifyGive(_task);
    }

    // Takes the jobs that are left, one after the other as the other core does, and returns when all are done.
    void join()
    {
        const uint32_t begin = clock();
        _call(*this, _context);
        const uint32_t done = clock();
        while (_asked.load(std::memory_order_acquire)) {
        }
        _times.here += done - begin;
        _times.waiting += clock() - done;
    }

    Times takeTimes()
    {
        Times times  = _times;
        times.there  = _there;
        _times       = {};
        _there       = 0;
        return times;
    }

private:
    static constexpr uint32_t StackSize = 5120;
    // Above the task that reads the touch screen on that core: a half is short, and the picture must not wait.
    static constexpr UBaseType_t Priority = 3;

    TaskHandle_t _task = nullptr;
    void (*_call)(Partner&, void*) = nullptr;
    void* _context                 = nullptr;
    int _jobs                      = 0;  // Of start(),
    std::atomic<int> _next{0};           // and the next one that nobody has taken.
    std::atomic<bool> _asked{false};
    std::atomic<bool> _stop{false};
    std::atomic<bool> _stopped{false};
    Times _times;
    uint32_t _there = 0;  // Only read while the other core does not work.

    // Only the measurement needs the times.
    static uint32_t clock()
    {
#ifdef STOPWATCH_EYES_PROFILE
        return uint32_t(esp_timer_get_time());
#else
        return 0;
#endif
    }

    // Either core: a job belongs to whoever takes its number.
    template <typename Work>
    void take(Work& work)
    {
        for (int job = _next.fetch_add(1, std::memory_order_relaxed); job < _jobs;
             job     = _next.fetch_add(1, std::memory_order_relaxed)) {
            work(job);
        }
    }

    static void run(void* context)
    {
        auto& self = *static_cast<Partner*>(context);
        while (!self._stop.load(std::memory_order_acquire)) {
            ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
            if (!self._asked.load(std::memory_order_acquire)) continue;
            const uint32_t begin = clock();
            self._call(self, self._context);
            self._there += clock() - begin;
            self._asked.store(false, std::memory_order_release);
        }
        self._stopped.store(true, std::memory_order_release);
        vTaskDelete(nullptr);
    }
};

}  // namespace eyes
