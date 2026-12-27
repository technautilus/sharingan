/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Effects that no pack has, for the tests of what moves the lids and the look (Channel::Upper and those after it in
// engine/play/track.h). The build of eyes_leaning has them as its only effects, beside Glow.
#pragma once
#include "../main/apps/app_eyes/engine/play/played.h"

namespace eyes {
namespace effects {

// clang-format off
// It nods off: the upper lid sinks in two steps, and the look sinks with it; there it hangs, and starts up with the lids
// wide open for a moment. Nothing else of the eye moves.
inline constexpr play::Effect nod_off = {
    .name   = "nod_off",
    .tracks = {
        {.keys = {{.to = {.times = 0.35f}, .pace = 5.0f},
                  {.at = {.times = 0.9f}, .to = {.times = 0.75f}, .pace = 5.0f},
                  {.at = {.times = 2.2f}, .to = {.times = -0.9f}, .pace = 30.0f, .held = 0.25f, .back = 6.0f}},
         .outs = {{play::Channel::Upper}},
         .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 1.2f, .left = 1.8f}},
        {.keys = {{.at = {.times = 0.2f}, .to = {.times = 0.8f}, .pace = 3.0f},
                  {.at = {.times = 2.2f}, .to = {.times = 0.0f}, .pace = 25.0f}},
         .outs = {{play::Channel::LookY}},
         .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 0.2f, .over = 0.6f, .left = 0.8f}}},
};
// It looks away while its lids narrow from both sides, comes back, and draws its pattern together: four tracks, which is
// as many as a description may have.
inline constexpr play::Effect measure = {
    .name   = "measure",
    .tracks = {
        {.keys = {{.to = {.times = 0.7f, .other_way = 2}, .pace = 9.0f, .held = 0.8f, .back = 14.0f}},
         .outs = {{play::Channel::LookX}, {play::Channel::LookY, play::Mix::Add, -0.5f}},
         .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 0.8f, .left = 0.9f}},
        {.keys = {{.at = {.times = 0.3f}, .to = {.times = 0.45f}, .pace = 6.0f, .held = 1.6f, .back = 5.0f}},
         .outs = {{play::Channel::Upper}},
         .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 1.2f, .left = 1.8f}},
        {.keys = {{.at = {.times = 0.5f}, .to = {.times = 0.5f}, .pace = 6.0f, .held = 1.4f, .back = 5.0f}},
         .outs = {{play::Channel::Lower}},
         .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 1.2f, .left = 1.8f}},
        {.keys = {{.at = {.times = 1.2f}, .to = {.times = 0.12f}, .pace = 12.0f, .held = 0.5f, .back = 5.0f}},
         .outs = {{play::Channel::Tight}},
         .cut_pace = 20.0f, .gone = 0.001f, .after = {.held = 0.3f, .over = 1.2f, .left = 1.4f}}},
};
// It sulks: the upper lid sinks, and comes back so slowly that another effect may begin long before it is up again. Only
// for a gesture: eyes_leaning does not have it.
inline constexpr play::Effect sulk = {
    .name   = "sulk",
    .tracks = {
        {.keys = {{.to = {.times = 0.5f}, .pace = 6.0f, .held = 0.8f, .back = 1.2f}},
         .outs = {{play::Channel::Upper}},
         .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 0.5f, .left = 8.0f}}},
};
// clang-format on

}  // namespace effects

using NodOff  = play::PlayedAs<effects::nod_off>;
using Measure = play::PlayedAs<effects::measure>;
using Sulk    = play::PlayedAs<effects::sulk>;

}  // namespace eyes
