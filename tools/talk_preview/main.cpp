/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Plays the Talk screen through every state and change, saves pictures of it and checks it.
// Usage: talk_preview <output directory> [scenario]
#include "player.h"
#include <view/theme.h>
#include <pthread.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <numeric>
#include <string_view>
#include <thread>

using namespace preview;

namespace {

constexpr float PushLimitMs = 6.0f;

struct Spread {
    float average = 0, p95 = 0, most = 0;
};

Spread spread(const std::vector<Cost>& costs, float Cost::* member, bool steady_only = false)
{
    std::vector<float> values;
    for (const auto& cost : costs) {
        if (cost.steady || !steady_only) values.push_back(cost.*member);
    }
    if (values.empty()) return {};
    std::sort(values.begin(), values.end());
    return {std::accumulate(values.begin(), values.end(), 0.0f) / values.size(), values[(values.size() - 1) * 95 / 100],
            values.back()};
}

void print_costs(const std::vector<Result>& results)
{
    std::printf(
        "\nCOST PER FRAME (average / 95th percentile / maximum). \"push\" is estimated from the box that the watch "
        "must\n"
        "send, at 11 ms for the full screen. \"drawn\" counts a pixel once for every command that touches it. \"Mac\" "
        "is\n"
        "the time of TalkUi::update on this computer: use it only to compare two versions, it is NOT a time of the "
        "watch.\n\n");
    std::printf("%-28s %-13s %-19s %-11s %-16s %-8s %s\n", "scenario", "commands", "painted, 1000 px", "drawn avg",
                "push, ms", "steady", "Mac, us");
    std::vector<const Result*> heavy;
    for (const auto& result : results) {
        const auto commands = spread(result.costs, &Cost::commands);
        const auto painted  = spread(result.costs, &Cost::painted);
        const auto drawn    = spread(result.costs, &Cost::drawn);
        const auto push     = spread(result.costs, &Cost::push_ms);
        const auto steady   = spread(result.costs, &Cost::push_ms, true);
        const auto cpu      = spread(result.costs, &Cost::cpu_us);
        const bool slow     = steady.p95 > PushLimitMs;
        if (slow) heavy.push_back(&result);
        std::printf(
            "%-28s %3.0f %3.0f %3.0f   %5.1f %5.1f %5.1f   %7.1f     %4.1f %4.1f %4.1f   %4.1f%s   %5.0f %5.0f %5.0f\n",
            result.scenario->name.c_str(), commands.average, commands.p95, commands.most, painted.average / 1000,
            painted.p95 / 1000, painted.most / 1000, drawn.average / 1000, push.average, push.p95, push.most,
            steady.p95, slow ? "!" : " ", cpu.average, cpu.p95, cpu.most);
    }
    std::printf("\nMore than %.0f ms for the push alone while steady (95th percentile, from 0.5 s after a change):",
                PushLimitMs);
    for (const auto* result : heavy) std::printf(" %s", result->scenario->name.c_str());
    std::printf("%s\n", heavy.empty() ? " none" : "");
}

bool write_overview(const std::filesystem::path& output, const std::vector<Result>& results)
{
    std::vector<Shot> shots;
    for (const auto& result : results) {
        if (result.scenario->single()) {
            shots.push_back(make_shot(result.last_screen, talk::theme::ScreenSize, result.scenario->name, ""));
        }
    }
    return write_sheets(output, "overview", shots, 4, 4);
}

}  // namespace

int main(int argc, char** argv)
{
    const auto start = std::chrono::steady_clock::now();
    std::vector<const Scenario*> chosen;
    for (const auto& scenario : scenarios()) {
        if (argc == 2 || (argc == 3 && scenario.name == argv[2])) chosen.push_back(&scenario);
    }
    if (chosen.empty()) {
        std::fprintf(stderr, "usage: %s <output directory> [scenario]\n\nscenarios:\n", argv[0]);
        for (const auto& scenario : scenarios()) std::fprintf(stderr, "  %s\n", scenario.name.c_str());
        return 2;
    }
    const std::filesystem::path output = argv[1];
    std::filesystem::create_directories(output);
    std::filesystem::path frames;
    if (argc == 3) {
        frames = output / chosen.front()->name;
        std::filesystem::create_directories(frames);
        for (const auto& old : std::filesystem::directory_iterator(frames)) {
            if (old.path().extension() == ".png") std::filesystem::remove(old.path());
        }
    }

    // The long ones first, so that nobody waits for them at the end.
    std::vector<std::size_t> order(chosen.size());
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(),
                     [&](std::size_t a, std::size_t b) { return chosen[a]->end > chosen[b]->end; });
    std::vector<Result> results(chosen.size());
    std::atomic_size_t next = 0;
    std::atomic_bool saved  = true;
    std::vector<std::thread> threads;
    for (unsigned i = 0; i < std::min<std::size_t>(std::thread::hardware_concurrency(), chosen.size()); ++i) {
        threads.emplace_back([&] {
            pthread_set_qos_class_self_np(QOS_CLASS_USER_INITIATED, 0);
            for (std::size_t job; (job = next++) < order.size();) {
                auto& result = results[order[job]];
                result       = play(*chosen[order[job]], frames);
                if (!write_sheets(output, result.scenario->name, result.shots, 6, 5)) saved = false;
                result.shots.clear();
            }
        });
    }
    for (auto& thread : threads) thread.join();
    if (chosen.size() > 1 && !write_overview(output, results)) saved = false;

    print_costs(results);
    if (!saved) std::fprintf(stderr, "cannot write to %s\n", output.c_str());
    const std::chrono::duration<float> elapsed = std::chrono::steady_clock::now() - start;
    std::printf("\nPictures: %s   (%.1f s)\n", std::filesystem::absolute(output).c_str(), elapsed.count());
    return saved ? 0 : 1;
}
