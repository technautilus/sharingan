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
// The eyes of this pack, or of the file that is shown in its place: how many, which one the watch begins with, and the file of tools/eyes/patterns/ of each.
EYE_API int eye_count();
EYE_API int eye_first();
EYE_API const char* eye_name(int eye);

// Switches the watch on, with this eye. The seed throws its dice.
EYE_API void eye_open(int eye, uint32_t seed);
// Switches it off, before file_show() or file_hide().
EYE_API void eye_close();
EYE_API int eye_current();
// The keys: 1 is the right one, -1 the left one.
EYE_API void eye_step(int eyes);
// To any eye, turning as the right key does (1) or as the left one (-1).
EYE_API void eye_go(int eye, int direction);
// The eye on the screen has its shapes and colours: a change to it is over, or only still turns. Before that a new change
// would go on from halfway.
EYE_API int eye_formed();
// What a finger does to the eye that is shown, as its character says: 0 turns its pattern, 1 it looks at the finger, 2 the
// finger pushes its iris along, 3 none of these: it goes on with what it does.
EYE_API int eye_on_finger();
// Whether the character of the eye on the screen lets a pattern turn, whatever own_behave() said of `turns`.
EYE_API int eye_could_turn();
// The finger, in pixels of the screen and milliseconds: every time that it moves, and once for a picture in any case.
EYE_API void eye_touch(int down, int x, int y, uint32_t now);
// A hand shakes the watch to and fro with this force from now on, in g, and stops with 0. As on the watch, this does
// nothing while the eye is in use: while a finger or a key turns it. eye_fights() says whether the eye has begun to
// fight, or to do what its character does instead.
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
// Behind them, while a file is shown, its eyes, by "file/" and their ids.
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
// The words of the pack: its kinds from the least to the greatest, and its tags.
EYE_API int own_kinds();
EYE_API const char* own_kind(int kind);
EYE_API int own_tags();
EYE_API const char* own_tag(int tag);

// Makes an eye: own_begin(), then its parts, then own_place() or own_still(). `kind` is a place among the kinds, or -1 for
// none, `white` is 0 for an eye without one, and `tags` has a bit for each tag.
EYE_API void own_begin(int kind, int white, int tags, float pupil, float core_in, float core_out);
EYE_API void own_colour(float at, int red, int green, int blue);
// With `pupil` a shape that goes around once is the pupil that an effect narrows and opens: the shape, or its only
// hole.
EYE_API float own_shape(int drawing, int piece, int times, float out, float turn, int pupil);
EYE_API void own_ring(float radius, float width, float strength);
// In how many positions it stands upright. 0: it is free.
EYE_API void own_stand(int upright);
// It stands for this eye of the file that is shown, and has its character.
// If `turns` is 0, it has a character of its own, which says that nothing turns its pattern, and all else as that one.
EYE_API void own_behave(int eye, int turns);
// It has the character of this guest: guest_take(). Without this it is nobody, unless it stands for an eye of a file.
EYE_API void own_character(int guest);
// And this number of its character is another one: the number of a field in character_fields().
EYE_API void own_habit(int number, double value);
// And what it does at this event is this: their numbers in character_events().
EYE_API void own_answer(int on, int does);
// A tap shows the powers of this guest, and none for -1. Without this it shows those of its character.
EYE_API void own_tap(int guest);
// The numbers of its character with all of that, by their names, as character_told() has them, and what it does at each
// event: { numbers, does }, a text of JSON. And the rule that they break together, in the words of the reader of a pack, or "".
EYE_API const char* own_habits();
EYE_API const char* own_habits_wrong();
// How often it blinks and looks aside in ten minutes in which nobody touches it: { blinks, asides }. Its life is run
// for that without a picture. This ends the making of it, as own_still() does.
EYE_API const char* own_day();
// It stands at this place of the list of the eyes, whatever its place in the engine is.
EYE_API void own_order(int place);
// Its own change into the next eye and back: a place in change_list(), and the numbers that are to be others there.
// Below zero a number stays as it is. The turn is in degrees. Without this an eye that is made here has the quiet one.
EYE_API void own_change(int which, float pace, float turn, float bounce, float flare, float dark);
// What the check of a file would say of that change, or "" for nothing; and how many seconds it takes until all rests.
EYE_API const char* own_change_wrong();
EYE_API float own_change_seconds();
// Gives this change, and nothing else, to the eye on the screen, if it was made here.
EYE_API void own_change_now();
// Its style: without this it is that of the pack. A field, by its number in style_fields(), and as many numbers of the
// three as it has, as a file of styles/ writes them.
EYE_API void own_style(int field, float first, float second, float third);
// What the build or its tests would refuse in the style of the eye that is being made, in their words, or "" for
// nothing. Only what is so in every pack (0), all of it (1), or all of it in a pack that has this style as its own (2).
EYE_API const char* own_style_wrong(int all);
// Its place among the eyes, for eye_go(). The eye before it on the screen stays until the change is over.
EYE_API int own_place();
// Or a place in which nobody sees it, for change_can() and change_met(). The next one takes it.
EYE_API int own_aside();
// A small picture of it, as eye_still().
EYE_API const uint8_t* own_still();
// The same eye with its lids as they lie on one of their arcs, by the number of that field.
EYE_API const uint8_t* own_posed(int arc);
// The outlines of an eye as numbers, for the test: how many, and for each its radius, its angle, how often it goes
// around, whether it is a hole, whether it is the pupil, and its points.
EYE_API const float* own_outlines(int eye);
// The number of own_stand(), as an eye has it.
EYE_API int own_stands(int eye);

