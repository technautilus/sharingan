/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// What every character of the eye is made of. characters/uchiha.h is the character of the watch.

namespace eyes::feel {

// What the power costs an eye is seen in its lids, as an actor would show it. A character says this for each kind of
// eye.
struct Power {
    float open;    // The lids open this part of the way from their rest to wide open,
    float strain;  // and the lower one comes this part of that way back while the power shows.
    float pace;    // How fast the eye does things, per second: an effect takes about so many times 1 / pace.
    bool tires;    // Afterwards the lids sink for a while.
};

}  // namespace eyes::feel
