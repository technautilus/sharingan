# The effects of the power

When you tap the eye, and now and then by itself, it looks straight at you and shows its power. What it shows is one **effect**, picked by chance: it never shows the same one first twice in a row if it can show another, and one time in four a second one follows when the first is over.

Each effect is one file in this folder. [The guide of the app](../README.md#effects-of-the-power) explains how they work and how to add one.

## On the watch

| Effect | What you see | Which eyes |
| --- | --- | --- |
| `turn` | The pattern turns once around by itself, fast at first and then slower and slower. | All with shapes. In the Rinnegan it comes only together with `ring_push`. |
| `afterimage` | The pattern is seen twice for a moment, and the two flow together again. | All with shapes, but not the Rinnegan |
| `ring_push` | The rings draw together slowly, and are pushed out at once. | The Rinnegan |
| `glow` | The iris shines, and a halo of light lies around it. | All |
| `negative` | The whole picture becomes its negative for a moment, from the pupil outward. Only at the end of another effect, one time in six. | All |
| `blood` | Blood wells up at the lower lid and runs down in two streaks. Only at the end of another effect, one time in four. | Itachi's, and the two of Sasuke with Amaterasu |

All of these were made by Yunho Ding.

## To choose from

These three are in this folder, but the watch does not show them until you say so: see [Choose your effects](#choose-your-effects).

### `heartbeat`

<img src="../../../../docs/images/heartbeat.gif" width="260" alt="Three tomoe: the iris thumps twice, a strong beat and a weaker one, pauses, and does it again">

The eye beats like a heart that you hear in the silence. The whole iris thumps towards you, its pattern is driven outward and its pupil widens; a weaker thump comes right behind, then a pause, and the next beat. It beats two or three times, never quite evenly, and a strong eye has a slow heart. In the Rinnegan each thump runs through all the rings.

- **Which eyes:** all
- **To have it:** name `Heartbeat` in the list of a pack, as below
- **Its file:** [`heartbeat.h`](heartbeat.h), with all its numbers
- **Made by:** Yunho Ding, with Claude

### `clench`

<img src="../../../../docs/images/clench.gif" width="260" alt="Itachi's eye: the iris shrinks until it stands small in the white, trembles, and springs open again">

The eye clenches with rage. Its iris shrinks until it stands small in the white, and trembles, harder and harder. Then it gives way: the iris springs open, larger than it was, and quivers until it is calm again. The stronger the eye, the longer it holds out, and it is never quite as long as the last time.

- **Which eyes:** all but the Rinnegan, which have no white around their iris
- **To have it:** name `Clench` in the list of a pack, as below
- **Its file:** [`clench.h`](clench.h), with all its numbers
- **Made by:** Yunho Ding, with Claude

### `ring_wave`

<img src="../../../../docs/images/ring_wave.gif" width="260" alt="Three tomoe on a thin ring: they draw together slowly around the pupil, then are driven outwards three times, each time less, and settle; the rim of the iris stands still">

The rings of the iris draw together slowly around the pupil, like a breath that is taken. Then they are driven out in three pushes, one close behind the other and each weaker than the last, like rings on water, and settle. All of it lies inside the iris: its rim and the white stand still. It is made for an eye with rings and a white. In the Rinnegan, `ring_push` is the stronger one: it brings the whole eye nearer.

- **Which eyes:** all. Shapes move as the rings do.
- **To have it:** name `RingWave` in the list of a pack, as below
- **Its file:** [`ring_wave.h`](ring_wave.h), with all its numbers
- **Made by:** Yunho Ding, with Claude

## Choose your effects

The effects of a watch are one line of its [pack](../packs/README.md). This is the watch as it comes, in [`packs/uchiha/pack.h`](../packs/uchiha/pack.h):

```cpp
#define EYES_EFFECTS Turn, Afterimage, RingPush, Glow, Negative, Blood
```

For other effects, make a pack of your own. One line is enough, in `packs/mine/pack.h`: what a pack does not say is as in the watch as it comes. Write the class of an effect at the end to have it too, or leave one out that you do not like:

```cpp
#define EYES_EFFECTS Turn, Afterimage, RingPush, Glow, Negative, Blood, Heartbeat, Clench
```

Then build with your pack, in a folder of its own: `idf.py -B build/mine -DIDF_TARGET=esp32s3 -DEYES_PACK=mine build`. Leave at least two that every eye can show by themselves, or an eye shows the same one every time. The Rinnegan can show `ring_push`, `glow`, `heartbeat` and `ring_wave`; the other eyes can show `turn`, `afterimage`, `glow`, `heartbeat`, `clench` and `ring_wave`.

The more effects there are, the less often each of them comes. So often one use of the power begins with each:

| | As the watch comes | With `Heartbeat, Clench` |
| --- | --- | --- |
| The eyes with tomoe and the Mangekyo | `turn`, `afterimage` and `glow`: 1 in 3 each | those three, `heartbeat` and `clench`: 1 in 5 each |
| The Rinnegan | `ring_push` and `glow`, in turns | `ring_push`, `glow` and `heartbeat`: 1 in 3 each |

To see one alone on the computer, also one that no pack names yet:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
build/eyes_preview/gaze_preview_all_effects effect build/out.rgb itachi clench
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif    # with ImageMagick
```
