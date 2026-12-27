# The pack file: what it promises, and how it is written

**This is a draft of version 1.0 until the first release.** Until then a value may still change its form, and a file
may have to be written again. One thing holds from now on: a number, once given, is never used for something else.
This page keeps the list of all numbers, also of those that are only kept for something. Whoever needs a new one takes
it here first.

A pack file holds what a watch shows, as data: an engine that reads it needs no compiler. Today the eyes can be in it,
with their outlines, their looks and their characters. The other records wait until what they hold is a value and no code. The tables of this page are in
[`fields.h`](fields.h) for the engine, and [a test](../../../../../tests/pack_fields_test.cpp) holds the two together.

## The promises

1. The file begins with a mark, the version of the format, its length and a checksum.
2. Everything in it is written by rule, not by a compiler: little-endian, integers of 8, 16 and 32 bits,
   floating-point numbers of 32 bits (IEEE 754), text as UTF-8 with its length. No pointers: one part names another
   by its place in a list. No padding that this page does not name.
3. It is a list of records. A record has a number for what it is, a length, and a mark whether it is needed. A
   reader skips a record that it does not know, unless it is marked as needed: then it refuses the pack and says
   which record.
4. A pack is complete when it has every record of the list below. A record that a file does not hold is taken from
   the engine that shows it: a file with eyes only has the look and the character of that engine, and says so by
   what it leaves out. Only `sizes` and `eyes` must be there.
5. A value is written in full. The tool fills in the defaults when it writes; the reader does not. A field that a
   later version adds has a default that means "as before the field existed". So an engine reads every pack of
   its major version that was written before it.
6. The vocabulary of the engine (channels of the pose, curves, motions, layers, detectors) has numbers that never
   change their meaning. New ones come at the end. A pack says the lowest vocabulary that it needs.
7. No number depends on a screen or a chip. Lengths of an eye are in parts of the radius of its iris, lengths of
   the look in parts of the radius of the screen, times in seconds, amounts in parts of one, colours in 8 bits
   for each of red, green and blue.

Not promised: the same pixels on two platforms (the same eye, and for a seed the same life, to the rounding of the
platform); that a pack is in time on a device; new vocabulary without a new engine.

## The head

24 bytes.

| At | Type | What |
|---|---|---|
| 0 | 4 bytes | The mark: `45 59 45 50` ("EYEP"). |
| 4 | u16 | Major version: 1. A reader refuses a higher one. |
| 6 | u16 | Minor version: 0. A reader accepts a higher one and skips what it does not know. |
| 8 | u32 | Length of the whole file in bytes, the head included. A multiple of 4. |
| 12 | u32 | CRC-32 (the one of zlib) of all bytes from 24 to the end. |
| 16 | u32 | The lowest vocabulary that the pack needs. 0 for a pack that holds no descriptions. A reader refuses more than it has. |
| 20 | u32 | The number of records. |

## A record

The records follow the head, one after the other. Their kinds go up, and there is one of each at most.

| At | Type | What |
|---|---|---|
| 0 | u16 | Its kind: see the list. |
| 2 | u16 | Marks. Bit 0: needed. The others are 0, and a reader ignores them. |
| 4 | u32 | Length of its body in bytes. |
| 8 | | The body: one value. Then zeros up to the next multiple of 4. |

| Kind | Name | Needed | Holds | Defined |
|---|---|---|---|---|
| 1 | about | no | Title, author, licence, credits, the tool that wrote it. | here |
| 2 | sizes | yes | What the pack asks of the memory of the engine. A reader looks here first and refuses before it takes memory. | here; it grows with each record |
| 3 | kinds | yes | What an eye can be in this pack, and the words that its eyes can be tagged with. | here |
| 4 | outlines | yes | The outlines that the eyes share: 64 points each. | here |
| 5 | eyes | yes | The eyes in the order of the watch, and which one is first. | here |
| 6 | looks | yes | The shape around the iris, the lids, the white, the halo: a list, that of the pack first, then those that single eyes have. | here. The numbers of the fields of a look: [`style.h`](../kinds/style.h) |
| 7 | characters | yes | How the eye behaves: a list in the same way. | here. The numbers of the fields of a character: [`habits.h`](../kinds/habits.h) |
| 8 | effects | yes | The descriptions of the power, in the order in which the dice pick. | not yet |
| 9 | changes | yes | How one eye turns into another, and the rule which change two eyes get. | not yet |
| 10 | habits | yes | What the eye does by itself. | not yet |
| 11 | controls | yes | What a key, a tap, a turn and a shake do. | not yet |
| 12 | measured | no | The eyes that the measuring firmware plays the scenes with. | not yet |