// The styles. The fields of a style as the table of the engine has them, and the numbers of an eye of the pack, or of
// the style of the pack itself (-1), or of a style that says nothing (-2): texts of an array and of an object of
// JavaScript, see own_style.h.
EYE_API const char* style_fields();
EYE_API const char* style_numbers(int eye);
// The files of styles/ that there are, with commas between them.
EYE_API const char* style_files();
// The same of characters/.
EYE_API const char* character_files();

// What this pack names, for a pack with one eye: its style, its character, and those of its effects that the eye can
// show.
EYE_API const char* pack_style();
EYE_API const char* pack_character();
// Whether that character lets a pattern turn.
EYE_API int pack_turns();
EYE_API const char* pack_effects(int eye);

// All the effects that this module has, with ", " between them.
EYE_API const char* pack_powers();
// The eyes of this pack in their order, with ", " between them, whatever file is shown.
EYE_API const char* pack_order();
// The character of one of them, by its place there: a text of an object of JavaScript with `file`, its name in
// characters/, and `base`, that of the pack; `power`, what its power costs it, and `powers`, that of each kind;
// `effects` and `gestures`, each a list of { effect, share, closes_of }; `events`, the rows of its table that are not
// those of nobody, each { on, does, list }; `never`; `numbers`, all its numbers by their
// names; and what a pack must build that names the two: the effects `builds` and the changes `changes`. `goes` says
// that it names a change of its own. `every` says that its file names no effects, and has all of its pack.
EYE_API const char* character_told(int eye);
// The table of these numbers: a text of an array of objects { number, name, file, type, unit, least, greatest,
// usual, text }: `usual` is the number of nobody.
EYE_API const char* character_fields();
// What can happen to an eye, and how it may answer: a text of an array of objects { on, nobody, answers } in the order
// of the events. `nobody` is the answer of an eye without a character, and each of `answers` is { does, number, needs }:
// it needs "nothing", "effects" or a "sign". The names are those of engine/kinds/events.h, and they stay the same.
EYE_API const char* character_events();
// The same character for another module, in bytes: how many, and where they are, until it is asked for the next one.
EYE_API int character_pack(int eye);
// One effect of pack_powers(), by its place there, in the same way: with the character of nobody.
EYE_API int power_pack(int effect);
EYE_API const uint8_t* character_bytes();
// Takes such bytes out of file_room(). Returns the number of the guest for own_character(), -1 if they are not sound,
// and -2 if there is no room for its powers beside those of the others.
EYE_API int guest_take(int size);

// The changes of changes/ that an eye can name for itself: a text of an array of JavaScript with the name and the five
// numbers of each, and `every`: whether every two eyes can have it, as far as its shapes go.
EYE_API const char* change_list();
// Whether two eyes can have one of them: 0 or 1.
EYE_API int change_can(int which, int eye, int other);
// What two eyes get, there and back: a text of an object with its name, "" for the quiet one, and `whose`: the first
// eye has named it (1), the other one (2), or neither (0).
EYE_API const char* change_met(int eye, int other);
// The names of the changes that an eye names, with a space between them.
EYE_API const char* change_names(int eye);

// ---- The file of a pack, main/apps/app_eyes/engine/pack/FORMAT.md: pack_api.cpp. It is read by the reader of the watch.

// A place for so many bytes, for a file or for a text. It is the same one each time.
EYE_API uint8_t* file_room(int size);
// Reads the file that lies there. A text of an object of JavaScript: page/packfile.js says what is in it.
EYE_API const char* file_open(int size);
// All that may be wrong with a file, in the words of the engine: a text of an array. The page has its own for each.
EYE_API const char* file_reasons();
// Puts the eyes of the file that was opened last in the place of those of the pack, with their styles, characters
// and effects. The changes stay those of the pack, and so do the effects if the file has none. file_hide() brings the eyes of the pack back. After both the watch is
// off: eye_open() switches it on.
EYE_API void file_show();
EYE_API void file_hide();
// For the test: whether the file that was opened last, written again, is the same.
EYE_API int file_again();

// Writes a file: file_begin(), then its texts and its eyes, and file_write(). A text lies in file_room(): 0 to 4 are the
// title, the author, the licence, the credits and the tool, and 5 and 6 the id and the name of the next eye.
EYE_API void file_begin();
EYE_API void file_text(int which, int size);
// Adds the eye that was made by own_begin() and what belongs to it.
EYE_API void file_eye();
// Puts the file into file_room() and reads it there: the answer is that of file_open(). `first` is the eye that is shown
// first, by its place among those of the file.
EYE_API const char* file_write(int first);

// Or the file that is shown, with other eyes: file_begin(), then its texts, and for every eye that is another now its name
// (6), the eye by own_begin() and what belongs to it, and file_change() with the place of the one that it takes. That one
// keeps its id and its character, and all others stay as they are. file_save() answers as file_write() does.
EYE_API void file_change(int place);
EYE_API const char* file_save();
}
