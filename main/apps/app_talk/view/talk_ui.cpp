/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "talk_ui.h"
#include <algorithm>

using namespace mcui::render;

namespace talk {

TalkUi::TalkUi(IDisplayBackend& display, const std::array<Surface, 2>& strips)
    : _caps(display.Caps()),
      _vector_scratch(_caps.width + 256),
      _list(_commands.data(), _commands.size(), _index.data(), _index.size()),
      _compositor(display, _rasterizer,
                  {.mode                    = RenderMode::kPartialStrip,
                   .primary_surface         = strips[0],
                   .secondary_surface       = strips[1],
                   .prev_cmd_storage        = _previous.data(),
                   .prev_cmd_capacity       = _previous.size(),
                   .clear_color             = theme::Background,
                   .prev_cmd_index_slots    = _previous_index.data(),
                   .prev_cmd_index_capacity = _previous_index.size()})
{
    _rasterizer.SetVectorScratch({_vector_scratch.data(), _vector_scratch.size() * sizeof(float)});
    _compositor.InvalidateAll();
}

FrameStats TalkUi::update(const State& state)
{
    const bool changed = !_started || state.mode != _state.mode || state.leaving != _state.leaving ||
                         state.connected != _state.connected || state.listening != _state.listening ||
                         state.blocked != _state.blocked || state.pressed != _state.pressed;
    const uint32_t dt = _started ? std::min(state.now - _state.now, theme::MaxStepMs) : 0;
    _state            = state;
    _started          = true;

    for (auto* component : _components) {
        if (changed) component->animateTo(state);
        component->update(state, dt);
    }

    // Nothing can be seen while the panel is off.
    if (_stage.brightness() == 0) return {.status = RenderStatus::kIdle};

    _list.Clear();
    Canvas canvas(_list, {0, 0, _caps.width, _caps.height});
    const Frame frame = _stage.frame();
    for (auto* component : _components) component->draw(canvas, frame);
    return _compositor.RenderFrame(_list);
}

}  // namespace talk
