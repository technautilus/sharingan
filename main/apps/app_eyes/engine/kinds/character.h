/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "answers.h"
#include "listed.h"
// What every file of a character is written with. README.md of that folder says how to make one, and habits.h
// lists all the numbers that a character has. Its list of effects is written as listed.h says.

namespace eyes {

// What the power costs an eye is seen in its lids, as an actor would show it. A character says this for each kind of
// eye.
struct Power {
    float open;    // The lids open this part of the way from their rest to wide open,
    float strain;  // and the lower one comes this part of that way back while the power shows.
    float pace;    // How fast the eye does things, per second: an effect takes about so many times 1 / pace.
    bool tires;    // Afterwards the lids sink for a while.
};

// By this name the tests ask for it, as they do for the numbers: feel::Power.
namespace feel {
using eyes::Power;
}

}  // namespace eyes
