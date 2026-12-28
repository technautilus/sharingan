# The pack file: what it promises, and how it is written

**This is a draft of version 2 until the first release.** Until then a value may still change its form, and a file
may have to be written again. One thing holds from now on: a number, once given, is never used for something else.
This page keeps the list of all numbers, also of those that are only kept for something. Whoever needs a new one takes
it here first.

A pack file holds what a watch shows, as data: an engine that reads it needs no compiler. Today the eyes can be in it,
with their outlines, their looks, their characters, the effects of their power and the changes between them. The other records wait until what they hold is a value and no code. The tables of this page are in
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
| 4 | u16 | Major version: 2. A reader refuses a higher one. Version 1 is read too: [what was different](#before-version-2). |
| 6 | u16 | Minor version: 0. A reader accepts a higher one and skips what it does not know. |
| 8 | u32 | Length of the whole file in bytes, the head included. A multiple of 4. |
| 12 | u32 | CRC-32 (the one of zlib) of all bytes from 24 to the end. |
| 16 | u32 | The lowest vocabulary that the pack needs. 0 for a pack without the record `effects`, 1 for one with it, 2 if an effect moves the pupil, and 3 if one lights up an ink: the words of [`track.h`](../play/track.h). A reader refuses more than it has. |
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
| 8 | effects | yes | The descriptions of the power, in the order in which the dice pick. | here. What a description means: [`track.h`](../play/track.h) |
| 9 | changes | yes | How one eye turns into another, and which change every two eyes get when nothing says another one. Not yet: the rules which two eyes get which change. | here. What the numbers do: [`change.h`](../kinds/change.h) |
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
- A field that is missing has the default of the table, which for every field after version 1 means "as before".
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

## The records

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
| 12 | effects | u16 | How many effects. |
| 13 | tracks | u16 | The most tracks of one effect. |
| 14 | keys | u16 | The most keys of one track. |
| 15 | outs | u16 | The most outs of one track. |
| 16 | changes | u16 | How many changes. |
| 17 | inks | u16 | The most inks of one eye. |
| 18 | lights | u16 | The most lights of one eye. |

An engine has a greatest value for each, and refuses a pack that asks for more. This one takes 200 eyes, 1000 outlines,
36 shapes in an eye (and so no more contours), 32 rings, 32 stops, 17 looks, 33 characters, 32 names and 32 words on the lists of a character, an iris of 0.76, 32 effects, 4
tracks in an effect, 8 keys and 4 outs in a track, and 16 changes. Later records add their own fields here.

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
| 13 | inks | list | | The colours of those of its shapes that are not black, up to four: see below. |
| 14 | lights | list | | Its shapes that do not turn with the pattern, as a highlight: contours, each with an ink, and none of them the pupil. With them an eye has 36 shapes at most. An engine from before the lights leaves them out. |
| 15 | opened | *kept* | | A second outline for its pupil, when it is open. Without one it opens to a circle. |
| 16 | upright | u8 | | In how many positions, evenly around, its pattern stands as it should, up to 12. 0, the default: in every one. |
| 17 | turns | *gone* | | Was once 0 for an eye that its power may not turn. A reader skips it, and no writer writes it: whether a pattern turns is said by the character, in its field `turns`, and that counts also in a file that has both. |
| 18 | white | u8 | | 1, the default: it has a white. 0: it has none, and if it has two rings or more they go on to the corners of the eye. |

A stop. The first is at 0 and the last at 1, and each is further out than the one before:

| Field | Name | Type | Unit | What |
|---|---|---|---|---|
| 1 | at | f32 | radius of the iris | How far from the middle. |
| 2 | colour | u8 × 3 | | The colour there. It goes evenly to that of the next one. |

A contour. All of it lies less than 270 lengths of an eye from the middle of the eye. And the engine has room for a
certain number of edges, the more, the larger the iris: an eye with long and jagged outlines, repeated many times, can have
too many, and is refused (`edges_of()` in [`fields.h`](fields.h)). The fullest eye of the packs takes a third of the
room, and one of a test, with 36 shapes, six tenths:

| Field | Name | Type | Unit | What |
|---|---|---|---|---|
| 1 | outline | u16 | | Its place in the pool of outlines. |
| 2 | radius | f32 | length of an eye | How far its middle lies from the middle of the eye. |
| 3 | angle | f32 | radians | Where, clockwise from the right. |
| 4 | repeat | u8 | | How often it is repeated around the middle. 1 is the default. |
| 5 | hole | u8 | | 1: it takes away from the shape around it. |
| 6 | ink | u8 | | The place of its ink in the inks of its eye, counted from 1. 0, the default, is black. An eye with an ink that it does not have is refused, and an engine from before the inks shows the shape in black. |
| 7 | share | *kept* | | Its share of the turn of the pattern. |
| 8 | turning | *kept* | | A turn of its own. |
| 9 | pupil | u8 | | 1: it is the pupil, which an effect may narrow and open. |

An ink. Its shapes lie above the black ones and above the core, and those of a later ink above those of an earlier one. A hole takes
only from the shapes of its own ink:

| Field | Name | Type | Unit | What |
|---|---|---|---|---|
| 1 | colour | u8 × 3 | | The colour of its shapes. |
| 2 | strength | f32 | parts of one | How much of what lies below they cover. 1, the default, lets nothing through. |
| 3 | lit_colour | u8 × 3 | | Their colour when an effect has lit them. White is the default. |
| 4 | lit_strength | f32 | parts of one | How much they cover then. 1 is the default. |
| 5 | wave | f32 | parts of one | 0, the default: they light up together. Above it, the repeats of a contour light up one after the other, clockwise from the first. At 1 the last one begins when the others are lit. |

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

The number 74, `even_30`, is *gone*: it was 1 for an eye that had 30 pictures a second in all that it does. A reader skips it, no
writer writes it, and nothing else gets the number.

| In `style.h` | In the file |
|---|---|
| a number (`float`) | f32 |
| a flag (`bool`) | u8: 0 or 1 |
| a count (`uint8_t`), 85 | u8 |
| a colour (`Rgb`) | u8 × 3 |
| a corner, 1 and 2 | f32 × 2: to the right, and down |
| an arc, 3 to 9 and 55 to 58 | f32 × 3: the point that pulls it, and how hard, 0.05 to 8 |

The first look, that of the pack, has the largest `iris_size`: from 0.27 to 0.76. Above that the light around the iris has no
room before the corner of the screen, and below it the engine has too little for the edges of an eye. Another look has the
same one, or a smaller one down to 0.6 of it, if it has the whole eye (`whole_eye` is 1).

The light around the iris ends before the tables of its colours do, which are made for the first look: the `iris_size` of the
first look times 1 + the `halo_reach` of any look is 1.406 at most. And the streaks of blood of a look, `blood_streaks` from
`blood_left` to `blood_right`, have 0.3 radii of the iris or more between them. A reader refuses a pack that breaks one of
the two.

| Fields of a look | What |
|---|---|
| 75 to 77 | The breath of light: its time in seconds, how deep it is (0: none), and how much later it comes at the rim, in parts of a breath |
| 78 to 83 | The glow and its halo: the light and the heat of the iris, the light and the tint on the white, how far the halo reaches, and what of it is left in the night |
| 84 to 89 | What runs down from an eye that bleeds: the colour, how many streaks, and the middle and the width of the outer two |
| 90 | How round the opening ends: 0 has two corners, 1 has none |

A line that goes round such an end has no point beyond it: a reader refuses a look whose `round` is above 0 and whose
`tip_in`, `tip_out` or `tip_out_drop` is not 0.

### characters (7)

| Field | Name | Type | What |
|---|---|---|---|
| 1 | characters | list | The character of the pack, and then those that single eyes have: at least one. |

A character has the fields of [`habits.h`](../kinds/habits.h) in the same way: a number is an f32, a count (`uint32_t`) a u32,
a flag a u8, and a sign of [`events.h`](../kinds/events.h) the number that it has there, a u32. 1 to 16 say what the power costs an eye, four fields for each of the first four kinds of the pack. An eye of
a later kind, or of none, pays as the fourth.

A character is refused, with the reason, if its numbers do not go together: `broken()` in
[`habit_limits.h`](../kinds/habit_limits.h) is the list, and the tests ask the same of the characters of this repository. For
example, `hold_from` and `hold_to` are 0.1 or more, because an eye that never rests would never come to its next picture.

These numbers of a character are kept for what is in work (issue 9). The next free one behind those of `habits.h` is 183:

| Field | What |
|---|---|
| 120 to 139 | More of what shaking does |
| 155 to 159 | More lists |

Beside its numbers a character has three lists:

| Field | Name | Type | What |
|---|---|---|---|
| 151 | never | list | What its eye never does: words for people and for a check. The engine does not read them. |
| 153 | changes | list | Its own changes into the next eye, in the order in which they are asked. Without one the list of the engine that shows the file decides. An engine from before this list does not know it, and does the same. |
| 154 | events | list | What it does at each event, in the order of the events and each once. An event that is left out is answered as by nobody. The writer leaves out none. |

An event on its list:

| Field | Name | Type | What |
|---|---|---|---|
| 1 | on | u8 | The event: 0 rest, 1 a tap, 2 a finger, 3 when that has gone, 4 light shaking, 5 when that is over, 6 hard shaking, 7 when that is over. |
| 2 | does | u8 | The answer: the number of `Does` in [`events.h`](../kinds/events.h). `EveryAnswer` there says which answers an event may have, and any other is refused. |
| 3 | effects | list | Beside a power and gestures, what it shows. A list beside another answer is refused, and so is `every` or `closes_of` beside gestures. Gestures have the list of the first event that has one, until an engine can do more. |

An effect on the list of an event:

| Field | Name | Type | What |
|---|---|---|---|
| 1 | effect | text | Its name. `every` is every effect of the file, or every one that the engine has if the file has no record `effects`. `none` is no effect at all: each of them stands alone on its list. |
| 2 | share | u16 | It comes so many times as often as an effect with 1, the default. At most 100. |
| 3 | closes_of | u16 | Of an effect that closes the power: one time in so many it comes. 0, the default: as the effect says itself. At most 255. |

A word of what it never does:

| Field | Name | Type | What |
|---|---|---|---|
| 1 | word | text | One of [these words](../../README.md#what-it-never-does), or the name of an effect or of a change. |

A change on its list:

| Field | Name | Type | What |
|---|---|---|---|
| 1 | change | text | The name of a change. `none` is no change of its own, and stands alone on its list. |

[The guide](../../README.md#its-own-change-into-the-next-eye) says which of two eyes is asked first, and which change it can have.

An effect or a change stands there with its name and not with a number, because each build has its own. An effect is first
looked for in the file, and then in the build: so one of the file wins over one of the same name in the build. A change is
looked for in the build. A name that neither has is skipped, as a word that nobody has is. If an effect is there twice, the last one
counts, and of a change the first.

A field that a look or a character leaves out has the engine's own number, which is in the same line of those two files. The
writer leaves out none.

#### Before version 2

A file of version 1 has no list of events, and these fields in its place. A reader makes the same of them. Nobody writes
them any more, and their numbers are never given again. The numbers of the answers are those of `ShakenBefore`, `OverBefore`
and `FingerBefore` in [`fields.h`](fields.h).

| Field | Name | Type | What |
|---|---|---|---|
| 110 | on_shake | u32 | What it does in light shaking. |
| 111 | on_shake_hard | u32 | In hard shaking. |
| 112 | after_shake | u32 | When light shaking is over. |
| 124 | after_shake_hard | u32 | When hard shaking is over. |
| 150 | effects | list | What its power shows at a tap: a list of effects, as above. After shaking comes the first of them. |
| 152 | gestures | list | Its gestures, at rest and with shaking. |
| 161 | on_finger | u32 | What it does under a finger. |
| 166 | finger_blinks | u32 | 1 if it blinks when the finger has gone. |
| 167 | finger_casts | u32 | 1 if it uses its power then. |

A gesture on that list:

| Field | Name | Type | What |
|---|---|---|---|
| 1 | effect | text | The name of an effect. `none` is no gesture, and stands alone on its list. `every` is refused. |
| 2 | share | u16 | It comes so many times as often as a gesture with 1, the default. At most 100. |

### effects (8)

| Field | Name | Type | What |
|---|---|---|---|
| 1 | at_30 | *gone* | It said which scenes have 30 pictures in a second. A reader skips it, and no writer writes it: the engine finds the pace of each scene by itself. |
| 2 | effects | list | The effects, in the order in which the dice pick. |

An effect is a description as [`track.h`](../play/track.h) has it, with the same members: there it says what each of them
does, and [the guide](../../README.md#add-an-effect) how one is made. A word of a description (a channel, a curve, a motion)
is the number that it has there. A field that is left out is what a description leaves out.

| Field | Name | Type | Unit | What |
|---|---|---|---|---|
| 1 | name | text | | By this the lists of a character name it, 40 bytes at most: that in `EYES_EFFECTS` for an effect of this repository. |
| 2 | shapes | u8 | | 1: only eyes with shapes in their pattern show it. |
| 3 | white | u8 | | 1: only eyes with a white. 0: only those without one. 255, the default: all. |
| 4 | tags | text | | Only eyes that carry all of these: words of the tags of the pack. |
| 5 | closes_of | u8 | one time in so many | It closes a use of the power, and never begins one. 0: it is none of those. |
| 6 | joins | text | | The name of the effect that it goes with. |
| 7 | tracks | list | | Its tracks, 4 at most. |
| 8 | motion | u8 | | In place of tracks a motion of the engine: 0 none, 1 a burst, 2 a flow. |
| 9 | out | f32 | seconds | Until the motion has come. |
| 10 | held | f32 × 2 | seconds | It stays so long: from, and to. |
| 11 | back | f32 | seconds | Until it has left. |

A track:

| Field | Name | Type | Unit | What |
|---|---|---|---|---|
| 1 | keys | list | | Its keys, 1 to 8. |
| 2 | outs | list | | Which numbers of the pose get its value, 1 to 4. |
| 3 | follows | u8 | | 1: it goes on where the track before it ends. |
| 4 | beats | u8 × 2 | | Its keys come so many times: from, and to. |
| 5 | every | f32 | see 7 | From one beat to the next: so many times what the dice give. |
| 6 | every_varies | f32 × 2 | times | What the dice give for that: from, and to. |
| 7 | every_per | u8 | | What it is counted in: 0 seconds, 1 the pace of the eye. |
| 8 | cut | u8 | | When something cuts the power short: 0 it goes to rest, 1 it finishes. |
| 9 | cut_pace | f32 | per second | How fast it goes to rest then. |
| 10 | cut_pace_of | u8 | | A pace of the character in place of that: 0 none, 3 its settle pace. |
| 11 | gone | f32 | | At rest again it is over when less than this is left of its value. |
| 12 | after | f32 × 4 | see 13 | `held`, `over`, `left` and `left_gone` of [`track.h`](../play/track.h), after its last key. |
| 13 | after_per | u8 | | What these are counted in: 0 seconds, 2 the pace of that key. |

A key:

| Field | Name | Type | Unit | What |
|---|---|---|---|---|
| 1 | at | f32 | see 3 | So long after the beginning of its beat: so many times what the dice give. |
| 2 | at_varies | f32 × 2 | times | What the dice give for that: from, and to. |
| 3 | at_per | u8 | | What it is counted in: 0 seconds, 1 the pace of the eye. |
| 4 | to | f32 | times | Where the value goes: so many times what the dice give. |
| 5 | to_varies | f32 × 2 | | What the dice give for that: from, and to. |
| 6 | like | u8 | | The place of an earlier key, whose target it takes in place of the dice. 255, the default: none. |
| 7 | other_way | u8 | one time in so many | It goes to the other side of rest. 0: never. |
| 8 | less | u8 | | What the stare has done already and is taken off: 0 nothing, 1 how near, 2 how tight. |
| 9 | pace | f32 | see 10 | How fast it goes there. |
| 10 | pace_per | u8 | | 0 per second, 1 in paces of the eye. |
| 11 | held | f32 | seconds | Above 0: so long after its moment the value goes back to rest. |
| 12 | back | f32 | per second | How fast it goes back. |
| 13 | back_of | u8 | | A pace of the character in place of that: 0 none, 3 its settle pace. |
| 14 | curve | u8 | | 0 on a spring, 1 it settles. |

An out:

| Field | Name | Type | Unit | What |
|---|---|---|---|---|
| 1 | channel | u8 | | The number of the pose that gets the value. |
| 2 | mix | u8 | | 0 on top, 1 the larger of the two, 2 by its steps. |
| 3 | times | f32 | times | So many times the value. |
| 4 | less | u8 | | As `less` of a key, taken off `times`. |

A time is 30 at most, a pace 200, and all else that says so many times is between -30 and 30. A pack is refused, with the
effect and the reason, if

- an effect breaks a rule of its description: `broken()` in [`track.h`](../play/track.h) is the list. The compiler asks the
  same of an effect that is compiled;
- an effect can last longer than 30 seconds until nothing of it is left: `longest()` in [`longest.h`](../play/longest.h). The
  eye waits for its power that long. It is also asked for the slowest eye of the file: the least `power_…_pace` of its
  characters, less what `pace_varies` takes off it, if that is below 1;
- two effects have one name, or one is called `every` or `none`;
- an effect goes with one that the pack does not have, that goes with another itself, or that closes the power.

It is not refused for what it costs the watch: a reader cannot know that. The engine draws such a scene at 30 pictures a second
by itself ([the pace](../../../../../docs/ARCHITECTURE.md#the-pace)). Nor is it refused for an effect that no eye can show.

A pack without this record has the effects of the engine that shows it.

An engine that takes the effects of a file plays five of them at once, each with its own player. More than the power, its
ending, a gesture and what still fades of the last ones do not come together. The
order of the effects is that in which their values are added to a pose.

### changes (9)

| Field | Name | Type | What |
|---|---|---|---|
| 1 | common | text | The name of the change that every two eyes get when nothing says another one. Empty: a quiet one of the engine. |
| 2 | changes | list | The changes, in the order in which they are asked. |

A change has the numbers of [`change.h`](../kinds/change.h), which says what each of them does. The way goes from 0, the
old eye, to 1, the new one, and a piece of the way is two numbers: from, and to. The change is for the way from the lesser
eye to the greater one. The way back is the same in a mirror.

| Field | Name | Type | Unit | What |
|---|---|---|---|---|
| 1 | name | text | | By this the lists of a character name it, 40 bytes at most: that in `EYES_CHANGES` for a change of this repository. |
| 2 | turn | f32 | radians | So far the whole eye spins: two whole turns at most. |
| 3 | pace | f32 | per second | How fast it goes, 1 to 25. |
| 4 | bounce | f32 | parts of the way | So far the spin runs past the end: less than a half. |
| 5 | pull | f32 | parts of one | The shapes draw together at full speed: less than 1. |
| 6 | flare | f32 | parts of one | The iris lights up then. |
| 7 | morph | f32 × 2 | piece of the way | The shapes get their new outlines. |
| 8 | shutter | f32 | parts of a picture | So long the movement is blurred: above 0. |
| 9 | smear | f32 | radians | A blur that is so much longer than the movement: a whole turn at most. |
| 10 | rings | f32 × 2 | piece of the way | All of that blur is there. |
| 11 | dissolve | f32 | parts of the way | The blur and the dark take so long to come, and to go. |
| 12 | swell | f32 | length of an eye | The pupil gets so much larger than `pupil`. Together they are 236 at most. |
| 13 | swollen | f32 × 2 | piece of the way | It is as large as that. |
| 14 | guests | f32 × 2 | piece of the way | The shapes of a second pattern come in from the rim. |
| 15 | swing | f32 | radians | So far shapes turn on their way to the rim or to the pupil: a whole turn at most, to either side. |
| 16 | colours | u8 | | 0: the new colours spread from the middle. 1: a front of ripples brings them. |
| 17 | spread | f32 × 2 | piece of the way | The new colours go from the middle to the rim. |
| 18 | in_place | u8 | | 1: each shape grows where it stands, and sinks back there. |
| 19 | sink | f32 × 2 | piece of the way | Only the shapes of the lesser eye do so. |
| 20 | dark | f32 | parts of one | The iris gets darker, 1 is black. |
| 21 | darkened | f32 × 2 | piece of the way | It is as dark as that. |
| 22 | pupil | f32 | length of an eye | The radius of the pupil that gets larger. |
| 23 | asked | u8 | | 1: also those eyes get it that the change of the engine by this name is meant for. 0, the default: only eyes that name it. |

A change that leaves out a number has the usual one: a pace of 7, a shutter of 0.85, the whole way for `morph` and for
`spread`, and 0 for everything else. A pack is refused, with the change and the reason, if

- the numbers of a change do not go together. `wrong()` in [`change_limits.h`](../kinds/change_limits.h) is the list, and
  the compiler asks the same of a change that is compiled: a piece must not end before it begins, nothing may change after
  the end of the way, and shapes can do only one of these: go with the ripples, come in as guests, stay in their place, or
  sink;
- a change is not at rest after 4 seconds. The reader plays its spring without a picture, so it knows that beforehand;
- two changes have one name, or one is called `none`;
- the one for every two eyes is not in the pack, or not every two eyes can have it, because it has ripples or guests.

Which change two eyes get, on an engine that plays them:

1. The first that one of the two names in its list `changes` and that both can have. The lesser of them is asked first. A
   name is looked for in the file, and then in the build.
2. Else the first of this record with `asked` that is meant for them. The rule is that of the change of the build by the same
   name. If the build has none, it is passed over.
3. Else `common`. If that spins into rings and one of the two eyes does not turn, they get the quiet one.

The quiet one opens the pupil as wide as it goes, and closes it over the new eye. Nothing turns. A pack that has no `common`,
or that is without this record, has it too: the changes of the pack in the build belong to the eyes of that pack, and are
never shown on others.

## Two places on the watch

The partition `packs` (`partitions.csv`) has two places of 512 KB each: from `0xe10000` and from `0xe90000` in the flash. A
file lies in a place from its first byte on, with nothing before it.

The watch looks there when the app is opened for the first time.

1. The file in the first place is shown, if it is sound.
2. Else the file in the second place, if that is sound.
3. Else the file that the build has put into the firmware.

- A place that does not begin with the mark of a file is empty. A file that is refused is named in the log, with the reason.
- The file may be that of any pack, with any number of eyes and any size of the iris. It must have `looks` and
  `characters`: else its eyes would wear what the engine has for nobody.
- Its effects and its changes come from the file too. See below.
- The file is read where it lies, as long as the watch is on. So who writes a new one must restart the watch after that.

Who writes a new file never leaves the watch without a sound one:

- **The first place is empty or broken:** write the first place, and its first 4 KB last. As soon as they are there, the
  new file is the one that counts. The old one stays behind it.
- **The first place has the file that is shown:** write the second place. Then erase the first 4 KB of the first one.

Nothing writes there yet. The measuring firmware does not look there: it names the eyes that it measures by the pack that it
was built with.

## What is open

- **What has run on a watch.** The measuring firmware, last on 28 December 2026 at 4b04d215, with the default pack and
  with `byakugan`, which has a larger iris: the looks, the characters, the effects and the changes of the file, and no
  picture torn or late. A file in the partition has not run on a watch yet.
- **The compiled way is still there on the computer.** The previews and most tests are built for one pack. They check the
  looks and the characters of the file and show those that were compiled with them. They do not play the effects and the
  changes of a file either, and take only a file with as many eyes as their pack has. The living page and the watch play
  all of a file.
- **The rules of the changes.** They are still compiled, and the watch has those of every change in `changes/`. The words
  that they ask for are looked up in the file, so a file may list any words. A change by a name that the build does not
  have goes only to eyes that name it, and to all if it is `common`.
- **The names.** Nothing looks up an eye by its name. An effect or a change that is for some eyes only asks for a kind
  or a tag: `effects/blood.h` for the tag `bleeds`, and `changes/kamui.h` for the tag `kamui`.
- **The seed of the life** is not in the file: it belongs to the device.