A number of this list is never used for something else.

## A value

Every body is a value, and so is every member of a list. A value is fields with numbers, so that a reader can
skip a field that it does not know and a writer can add one.

A value: `u16` the number of its fields, `u16` its whole length in units of 4 bytes (these 4 bytes included), then
the fields. Their numbers go up, and there is one of each at most.

A field: `u16` its number in the table of fields of its value, `u8` its type, `u8` a count `n`, then its data, then
zeros up to the next multiple of 4.

| Type | Data | `n` |
|---|---|---|
| 1 | `u8`, n of them | 1 to 255 |
| 2 | `i16`, n of them | 1 to 255 |
| 3 | `u16`, n of them | 1 to 255 |
| 4 | `i32`, n of them | 1 to 255 |
| 5 | `u32`, n of them | 1 to 255 |
| 6 | `f32`, n of them | 1 to 255 |
| 7 | Text: `u32` its length in bytes, then UTF-8 without an end mark. | 0 |
| 8 | A list: `u32` how many, then so many values. | 0 |
| 9 | A row of `i16`: `u32` how many, then the numbers. For points. | 0 |

Rules for a reader:

- A field with an unknown number is skipped. A field with a known number and another type than the table says makes
  the pack unsound.
- A field that is missing has the default of the table, which for every field after version 1.0 means "as before".
- Every length is checked against what is left of the record before it is used, every count against `sizes`, every
  number against the range of its table, and every `f32` must be finite. An unsound pack is refused as a whole,
  with the record and the field named. The engine then shows what it had before.
- What is left between a field and the next multiple of 4 must be zeros, and a text has no zero in it.
- The file itself lies at a multiple of 4 in the memory. The points of the outlines are read where they lie.

## The table of fields

Each value has one table in the code of the engine: for each field its number, name, type, unit, default, least and
greatest value, and a line of text. The reader, the writer, the JSON spelling, the check of ranges, the
documentation and the sliders of an editor are loops over this table. A test holds the table against the struct
that the drawing uses, so that no field is forgotten. A number of a field is never used for something else.

The JSON spelling of a pack is the same content with the names of the table in place of the numbers. It is for
people, and for comparing two packs; an engine reads bytes.

A field that is *kept* has its number, and is not in a file yet: it stands in the tables below so that nobody else takes
the number. A field that is *gone* was in files once: a reader skips it, and its number is never given again.

## Units

- **Lengths of an eye:** 1/233 of the radius of its iris. These are the numbers of the drawings today, where they
  are called pixels: a pattern is drawn for an iris that fills a screen of 466, and the engine scales it by the
  size of the iris of the look.
- **Points of an outline:** `i16`, in 1/64 of that unit.
- **Angles:** radians, clockwise from the right.
- **Lengths of the look:** parts of the radius of the iris or of the screen, whichever the field follows; its line
  in the table of fields says which. (Today some are pixels of a screen of 466: `RimLine`, `HaloBeyond`.)
- **Times:** seconds. **Amounts:** parts of one. **Colours:** 8 bits each, sRGB.

## The records of version 1.0

### about (1)

| Field | Name | Type | What |
|---|---|---|---|
| 1 | title | text | The name of the pack for people. |
| 2 | author | text | |
| 3 | licence | text | An SPDX name where there is one. |
| 4 | credits | text | Whose drawings the eyes come from, with their licences: what a licence asks to be passed on with the file. |
| 5 | tool | text | What wrote the file, and its version. |

