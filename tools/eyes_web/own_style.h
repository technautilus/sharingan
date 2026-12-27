/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The style of an eye that is made in the page: its lids, its white, and all else that a file of styles/ says. What there
// is to change comes from the table of the engine (engine/kinds/style.h) and is not listed here a second time.
//
// Numbers are as a file of styles/ writes them: the line around the iris is in pixels of the screen there.
#pragma once
#include "engine.h"
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace eyes::own {

const Style& pack_style();  // own_eyes.h

// The fields of a style and the numbers of one, each as the text of an object of JavaScript: page/own.js reads them.
std::string fields();
std::string numbers(const Style& style);
// Writes one field, by its number in the table. A number without a field changes nothing.
void write(Style& style, int number, const std::array<float, 3>& as_written);
// What the build or its tests would say against this style, in their words: the first thing, or nothing. Only its ranges,
// or all of it: that is asked beside a pack with this style, which has the largest iris of its eyes.
std::string wrong(const Style& style, bool all, const Style& pack = pack_style());
// The same style with an iris that the engine has room for. An eye from another pack may ask for a larger one: wrong() says
// so, and until then the eye is shown at a size that this pack can draw.
Style drawable(Style style);
// An eye of the table with its lids as they lie on one of their arcs, by the number of that in the table.
void posed(int eye, int arc, std::vector<uint16_t>& picture);

}  // namespace eyes::own
