/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The one place that says which variant of the eye is built, where there can be only one. The watch, the previews and
// the tests on the computer all read it. README.md says how to make a variant of your own.
//
// To try one without changing this file, give its name to the compiler: -DEYES_STYLE=round.

// The shape of the eye: a file in styles/.
#ifndef EYES_STYLE
#define EYES_STYLE uchiha
#endif

// The character of the eye, what it does and how often: a file in characters/.
#ifndef EYES_CHARACTER
#define EYES_CHARACTER uchiha
#endif

#define EYES_QUOTE(text) #text
#define EYES_FILE(folder, name) EYES_QUOTE(folder/name.h)
#include EYES_FILE(styles, EYES_STYLE)
#include EYES_FILE(characters, EYES_CHARACTER)