### sizes (2)

| Field | Name | Type | What |
|---|---|---|---|
| 1 | eyes | u16 | How many eyes. |
| 2 | outlines | u16 | How many outlines in the pool. |
| 3 | contours | u16 | The most contours of one eye. |
| 4 | rings | u16 | The most rings of one eye. |
| 5 | stops | u16 | The most colours along the radius of one iris. |
| 6 | shapes | u16 | The most shapes of one eye: its contours, each as often as it is repeated. |
| 7 | looks | u16 | How many looks: as many as the record `looks` has, 0 without it. |
| 8 | characters | u16 | How many characters, in the same way. |
| 9 | iris | f32 | The `iris_size` of the first look, which is the largest, in parts of the radius of the screen, 0 without looks. The tables of the drawing are made for it. |
| 10 | listed | u16 | The most names on one list of a character: of `effects`, of `gestures` or of `changes`. |
| 11 | never | u16 | The most words of one character for what it never does. |

An engine has a greatest value for each, and refuses a pack that asks for more. This one takes 200 eyes, 1000 outlines,
36 shapes in an eye (and so no more contours), 32 rings, 32 stops, 17 looks, 33 characters, 32 names and 32 words on the lists of a character, and an iris of 0.76. Later
records add their own fields here (tracks of an effect).

### kinds (3)

| Field | Name | Type | What |
|---|---|---|---|
| 1 | kinds | text | What an eye can be, from the least to the greatest: words with one space between them, 255 at most. |
| 2 | tags | text | What an eye can carry besides: words in the same way, 15 at most. |

A word has small letters, digits and `_`, and is in its list once. The engine knows none of them: for it a kind is its
place in the list, and a tag is a bit. A pack without this record has no words, and its eyes have no kind and no tags. A
kind says nothing else of itself: what the power costs an eye of a kind belongs to the characters.

### outlines (4)

| Field | Name | Type | What |
|---|---|---|---|
| 1 | points | row | `i16`, 128 numbers for each outline: 64 pairs of x and y, relative to the middle of the outline, all outlines the same way round. |

The row starts at a multiple of 4 in the file, so an engine may read the points where they lie.

### eyes (5)

| Field | Name | Type | What |
|---|---|---|---|
| 1 | first | u16 | The place of the eye that is shown first. |
| 2 | eyes | list | The eyes, in the order of the watch. |

An eye:

| Field | Name | Type | Unit | What |
|---|---|---|---|---|
| 1 | id | text | | Its identity: the name of the file of its drawing, in small plain letters, digits and `_`, 31 of them at most. One in a pack. |
| 2 | name | text | | Its name for people, 100 bytes at most. |
| 3 | kind | u16 | | Its place in the kinds of the pack, from 0 on. 255, the default: it has none. |
| 4 | tags | text | | Words of the tags of the pack, with one space between them, each once. |
| 5 | colours | u8 × 9 | | Inner, middle and outer colour of the iris. |
| 6 | stops | list | | Colours along the radius, if it has more than three or has them at other places: see below. |
| 7 | contours | list | | Its shapes: see below. |
| 8 | rings | list | | Its rings: see below. |
| 9 | pupil | f32 | length of an eye | The radius of the black middle, 0 without one. |
| 10 | core | f32 × 2 | length of an eye | The ring that keeps its colour above the shapes, from and to. |
| 11 | look | u16 | | Its place in the looks of the pack. 0, the default: the first one, which is that of the pack. Any other must be there. |
| 12 | character | u16 | | The same for the characters of the pack. |
| 13 | inks | *kept* | | The colours of its shapes, a list. An ink: field 1 `colour` (u8 × 3), field 2 `strength` (f32, parts of one; 1, the default, lets nothing of the iris through). |
| 14 | lights | *kept* | | Highlights that stay in place, a list. |
| 15 | opened | *kept* | | A second outline for its pupil, when it is open. |
| 16 | upright | u8 | | In how many positions, evenly around, its pattern stands as it should, up to 12. 0, the default: in every one. |
| 17 | turns | *gone* | | Was once 0 for an eye that its power may not turn. A reader skips it, and no writer writes it: whether a pattern turns is said by the character, in its field `turns`, and that counts also in a file that has both. |
| 18 | white | u8 | | 1, the default: it has a white. 0: it has none, and if it has two rings or more they go on to the corners of the eye. |

