/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye behind plain functions of C, for whatever is not the watch: a page in a browser, or a test. All of it is the
// engine of the watch. There is one eye, and nothing here runs at the same time as anything else.
#pragma once
#include <cstdint>

// The compiler of the page exports what is marked with this, so there is no second list of these functions.
#ifdef __EMSCRIPTEN__
#include <emscripten/em_macros.h>
#define EYE_API EMSCRIPTEN_KEEPALIVE
#else
#define EYE_API
#endif

extern "C" {

// The screen is a square of so many pixels, and the iris takes this part of its width.
EYE_API int eye_size();
EYE_API float eye_iris();
// The eyes of this pack: how many, which one the watch begins with, and the file of tools/eyes/patterns/ of each.
EYE_API int eye_count();
EYE_API int eye_first();
EYE_API const char* eye_name(int eye);

// Switches the watch on, with this eye. The seed throws its dice.
EYE_API void eye_open(int eye, uint32_t seed);
EYE_API int eye_current();
// The keys: 1 is the right one, -1 the left one.
EYE_API void eye_step(int eyes);
// The finger, in pixels of the screen and milliseconds: every time that it moves, and once for a picture in any case.
EYE_API void eye_touch(int down, int x, int y, uint32_t now);
// A hand begins to shake the watch, or stops. As on the watch, this does nothing while the eye is in use: while a finger
// or a key turns it. eye_fights() says whether the eye has begun to fight.
EYE_API void eye_shake(int shaking);
EYE_API int eye_fights();

// The next picture, so many seconds after the last one. It stays where it is until the next call.
EYE_API void eye_draw(float seconds);
// The picture as the panel gets it: 16 bits a pixel, the high byte first.
EYE_API const uint16_t* eye_picture();
// The same as a canvas takes it: red, green, blue and 255, a byte each.
EYE_API const uint8_t* eye_rgba();

// Another eye of the pack as it rests before its first blink, for a small picture of it: as eye_rgba(). The eye on the
// screen knows nothing of it.
EYE_API const uint8_t* eye_still(int eye);
}
