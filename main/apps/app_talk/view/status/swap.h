/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <mooncake_ui/core/animator.h>
#include <algorithm>
#include <cmath>

namespace talk {

/**
 * @brief Replaces one content with another: the old one drifts away and fades, then the new one drifts in from the
 * other side and carries on the same movement.
 *
 * Only one content is ever visible. A change halfway starts from what is visible, and only the latest content follows.
 */
template <typename Content>
class Swap {
public:
    // Asks for a content. dim makes it start to leave, 0..1, without going.
    void show(Content content, float dim = 0.0f)
    {
        _next = content;
        _rest = -dim;
        aim();
    }

    void update(uint32_t dtMs, const mcui::core::SpringConfig& spring)
    {
        _place.Step(dtMs, spring);
        if (_next == _shown || std::fabs(_place.value) < 1.0f) return;
        // Invisible now, so it can change sides unseen. The speed stays.
        _shown       = _next;
        _place.value = _place.value < 0.0f ? std::max(_place.value + 2.0f, 0.0f) : std::min(_place.value - 2.0f, 0.0f);
        aim();
    }

    const Content& shown() const
    {
        return _shown;
    }
    float opacity() const
    {
        return std::max(1.0f - std::fabs(_place.value), 0.0f);
    }
    // -1..1 while visible, 0 at rest. Positive is below.
    float place() const
    {
        return _place.value;
    }

private:
    // Far beyond the edge of visibility at 1, so that the old content leaves quickly.
    static constexpr float Away = 3.0f;

    void aim()
    {
        if (_next == _shown) {
            _place.SetTarget(_rest);
        } else {
            // One that is still arriving turns back.
            _place.SetTarget(_place.value > 0.0f ? Away : -Away);
        }
    }

    Content _shown{};
    Content _next{};
    float _rest = 0.0f;
    mcui::core::SpringState _place{.value = -1.0f, .target = -1.0f};  // Starts invisible.
};

}  // namespace talk
