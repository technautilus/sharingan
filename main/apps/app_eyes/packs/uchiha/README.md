# uchiha: Sharingan, the watch as it comes

<p align="center"><img src="../../../../../docs/images/alive.gif" width="300" alt="Itachi's eye on the round screen: it blinks for the first time, glances aside, opens wide, turns its pattern once around, is seen twice for a moment and calms down again"></p>

The eyes of the Uchiha and the Rinnegan: 27 eyes of the series, from the first tomoe to the eye of Kaguya, in a long, low, slanted eye that rests on you, calm and sure of itself. This is the pack of every build that names no other, and [the README of the repository](../../../../../README.md) shows all that it does.

![All 27 eyes with their names](../../../../../docs/images/eyes.png)

## What it names

| | |
| --- | --- |
| The shape of the eye | [`uchiha`](../../styles/README.md): measured from a picture of Itachi's eye. |
| Its character | [`uchiha`](../../characters/README.md): it rests on you, and now and then does something sudden. |
| What its power shows | `Turn, Afterimage, RingPush, Glow, Negative, Blood`: [the effects](../../effects/README.md). |
| How one eye turns into another | `Ripples, Tomoe, Awakening, Eternal, Rings`: [the changes](../../changes/README.md). |
| The eyes | [The 27 eyes of the series](../../../../../tools/eyes/patterns/README.md#the-eyes-of-the-series), and the watch begins with the first tomoe. |

Every other pack takes from [`pack.h`](pack.h) what it leaves out. So a line that changes here changes all of them, and the watch of everybody: please open an issue first.

## Build it

```bash
idf.py -DIDF_TARGET=esp32s3 build
idf.py -p PORT flash
```

In a build folder that was given another pack, `-DEYES_PACK=uchiha` goes back to this one.

## Measured on the watch

**Yes.** In the measuring run of the firmware no picture of this pack is late. Its heaviest pictures cost about as much as a refresh of 16.8 ms, and one may cost a little more without being late: [On the watch](../../README.md#on-the-watch) says why, and how such a run tells the room that is left. [`tests/cost_measured.txt`](../../../../../tests/cost_measured.txt) holds what the drawing was asked for in that run, and `eye_cost_test` fails when this pack comes to ask for more: [What a part costs](../../README.md#what-a-part-costs).

## Made by

Yunho Ding. MIT licence. The shapes of some eyes come from drawings on Wikimedia Commons under CC BY-SA 3.0: [CREDITS.md](../../CREDITS.md) names them and their authors.