A stop. The first is at 0 and the last at 1, and each is further out than the one before:

| Field | Name | Type | Unit | What |
|---|---|---|---|---|
| 1 | at | f32 | radius of the iris | How far from the middle. |
| 2 | colour | u8 × 3 | | The colour there. It goes evenly to that of the next one. |

A contour. All of it lies less than 270 lengths of an eye from the middle of the eye:

| Field | Name | Type | Unit | What |
|---|---|---|---|---|
| 1 | outline | u16 | | Its place in the pool of outlines. |
| 2 | radius | f32 | length of an eye | How far its middle lies from the middle of the eye. |
| 3 | angle | f32 | radians | Where, clockwise from the right. |
| 4 | repeat | u8 | | How often it is repeated around the middle. 1 is the default. |
| 5 | hole | u8 | | 1: it takes away from the shape around it. |
| 6 | ink | *kept* | | The place of its ink in the inks of its eye, counted from 1, as u8. 0, the default, is black. |
| 7 | share | *kept* | | Its share of the turn of the pattern. |
| 8 | turning | *kept* | | A turn of its own. |

A ring. Each is at least one length of an eye further out than the one before:

| Field | Name | Type | Unit | What |
|---|---|---|---|---|
| 1 | radius | f32 | length of an eye | How far from the middle its line runs. |
| 2 | width | f32 | length of an eye | How wide its line is. |
| 3 | strength | f32 | parts of one | How much of the light it takes. 1 is the default. |

Two contours that have the same outline name the same place in the pool. The engine knows by that which eyes belong
together: the pattern of one may be a part of the other's.

### looks (6)

| Field | Name | Type | What |
|---|---|---|---|
| 1 | looks | list | The look of the pack, and then those that single eyes have: at least one. |

A look has the fields of [`style.h`](../kinds/style.h), with the numbers and the names that they have there. That file is the
register of them, as this page is for all else: whoever needs a new number for a look takes it there. Every number is what
the value of the engine has: `rim_line` is in parts of the radius of the screen, not in pixels as a file of `styles/` says it.

| In `style.h` | In the file |
|---|---|
| a number (`float`) | f32 |
| a flag (`bool`) | u8: 0 or 1 |
| a colour (`Rgb`) | u8 × 3 |
| a corner, 1 and 2 | f32 × 2: to the right, and down |
| an arc, 3 to 9 | f32 × 3: the point that pulls it, and how hard, 0.05 to 8 |

The first look, that of the pack, has the largest `iris_size`: from 0.27 to 0.76. Above that the light around the iris has no
room before the corner of the screen, and below it the engine has too little for the edges of an eye. Another look has the
same one, or a smaller one down to 0.6 of it, if it has the whole eye (`whole_eye` is 1).

### characters (7)

| Field | Name | Type | What |
|---|---|---|---|
| 1 | characters | list | The character of the pack, and then those that single eyes have: at least one. |

A character has the fields of [`habits.h`](../kinds/habits.h) in the same way: a number is an f32, a count (`uint32_t`) a u32,
a flag a u8, and a name of [`answers.h`](../kinds/answers.h) the number that it has there, a u32. 1 to 16 say what the power costs an eye, four fields for each of the first four kinds of the pack. An eye of
a later kind, or of none, pays as the fourth.

These numbers of a character are kept for what is in work (issue 9). The next free one behind those of `habits.h` is 177:

| Field | What |
|---|---|
| 120 to 139 | More of what shaking does |
| 154 to 159 | More lists |

Beside its numbers a character has four lists:

