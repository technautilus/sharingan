# chainsaw: the eye of Makima

![Makima's eye: a gold iris with two rings of red around a small dark pupil, between calm lids under a dark band, in light skin, looking about and blinking](../../../../../docs/images/patterns/makima.gif)

The eye of Makima in *Chainsaw Man*: a small dark pupil, two rings of red in a gold iris, and a dark outline. The lids are long and calm, and the upper one lies over the top of the iris, so the eye gives nothing away.

A watch has one eye with this pack. It rests on you and hardly moves, blinks seldom and slowly, and neither a tap nor shaking startles it: the [profile](#profiles) says who she is. A key shows the same eye again.

## The skin and the line

Measured on 28 December 2026 in a close view of her in the anime, the fourth picture of [an article of Fiction Horizon](https://fictionhorizon.com/?p=319893), in radii of the iris. The upper line is a dark brown band, 0.38 to 0.43 wide towards the inner corner and 0.2 at the outer one, where it runs far out of the eye as one straight lash. Below there is hardly a line, only a few lashes as thin as a hair. The skin is the tone of the same still.

Here the band is 0.34 wide over the iris, and the lash leaves the eye by a quarter of a radius, because the round screen ends there. Below there is a line of 0.03. The still has the upper lid lower yet, over nearly half of the iris: here it hides a quarter, so that the pupil is seen. [The page of `kimetsu`](../kimetsu/README.md#the-skin-and-the-line) shows her with a smile, shut and worried.

## Profiles

Who this eye is, and how it should behave, in the form of [the page of the packs](../README.md). The sources were opened on 27 December 2026; they retell the series, and no episode was watched for this. A sentence that says *mine* is a conclusion of the maker and stands in no source.

**The pack does only a part of this yet.** The eye has her habits: how it blinks, where it looks, how it takes a tap, and that shaking does not move it. Her signature is not built, a finger does not make the rings draw in for as long as it stays, and a tap still shows the effects of the pack, which the profile calls wrong for her. [What is still missing](#what-is-still-missing) lists it.

### Makima, `makima`

| | |
| --- | --- |
| Who | A gentle superior with nothing gentle behind it: "a Machiavellian manipulator who desires above all else to control the world", who "uses her intimidating but gentle façade to hide her true nature". [1] She treats people as dogs. [1] |
| Signature | The grip. The rings draw in around the pupil in three even presses, each held; then she holds, and lets go slowly. Neither the lids nor the ball move, and there is no light. It stands for the ritual of episode 9: far away her enemies die "one by one" while she makes signs with her hands, with an "extremely stoic and calm demeanor". [2] |
| Turning | By itself: no. With its power: no. At a key: no. Her pattern is rings, so a turn could not be seen in it. |
| Habits | She rests on you for six to twelve seconds and longer, and is never the first to look away. Few blinks, slow and whole. Once in a minute or two the lower lid arches up a little, a third of a smile, and never as an answer to anything: the gentle face. That she blinks seldom is mine, from "usually quiet and stoic". [2] |
| A tap | Does not startle her. The lids do not move, and after half a second the grip comes, the same every time. |
| A finger | Her look goes with the finger, slowly, and does not let it go; the rings draw in a little for as long as it stays. She watches everybody: she is "using rats and crows to spy on enemies". [1] How the eye shows it is mine. |
| Shaking | Weakly and hard: unmoved, and one slow blink when it ends. Shot in episode 8, "she denies getting shot at all". [3] |
| Effects | The grip, and nothing else. |
| Never | `Glow`, `Afterimage`, `Negative`, `Heartbeat`: no source has her eyes shine, and a heartbeat shows a feeling. Surprise, wide lids, quick or double blinks, glances about, a glare, dizziness, an X. |
| Not known | How she blinks. A scene in which she is surprised, frightened or knocked down. |
| Not possible yet | The grip itself, as an effect of her own. Rings that close one after the other. The third of a smile. |

**Sources.** [1] [Makima](https://en.wikipedia.org/wiki/Makima), Wikipedia. [2] Episode 9 of the anime, as told by [Slashfilm](https://slashfilm.com/1129269/chainsaw-man-episode-9-finally-unleashes-makimas-power). [3] [List of Chainsaw Man episodes](https://en.wikipedia.org/wiki/List_of_Chainsaw_Man_episodes), Wikipedia.

## What is still missing

| | Today | Waits for |
| --- | --- | --- |
| The signature | Not built. A tap shows one of the three effects of the pack. | An effect of her own. |
| The effects that the profile calls wrong | `Glow`, `Heartbeat` and `Negative` are still the list of the pack. | The same. |
| A finger | Her look goes with the finger, but the rings draw in only at the press. | A number for a pattern that stays drawn in. |
| The third of a smile | Not there. | A gesture of the lids. |

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/makima.h`](../../styles/makima.h): long and low, with an upper lid that covers the top of the iris, a heavy line above and a light skin. The iris takes 46 % of the screen. |
| Its pace | `EYES_AT_30 Heavy`: the power and a light have 30 pictures a second, because the skin lights the whole screen. The calm eye has 59. |
| Its character | [`makima`](../../characters/makima.h), as the [profile](#profiles) says. |
| What its power shows | `Glow, Heartbeat, Negative`. The eye is colours alone, so it has no shape that could turn or be seen twice. |
| How one eye turns into another | `Bloom`, for a key that shows the same eye again: the lids open wide and the rings stand still. `Dilate` would open her pupil as in surprise, and `Kindle` take the light from her eye. Neither is hers. |
| The eyes | [`makima`](../../../../../tools/eyes/patterns/makima.py), which [the page of the eyes](../../../../../tools/eyes/patterns/README.md#eyes-of-other-series) describes. |

## What the watch cannot draw yet

- **Her lower lashes:** five or six short ones, each as thin as a hair, that stand free of the lid.
- **The fold above the lid,** a thin line, **and the shade of the fringe** over the eye.

## What is not certain

The number of rings is from a small picture and from what readers of the manga know of this eye: no close still of the anime was at hand to count them. If you have one, count, and correct [`makima.py`](../../../../../tools/eyes/patterns/makima.py).

## Build it

```bash
idf.py -B build/chainsaw -DIDF_TARGET=esp32s3 -DEYES_PACK=chainsaw build
idf.py -B build/chainsaw -p PORT flash
```

Without a watch: `build/eyes_preview/gaze_preview_pack_chainsaw film build/out.rgb makima 20`. [The page of the packs](../README.md#see-a-pack-without-a-watch) has the rest.

## Measured on the watch

**Not measured on a watch yet.** The firmware compiles with it without a warning, and its tests pass on the computer. Its cost sheet, `build/eyes_preview/eye_cost_pack_chainsaw`, says what to look at there. The skin lights the whole screen, 170,580 pixels, 90 % more than the heaviest measured picture of the watch as it comes. The line has up to 16,255 pixels. No more than 72,194 pixels are filled with colour, 20 % less than in that picture. It draws no outline at all. Its tables take 6,486 bytes more of the fast memory, of which the watch has 28,463 left, and the code of the line and the skin takes about 6.5 KB more. [Measured, or not](../README.md#measured-or-not) says how a watch is asked.

## Where the design comes from

The name and the design belong to *Chainsaw Man* by Tatsuki Fujimoto. This is a fan project. It is not affiliated with, or endorsed by, the rights holders. The eye was drawn for this app, and no picture of the series is in the repository.

## In the list of the README

| Eye | Chainsaw Man | 电锯人 | チェンソーマン |
| --- | --- | --- | --- |
| The pack | Chainsaw | 电锯人 | チェンソーマン |
| `makima` | Makima | 玛奇玛 | マキマ |

## On the living page

The [living page](https://yunho7687.github.io/irisling/) says under an eye who it is, with these sentences. They say only what the eye does today, and [the page of the example](../example/README.md#on-the-living-page) says what the lines are.

| Eye | | English | Chinese | Japanese |
| --- | --- | --- | --- | --- |
| `makima` | Signature | It rests on you for six to twelve seconds, blinks slowly, and hardly ever looks aside. | 它注视你六到十二秒，慢慢眨眼，几乎不看别处。 | 六秒から十二秒あなたを見つめ、ゆっくりまばたきし、ほとんど目をそらしません。 |
| | Never | Uses its power without a tap. | 没有被点到就发动力量。 | タップされていないのに力を使うこと。 |
| | Shaken | Nothing moves it, however hard you shake. When it is over, it blinks once, slowly. | 无论摇得多用力，它都不动。摇晃停下后，慢慢眨一次眼。 | どれだけ強く揺さぶっても動きません。収まると、一度ゆっくりまばたきします。 |

## Made by

Yunho Ding, with Claude. MIT licence.
