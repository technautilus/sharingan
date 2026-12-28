# The eyes

Each file in this folder is one eye: its black shapes, the colours of its iris, its rings and its pupil. A [pack](../../../main/apps/app_eyes/packs/README.md) names the eyes that are on its watch, in the order of the right key. The last one is followed by the first. [Add an eye](../../../main/apps/app_eyes/README.md#add-an-eye) says how to draw one of your own, and the editor of the [living page](https://yunho7687.github.io/irisling/) makes one out of the shapes that are here. A slit, or any other pattern that must not lie aslant, says so in its file: [An eye that stands upright](../../../main/apps/app_eyes/README.md#an-eye-that-stands-upright).

## Choosing the eyes of your watch

The line `EYES_ORDER` of a pack decides. The watch as it comes is the pack [`uchiha`](../../../main/apps/app_eyes/packs/uchiha/README.md): it has the 27 [eyes of the series](#the-eyes-of-the-series), which have a number below. The [eyes of other series](#eyes-of-other-series) have a pack for each series.

For a watch with the eyes that you choose, make a pack. One file with one line is enough, `main/apps/app_eyes/packs/mine/pack.h`:

```c
#define EYES_ORDER itachi, shisui, kaguya
```

- **Which eyes:** every file of this folder can be named, without `.py`.
- **Which eye comes first:** the first of the line. The app shows that eye when it is opened after the watch was switched on. A second line, `#define EYES_FIRST kaguya`, makes it another one and leaves the order of the keys.

Then build with your pack, in a folder of its own:

```bash
idf.py -B build/mine -DIDF_TARGET=esp32s3 -DEYES_PACK=mine build
idf.py -B build/mine -p PORT flash
```

No tool has to run for that. The table of the firmware holds every eye of this folder, and a watch is built with those that its pack names. [The page of the packs](../../../main/apps/app_eyes/packs/README.md) says what else a pack can name, and how to look at it without a watch.

## Eyes of other series

These are famous eyes of other anime. Each was drawn after stills of its series, so that somebody who has seen the series knows whose eye it is. They are not on the watch as it comes: each series is a pack, and you build with that. [Drawing an eye that people know](../../../main/apps/app_eyes/ART.md) says how such an eye is made. The animations show the eye living by itself, at real speed: first the pattern alone, then, after the first blink, the whole eye between its lids.

### Demon Slayer: Kimetsu no Yaiba

The pack [`kimetsu`](../../../main/apps/app_eyes/packs/kimetsu/README.md) has these four, between the lids of the style [`styles/tanjiro.h`](../../../main/apps/app_eyes/styles/tanjiro.h): the large, tall eye of the young characters of the series, whose lids touch the iris above and below. Nezuko, Rengoku and Muzan have [a line, a skin and lids of their own](../../../main/apps/app_eyes/packs/kimetsu/README.md#the-skin-and-the-line). Build it with `idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build`.

| | | |
| --- | --- | --- |
| <img src="../../../docs/images/patterns/tanjiro.gif" width="170" alt="A crimson iris, nearly black in its upper part with a jagged lower edge, and a white pupil, looking about and blinking"> | **Tanjiro Kamado**, [`tanjiro.py`](tanjiro.py) | The upper part of the iris is nearly black and ends in a jagged edge. Below it lies a bright crimson crescent, and the pupil is a white oval. The dark part is one black shape, and the pupil is a hole in it over a white middle. A ring of the iris stays free around the dark part: without it the lid would bite a piece out of the eye. |
| <img src="../../../docs/images/patterns/nezuko.gif" width="170" alt="A pink iris, dark plum above a jagged edge and nearly white below, with a white diamond for a pupil"> | **Nezuko Kamado**, [`nezuko.py`](nezuko.py) | The same build in pink: dark plum above, nearly white at the lower rim, and a white diamond for a pupil. The dark part is drawn by the function of `tanjiro.py`, with other numbers. |
| <img src="../../../docs/images/patterns/rengoku.gif" width="170" alt="A white dot in a red disc in a gold iris with a dark outline"> | **Kyojuro Rengoku**, [`rengoku.py`](rengoku.py) | A white dot in a red disc that takes half of the iris, gold around it, a fine line near the rim and a dark outline. It has no shape at all: the eye is thirteen colours on the way from the middle to the rim. |
| <img src="../../../docs/images/patterns/muzan.gif" width="170" alt="An upright slit in an iris that glows from salmon in the middle to red at the rim, with fine dark strokes"> | **Muzan Kibutsuji**, [`muzan.py`](muzan.py) | An upright slit, pointed at both ends, in an iris that glows from salmon in the middle to red at the rim. Seven fine strokes of uneven length come in from the rim, and stand twice around. |

Made by Yunho Ding, with Claude. MIT licence. The names and designs belong to *Demon Slayer: Kimetsu no Yaiba* by Koyoharu Gotouge.

### Chainsaw Man

The pack [`chainsaw`](../../../main/apps/app_eyes/packs/chainsaw/README.md) is a watch of one eye, between the long, calm lids of the style [`styles/makima.h`](../../../main/apps/app_eyes/styles/makima.h). Build it with `idf.py -B build/chainsaw -DIDF_TARGET=esp32s3 -DEYES_PACK=chainsaw build`.

| | | |
| --- | --- | --- |
| <img src="../../../docs/images/patterns/makima.gif" width="170" alt="A gold iris with two rings of red around a small dark pupil, between calm lids"> | **Makima**, [`makima.py`](makima.py) | A small dark pupil, two rings of red in a gold iris, and a dark outline. Colours alone, like Rengoku's. The number of rings is not counted from a close still: [the page of the pack](../../../main/apps/app_eyes/packs/chainsaw/README.md#what-is-not-certain) says so. |

Made by Yunho Ding, with Claude. MIT licence. The name and the design belong to *Chainsaw Man* by Tatsuki Fujimoto.

### Bleach

![Ulquiorra, and Ulquiorra in his second release, at rest, half covered, under a finger, and two moments of the power of each](../../../main/apps/app_eyes/packs/espada/states.png)

![The Hollow in Ichigo, and Grimmjow, in the same states](../../../main/apps/app_eyes/packs/hollow/states.png)

- **[`ulquiorra.py`](ulquiorra.py):** one flat emerald with a slit.
- **[`grimmjow.py`](grimmjow.py):** light blue, a darker shade of it around a small pupil, in a heavy black ring.
- **[`hollow_ichigo.py`](hollow_ichigo.py):** flat yellow with a small round pupil.
- **[`ulquiorra_segunda.py`](ulquiorra_segunda.py):** yellow with the slit of `ulquiorra.py` and a heavy line around it.

`ulquiorra.py` and `ulquiorra_segunda.py` are the pack [`espada`](../../../main/apps/app_eyes/packs/espada/README.md), and the other two the pack [`hollow`](../../../main/apps/app_eyes/packs/hollow/README.md). Made by Yunho Ding, with Claude, after what the anime shows. The characters belong to Bleach by Tite Kubo.

### One Piece

![Mihawk, the shadow of Imu, and Imu, one in each row: at rest, half covered by the lid, under a finger, and in a cast](../../../main/apps/app_eyes/packs/grandline/eyes.png)

**[`mihawk.py`](mihawk.py):** the hawk eyes of Dracule Mihawk, a small dark pupil in a golden iris and two bold black rings around it: one half way out, and one that is the rim. The inner one is thicker on one side, as if a brush had drawn it.

**[`imu_shadow.py`](imu_shadow.py):** Imu as a shadow on the throne, a flat red with a thin pale ring and a small upright mark.

**[`imu.py`](imu.py):** Imu as on the cover of volume 116, a black pupil in red, and amber around it with one bold line between them. The yellow of this eye is no part of the drawing. It is the ball of the eye, in [`styles/imu.h`](../../../main/apps/app_eyes/styles/imu.h), so it reaches from corner to corner.

They are the pack [`grandline`](../../../main/apps/app_eyes/packs/grandline/README.md). Made by Yunho Ding, with Claude, after the anime and the cover. The characters belong to One Piece by Eiichiro Oda.

## The Byakugan and its family

![The Byakugan at rest and activated, the Tenseigan and the Jōgan side by side, each using its power](../../../main/apps/app_eyes/packs/byakugan/casts.gif)

Four eyes from Naruto and Boruto that are no Sharingan. Two of them show what a drawing can do besides black shapes: `byakugan` has none at all, only colours, and the hairs of `byakugan_active` stand apart but are few outlines, because seven of them hang on one thread that nobody can see.

- **Files:** the patterns [`byakugan.py`](byakugan.py), [`byakugan_active.py`](byakugan_active.py), [`tenseigan.py`](tenseigan.py) and [`jogan.py`](jogan.py), with a style and a character for each of them.
- **Select it:** build with the pack [`byakugan`](../../../main/apps/app_eyes/packs/byakugan/README.md): `idf.py -B build/byakugan -DIDF_TARGET=esp32s3 -DEYES_PACK=byakugan build`.
- **Made by:** Yunho Ding, with Claude, after pictures of the anime. [CREDITS.md](../../../main/apps/app_eyes/CREDITS.md) says to whom the designs belong.

## The eyes of Naruto Uzumaki

![Four rows of an open eye, blue with a round pupil, red with a slit, golden with a bar, yellow with a cross: at rest, looking aside, half covered, looking at a finger, and shining](../../../main/apps/app_eyes/packs/naruto/eyes.png)

`naruto`, `kyuubi`, `sennin` and `rikudo_sennin` are of the series, but no Sharingan: his own blue eye, the red one of the Nine-Tails, the golden one of Sage Mode with the bar of a toad, and the yellow one of Six Paths Sage Mode, whose cross is the slit and the bar in one. Each pattern is one black shape in the middle. They have one pack for the four together, and in it each has a character of its own.

- **Files:** the patterns [`naruto.py`](naruto.py), [`kyuubi.py`](kyuubi.py), [`sennin.py`](sennin.py) and [`rikudo_sennin.py`](rikudo_sennin.py), with the styles and the characters of the same names in [`styles/`](../../../main/apps/app_eyes/styles/README.md) and [`characters/`](../../../main/apps/app_eyes/characters/README.md#the-four-of-naruto).
- **Select it:** build with the pack [`naruto`](../../../main/apps/app_eyes/packs/naruto/README.md): `idf.py -B build/naruto -DIDF_TARGET=esp32s3 -DEYES_PACK=naruto build`.
- **Made by:** Yunho Ding, with Claude. Own drawings after the look of the anime. MIT licence.

## Orochimaru and Sakura

![A slanted golden eye with an upright slit on chalk-white skin shuts slowly, glides aside, narrows, draws back and strikes; at a key a large green eye under a bold black bow comes, looks to both sides, opens wide, looks aside once more and back; its lids narrow, its pupil draws together, and the iris thumps once](../../../main/apps/app_eyes/packs/orochimaru/preview.gif)

These two are of the series too, and have no power of the eye. The pack [`orochimaru`](../../../main/apps/app_eyes/packs/orochimaru/README.md) has both, each with lids, a skin and habits of its own.

- **Orochimaru,** [`orochimaru.py`](orochimaru.py): a narrow slit stands upright in brown, with a band of gold around it, a ragged fringe of level dark strokes on both sides, and a heavy black rim. His style is [`styles/orochimaru.h`](../../../main/apps/app_eyes/styles/orochimaru.h), a slanted almond with a low, pointed inner corner. His character is [`characters/orochimaru.h`](../../../main/apps/app_eyes/characters/orochimaru.h), a snake that waits: it hardly blinks, and its look glides.
- **Sakura Haruno,** [`sakura.py`](sakura.py): clear green, with a darker disc of the same green around a small pupil. Her style is [`styles/sakura.h`](../../../main/apps/app_eyes/styles/sakura.h), tall and round under one bold bow. Her character is [`characters/sakura.h`](../../../main/apps/app_eyes/characters/sakura.h): open, warm, and worried about others.
- **Select it:** `idf.py -B build/orochimaru -DIDF_TARGET=esp32s3 -DEYES_PACK=orochimaru build`.
- **Made by:** Yunho Ding, with Claude. MIT licence.

## Gaara of the sand

![A wide white in a broad ring of charcoal on pale skin, with a small pale iris without a pupil: it looks to one side and to the other and stands still; then the iris closes in slowly, is pressed small at once while both lids come in, and opens again slowly](../../../main/apps/app_eyes/packs/gaara/preview.gif)

Gaara has no power of the eye either, and does not sleep. One flat, pale blue-green tone without a pupil, with a thin line around it: the smallest iris of them all, alone in a large white. What makes it his eye is the broad black ring around it, and that is in his style.

- **Files:** the pattern [`gaara.py`](gaara.py), the style [`styles/gaara.h`](../../../main/apps/app_eyes/styles/gaara.h) and the character [`characters/gaara.h`](../../../main/apps/app_eyes/characters/gaara.h).
- **Select it:** build with the pack [`gaara`](../../../main/apps/app_eyes/packs/gaara/README.md): `idf.py -B build/gaara -DIDF_TARGET=esp32s3 -DEYES_PACK=gaara build`.
- **Made by:** Yunho Ding, with Claude. MIT licence.

## The eyes of the series

![The 27 eyes of the series with their names](../../../docs/images/eyes.png)

They came with the app, and were made by Yunho Ding. For those with a star the shapes, or the tomoe, come from drawings on Wikimedia Commons under CC BY-SA 3.0: [CREDITS.md](../../../main/apps/app_eyes/CREDITS.md) names the drawings and their authors.

| Number | File | What it is |
| --- | --- | --- |
| 1 | [`one_tomoe.py`](one_tomoe.py) * | One tomoe on a thin ring. |
| 2 | [`two_tomoe.py`](two_tomoe.py) * | Two tomoe, across from each other. |
| 3 | [`three_tomoe.py`](three_tomoe.py) * | Three tomoe, the full Sharingan. |
| 4 | [`itachi.py`](itachi.py) * | Itachi: three curved arms around a red middle. |
| 5 | [`sasuke.py`](sasuke.py) * | Sasuke: a red flower with six petals on black. |
| 6 | [`sasuke_eternal.py`](sasuke_eternal.py) * | Sasuke's Eternal Mangekyo: his flower with three black blades in it. |
| 7 | [`sarada.py`](sarada.py) | Sarada: a ring of black points around a large pupil. |
| 8 | [`fugaku.py`](fugaku.py) | Fugaku: three blades that grow out of red circles, each with a black dot in its bend. |
| 9 | [`shisui.py`](shisui.py) * | Shisui: a throwing star with four points. |
| 10 | [`obito_kakashi.py`](obito_kakashi.py) * | Obito and Kakashi: three blades that sweep around a red middle. |
| 11 | [`shin.py`](shin.py) | Shin: a large black disc with three points. |
| 12 | [`naori.py`](naori.py) | Naori: three red leaves with black between them. |
| 13 | [`naka.py`](naka.py) | Naka: three broad waves that come in from the rim. |
| 14 | [`rai.py`](rai.py) | Rai: three curved claws, and a fine line between each two. |
| 15 | [`baru.py`](baru.py) | Baru: a triangle of thin lines, with a black wave on each side. |
| 16 | [`nanashi.py`](nanashi.py) | Nanashi: three forked blades that turn around the pupil. |
| 17 | [`indra.py`](indra.py) | Indra: a spiral. |
| 18 | [`izuna.py`](izuna.py) * | Izuna: a black ring with three wide bars to the rim. |
| 19 | [`madara.py`](madara.py) * | Madara: three red circles, joined by black bows. |
| 20 | [`madara_eternal.py`](madara_eternal.py) * | Madara's Eternal Mangekyo: his circles with Izuna's bars. |
| 21 | [`nagato.py`](nagato.py) | Nagato and Madara: the Rinnegan, rings on violet. |
| 22 | [`sasuke_rinnegan.py`](sasuke_rinnegan.py) | Sasuke's Rinnegan: rings on violet, with six small tomoe. |
| 23 | [`momoshiki.py`](momoshiki.py) | Momoshiki: rings on red. |
| 24 | [`momoshiki_gold.py`](momoshiki_gold.py) | Momoshiki: rings on gold. |
| 25 | [`urashiki.py`](urashiki.py) | Urashiki: rings on red, with six small tomoe. |
| 26 | [`urashiki_blue.py`](urashiki_blue.py) | Urashiki: rings on blue. |
| 27 | [`kaguya.py`](kaguya.py) * | Kaguya's Rinne Sharingan: nine tomoe on three rings. |

[`nova.py`](nova.py) draws the compass rose of [the Nova pack](../../../main/apps/app_eyes/packs/nova/README.md). Four curved strokes frame four long points and four short ones.

[`example.py`](example.py) is not on the watch. It is the smallest eye there can be, one blade three times around a pupil, and a good file to copy.

[`plain_shapes.py`](plain_shapes.py) is no eye of anybody, but a shelf: a square, a dot, a bar and a highlight, for eyes that are put together from what is there.