| Field | Name | Type | What |
|---|---|---|---|
| 150 | effects | list | What its power shows, and how often each. Without one it shows none, as an eye of which nothing is said. |
| 151 | never | list | What its eye never does: words for people and for a check. The engine does not read them. |
| 152 | gestures | list | What it does by itself now and then or after shaking, and how often each. Without one it makes no gesture. An engine from before this list does not know it, and the eye makes none. |
| 153 | changes | list | Its own changes into the next eye, in the order in which they are asked. Without one the list of the engine that shows the file decides. An engine from before this list does not know it, and does the same. |

An effect on its list:

| Field | Name | Type | What |
|---|---|---|---|
| 1 | effect | text | Its name. `every` is every effect that the engine has, and `none` is no effect at all: each of them stands alone on its list. |
| 2 | share | u16 | It comes so many times as often as an effect with 1, the default. At most 100. |
| 3 | closes_of | u16 | Of an effect that closes the power: one time in so many it comes. 0, the default: as the effect says itself. At most 255. |

A word of what it never does:

| Field | Name | Type | What |
|---|---|---|---|
| 1 | word | text | One of [these words](../../README.md#what-it-never-does), or the name of an effect or of a change. |

A gesture on its list:

| Field | Name | Type | What |
|---|---|---|---|
| 1 | effect | text | The name of an effect. `none` is no gesture, and stands alone on its list. `every` is refused. |
| 2 | share | u16 | It comes so many times as often as a gesture with 1, the default. At most 100. |

A change on its list:

| Field | Name | Type | What |
|---|---|---|---|
| 1 | change | text | The name of a change. `none` is no change of its own, and stands alone on its list. |

[The guide](../../README.md#its-own-change-into-the-next-eye) says which of two eyes is asked first, and which change it can have.

An effect or a change stands there with its name and not with a number, because both are compiled and each build has its
own. A name that the build does not have is skipped, as a word that nobody has is. If an effect is there twice, the last one
counts, and of a change the first.

A field that a look or a character leaves out has the engine's own number, which is in the same line of those two files. The
writer leaves out none.

## Two places on the watch

The partition `packs` (`partitions.csv`) has two places of 512 KB each: from `0xe10000` and from `0xe90000` in the flash. A
file lies in a place from its first byte on, with nothing before it.

A watch that is built with `-DSTOPWATCH_EYES_FROM_FILE=ON` looks there when the app is opened for the first time:

1. The file in the first place is shown, if it is sound.
2. Else the file in the second place, if that is sound.
3. Else the file that was compiled into the firmware.

- A place that does not begin with the mark of a file is empty. A file that is refused is named in the log, with the reason.
- The file may be that of any pack, with any number of eyes and any size of the iris. It must have `looks` and
  `characters`: else its eyes would wear those of the pack in the firmware.
- Its effects and changes are those of the firmware. See below.
- The file is read where it lies, as long as the watch is on. So who writes a new one must restart the watch after that.

Who writes a new file never leaves the watch without a sound one:

- **The first place is empty or broken:** write the first place, and its first 4 KB last. As soon as they are there, the
  new file is the one that counts. The old one stays behind it.
- **The first place has the file that is shown:** write the second place. Then erase the first 4 KB of the first one.

Nothing writes there yet. The measuring firmware does not look there: it names the eyes that it measures by the pack that it
was built with.

## What is open

- **On the watch looks and characters are read, and not yet worn.** The watch of today checks them, and still shows the
  styles and the characters that were compiled with it. So a file with as many eyes and with other looks is not refused,
  and its eyes are shown in the looks of the build. Only a build with `-DSTOPWATCH_EYES_FROM_FILE=ON` wears those of the
  file, and makes its tables for the size of the iris that the file says. One run on a
  watch, with the default pack and three of its eyes (28 December 2026, 428ed5fb), had no picture torn or late. Another
  pack, and an iris of another size, have not been measured in this way.
- **Effects and changes of another build.** They are still compiled. The words that they ask for are looked up in the file, so
  a file may list any words. But an effect or a change that the build does not have is not shown, whatever the file says.
- **The names.** The engine does not look up the name of an eye, but for two parts of the content, which still know their
  eyes by it: `effects/blood.h` and `changes/kamui.h`.
- **The seed of the life** is not in the file: it belongs to the device.
