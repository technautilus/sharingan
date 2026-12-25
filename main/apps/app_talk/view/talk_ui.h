/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "component.h"
#include "mask_rasterizer.h"
#include "theme.h"
#include "hints/hints.h"
#include "stage/stage.h"
#include "status/status.h"
#include "visual/visual.h"
#include <mooncake_ui/render/compositor.h>
#include <array>
#include <vector>

namespace talk {

/**
 * @brief Owns the components and paints them as one picture. Every frame reads most of this object, so keep it in fast
 * memory.
 */
class TalkUi {
public:
    // Draws into the strips in turn. The display may still be sending one while the other is drawn.
    TalkUi(mcui::render::IDisplayBackend& display, const std::array<mcui::render::Surface, 2>& strips);

    // Advances to state.now and paints what changed.
    mcui::render::FrameStats update(const State& state);

    // The brightness the panel should have now, 0..100.
    int brightness() const
    {
        return _stage.brightness();
    }
    // The leaving animation has ended.
    bool closed() const
    {
        return _stage.closed();
    }
    mcui::render::Compositor& compositor()
    {
        return _compositor;
    }

private:
    static constexpr std::size_t CommandCount =
        theme::StageCommands + theme::VisualCommands + theme::HintsCommands + theme::StatusCommands;
    static constexpr std::size_t IndexSlots = mcui::render::DisplayList::RecommendedIndexCapacity(CommandCount);
    using Commands                          = std::array<mcui::render::DrawCmd, CommandCount>;
    using Index                             = std::array<int32_t, IndexSlots>;

    Stage _stage;
    const DotSprites _dots;
    Visual _visual{_dots};
    Hints _hints{_dots};
    Status _status;
    const std::array<Component*, 4> _components{&_stage, &_visual, &_hints, &_status};  // In drawing order.
    State _state;
    bool _started = false;

    const mcui::render::DisplayCaps _caps;
    std::vector<float> _vector_scratch;
    Commands _commands{};
    Commands _previous{};
    Index _index{};
    Index _previous_index{};
    mcui::render::DisplayList _list;
    MaskRasterizer _rasterizer;
    mcui::render::Compositor _compositor;
};

}  // namespace talk
