# The styles

A style is what the eye looks like around its pattern: the outline of the lids, how much of the iris they cover, the shadow under the upper lid, and the white. Each one is a file of numbers in this folder, and one of them is built. What an outline is made of is a type of the engine: [`outline.h`](../engine/kinds/outline.h). They change nothing that the eye does, and nothing about the keys, the tap, the finger or the shaking.

| Name | What it is | Made by |
| --- | --- | --- |
| `uchiha` | **The style of the watch.** A long, low, slanted eye, measured from a picture of Itachi's. | Yunho Ding |
| `round` | The example of another style: a rounder, wide-awake eye with a warmer white. | Yunho Ding |
| [`plain`](#plain) | An eye that is nobody's: level, symmetric, without a mood and without a line around the iris. A place to begin from. | Yunho Ding, with Claude |
| [`cold`](#cold), `cold_right` | Narrow and sharp, with a flat upper lid and a pointed outer corner. | Yunho Ding, with Claude |
| [`dark`](#for-single-eyes) | For single eyes of a pack: the ball is dark around the iris, and the iris has no line around it. All else is the style of its pack. | Yunho Ding, with Claude |

`kimetsu` is a large, tall eye without a line and a skin. [`nova`](../packs/nova/README.md) wears it, so what is one person's own does not go in there. `tanjiro` is the same eye with a heavy dark red line and a light skin, and is what [the pack `kimetsu`](../packs/kimetsu/README.md#the-skin-and-the-line) wears. Three more are for single eyes of that pack: `nezuko` has a blue black line that ends in a climbing lash, and paler skin, `rengoku` a smaller iris in an eye torn open, with a line all around, and `muzan` a narrow eye between black lines and a dark violet shade, with his skin in the shade. For that wide shade he has an even 30 pictures a second in all that he does. `makima`, long and low under a dark, nearly straight band, comes with [`chainsaw`](../packs/chainsaw/README.md). `kimetsu` apart, all of these have a fold above the upper lid.

Four belong to characters of Bleach, each with its own lids, ball and skin: `ulquiorra` and `ulquiorra_segunda` (with a green ball) come with the pack [`espada`](../packs/espada/README.md), `hollow_ichigo` (with a black one) and `grimmjow` with the pack [`hollow`](../packs/hollow/README.md).

One more style, `byakugan`, comes with the [pack](../packs/byakugan/README.md) of the same name: a wide almond with a very large iris, a white that is almost white, a strong line around the iris, and a light skin around the eye. `byakugan_active`, `tenseigan` and `jogan` are for its other eyes: each says what line and what skin its eye has, and where its lids stand. That of `tenseigan` rests at a slit, and that of `jogan` has a smaller iris and a dark ball.

`naruto`, large, open and nearly level, comes with the four eyes of [its pack](../packs/naruto/README.md). Three more are for single eyes of that pack: `kyuubi` has heavy black rims and a skin red with chakra, `sennin` narrower lids and an orange patch around the outer half of the eye, and `rikudo_sennin` an upper lid that stands clear of the iris, and a greyish brown outline on light skin.

`orochimaru`, a slanted almond with a low, pointed inner corner and a grey white, comes with [the pack of its name](../packs/orochimaru/README.md).

`hawk`, a very long slit under a nearly straight lid with a heavy black line, comes with the pack [`grandline`](../packs/grandline/README.md). So do two for single eyes: `imu`, whose ball is yellow, and `imu_shadow`, a short eye in the night.

## Choose one

Name it when you build, here `cold`. Give that build a folder of its own, so that your usual build stays what it is:

```bash
idf.py -B build/cold -DIDF_TARGET=esp32s3 -DEYES_STYLE=cold build
idf.py -B build/cold -p PORT flash
```

The folder keeps the name until it is given another one, and `-DEYES_STYLE=` with nothing behind it takes it back. A [pack](../packs/README.md) can name a style too, with a character, the eyes and all else that a watch has.

To see it on the computer, without a watch:

```bash
cmake -S tools/eyes_preview -B build/preview_cold -G Ninja -DEYES_STYLE=cold
cmake --build build/preview_cold --target gaze_preview
build/preview_cold/gaze_preview film build/out.rgb itachi 20
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif    # with ImageMagick
```

In the usual build, without a choice, every style has a preview of its own: `gaze_preview_style_cold`. So several can be compared. [The guide of the app](../README.md#make-a-style) says how to make a style of your own.

The file of a pack has the numbers of its styles too. After a change in a style that a pack names, run `python3 tools/eyes/write_packs.py`, and commit the `pack.bin` and the `pack.sources` that it writes: a build stops at a file that is out of date.

## For single eyes

A [pack](../packs/README.md#a-style-for-single-eyes) has one style for its eyes, and may give single eyes another one: `#define EYES_STYLES (dark, madara), (cold, sarada)`. Any style of this folder can be named there, if its iris is no larger than that of the pack and at least 0.6 of it: such an eye is [drawn smaller](../packs/README.md#a-smaller-eye) than the others.

A file that is made for single eyes says only what it changes. [`dark.h`](dark.h) has two lines, `White` and `RimLine`: the eye keeps the lids, the shadow and the look of its pack, and the ball around its iris is dark. A number that such a file leaves out is that of the style of the pack; one that the pack leaves out too is that of `plain`. Built alone, as `-DEYES_STYLE=dark`, it is `plain` with a dark ball.

## cold

<img src="images/cold.gif" width="233" alt="Itachi's pattern in a narrow, slanted eye: it blinks, glances aside, fights, and glares through a slit">

A narrow eye that is not impressed. The upper lid is one long, nearly straight line just above the pupil, the shadow under it is thin and hard, and the outer corner is a point drawn far up. The white is cool. It moves its look and hardly its lids, and its glare is a slit. Made by Yunho Ding, with Claude.

## plain

<img src="images/plain.png" width="466" alt="The pattern of three tomoe in a level, symmetric eye: at rest, looking aside, wide open and in the glare">

The left half is the mirror of the right one, so it is a left eye and a right one. At rest it is open as far as a person's eye is, for the size of its iris. Alert or bored, its lids stand as at rest. The white is a grey without a tint. On the picture: at rest, looking aside, the stare, the glare. Not measured on a watch. Made by Yunho Ding, with Claude.

## The right eye

![The style cold as a pair, at rest and in the glare](images/pairs.png)

Every style on this page is a left eye. `cold_right` is the right eye that belongs to `cold`: the same lids in a mirror. Seen from the front, the right eye stands on the left, so two watches side by side look at you with a pair. Only the lids are mirrored: the pattern, and the way it turns, stays as it is. Made by Yunho Ding, with Claude.

A pack cannot name both eyes of a pair yet, one for its eyes and one for a single eye: the build says so.

A new style gets its right eye from [`mirror.h`](../engine/kinds/mirror.h): `cold.h` and `cold_right.h` show how. It needs `ShadowOut = 0`, because the edge of the shadow can lean only towards the corner at the right of the screen. `uchiha` leans it, so it has no right eye yet.
