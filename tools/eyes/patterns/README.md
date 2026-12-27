# The eyes

Each file in this folder is one eye: its black shapes, the colours of its iris, its rings and its pupil. A [pack](../../../main/apps/app_eyes/packs/README.md) names the eyes that are on its watch, in the order of the right key. The last one is followed by the first. [Add an eye](../../../main/apps/app_eyes/README.md#add-an-eye) says how to draw one of your own.

## Choosing the eyes of your watch

The line `EYES_ORDER` of a pack decides. The watch as it comes is the pack [`uchiha`](../../../main/apps/app_eyes/packs/uchiha/README.md): it has the 27 [eyes of the series](#the-eyes-of-the-series), which have a number below. The four [new designs](#new-designs) are the pack [`originals`](../../../main/apps/app_eyes/packs/originals/README.md), and each of the three [eyes of other worlds](#eyes-of-other-worlds) has a pack of its own.

For a watch with the eyes that you choose, make a pack. One file with one line is enough, `main/apps/app_eyes/packs/mine/pack.h`:

```c
#define EYES_ORDER itachi, mikazuki, kaguya
```

- **Which eyes:** every file of this folder can be named, without `.py`.
- **Which eye comes first:** the first of the line. The watch shows that eye after it is switched on. A second line, `#define EYES_FIRST kaguya`, makes it another one and leaves the order of the keys.

Then build with your pack, in a folder of its own:

```bash
idf.py -B build/mine -DIDF_TARGET=esp32s3 -DEYES_PACK=mine build
idf.py -B build/mine -p PORT flash
```

No tool has to run for that. The table of the firmware holds every eye of this folder, and a watch is built with those that its pack names. [The page of the packs](../../../main/apps/app_eyes/packs/README.md) says what else a pack can name, and how to look at it without a watch.

## Eyes of other series

These are famous eyes of other anime. Each was drawn after stills of its series, so that somebody who has seen the series knows whose eye it is. They are not on the watch as it comes: each series is a pack, and you build with that. The animations show the eye living by itself, at real speed: first the pattern alone, then, after the first blink, the whole eye between its lids.

### Demon Slayer: Kimetsu no Yaiba

The pack [`kimetsu`](../../../main/apps/app_eyes/packs/kimetsu/README.md) has these four, between the lids of the style [`styles/kimetsu.h`](../../../main/apps/app_eyes/styles/kimetsu.h): the large, tall eye of the young characters of the series, whose lids touch the iris above and below. Build it with `idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build`.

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

## New designs

These four belong to nobody in the series. They were designed and drawn for this app. They are not on the watch as it comes: the pack [`originals`](../../../main/apps/app_eyes/packs/originals/README.md) is a watch of these four, and a pack of your own can name any of them. In the animations a finger turns the eye once and lets go: while it turns, the lids are away, and they come back when it rests.

### Mikazuki, the crescent moons

![Four black crescent moons around a pupil on a red iris, first between the lids, then turning](../../../docs/images/patterns/mikazuki.gif)

Four crescent moons stand back to back around the pupil and hold a small red square between them. The horns all point the same way, so the eye seems to roll even when it rests. In a fast turn the moons run together into a whirl.

- **File:** [`mikazuki.py`](mikazuki.py).
- **Select it:** build with the pack [`originals`](../../../main/apps/app_eyes/packs/originals/README.md), or name `mikazuki` in the `EYES_ORDER` of a pack of your own.
- **Made by:** Yunho Ding, with Claude. MIT licence.

### Kakera, the splinters

![Five black splinters with straight edges around a pupil on a red iris, first between the lids, then turning](../../../docs/images/patterns/kakera.gif)

Five splinters of flint point outward from the pupil, with straight edges and hard corners and no curve anywhere. No splinter is even on both sides, so you can tell at rest which way round the eye is.

- **File:** [`kakera.py`](kakera.py).
- **Select it:** build with the pack [`originals`](../../../main/apps/app_eyes/packs/originals/README.md), or name `kakera` in the `EYES_ORDER` of a pack of your own.
- **Made by:** Yunho Ding, with Claude. MIT licence.

### Juzu, the prayer beads

![Four large black beads in the gaps of a wide ring and four small ones on a thin ring, on a red iris, first between the lids, then turning](../../../docs/images/patterns/juzu.gif)

Four large beads sit in the gaps of a wide black ring, each with a red gap around it. Four small ones sit on a thin ring closer to the pupil, between the large ones. In a fast turn the beads melt into their rings, and they come apart again as the eye slows down.

- **File:** [`juzu.py`](juzu.py).
- **Select it:** build with the pack [`originals`](../../../main/apps/app_eyes/packs/originals/README.md), or name `juzu` in the `EYES_ORDER` of a pack of your own.
- **Made by:** Yunho Ding, with Claude. MIT licence.

### Shibori, the shutter

![Six bowed black blades around a red hexagon with a free pupil, first between the lids, then turning](../../../docs/images/patterns/shibori.gif)

Six bowed blades stand open like the shutter of a camera, and leave a red hexagon in the middle with the pupil free in it. Between the blades run red slits, as thin as a hair at the hexagon and wide at the rim. It is the darkest of the four, with the calmest middle.

- **File:** [`shibori.py`](shibori.py).
- **Select it:** build with the pack [`originals`](../../../main/apps/app_eyes/packs/originals/README.md), or name `shibori` in the `EYES_ORDER` of a pack of your own.
- **Made by:** Yunho Ding, with Claude. MIT licence.

## Eyes of other worlds

These three have nothing to do with the Sharingan. Each is drawn in the manner of another kind of anime, and brings a shape of the eye (a style) and a way to behave (a character) of its own. Each has a pack of its own, and you build with that.

A watch has one style and one character, so each of these packs is a watch of one eye. A pack of your own can put one of them beside other eyes: then they all get the same lids and the same habits. The animations show the eye living by itself, at real speed.

### Konpeito, the sugar star

![A large round eye with a violet and pink iris, a black pupil with a white star and two white dots in it, looking about and blinking](../../../docs/images/patterns/konpeito.gif)

A large, soft eye in the manner of a romantic comedy. The iris goes from violet to a rosy pink, and three highlights sparkle in a big black pupil: a star with four points and two dots. The highlights are part of the pattern, so they turn with it when a finger turns the eye.

- **Files:** the pattern [`konpeito.py`](konpeito.py), the style [`styles/konpeito.h`](../../../main/apps/app_eyes/styles/konpeito.h) and the character [`characters/konpeito.h`](../../../main/apps/app_eyes/characters/konpeito.h).
- **The style:** large and round, all iris. The iris takes 56 % of the screen, against 42 % in the style of the watch, and the white is a little rosy.
- **The character:** trusting and lively. It looks at you a lot, blinks often and softly, and opens its lids wide when something surprises it.
- **Select it:** build with the pack [`konpeito`](../../../main/apps/app_eyes/packs/konpeito/README.md): `idf.py -B build/konpeito -DIDF_TARGET=esp32s3 -DEYES_PACK=konpeito build`.
- **Made by:** Yunho Ding, with Claude. MIT licence.

### Tokage, the lizard

![A slanted eye with a dark ball, a gold and green iris with fine black fibres and an upright slit for a pupil, looking about and blinking slowly](../../../docs/images/patterns/tokage.gif)

The eye of a reptile, in the manner of dark fantasy. An upright slit runs from rim to rim through an iris that is gold in the middle and dark green at the edge, with sixteen fine fibres around it. There is no white: the ball is dark, like wet stone.

- **Files:** the pattern [`tokage.py`](tokage.py), the style [`styles/tokage.h`](../../../main/apps/app_eyes/styles/tokage.h) and the character [`characters/tokage.h`](../../../main/apps/app_eyes/characters/tokage.h).
- **The style:** a long slanted almond with sharp corners. The upper and the lower lid are the same shape, turned upside down.
- **The character:** cold-blooded. It lies in wait, holds you for a long time without a tremble, and then its look is somewhere else at once. It blinks seldom and slowly.
- **Select it:** build with the pack [`tokage`](../../../main/apps/app_eyes/packs/tokage/README.md): `idf.py -B build/tokage -DIDF_TARGET=esp32s3 -DEYES_PACK=tokage build`. The pack leaves out the powers that would spin the slit.
- **Made by:** Yunho Ding, with Claude. MIT licence.

### Renzu, the lens

![A round lens with a lit core, rings of cyan and amber light and a broken black ring, looking about in straight moves and closing to a slit](../../../docs/images/patterns/renzu.gif)

The lens of a machine. A white core shines in the middle, with rings of cyan and amber light around it, and a broken black ring with twelve marks turns at the edge. In the glare two shutters leave only a slit.

- **Files:** the pattern [`renzu.py`](renzu.py), the style [`styles/renzu.h`](../../../main/apps/app_eyes/styles/renzu.h) and the character [`characters/renzu.h`](../../../main/apps/app_eyes/characters/renzu.h).
- **The style:** a lens that hangs in the dark. It has no white and no corners, and two shutters close it from above and below.
- **The character:** exact. Every blink is like the last one, it never trembles, and its look goes to a point in one straight move and holds it.
- **Select it:** build with the pack [`renzu`](../../../main/apps/app_eyes/packs/renzu/README.md): `idf.py -B build/renzu -DIDF_TARGET=esp32s3 -DEYES_PACK=renzu build`.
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

[`example.py`](example.py) is not on the watch. It is the smallest eye there can be, one blade three times around a pupil, and a good file to copy.
