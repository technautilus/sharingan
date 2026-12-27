# nova: Compass rose

![Four long rays and four shorter ones in a violet iris. The eye shines twice.](preview.gif)

A pale compass rose opens in a pink and violet iris. Four curved strokes frame the eight points. The star is part of the iris and follows the gaze.

## What it does

The [`curious` character](../../characters/curious.h) glances aside and blinks under the wide [`kimetsu` lids](../../styles/kimetsu.h). A tap starts either a sustained [`Glow`](../../effects/glow.h) or [`Twinkle`](../../effects/twinkle.h). In Twinkle a small glint dies down before a brighter one spreads the pattern towards the rim. The light and the pattern settle together. Turn the [drawing](../../../../../tools/eyes/patterns/nova.py) with a finger and it returns to the nearest upright position.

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

Not measured on either C152 or C152-V11. The cost tool counted 10,493 pictures on a computer. Each row gives a maximum, so the numbers can come from different pictures.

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

| Eye | Original designs | 原创设计 |
| --- | --- | --- |
| `nova` | Nova | 新星 |

## Made by

Original drawing and effect made with OpenAI Codex under the MIT licence. The preview uses the watch renderer. No third-party images, fonts or sounds are included.
