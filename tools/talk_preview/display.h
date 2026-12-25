/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <mooncake_ui/render/display_backend.h>
#include <mooncake_ui/render/software_rasterizer.h>
#include <algorithm>
#include <array>
#include <vector>

namespace preview {

/**
 * @brief The panel: keeps the picture and notes the one box that the watch would send for a frame. Never allocates
 * after construction, so that it does not disturb the check for allocations.
 */
class Display final : public mcui::render::IDisplayBackend {
public:
    using Rect = mcui::render::Rect;

    explicit Display(int16_t size)
        : _size(size), _pixels(std::size_t(size) * size), _strips(2 * StripRows * std::size_t(size))
    {
    }

    std::array<mcui::render::Surface, 2> strips()
    {
        const auto surface = [this](int index) {
            return mcui::render::Surface{_strips.data() + index * StripRows * _size, _size, StripRows, _size};
        };
        return {surface(0), surface(1)};
    }
    mcui::render::DisplayCaps Caps() const override
    {
        return {.width = _size, .height = _size, .align_x = 2, .align_y = 2};
    }
    void Present(const Rect& area, const mcui::render::Surface& source) override
    {
        for (int16_t y = 0; y < area.height; ++y) {
            std::copy_n(source.RowPtr(y), area.width, _pixels.data() + (area.y + y) * _size + area.x);
        }
        _box = _box.Union(area);
    }

    void clear_box()
    {
        _box = {};
    }
    const Rect& box() const
    {
        return _box;
    }
    std::vector<uint16_t>& pixels()
    {
        return _pixels;
    }

private:
    static constexpr int16_t StripRows = 16;

    const int16_t _size;
    std::vector<uint16_t> _pixels;
    std::vector<uint16_t> _strips;
    Rect _box;
};

}  // namespace preview
