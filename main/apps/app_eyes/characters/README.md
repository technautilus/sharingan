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

Four come with the pack [`kimetsu`](../packs/kimetsu/README.md), one for each of its eyes: `tanjiro`, who rests on you and comes back to you after every glance; `nezuko`, who drifts off, blinks slowly and often only half, is torn awake by a tap, and is rocked to sleep when the watch is shaken weakly; `rengoku`, who looks straight ahead, jumps far aside and back, and fights at the lightest shaking; and `muzan`, who looks past you and comes back to you like a clock, is not moved by shaking, and shuts the eye when it is hard.

`makima`, who rests on you without end, blinks seldom and slowly, and is moved by neither a tap nor shaking, comes with the pack [`chainsaw`](../packs/chainsaw/README.md).

These five say what the power costs an eye in four equal lines: they are no Uchiha, and pay the same whatever kind the table takes their eye for.

<img src="../../../../docs/images/character-kimetsu-chainsaw.gif" width="775" alt="Five eyes side by side. Tapped, the first opens wide, the lids of the second fly up, the third shines, the fourth narrows its lids and the fifth does not move">

*From the left `tanjiro`, `nezuko`, `rengoku`, `muzan` and `makima`, each in its own eye, at the same seconds and at real speed. The bar below is white while the eyes are tapped. The light after the tap is the effect of their packs, not a trait of these characters.*

<img src="../../../../docs/images/character-kimetsu-chainsaw-shaken.gif" width="775" alt="The same five eyes, shaken weakly above and hard below. Above, the first and the third fight, the lids of the second sink until it sleeps, and the last two do not move. Below, the first turns into a white eye with a dot for half a second, the second fights and then sleeps, the third fights, the fourth is shut, and the fifth does not move">

*The same five, shaken for as long as the bar is white: above at 0.9 g, as a hand does it that is not in earnest, below at 3 g. [Make a character](../README.md#make-a-character) says which answers there are.*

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

The pictures of `sleepy`, `veteran` and `curious` show the eye with three tomoe, left alone, at real speed. They are not filmed: the preview tool draws them with the code of the watch. The shape of the tomoe is from a drawing under CC BY-SA 3.0, and so are these pictures: see [CREDITS.md](../CREDITS.md).
