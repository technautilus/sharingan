# The packs

A pack is all that a watch has: its eyes, the shape of the eye, how it behaves, for all of them or for single ones, what its power shows, and how one eye turns into another. It is one small file of names, `packs/<name>/pack.h`, with a README beside it, and with `pack.bin`, its eyes as bytes, which a tool writes from the names. A pack holds no code and draws nothing. Every name in it stands for a file that is in the repository already: a part in one of the folders beside this one, or an eye. The table of all eyes, `eye_designs.cpp`, lies here too. A tool writes it, and nobody edits it. [What you can make your own](../../../../docs/MAKE-IT-YOUR-OWN.md) says what each of these things is, and [How a pack plugs into this](../../../../docs/ARCHITECTURE.md#how-a-pack-plugs-into-this) which part of the engine reads it.

| Pack | What it is | Eyes | Measured on the watch |
| --- | --- | --- | --- |
| [`uchiha`](uchiha/README.md) | **Sharingan, the watch as it comes:** the eyes of the Uchiha and the Rinnegan. | 27 | Yes, in time |
| [`kimetsu`](kimetsu/README.md) | Four eyes of Demon Slayer, drawn after stills of the anime: Tanjiro, Nezuko, Rengoku and Muzan. | 4 | In time, with heavy scenes at 30, and Muzan at 30 always |
| [`chainsaw`](chainsaw/README.md) | The eye of Makima in Chainsaw Man: rings of red in gold. | 1 | Not yet |
| [`espada`](espada/README.md) | Bleach: Ulquiorra, as he comes and in his second release, each with its own lids and ball. | 2 | Yes, in time |
| [`hollow`](hollow/README.md) | Bleach: the Hollow in Ichigo, with a black ball of the eye, and Grimmjow, each with its own lids and skin. | 2 | Yes, in time |
| [`byakugan`](byakugan/README.md) | The Byakugan and its family, from Naruto and Boruto: at rest, activated, the Tenseigan and the Jōgan. | 4 | In time, with heavy scenes at 30 |
| [`naruto`](naruto/README.md) | The four eyes of Naruto Uzumaki: his own, the Nine-Tails', that of Sage Mode, and that of Six Paths Sage Mode. | 4 | In time, with heavy scenes at 30 |
| [`orochimaru`](orochimaru/README.md) | Two eyes of Naruto: Orochimaru's slit in brown and gold, and Sakura's clear green. | 2 | No |
| [`gaara`](gaara/README.md) | Gaara of Naruto: a small pale iris in a wide white, in a broad black ring. | 1 | No |
| [`grandline`](grandline/README.md) | Two rulers of One Piece: the hawk eyes of Mihawk, gold with two bold rings, and Imu, first as a shadow and then in yellow, amber and red. | 3 | No |
| [`nova`](nova/README.md) | A compass rose in a violet iris. A tap brings two glints of light. | 1 | Yes, in time |
| [`example`](example/README.md) | The example of a pack, with every line that a pack can have. | 3 | No |

## Build a pack

Name it when you build, and give it a build folder of its own. Here it is `kimetsu`:

```bash
idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build
idf.py -B build/kimetsu -p PORT flash
```

The build says in one line what it builds: `Irisling: the pack kimetsu`. A name that is no pack stops it, with the list of the packs that there are.

A build folder keeps what it was given until it is given something else. So with a folder for each pack your usual folder stays the watch as it comes, and a later `idf.py -B build/kimetsu build` is the pack again. `-DEYES_PACK=uchiha` goes back to the watch as it comes in any folder.

Two more options take one thing in place of what the pack says: `-DEYES_STYLE=<name>` for a file of [`styles/`](../styles/README.md), and `-DEYES_CHARACTER=<name>` for a file of [`characters/`](../characters/README.md). They work with a pack and without one, and `-DEYES_STYLE=` with nothing behind it takes the option back:

```bash
idf.py -B build/sleepy -DIDF_TARGET=esp32s3 -DEYES_CHARACTER=sleepy build
```

## See a pack without a watch

The [living page](https://yunho7687.github.io/irisling/) has every pack of `main`, alive in a browser. For a pack of your own, and for more than a look, the build on the computer makes a preview, a test and a cost sheet for every pack in this folder:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
build/eyes_preview/gaze_preview_pack_kimetsu film build/out.rgb tanjiro 20       # the eye tanjiro, alive for 20 seconds
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif           # with ImageMagick
build/eyes_preview/eye_pack_test_kimetsu                                         # what every pack must keep
build/eyes_preview/eye_sheet_pack_kimetsu                                        # what each eye does, and what the pack left out
build/eyes_preview/eye_cost_pack_kimetsu                                         # what it asks of the watch
```

The top of [`gaze_preview.cpp`](../../../../tools/eyes_preview/gaze_preview.cpp) says what else the preview can film: a tap, a key, a finger, shaking (as strong in every picture, or as uneven as a hand: `1.5g`), one effect alone, the way from one eye to others.

<a name="read-a-file-back"></a>
**What is in a `pack.bin`?** `gaze_preview_file` has no eyes of its own. It takes the file of any pack, reads it as a watch does, and then does what every `gaze_preview` does. So you can look at a file without the sources that it was made from:

```bash
cmake --build build/eyes_preview --target gaze_preview_file gaze_preview_pack_kimetsu
build/eyes_preview/gaze_preview_file main/apps/app_eyes/packs/kimetsu/pack.bin film build/out.rgb 1 20    # its first eye, alive for 20 seconds
build/eyes_preview/gaze_preview_file main/apps/app_eyes/packs/kimetsu/pack.bin sums > build/file.txt      # a sum of every picture of seven scenes
build/eyes_preview/gaze_preview_pack_kimetsu sums > build/pack.txt                                        # the same from the build of the pack
cmp build/file.txt build/pack.txt                                                                         # says nothing: the file shows what the pack shows
```

An eye is named by its place in the file, or by the name that the file gives it: a file does not know how the drawings are called. The scenes are rest, a tap, a finger, weak and hard shaking, and the keys to both sides, 600 pictures each. `sums` with an eye behind it does one eye only. If the file is broken, or of another version, the program says why it does not take it.

The three options of the watch work here too. With one of them the whole build is that choice, and it leaves out the tests that are written for the watch as it comes:

```bash
cmake -S tools/eyes_preview -B build/preview_sleepy -G Ninja -DEYES_CHARACTER=sleepy
```

## The profile of an eye

An eye is a character. Before a pack gets its numbers, its page says for each eye who that is. [Understand the character first](../../../../AGENTS.md#understand-the-character-first) has the rule and the questions, and [CONTRIBUTING.md](../../../../CONTRIBUTING.md#what-an-eye-is-reviewed-by) says how it is reviewed. The form, to copy into the page of the pack under a heading *Profiles*:

```markdown
### Name, `eye`

| | |
| --- | --- |
| Who | One sentence: the form or season, and what kind of person. [1] |
| Signature | What this eye does and no other does, and what it stands for. [2] |
| Turning | By itself: . With its power: . At a key: . |
| Habits | How it blinks, where it looks, how long it holds a look. |
| A tap | What is seen, and in which mood. |
| A finger | Whether it lets itself be turned, and what it does if not. |
| Shaking | Weakly: . Hard: . |
| Effects | `Effect`: what it stands for. One after the other. |
| Never | What would be wrong for this character. |
| Not known | What no source says. "Nothing" if nothing is open. |
| Not possible yet | What the engine cannot do. |

**Sources.** [1] series, chapter or episode, or a link. [2] ...
```

- The heading has the name of the file of the eye in backquotes.
- A number in brackets behind an answer names its source. A conclusion of your own says so.
- An eye of your own invention has you as its source: "**Sources.** An invention of its maker."
- `python3 tests/profiles_test.py <pack>` says which lines are missing. `tools/check.py folders` runs it for the packs of its list `PROFILED`. A pack whose eyes all have a profile goes into that list; `byakugan`, `espada`, `gaara`, `grandline`, `hollow`, `orochimaru` and `uchiha` are there.

An example, with sources that were opened on 27 December 2026. It says how Makima should behave. Her pack [`chainsaw`](chainsaw/README.md) has the whole profile and her character. The grip is not made yet.

| | |
| --- | --- |
| Who | A gentle superior who wants to control the world: "a Machiavellian manipulator" behind a gentle façade. [1] |
| Signature | The grip: the rings draw in around the pupil in three steps, are held, and let go slowly. It stands for the scene in which she makes signs with her hands and her enemies are crushed far away. [2] |
| Turning | By itself: no. With its power: no. At a key: no. Her pattern is rings, so a turn could not be seen in it. |
| Habits | Rests on you for a long time and hardly looks aside. Few, slow, whole blinks: a conclusion from "usually quiet and stoic". [2] |
| A tap | Does not startle her. The lids stay, and after half a second the grip comes. |
| A finger | The rings draw in a little for as long as it stays. A choice of the maker, without a source. |
| Shaking | Weakly and hard: unmoved. She "denies getting shot at all". [2] |
| Effects | One of her own, for the grip. |
| Never | Surprise, wide lids, fast blinks, a glare. No glow, heartbeat, negative or afterimage: no source shows her eyes shining, and a heartbeat shows a feeling. |
| Not known | How she blinks. A scene in which she is surprised. |
| Not possible yet | Rings that close one after the other. |

**Sources.** [1] [Makima](https://en.wikipedia.org/wiki/Makima), Wikipedia. [2] Episode 9 of the anime, as told by [Slashfilm](https://www.slashfilm.com/1129269/chainsaw-man-episode-9-finally-unleashes-makimas-power/).

**On the living page.** Three sentences for a visitor can stand on the page of the pack too: the signature, what the eye never does, and how it takes being shaken, in English, Chinese and Japanese. They say what the eye does today, and not what the profile wishes. [`example`](example/README.md#on-the-living-page) has the form.

[From a source to a number](../../../../docs/DEVELOPMENT.md#from-a-source-to-a-number) goes on from here to the file of her character.

## Make a pack

1. Write [the profile](#the-profile-of-an-eye) of each eye first. The lines of the pack, and the character of each eye, follow from it.
2. Copy the folder [`example/`](example) to `packs/<name>/`. The name is the one that you build with: small letters, digits and `_`.
3. In `pack.h`, keep the lines that say something about your eyes, and delete the others. What a line would have said is then nobody's: nothing is taken from another pack, so say at least the style and the character. A build of a pack without one of the two says so:

   | Line | What it names | Without the line |
   | --- | --- | --- |
   | `EYES_STYLE` | The shape of the eye: one file of [`styles/`](../styles/README.md). | `plain`: level and symmetric |
   | `EYES_STYLES` | Shapes for single eyes, beside that of the pack: `(style, eye, eye), (style, eye)`. See [A style for single eyes](#a-style-for-single-eyes). | Every eye has the style of the pack |
   | `EYES_CHARACTER` | How the eye behaves: one file of [`characters/`](../characters/README.md). | `plain`: it blinks and rests on you, and has no trait and no effect |
   | `EYES_CHARACTERS` | Characters for single eyes, beside that of the pack: `(character, eye, eye), (character, eye)`. See [A character for single eyes](#a-character-for-single-eyes). | Every eye has the character of the pack |
   | `EYES_EFFECTS` | What the power of its eyes can show: classes of [`effects/`](../effects/README.md), in the order in which the dice pick them. Which of them an eye has, and how often each comes, is said by its character: [The effects of a character](../README.md#the-effects-of-a-character). | None: a tap only makes the eye look at you |
   | `EYES_CHANGES` | How one eye turns into another: classes of [`changes/`](../changes/README.md), in the order in which they are asked. Two eyes get the first that is theirs, and the last one takes every pair that is left. An eye may [name its own](../README.md#its-own-change-into-the-next-eye). | `Dilate`, which suits every eye |
   | `EYES_KINDS` | The kinds of its eyes, from the least to the greatest: the words that a drawing may say as its `kind`. See [The words of a pack](#the-words-of-a-pack). | `low, middle, high, highest` |
   | `EYES_TAGS` | What an eye may carry besides: the words that a drawing may say in its `tags`. No more than 15. | None |
   | `EYES_ORDER` | The eyes, in the order of the right key: files of [`tools/eyes/patterns/`](../../../../tools/eyes/patterns/README.md), without `.py`. | The build stops: a pack has to name its eyes |
   | `EYES_AT_30` | Which scenes have 30 pictures in a second and not 59: `Never`, `Heavy` or `Always`. See [Heavy scenes at 30](#heavy-scenes-at-30). | `Never` |
   | `EYES_MEASURED` | Up to four eyes in which the measuring firmware plays the scenes of the power, the heaviest to draw first. Only a pack with more than four eyes needs it. | The first and the last of `EYES_ORDER` |
   | `EYES_FIRST` | The eye that the app shows first when it is opened after the watch was switched on. | The first of `EYES_ORDER` |

4. In `README.md` beside it, write the first line, `# <name>: ` and the title of your pack, and the part "Made by": who made it, and its licence. Then write the file of the pack, and commit it with the others:

   ```bash
   python3 tools/eyes/write_packs.py <name>
   ```

   That is `pack.bin`: the eyes of the pack as bytes, with their styles, their characters, their effects, the title and the words under "Made by". The builds read the eyes from it. Write it again whenever `pack.h`, a style, a character or an effect that it names, or these lines change: a test says when it is out of date.
5. Build it on the computer, as above, and run its tests: `ctest --test-dir build/eyes_preview -R _<name> --output-on-failure`. No line has to be written anywhere for that: a new folder is found by itself.
6. Look at it: film every eye of it, and read its cost sheet. [Cover the pattern](../../../../docs/DEVELOPMENT.md#the-character-of-an-eye): could one still tell who it is?
7. Write the rest of `README.md`: the profiles, what is seen, a preview, the build command, whether it was measured on the watch, and the table "In the list of the README", as [the page of `example`](example/README.md#in-the-list-of-the-readme) has it. This table says in English, Chinese and Japanese what the series is called (its first line), what the pack is called (the line *The pack*), and what each eye is called. The READMEs and the [living page](https://yunho7687.github.io/irisling/) show these names. The Chinese and the Japanese names may be left out: the English one is shown then. Give the pack a line in the table above, and run `python3 tools/readme_media/make_media.py list`: that puts its eyes into the list of the READMEs. It needs numpy and Pillow. The environment of the drawing tools has the first, and gets the second with `build/eyes_tool/bin/pip install pillow`; then start the tool with `build/eyes_tool/bin/python`.

Every eye that is drawn is in the table of the eyes already, and `pack.bin` has those that the pack names: the others take no room in a watch. So a pack of eyes that exist needs no drawing tool. An eye of your own is drawn first: [Add an eye](../README.md#add-an-eye).

A pack cannot bring code. A new effect is a file in `effects/`, a new change one in `changes/`, a new shape one in `styles/` and a new character one in `characters/`: [the guide of the app](../README.md#what-you-can-add) says how to make each. The pack then names it.

## The words of a pack

What an eye is says its drawing, in words that the pack lists:

```c
#define EYES_KINDS calm, wild
#define EYES_TAGS glows
```

```python
EYE = Eye(name="...", kind="wild", tags=["glows"], ...)
```

The engine knows none of these words. A kind is its place in the list: a greater one has a later line of `Powers` in the character, and a change between two eyes runs from the lesser one to the greater one. An eye beyond the fourth kind pays as the last line says. A tag is a yes or no that an effect or a change may ask for.

An effect or a change says the word that it asks for in its file: `blood` the tag `bleeds`, `Tomoe` and `Awakening` the kind `tomoe`, `Snap` the kind `mangekyo`, `Kamui` the tag `kamui`. If your pack names one of them in `EYES_EFFECTS` or `EYES_CHANGES`, it must list the word. `eye_pack_test_<name>` fails if it does not, and says who asks for which word: it may be misspelt, or nobody in your pack needs who asks. A pack that leaves these two lines out has no effect, and the change `Dilate`, which asks for no word.

No eye is of a kind that the pack does not have, and none carries such a tag: neither an eye without a kind, nor one with every tag that there is. So nothing breaks if a pack that is read from a file lacks a word: the effect is never shown, and the change never taken. The words of a file are looked up once, when the file is taken: `take_words()` in [`take_words.h`](../take_words.h). Its kinds and tags may stand in another order than in the build. The order of the kinds still means something: from the least to the greatest.

A pack may have no kinds and no tags at all, with the two lines empty: `#define EYES_KINDS` and nothing behind it. If it has kinds, each of its eyes needs one of them. `eye_pack_test_<name>` and `python tools/eyes/bake_eyes.py --check` say which eye has a word that its pack does not list.

A drawing from before there were these words says `level="Mangekyo"`. `python3 tools/eyes/words_for_levels.py` rewrites such drawings, and `bake_eyes.py` then makes the table.

## A style for single eyes

The eyes of a pack need not all look alike around their patterns. `EYES_STYLE` is the style of the pack, and `EYES_STYLES` names others beside it, each in brackets with the eyes that have it:

```c
#define EYES_STYLE cold
#define EYES_STYLES (uchiha, sarada), (dark, madara, obito_kakashi)
```

Here `sarada` has the lids, the white and the look of `uchiha`, `madara` and `obito_kakashi` have what `dark` says, and every other eye of the pack is `cold`. The first name in a bracket is a file of [`styles/`](../styles/README.md), and the others are eyes of `EYES_ORDER`.

If every eye of the pack stands in this list, nobody wears the style of the pack, and the pack needs none: leave `EYES_STYLE` out. What a file of the list leaves out is then nobody's (`styles/plain.h`).

Such a file may be a whole style, as `uchiha` is. Or it says only what it changes, and all else is as in the style of the pack. [`styles/dark.h`](../styles/dark.h) is the one to copy: two lines, a ball that is dark around the iris, and no line around the iris.

```c++
#pragma once
#include "../engine/model/eye_design.h"

namespace eyes::feel {

inline constexpr Rgb White     = {56, 56, 64};
inline constexpr float RimLine = 0.0f;

}  // namespace eyes::feel
```

Every number of a style can be written so, under the name that it has in [`styles/uchiha.h`](../styles/uchiha.h). What neither the file nor the style of the pack says is nobody's, that of [`styles/plain.h`](../styles/plain.h).

A key that brings the next eye ends what the last one does within a twentieth of a second, with its own lids and its own numbers. The lids of the next eye come in its style. No picture has the lids of one eye with the numbers of another.

### A smaller eye

A file for single eyes may say a size too, and its eyes are drawn that much smaller than the others of the pack. [`tests/eye_small.h`](../../../../tests/eye_small.h) is such a file, with this one line in it:

```c++
inline constexpr float IrisSize = 0.34f;
```

<img src="../../../../docs/images/size-single.gif" width="465" alt="Three eyes of one pack side by side. Their patterns are of one size. After the first blink the second eye is three quarters as large as the first, and the third six tenths, each with its lids, its line and its skin">

The three are eyes of [`tests/packs/three_sizes`](../../../../tests/packs/three_sizes/pack.h), with the style of the tests, whose line and skin are made to be seen.

In a pack whose style has an `IrisSize` of 0.44, the iris of such an eye is 0.34 of the screen wide. All of the eye is smaller by the same part, around the middle of the screen: the ball with its pattern, the lids with their shadow and the line along them, the skin, and the blood. Whatever a style says in radii of the iris counts in radii of the eye's own iris. The black line around the iris, `RimLine`, stays as many pixels wide as the style says.

What a pack must know of it:

- The style that `EYES_STYLE` names has the largest `IrisSize` of the pack, between 0.27 and 0.76. The pattern is made for that size, and a single eye is drawn smaller than it, never larger: between 0.6 of the pack's size and all of it. Below 0.6 the eye that opens in the first blink is so much smaller than the pattern that closed that it reads as another eye.
- The pattern alone has the size of the pack: before the first blink, when no white is there yet, and while it turns from one eye to the next. An eye draws to its own size behind the lids of its first blink, with the first quarter of its white (`SizeIn` in `engine/model/feel.h`), and it is the pattern of the pack again when its white has gone. A key takes the white away within three pictures, and the eye goes back to the size of the pattern with it, by even steps. So a smaller eye closes its first blink over the pattern of the pack and opens it at its own size.
- Only a style with the whole eye has a size of its own. A file with `WholeEye = false` leaves the line out.
- The lines of the pattern get thinner with the eye. A ring of 2 pixels at the size of the pack is 1.3 pixels wide at two thirds of it: look at the smallest eye of a pack before you give it a fine pattern.
- The code of a pack with styles for single eyes is laid out a little differently since such eyes can have sizes, also when all of its styles have one size: a few bytes in what runs once for a picture, and nothing for a row or a pixel. A pack with one style is byte for byte what it was.

`eye_sizes_test_<name>` is built for the pack and measures each of this on its eyes.

### A tall iris

A file for single eyes may say that its iris is higher than wide, and so may the style of the pack. [`tests/eye_tall.h`](../../../../tests/eye_tall.h) is such a file, with this one line in it:

```c++
inline constexpr float IrisTall = 1.25f;
```

<img src="../../../../docs/images/tall-single.gif" width="465" alt="Three eyes of one pack side by side. Their patterns are round. After the first blink the iris of the first eye is round, that of the second a quarter higher than wide, and that of the third four tenths higher. The lids cut the two tall ones above and below">

The three are eyes of [`tests/packs/tall`](../../../../tests/packs/tall/pack.h): round, 1.25 and 1.4. The style of the tests has a line and a skin that are made to be seen, and lids that are made for a round iris.

The iris of such an eye is a quarter higher than wide, with its pattern, and as wide as the others of the pack. [Make a style](../README.md#make-a-style) says what is stretched, what the lids do, and what it costs. What a pack must know of it:

- The height is between 1 and 1.4. A style that leaves the line out has the height of the style of the pack, as with every number; a round eye in a pack of tall ones says `IrisTall = 1.0f`.
- The pattern alone is round, as it has the size of the pack. An eye draws to its height behind the lids of its first blink, with the first quarter of its white, as a smaller eye draws to its size. It is round again when its white has gone.
- A tall style brings its own lids. The lids of the pack that hold a round iris cut a tall one above and below.
- A pack with a tall iris has other code than a pack without one where a pose is made and read: the pose of the life and that of the ball hold one number more. A pack with one style that is not tall is byte for byte what it was. A pack with styles for single eyes holds the new number for each of its styles, 4 bytes, also when none of them is tall, and finds a style in its table with 8 bytes more of code, once for a picture.

`eye_tall_test_<name>` is built for the pack: it measures the height of each tall eye in the picture, and whether the edges of its outlines have room when the eye is as near as it comes.

What a pack cannot do yet:

- A file is named once. The left and the right eye of a pair, such as `cold` and `cold_right`, cannot both be in one pack.
- There is room for 16 styles beside that of the pack.

A line that breaks one of these, names an eye that the pack does not have, gives an eye two styles, or names a file that is not there, stops the build with a sentence that says which.

`eye_styles_test_<name>` is built for the pack: it looks at each eye for the lids, the white and the line of its style, and presses the key in the middle of a fight, a glare, a blink and a stare. A build that names one style in place of the pack's, `-DEYES_STYLE=<name>`, leaves the eyes of `EYES_STYLES` as they are.

**What it costs.** A pack with one style has its numbers written into the code, as the watch as it comes has: nothing is paid. A pack with styles for single eyes reads them from memory: 260 bytes of the firmware for each style, 8 bytes in each of the parts that wear one, and other code in the lids, the ball and the life than the watch as it comes was measured with. So its README says *measured* only after a watch has measured this pack: [Measured, or not](#measured-or-not).

## A character for single eyes

The eyes of a pack need not all behave alike either. `EYES_CHARACTER` is the character of the pack, and `EYES_CHARACTERS` names others beside it, written as the styles are:

```c
#define EYES_CHARACTER curious
#define EYES_CHARACTERS (still, sarada), (veteran, madara, obito_kakashi)
```

Here `sarada` rests on you and hardly moves, `madara` and `obito_kakashi` do not let you go, and every other eye of the pack is `curious`. The first name in a bracket is a file of [`characters/`](../characters/README.md), and the others are eyes of `EYES_ORDER`. An eye may be named in both lines, and then has a style and a character of its own.

<img src="../../../../docs/images/character-single.gif" width="312" alt="Two eyes of one pack side by side: the left one looks to one side and the other and blinks, the right one stays on you">

Two eyes of the pack [`example`](example/README.md), side by side from the same second on: the left one has the restless character of the pack, and the right one is `still`.

As with the styles, a pack whose eyes all stand in this list needs no `EYES_CHARACTER`.

Such a file may be a whole character, as `veteran` is. Or it says only what it changes, and all else is as in the character of the pack. [`characters/still.h`](../characters/still.h) is the one to copy: an eye that hardly moves, in five numbers and a list of one effect.

```c++
#pragma once
#include "../engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GlanceOf   = 8;
inline constexpr int AwayOf     = 0;
inline constexpr float HoldFrom = 4.0f;
inline constexpr float HoldTo   = 9.0f;
inline constexpr float TinyJump = 0.012f;

inline constexpr Listed Effects[] = {{"Glow"}};

}  // namespace eyes::feel
```

Every number of a character can be written so, under the name that it has in [`engine/kinds/habits.h`](../engine/kinds/habits.h): how it blinks, looks, stares, fights and glows, what its power costs it (`Powers`, always with its four lines), and how fast an eye that stands upright swings back. `StareTight` is 0.1 at most: the stare draws the pattern together by that much, and an effect of the power has the rest of the 0.2 that can be drawn. What neither the file nor the character of the pack says is nobody's, as in [`characters/plain.h`](../characters/plain.h). The numbers of the two together must still make sense, for example `FightUntil` below `FightFrom`: the test of the pack says which do not.

A key that brings the next eye ends what the last one does, and the next one begins anew with its own numbers. An effect of the power goes on from the stare of its eye, and goes back at the pace of that eye.

A file is named once, with all the eyes that have it, and there is room for 32 characters beside that of the pack. A line that names an eye that the pack does not have, gives an eye two characters, or names a file that is not there, stops the build with a sentence that says which.

`eye_characters_test_<name>` is built for the pack: it looks at the numbers of every character, and presses the key in the middle of a blink, a fight, a glare and the power. A build that names one character in place of the pack's, `-DEYES_CHARACTER=<name>`, leaves the eyes of `EYES_CHARACTERS` as they are. Only in the watch as it comes all eyes get it.

**What it costs.** A pack with one character has its numbers written into the code: nothing is paid. A pack with characters for single eyes, as the watch as it comes, reads them from memory: 480 bytes of the firmware for each character and 33 for its list of effects, 4 bytes in the life and 8 in each effect that is a value with keys, and other code in the life than in the last measuring run of the watch as it comes. It asks nothing more of the drawing by that: only what an eye does more often, or for longer, does.

## What the test asks

`tests/eye_pack_test.cpp` is built once for every pack. It fails when a pack is not whole:

- It names no eye, or one eye twice.
- An eye whose character has no list of effects can show fewer than two of `EYES_EFFECTS`. With one it shows that one at every tap, and with none nothing. An effect that only closes the power, such as `Negative` or `Blood`, does not count, as it never comes first.
- A character has an effect on its list that `EYES_EFFECTS` does not name, or an eye can show nothing of the list of its character. A list with one effect is right: the character has chosen it.
- A character has a change on its list `Changes` that `EYES_CHANGES` does not name.
- An effect or a change asks for a kind or a tag that the pack does not list.
- A key does not lead to the next eye, or a change does not come to rest.
- An eye that lives, is shaken and is tapped lights a pixel outside the round screen, is dark while it is open, or gives a picture that the panel would not show as it was drawn.

Four more tests are built for it. `eye_change_test_<name>` compares every fast change between two of its eyes with the exact outlines: it finds a shape that goes too far beyond the rim. `effect_effects_test_<name>` looks at what the dice pick from its effects. `eye_styles_test_<name>` looks at the styles of its eyes, and `eye_characters_test_<name>` at their characters: see [A style for single eyes](#a-style-for-single-eyes) and [A character for single eyes](#a-character-for-single-eyes).

The first test also tells what a pack carries for nothing, and does not fail for it: an effect that none of its eyes shows, and changes that no two of them get. Take those out of the lists. And it says if `EYES_CHANGES` names no change that two of its eyes may have, because one of them [does not turn](../changes/README.md#changes-for-an-eye-that-does-not-turn). That line begins with `NOTICE`, and `tools/check.py tests` shows it at its end.

Two mistakes are found before the test runs. `EYES_FIRST` names an eye that `EYES_ORDER` does not have: the compiler says so. `EYES_ORDER` names an eye that is not drawn: the compiler stops in `packs/eye_designs.cpp`, at the line of the list, and `tools/eyes/bake_eyes.py --check` names the pack and the eye.

## The sheet of an eye

`eye_sheet_pack_<name>` prints what each eye of a pack does in this build: the files of its character and its style, how often it glances, stares and glows, which effects its power shows and how often, what shaking does, what a finger does (it turns the pattern, the eye looks at it, is pushed by it, or takes no notice of it), and the change to the next eye. It also says how far the iris goes in a look, and while the watch is shaken weakly and hard, in pixels of the watch and in hundredths of the opening of the eye. In a fight 25 hundredths are hardly seen, 35 are. The numbers come from the build and not from the files, so a number that you left out is there too. The program is built with the others. With the name of an eye it prints that one alone.

After the sheets it says what it has found, one line each:

| The line begins with | It means |
| --- | --- |
| `refused:` | The pack is not finished. An eye has no character or no style, because the pack names none and neither does the eye; nobody has said `OnShake` for an eye, a character names an effect or a change that the pack does not build, an eye does what its character says it [never does](../README.md#what-it-never-does), or two characters are the same in every number and have the same effects. |
| `left out:` | Nobody has said this number, or this list of effects, so the eye has the engine's. The line has the C++ that says it: copy it into the file, and change the value if the eye is another one. A number that counts for nothing in this character is not named: how long a stare lasts, for an eye that never stares. A character for a single eye that says a part of what shaking does is told here what it has from the character of its pack, and a fight that is hardly seen is named too. |
| `shared:` | Several eyes have one character, or have different ones with the same signature, which is the first name on the list `Effects`. If one of them is somebody else, it needs its own. |

The tests ask every pack for `OnShake`: `eye_sheet_pack_<name> shaken` says which character does not name it. Without that line an eye does not fight, whatever else its file says of a fight.

A character without a pack has a sheet too: build `eye_sheet` with `-DEYES_CHARACTER=<name>`, as [Make a character](../README.md#make-a-character) says, and name one eye.

`python3 tools/check.py sheets` builds and asks the sheets of all packs, and fails if one is refused. It also finds two packs that have the same character under two names. It is a part of the check of every pull request.

## Heavy scenes at 30

The panel shows 59 pictures in a second, and each may cost 16.8 ms. If a pack asks for more, some pictures come late, and the eye stutters. An even 30 looks better than that:

```c++
#define EYES_AT_30 Heavy
```

| The word | What has 30 pictures in a second | For which pack |
| --- | --- | --- |
| `Never`, or no line | Nothing | One that is in time |
| `Heavy` | The power, a fight up to the end of its glare, and a light that the eye lights by itself: each as a whole, until its last light is gone. The calm eye keeps 59, also under a finger | One that is late only there, as most with a skin are |
| `Always` | All that the eye does | One whose calm eye costs more than 16.8 ms already |

- The movement is as fast as before: each picture goes on by two refreshes.
- On the computer such scenes are even and whole up to 31 ms for a picture. A watch has shown pictures of up to 23.7 ms at this pace in time. More is not measured.
- The first picture of a scene that nobody could foresee, a fight for example, still comes at the pace before it. A blink that is shut for a single refresh may fall between two pictures.
- The word is for all eyes of a pack. The previews, the films and the living page always show 59.
- A spin into another eye goes by its own cost, whatever the word is, but for `Always`: two pictures that are too heavy, and the rest of it runs at 30.

First make the eye cheaper, and then use the word. It does not make a picture cheaper, and a glow at 59 is smoother.

### An eye at an even 30

Some eyes are late also when they are calm, and the others of their pack are not. Such an eye says it in its own style:

```c++
inline constexpr bool Even30 = true;  // In styles/<name>.h: 30 pictures a second in all that this eye does.
```

- It has this pace from its first picture to its last, whatever `EYES_AT_30` is, and never changes it. Its look, its blink and its answer to a finger are at 30 too. The other eyes keep their pace.
- Between it and an eye at 59 the pace changes once: at the beginning of a change to it, and at the end of a change from it.
- `muzan` has it, for the wide shade on his skin. In calm pictures that had 59 a second, a watch showed 58 one refresh late in five scenes. They took 17.2 to 18.4 ms, and a refresh takes 16.8. At the even 30 none was late, and each could have borne 4 ms more work or more.
- The cost sheet names an eye that may need it: one with more painted pixels in a calm picture than any that a watch has drawn in time. Say it only when a watch has shown late pictures in calm scenes, or the eye is as heavy as `muzan`.

## Measured, or not

The test cannot say whether the pictures of a pack are ready in time. A refresh of the panel is 16.8 ms, and the heaviest pictures of the watch as it comes cost about that much. A larger iris, more outlines or more light can be too much, and then the eye stutters.

- The cost sheet says what to expect: `eye_cost_pack_<name>` sets what the pack asks of the drawing, and of the fast memory, beside the watch as it comes. [What a part costs](../README.md#what-a-part-costs) says how to read it.
- Only a watch can say it: [On the watch](../README.md#on-the-watch). Build the measuring firmware with the pack, `idf.py -B build/<name>_measure -DIDF_TARGET=esp32s3 -DEYES_PACK=<name> -DSTOPWATCH_EYES_PROFILE=ON build`, and read how many pictures were late, what the `ROOM` lines say, and what the line of the fast memory says.

The measuring firmware plays the scenes of the power with the eyes of the pack, under their own names, and asks an eye only for the effects that it shows. A pack with at most four eyes is measured in each of them. A pack with more is measured in the eyes that its line `EYES_MEASURED` names, or in its first and its last eye without that line.

If the eyes of such a larger pack have several styles (`EYES_STYLES`), it is measured in one eye of each style instead, that of the pack among them: a line along the lids or a skin costs time in every picture, and only an eye that has it can show that. Of each style it is the eye that `EYES_MEASURED` names, or else the eye with the most outlines, and the first of them if several have as many. The outlines are only a guess at which eye is the heaviest to draw. The `SCENES` line of the log names the eyes that were measured and the style of each, by its file:

```text
SCENES in 3 of 27 eyes: 佐助 · 永恒 (style round), 宇智波鼬 (style eye_skinned), 宇智波佐助 (style eye_all_skin)
```

Each style more is one more eye, with a scene for each effect that it can show and one for the fight, so with three styles and many effects a run can take longer than the 300 seconds that it may. Then measure a part, as below, that has an eye of each style.

The README of a pack says which of the two it has: **measured**, with the result, the day and the commit, or **not measured**, with what its cost sheet tells.

Measured means one run of the measuring firmware on one watch. It lets the eyes rest and turn, presses the keys through all of them, and plays each power and a fight. For each scene it counts the pictures that were late or torn, and says what the heaviest ones cost. **Cost of the heaviest picture** is what that picture took of its refresh of 16.8 ms. A picture may cost a little more than a refresh and not be late: the next one begins that much later, and only a row of such pictures makes one late. [On the watch](../README.md#on-the-watch) says how to read that, and how a run tells the room that a scene has left. Another run throws other dice, and its times differ by a few tenths of a millisecond: so a pack whose heaviest pictures cost a refresh is in time, and has nothing to give away.

### A pack that is too large for one run

A run on the watch may take 300 seconds. About 30 of them go to the free runs and the keys (2.5 more for each eye beyond the fourth), and each scene takes about 11: an effect that an eye can show, or a fight. The fight of the first eye and each of its effects that glow count three times: `glow`, `cero`, `chakra_surge` and `twinkle`. So a pack whose four eyes show four effects each, 24 scenes, needs all of it: the run of `byakugan` was cut before its end. Measure such a pack in two runs, each with a build of its own:

```bash
idf.py -B build/byakugan_measure_1_2 -DIDF_TARGET=esp32s3 -DEYES_PACK=byakugan -DSTOPWATCH_EYES_PROFILE=ON -DSTOPWATCH_EYES_PROFILE_TO=2 build
idf.py -B build/byakugan_measure_3_4 -DIDF_TARGET=esp32s3 -DEYES_PACK=byakugan -DSTOPWATCH_EYES_PROFILE=ON -DSTOPWATCH_EYES_PROFILE_FROM=3 build
```

`STOPWATCH_EYES_PROFILE_FROM` is the first eye that is measured and `STOPWATCH_EYES_PROFILE_TO` the last one, by their places in `EYES_ORDER`, where the first is 1. One without the other goes from the first eye, or to the last. A number that the pack does not have stops the build. The first eye has the most scenes, so split a pack of four after its second. A part with at most four eyes is measured in each of them. A larger one is chosen from as a whole pack is: in one eye of each style that its own eyes have, or, if they have one style, in the eyes of `EYES_MEASURED` that lie in it, or in its first and its last eye.

The log of a part begins with a `PART` line, which says which eyes of how many are measured, and its `STACK` and `ALL` lines end with the same numbers. A log without them is that of a whole pack. To join the logs of all parts:

- `POWER`, and the lines below it (`PARTS`, `ROOM`, `MOST`, `NEAR`, `ODD`), belong to one scene of one eye. Put the logs one after the other: together they have each scene of a whole run, as often as there. A pack with more than four eyes is chosen from anew in each part, so there they can have more scenes than a whole run.
- `PRESS`: the keys go from the first eye of the part to the one behind its last, and back. So together the parts have each change of the pack once in each direction. The numbers begin anew in each log. The sixteen quick keys after that and the two free runs (`RUN`) are in every log, from the first eye of its part.
- `ALL` sums up the keys and not the scenes. Add `frames`, `torn`, `late` and `slow`, and take the larger `max`. For an average, weigh each log by its `frames`. The quick keys count once for each part.
- `STACK`: take the smallest number. The line of the fast memory is written before the first picture, and its tables are the same for every eye: it is no sum, and must say the same in every log.

A scene is measured in a part as in a whole run. Before each one the eye rests, and it begins its life anew when a key or a finger has brought it. This is also so for the first scene of a run: the free run and the quick keys come before it in every log, and its first picture counts. What differs are the dice, as between any two runs: the look goes elsewhere, and an effect takes a little more or less time.

## In a pull request

A pack is yours: its folder, and its line in the table above. Leave [`uchiha/`](uchiha) as it is. That pack is the watch that everybody gets. No other pack takes anything from it: what a pack leaves out is in [`left_out.h`](left_out.h).
