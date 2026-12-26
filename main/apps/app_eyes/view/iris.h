/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include <array>
#include <memory>
#include <cstdint>

namespace eyes {

/**
 * @brief The colours of the eye for every distance from its middle, ready for the panel.
 *
 * All that is round is in here: the shine of the iris, its rings, the pupil and the dark rim. A pixel then costs one
 * look into a table. The steps of the panel's few colours are hidden with four thresholds, in a pattern of 2 by 2.
 */
class Iris {
public:
    // The squared distance is the index: finer near the middle, where rings are small.
    static constexpr int NearRadius = 64;
    static constexpr int NearShift  = 2;
    static constexpr int FarShift   = 5;
    static constexpr int NearCount  = (NearRadius * NearRadius) >> NearShift;
    static constexpr int FarOffset  = NearCount - ((NearRadius * NearRadius) >> FarShift);
    static constexpr int Count      = FarOffset + ((233 * 234 + 233) >> FarShift) + 2;

    // The new colours spread from the middle.
    void show(const EyeDesign& design);
    // Light is 0..1; the phase of the slow wave of light is 0..1 too.
    void update(float progress, float light, float phase);

    // For the pixels of one row, first the even ones and then the odd ones. In the byte order of the panel.
    const uint16_t* base(int row, int column) const
    {
        return _base[(row & 1) * 2 + (column & 1)].data();
    }
    // The part of a black shape near the middle that stays red.
    const uint16_t* core(int row, int column) const
    {
        return _core[(row & 1) * 2 + (column & 1)].data();
    }

private:
    using Table = std::array<uint16_t, Count>;
    struct Colours {
        std::array<Rgb, Count> base;
        std::array<Rgb, NearCount> core;
    };

    std::array<Table, 4> _base;
    std::array<std::array<uint16_t, NearCount>, 4> _core;
    // Only read while they change or once for a frame, in order: PSRAM is good enough.
    const std::unique_ptr<Colours> _from = std::make_unique<Colours>();
    const std::unique_ptr<Colours> _to   = std::make_unique<Colours>();
    float _progress = 1.0f;

    static float distance(int index);
};

}  // namespace eyes
