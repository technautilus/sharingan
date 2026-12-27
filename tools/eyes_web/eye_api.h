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
// To any eye, turning as the right key does (1) or as the left one (-1).
EYE_API void eye_go(int eye, int direction);
// The eye on the screen has its shapes and colours: a change to it is over, or only still turns. Before that a new change
// would go on from halfway.
EYE_API int eye_formed();
// The finger, in pixels of the screen and milliseconds: every time that it moves, and once for a picture in any case.
EYE_API void eye_touch(int down, int x, int y, uint32_t now);
// A hand shakes the watch to and fro with this force from now on, in g, and stops with 0. As on the watch, this does
// nothing while the eye is in use: while a finger or a key turns it. eye_fights() says whether the eye has begun to fight.
EYE_API void eye_shake(float force);
EYE_API int eye_fights();
// Or a real sensor feels it, as that of a phone does: its force with the weight, in g, and how it turns, in degrees per
// second. It holds until the next call. A hand of eye_shake() goes before it.
EYE_API void eye_feel(float x, float y, float z, float turn_x, float turn_y, float turn_z);
// How hard the eye finds the last picture was shaken, 0..1: the number that its life gets.
EYE_API float eye_shaken();

// The next picture, so many seconds after the last one. It stays where it is until the next call.
EYE_API void eye_draw(float seconds);
// The picture as the panel gets it: 16 bits a pixel, the high byte first.
EYE_API const uint16_t* eye_picture();
// The same as a canvas takes it: red, green, blue and 255, a byte each.
EYE_API const uint8_t* eye_rgba();

// Another eye of the pack as it rests before its first blink, for a small picture of it: as eye_rgba(). The eye on the
// screen knows nothing of it.
EYE_API const uint8_t* eye_still(int eye);

// ---- Eyes that are made here: see own_eyes.h. Lengths are in radii of the iris, and angles in degrees.

// The shelf of shapes: the drawings of the repository, by the names of their files, and how many black pieces each has.
EYE_API int shelf_size();
EYE_API const char* shelf_name(int drawing);
EYE_API int shelf_pieces(int drawing);
// So many outlines has a piece, with its holes; one that others before it have too is no news for the shelf (0 or 1).
EYE_API int shelf_outlines(int drawing, int piece);
EYE_API int shelf_known(int drawing, int piece);
// Where the middle of a piece lies as it is drawn, in radians clockwise from the right: that way it is moved outward.
EYE_API float shelf_angle(int drawing, int piece);
// The whole eye of a drawing, as the text of an object of JavaScript: page/own.js says what is in it.
EYE_API const char* shelf_eye(int drawing);

// So many outlines may an eye have, each counted as often as it goes around.
EYE_API int own_most();
EYE_API int own_levels();
EYE_API const char* own_level(int level);

// Makes an eye: own_begin(), then its parts, then own_place() or own_still().
EYE_API void own_begin(int level, float pupil, float core_in, float core_out);
EYE_API void own_colour(float at, int red, int green, int blue);
EYE_API float own_shape(int drawing, int piece, int times, float out, float turn);
EYE_API void own_ring(float radius, float width, float strength);
// In how many positions it stands upright (0: free), and whether its power may turn it (0 or 1).
EYE_API void own_stand(int upright, int turns);
// Its place among the eyes, for eye_go(). The eye before it on the screen stays until the change is over.
EYE_API int own_place();
// A small picture of it, as eye_still().
EYE_API const uint8_t* own_still();
// The outlines of an eye as numbers, for the test: how many, and for each its radius, its angle, how often it goes around,
// whether it is a hole, and its points.
EYE_API const float* own_outlines(int eye);
// The two numbers of own_stand(), as an eye has them.
EYE_API const float* own_stands(int eye);

// What this pack names, for a pack with one eye: its style, its character, those of its effects that the eye can show,
// and the change that takes every pair.
EYE_API const char* pack_style();
EYE_API const char* pack_character();
EYE_API const char* pack_effects(int eye);
EYE_API const char* pack_change();
}
