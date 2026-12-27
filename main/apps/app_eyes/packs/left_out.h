/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// What an eye has whose pack does not say it (choice.h). It is that of nobody: a plain shape, quiet habits, no effect, and
// a change that suits every eye. So nothing that a pack leaves out makes its eyes like those of somebody else, and no
// trait is in an eye that its pack did not give to it.

#ifndef EYES_STYLE
#define EYES_STYLE plain
#endif

#ifndef EYES_CHARACTER
#define EYES_CHARACTER plain
#endif

// None is built.
#ifndef EYES_EFFECTS
#define EYES_EFFECTS
#endif

#ifndef EYES_CHANGES
#define EYES_CHANGES Dilate
#endif

// From the least to the greatest: what its power costs an eye, and which of two eyes is the lesser one.
#ifndef EYES_KINDS
#define EYES_KINDS low, middle, high, highest
#endif

#ifndef EYES_TAGS
#define EYES_TAGS
#endif

#ifndef EYES_ORDER
#error "The pack names no eye. Its pack.h needs the line: #define EYES_ORDER one_eye, another"
#endif
