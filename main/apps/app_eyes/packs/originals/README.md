# originals: the four eyes of this app

<p>
<img src="../../../../../docs/images/patterns/mikazuki.gif" width="180" alt="Four black crescent moons around a pupil on a red iris, first between the lids, then turning">
<img src="../../../../../docs/images/patterns/kakera.gif" width="180" alt="Five black splinters with straight edges around a pupil on a red iris, first between the lids, then turning">
<img src="../../../../../docs/images/patterns/juzu.gif" width="180" alt="Four large black beads in the gaps of a wide ring and four small ones on a thin ring, on a red iris, first between the lids, then turning">
<img src="../../../../../docs/images/patterns/shibori.gif" width="180" alt="Six bowed black blades around a red hexagon with a free pupil, first between the lids, then turning">
</p>

The four eyes that were designed and drawn for this app and belong to nobody in the series: Mikazuki, the crescent moons; Kakera, the splinters; Juzu, the prayer beads; and Shibori, the shutter. They look out between the lids of the series and behave like its eyes, and the keys go from one to the next. [The page of the eyes](../../../../../tools/eyes/patterns/README.md#new-designs) describes each.

## What it names

| | |
| --- | --- |
| The shape of the eye | Left out: that of the watch as it comes, `uchiha`. |
| Its character | Left out: that of the watch as it comes, `uchiha`. |
| What its power shows | `Turn, Afterimage, Glow, Negative`: the pattern turns once around, or is seen twice, or the eye glows, and now and then the picture is its negative for a moment. None of the four has rings to push, and none of them bleeds. |
| How one eye turns into another | `Rings`. The four are of one rank, so the change that takes every pair is the only one that they get. |
| The eyes | [`mikazuki`](../../../../../tools/eyes/patterns/mikazuki.py), [`kakera`](../../../../../tools/eyes/patterns/kakera.py), [`juzu`](../../../../../tools/eyes/patterns/juzu.py) and [`shibori`](../../../../../tools/eyes/patterns/shibori.py), in this order. |

## Build it

```bash
idf.py -B build/originals -DIDF_TARGET=esp32s3 -DEYES_PACK=originals build
idf.py -B build/originals -p PORT flash
```

Without a watch: `build/eyes_preview/gaze_preview_pack_originals film build/out.rgb juzu 20`. [The page of the packs](../README.md#see-a-pack-without-a-watch) has the rest.

## Measured on the watch

**No.** Nobody has measured it on a watch. Its cost sheet, `build/eyes_preview/eye_cost_pack_originals`, finds nothing that goes beyond the watch as it comes: the four have its lids, its tables and its fast memory, and none of them asks the drawing for more than the heaviest eye of the series. A cost sheet counts work and not time, so this is a good sign and no measurement: [Measured, or not](../README.md#measured-or-not).

## Made by

Yunho Ding, with Claude. MIT licence.
