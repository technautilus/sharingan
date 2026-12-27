# nova: Compass rose

![Four long rays and four shorter ones in a violet iris. The eye shines twice.](preview.gif)

A pale compass rose opens in a pink and violet iris. Four curved strokes frame the eight points. The star is part of the iris and follows the gaze.

## What it does

The [`curious` character](../../characters/curious.h) glances aside and blinks under the wide [`kimetsu` lids](../../styles/kimetsu.h). A tap starts either a sustained [`Glow`](../../effects/glow.h) or [`Twinkle`](../../effects/twinkle.h). In Twinkle a small glint dies down before a brighter one spreads the pattern towards the rim. The light and the pattern settle together. The [drawing](../../../../../tools/eyes/patterns/nova.py) stands upright and does not turn: the eye looks at a finger.

## What is missing

The engine gives the whole iris one radial colour gradient. The points take their colour from that gradient. There are no separate white reflections or independently moving lights. A watch shows one eye.

## Build and preview

```bash
idf.py -B build/nova -DIDF_TARGET=esp32s3 -DEYES_PACK=nova build
```

Run these commands from the root of the repository to see the double glint on a computer.

```bash
cmake -S tools/eyes_preview -B build/preview -G Ninja
cmake --build build/preview --target gaze_preview_pack_nova eye_cost_pack_nova
build/preview/gaze_preview_pack_nova effect build/nova.rgb nova twinkle 1 7
build/preview/eye_cost_pack_nova
```

## Measured on the watch

Measured on 27 December 2026 on a C152, at commit 5c43dc3, in one run of the measuring firmware of 105 s. Not measured on a C152-V11. The run had seven scenes: Twinkle once, Glow and the fight three times each. No picture was late or torn in any of them. Every picture could have borne at least 2.50 ms more work, the least in the three scenes of Glow. The work of a picture was 7.8 to 8.4 ms on average and 12.3 ms at most. In the heaviest eye of the default the most was 12.8 to 14.7 ms, depending on the scene. 23,055 bytes of the fast memory were left, the largest piece 13,824 bytes, and no table lay outside it.

The cost tool counted 10,493 pictures on a computer. Each row gives a maximum, so the numbers can come from different pictures.

| Work | Nova | Default |
| --- | ---: | ---: |
| Strips sent in ten pictures | 215 | 205 |
| Lit rows | 322 | 297 |
| Lit pixels | 73,577 | 89,831 |
| Pixels filled with colour | 76,429 | 90,755 |
| Outlines drawn | 8 | 30 |
| Pixels dimmed by the lids | 17,629 | 9,837 |
| Pixels in the halo outside the lids | 19,568 | 14,032 |
| Pixels from the fast spin table | 49,732 | 30,100 |
| Tables in fast memory, bytes | 136,914 | 131,328 |

The largest increases are in lid shading, fast spin and the halo. The tables need 5,586 more bytes of fast memory. Only a run on a watch can tell whether the allocations fit and each picture arrives in time.

## In the list of the README

| Eye | Original designs | 原创设计 | オリジナル |
| --- | --- | --- | --- |
| The pack | Nova | 新星 | ノヴァ |
| `nova` | Nova | 新星 | ノヴァ |

## On the living page

The [living page](https://yunho7687.github.io/irisling/) says under an eye who it is, with these sentences. They say only what the eye does today, and [the page of the example](../example/README.md#on-the-living-page) says what the lines are.

| Eye | | English | Chinese | Japanese |
| --- | --- | --- | --- | --- |
| `nova` | Signature | It has to look at everything, and is back on you between two looks. With its power it glows, or twinkles: first faintly, then brightly. | 它什么都要看一看，看完一处就回到你身上。发动力量时，它会发光，或者闪两下：先弱后强。 | 何でも見ずにはいられず、そのたびにあなたへ戻ります。力を使うと、光り続けるか、二度きらめきます。一度目は弱く、二度目は強く光ります。 |
| | Never | Turns its pattern, by itself or under a finger. | 让花纹转动，无论是自己转，还是被手指拨转。 | 模様が回ること。ひとりでに回ることも、指で回ることもありません。 |
| | Shaken | It fights: its look jumps from point to point. Then it narrows its lids and glows. | 它会战斗：视线从一点跳到另一点。停下后，它眯起眼睛并发光。 | 戦い始め、視線が点から点へ跳びます。収まると目を細めて光ります。 |

## Made by

Original drawing and effect made with OpenAI Codex under the MIT licence. The preview uses the watch renderer. No third-party images, fonts or sounds are included.
