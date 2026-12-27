# The characters of the eye

A character is how the eye behaves: how often it blinks and how, where it looks when nobody touches it, how it takes a tap, and what it does when the watch is shaken. It changes nothing in the eyes themselves, and nothing in what the keys, a finger, a tap and shaking do. One character is built into the firmware, or one for each eye.

| Name | What it is like | Shuts, in a minute | Looks aside, in a minute | Made by |
| --- | --- | --- | --- | --- |
| `uchiha` | **The one that the watch has.** It rests on you, calm and sure of itself, and now and then does something sudden. | 11 times | 7 times | Yunho Ding |
| `restless` | The example: it blinks often, glances about, and never rests on you for long. | 19 times | 19 times | Yunho Ding |
| `still` | The example of one that says only what it changes: it rests on you and hardly moves. | 10 times | 1 time | Yunho Ding, with Claude |
| [`sleepy`](#sleepy) | Its lids sink again and again, and it has to be woken. | 4 times, slowly, and 10 times half way | 5 times, slowly | Yunho Ding, with Claude |
| [`veteran`](#veteran) | It is on you and does not let go. | 7 times, fast | 3 times | Yunho Ding, with Claude |
| [`curious`](#curious) | It has to look at everything. | 15 times, and 12 times half way | 17 times | Yunho Ding, with Claude |

The numbers are means of eighty minutes in which nobody touches the eye. Chance decides, so no two minutes are the same. `gaze_preview count` counts them: see [Make a character](../README.md#make-a-character).

Two are the habits of characters of Bleach: `ulquiorra`, whom nothing surprises, and `hollow_ichigo`, who cannot wait. They come with the packs [`espada`](../packs/espada/README.md) and [`hollow`](../packs/hollow/README.md).

One more character, `hyuga`, comes with the [pack](../packs/byakugan/README.md) `byakugan`: calm, with a long gaze and a sudden stare, and it hardly ever looks aside.

`naruto`, who never sits still and glares longer than others, comes with the four eyes of [its pack](../packs/naruto/README.md): he shuts 17 times in a minute and looks aside 7 times.

`orochimaru`, a snake that waits and hardly blinks, comes with [the pack of its name](../packs/orochimaru/README.md).

`hawk`, who sits on you without a blink for a long time and blinks very fast, comes with the pack [`grandline`](../packs/grandline/README.md).

Ten more are for single eyes of the pack `uchiha`: [see below](#for-the-eyes-of-the-pack-uchiha).

Each character is one file of numbers in this folder. What acts them out belongs to the engine: [`engine/model/life.h`](../engine/model/life.h).

## Whose habits

A character of this folder belongs to somebody, or was made as an example. For an eye of a series, do not choose the one that comes near: write one from [the profile](../packs/README.md#the-profile-of-an-eye) of that eye. [What suits whom](../../../../docs/DEVELOPMENT.md#what-suits-whom) says for ten kinds of characters which numbers to begin with.

### Quiet values

A number that a file leaves out is that of the Uchiha today: their glances, their stare, the light in their glare. A fallback that belongs to nobody is [in work](https://github.com/yunho7687/irisling/issues/9). Until then, a character of which some habits are not known says these five, and its page lists them as open:

```c++
inline constexpr int GlanceOf    = 8;     // It hardly looks aside,
inline constexpr int AwayOf      = 0;     // never loses interest,
inline constexpr int StareOf     = 0;     // and never stares, or uses its power, by itself.
inline constexpr int EmberOf     = 0;     // It never glows by itself,
inline constexpr float GlareGlow = 0.0f;  // and its glare after shaking has no light.
```

With these alone it shuts 14 times in a minute and looks aside 2 times, and the test of a character passes.

## Choose one

Name it when you build, here `sleepy`. Give that build a folder of its own, so that your usual build stays what it is:

```bash
idf.py -B build/sleepy -DIDF_TARGET=esp32s3 -DEYES_CHARACTER=sleepy build
idf.py -B build/sleepy -p PORT flash
```

The folder keeps the name until it is given another one, and `-DEYES_CHARACTER=` with nothing behind it takes it back. A [pack](../packs/README.md) can name a character too, with a style, the eyes and all else that a watch has.

[Make a character](../README.md#make-a-character) says how to make your own, and how to look at one without a watch. When you add one, give it a line in the table and a part of its own below.

## For single eyes

A [pack](../packs/README.md#a-character-for-single-eyes) has one character for its eyes, and may give single eyes another one: `#define EYES_CHARACTERS (still, sarada), (veteran, madara)`. Any character of this folder can be named there.

A file that is made for single eyes says only what it changes. [`still.h`](still.h) has five numbers and a list of one effect: the eye hardly ever looks aside, rests on you for longer, and makes smaller tiny jumps, and its power only glows. Its blinks and its fight are those of its pack. A number that such a file leaves out is that of the character of the pack; one that the pack leaves out too is that of the watch as it comes. Built alone, as `-DEYES_CHARACTER=still`, it is the character of the watch, more at rest.

## For the eyes of the pack `uchiha`

Ten characters, each for one eye. Each file says only what differs from [`uchiha.h`](uchiha.h), and which effects are its own.

**No pack of the watch names them yet**: all eyes of the pack [`uchiha`](../packs/uchiha/README.md) still have the character `uchiha`. The pack [`own_people`](../../../../tests/packs/own_people/pack.h) of the tests gives them to their eyes. None of them is measured on a watch.

| Name | Eye | What it is like | Shuts, in a minute | Looks aside, in a minute | Its effects |
| --- | --- | --- | --- | --- | --- |
| `itachi` | `itachi` | Rests on you for long. A lid that sinks a little now and then. His lids do not move for his power. | 6 times, slowly | Less than once | `Turn`; every second time `Negative` after it, seldom `Blood` |
| `sasuke_boy` | `one_tomoe` | Frightened: blinks fast and looks everywhere. A tap startles him, and so does the weakest shaking. | 28 times, and 5 times half way | 16 times | `Turn`, `Glow` |
| `sasuke_team` | `two_tomoe` | Alert: quick blinks, short looks, always back to you. | 16 times, fast | 7 times | `Turn`, `Glow` |
| `sasuke_leaving` | `three_tomoe` | Angry and sure: a tap narrows his lids, and the power is there at once. | 13 times, fast | 2 times, far | `Turn`, `Afterimage`, `Glow` |
| `sasuke_eternal` | `sasuke_eternal` | Quiet and exact. A steady stare before the power, and few, exact jumps when he fights. | 9 times | 2 times | `Afterimage`, `Turn`; seldom `Blood` after them |
| `shisui` | `shisui` | Open and steady. A look aside is there and back in a tenth of a second or two. His power is one very slow turn. | 13 times, softly | 3 times, very fast | `Turn`, `Afterimage` |
| `kakashi` | `obito_kakashi` | Distant: slow blinks, many of them only half, and a look that drifts away. Shaking does not reach him. | 4 times, slowly, and 2 times half way | 4 times, slowly | `Afterimage`, `Turn` |
| `madara` | `madara_eternal` | Takes his time. For his power the lids rise slowly, and the eye comes nearer. After a fight he glows for long. | 7 times, slowly | 2 times, slowly | `Glow`, `Turn` |
| `nagato` | `nagato` | Weary: hardly any movement. For a while after his power a tap finds none. | 4 times, slowly | Less than once, and for long | `RingPush`, `Glow` |
| `kaguya` | `kaguya` | Not human: the lids go down and come up slowly, and the look glides. | 3 times, very slowly | Once, for long | `Glow` |

![Ten rows of nine pictures, one row for each eye in the order of the table, from the tap to the end of the power](../../../../docs/images/characters-uchiha.png)

*Each eye after a tap, in the order of the table, about six seconds from left to right.*

[The profiles of the pack](../packs/uchiha/README.md) say why each of them is like that, with the sources. What the files cannot say yet:

- **The power of its own.** Kamui is a change between two eyes and not an effect, so `kakashi` has `Afterimage` and `Turn` in its place. Shisui turns once around instead of half a step of his star. Kaguya has no wave through the rings, and Madara no heavy push.
- **A blink before the power every time.** Now it comes in one use of four. Shisui sinks his lids a little instead, as the sign that the tap was taken.
- **A fight without a glare.** Every fight ends with narrowed lids and a blink. Itachi, Sasuke with the eternal eye and Shisui have it as short as it can be, about a second, and Itachi and Shisui without a light.
- **An eye that nothing moves.** `kakashi`, `nagato` and `kaguya` fight only at the hardest shaking that the watch can tell.
- **How the lids stand at rest.** That is a matter of the [style](../styles/README.md). So the lids of Kakashi do not stand half down here.
- **Up or down.** Kaguya looks aside to any side, and not up.

## sleepy

<img src="../../../../docs/images/character-sleepy.gif" width="220" alt="The upper lid sinks half over the pupil, hangs there and comes up slowly, while the look drifts aside">

The upper lid sinks over half of the eye, hangs there for a moment and comes up slowly; now and then the eye shuts, as if it had dropped off, and stays shut for a second. The look drifts away and takes its time to come back. Tap it, and it uses its power like every eye, but it may need a long blink first, is slower about it, and is tired afterwards.

## veteran

<img src="../../../../docs/images/character-veteran.gif" width="220" alt="The eye looks straight out and hardly moves, checks a corner in an instant, and narrows its lids to a glare with a faint light">

It looks at you and hardly moves, often for ten seconds at a time, and its blinks are so fast that you may miss them. Now and then it checks a corner, all the way and back at once, or narrows at you, sometimes with a light in the eye. It never tears its lids open, not for its power either; and when you stop shaking the watch, it glares at you for longer than the others, and brighter.

## curious

<img src="../../../../docs/images/character-curious.gif" width="220" alt="The eye glances to one side and the other, near and far, and blinks now fast, now only half way">

It peeks to the left and to the right, near or as far as the corner, for an instant or for longer, and it is not still while it looks at you either. Its blinks are fast, slow, half or double. A tap surprises it: nearly every second time its lids fly up, the widest in the eyes with tomoe.

---

The pictures of `sleepy`, `veteran` and `curious` show the eye with three tomoe, left alone, at real speed. They are not filmed: the preview tool draws them with the code of the watch. The shape of the tomoe is from a drawing under CC BY-SA 3.0, and so are these pictures. The shapes in the picture of the ten characters have the licences that are named for each eye: see [CREDITS.md](../CREDITS.md).
