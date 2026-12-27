# example: a pack to copy

![A round eye with three black blades on a red iris: it blinks, glows after a tap, and spins into Sasuke's eye at a key](preview.gif)

The example of a pack, with every line that a pack can have. It is a small watch of three eyes in a rounder, wide-awake eye that never rests on you for long. It begins with the smallest eye of the repository, one blade three times around a pupil; the keys lead to the full Sharingan on one side and to Sasuke's eternal eye on the other. In the preview the eye is tapped and glows, and then a key is pressed.

[The page of the packs](../README.md#make-a-pack) says how to make your own from it.

## What it names

| Line of [`pack.h`](pack.h) | | |
| --- | --- | --- |
| `EYES_STYLE` | `round` | The example of a shape of the eye: [`styles/round.h`](../../styles/round.h). |
| `EYES_STYLES` | `(dark, sasuke_eternal)` | One eye with a shape of its own: [`styles/dark.h`](../../styles/dark.h) says that the ball is dark around the iris, and all else is `round`. |
| `EYES_CHARACTER` | `restless` | The example of a character: [`characters/restless.h`](../../characters/restless.h). |
| `EYES_CHARACTERS` | `(still, sasuke_eternal)` | One eye with a character of its own: [`characters/still.h`](../../characters/still.h) says that it hardly moves and that its power only glows, and all else is `restless`. |
| `EYES_EFFECTS` | `Turn, Glow` | The pattern turns once around, or the eye glows. |
| `EYES_CHANGES` | `Awakening, Rings` | `Awakening` between the Sharingan and each of the two others, `Rings` between those two. |
| `EYES_KINDS` | `tomoe, mangekyo, eternal` | The kinds of its three eyes, from the least to the greatest. |
| `EYES_TAGS` | `bleeds` | What an eye of it may carry: `sasuke_eternal` does. |
| `EYES_ORDER` | `three_tomoe, example, sasuke_eternal` | The eyes, in the order of the right key. |
| `EYES_FIRST` | `example` | The eye that the watch begins with. |

## Build it

```bash
idf.py -B build/example -DIDF_TARGET=esp32s3 -DEYES_PACK=example build
idf.py -B build/example -p PORT flash
```

Without a watch, and as the preview above was made:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
build/eyes_preview/gaze_preview_pack_example film build/out.rgb example 7.4 2 7 -1 -1 0.6 5.6 2.0    # a tap after 2.0 s, a key after 5.6 s
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif                             # with ImageMagick
```

`preview.gif` is that film from 1.3 s on, with every second picture and 96 colours, so that the file stays small.

## Measured on the watch

**No.** The firmware compiles with it, and its test passes; nobody has measured it on a watch. Its cost sheet, `build/eyes_preview/eye_cost_pack_example`, says what to look at there: the lids of the round eye dim 19,300 pixels in one picture, 96 % more than the heaviest measured picture of the watch as it comes, and its tables take 1,068 bytes more of the fast memory. [Measured, or not](../README.md#measured-or-not) says how a watch is asked.

## In the list of the README

The README lists the eyes of every pack but this one. It takes the series and the names of the eyes, in English, in Chinese and in Japanese, from a table like this on the page of the pack. The living page takes them from there too, and the name of the pack from the line *The pack*: that is what its button is called. A Chinese or a Japanese name may be left out: the English one is shown in that language then. Without the line *The pack* the button has the name of the folder.

| Eye | Example | 示例 | 見本 |
| --- | --- | --- | --- |
| The pack | Example | 示例 | 見本 |
| `three_tomoe` | Three tomoe | 三勾玉 | 三つ巴 |
| `example` | The blade | 刀刃 | 刃 |
| `sasuke_eternal` | Sasuke (Eternal) | 佐助（永恒） | うちはサスケ（永遠の万華鏡） |

## On the living page

The [living page](https://yunho7687.github.io/irisling/) says under an eye who it is. It takes the sentences from a table like this on the page of the pack. Each eye has the three lines, in the three languages, or none of them. The sentence behind *Never* names the thing itself, as the page puts the word in front of it. A line says only what the eye does today: `eye_sheet_pack_example` prints that. What the eye should do one day stands in [its profile](../README.md#the-profile-of-an-eye).

| Eye | | English | Chinese | Japanese |
| --- | --- | --- | --- | --- |
| `three_tomoe` | Signature | It looks about all the time. Its power turns the pattern once around, or the eye glows. | 总在四处看。发动瞳力时，花纹转一圈，或者眼睛发光。 | いつも周りを見回します。瞳力を使うと、模様が一回転するか、目が光ります。 |
| | Never | Looks at you for five seconds without a blink or a look aside. | 连续五秒注视你，不眨眼，也不看别处。 | まばたきもよそ見もせずに、五秒間あなたを見つめること。 |
| | Shaken | Light shaking is enough to make it fight: its look jumps from point to point. | 轻轻摇晃就足以让它战斗：视线从一点跳到另一点。 | 軽く揺さぶるだけで戦い始め、視線が点から点へ跳びます。 |
| `example` | Signature | One blade, three times around the pupil. It is as restless as the three tomoe, and its power is the same. | 一片刀刃，绕瞳孔重复三次。它和三勾玉一样坐不住，瞳力也相同。 | 一枚の刃が、瞳孔の周りに三つ並びます。三つ巴と同じく落ち着きがなく、瞳力も同じです。 |
| | Never | Looks at you for five seconds without a blink or a look aside. | 连续五秒注视你，不眨眼，也不看别处。 | まばたきもよそ見もせずに、五秒間あなたを見つめること。 |
| | Shaken | Light shaking is enough to make it fight: its look jumps from point to point. | 轻轻摇晃就足以让它战斗：视线从一点跳到另一点。 | 軽く揺さぶるだけで戦い始め、視線が点から点へ跳びます。 |
| `sasuke_eternal` | Signature | It mostly rests on you for four to nine seconds before it blinks, and hardly looks aside. Its power is a glow. | 多数时候注视你四到九秒才眨眼，几乎不看别处。它的瞳力是发光。 | たいてい、まばたきまで四秒から九秒あなたを見つめ、ほとんど目をそらしません。瞳力は光です。 |
| | Never | Loses interest in you, or turns its pattern with its power. | 对你失去兴趣，或者用瞳力转动花纹。 | あなたへの興味を失うこと。瞳力で模様を回すこと。 |
| | Shaken | Light shaking is enough to make it fight: its look jumps from point to point. | 轻轻摇晃就足以让它战斗：视线从一点跳到另一点。 | 軽く揺さぶるだけで戦い始め、視線が点から点へ跳びます。 |

## Made by

Yunho Ding, with Claude. MIT licence.
