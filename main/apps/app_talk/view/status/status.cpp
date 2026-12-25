/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "status.h"
#include <UiMontserrat28.h>
#include <cmath>

namespace talk {

void Status::animateTo(const State& state)
{
    switch (state.mode) {
        case Mode::Starting:
            _heading = "Starting";
            break;
        case Mode::Failed:
            _heading = "Mic failed";
            break;
        case Mode::NotConnected:
            _heading = "Not connected";
            break;
        case Mode::Ready:
        case Mode::Tail:
            _heading = "Ready";
            break;
        case Mode::Talking:
            _heading = "Talking";
            break;
        case Mode::HandsFree:
            _heading = "Listening";
            break;
        case Mode::LetGo:
            _heading = "Mic is off";
            break;
    }
}

void Status::update(const State&, uint32_t)
{
}

void Status::draw(mcui::render::Canvas& canvas, const Frame& frame)
{
    const auto size = UiMontserrat28.MeasureText(_heading, 32);
    canvas.Text(theme::ids::Status,
                {int16_t(theme::CenterX + std::lround(frame.dx) - size.width / 2),
                 int16_t(theme::HeadingY + std::lround(frame.dy) - size.height / 2)},
                _heading, UiMontserrat28, theme::faded(theme::Text, frame.opacity));
}

}  // namespace talk
