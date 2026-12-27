# The eyes

Each file in this folder is one eye: its black shapes, the colours of its iris, its rings and its pupil. [`order.py`](../order.py) names the eyes that are on the watch, in the order of the right key. The last line is followed by the first. [Add an eye](../../../main/apps/app_eyes/README.md#add-an-eye) says how to draw one of your own.

## Choosing the eyes of your watch

The list in `order.py` decides. The default list holds the 27 [eyes of the series](#the-eyes-of-the-series), which have a number below. The four [new designs](#new-designs) and the three [eyes of other worlds](#eyes-of-other-worlds) are not in it.

- **Which eye comes first:** put its line at the top. The watch shows that eye after it is switched on.
- **Fewer eyes:** delete the lines of the others. The files can stay.
- **One more:** add the name of its file, without `.py`.

Then make the table again, and build and flash the watch as always. The first two lines are needed only once:

```bash
python3 -m venv build/eyes_tool
build/eyes_tool/bin/pip install -r tools/eyes/requirements.txt
build/eyes_tool/bin/python tools/eyes/bake_eyes.py
```

Keep a list of your own to yourself: it changes the watch for everybody if it goes into a pull request. Some of the tests, and the preview tool `eyes_preview`, look for certain eyes and need the full list. `gaze_preview` works with any.

## New designs

These four belong to nobody in the series. They were designed and drawn for this app. They are not on the watch as it comes: you add them to its list. In the animations a finger turns the eye once and lets go: while it turns, the lids are away, and they come back when it rests.

### Mikazuki, the crescent moons

![Four black crescent moons around a pupil on a red iris, first between the lids, then turning](../../../docs/images/patterns/mikazuki.gif)

Four crescent moons stand back to back around the pupil and hold a small red square between them. The horns all point the same way, so the eye seems to roll even when it rests. In a fast turn the moons run together into a whirl.

- **File:** [`mikazuki.py`](mikazuki.py).
- **Select it:** put `"mikazuki",` into `ORDER` in `order.py` and run `bake_eyes.py`. At the top it is the eye that the watch shows first; after `"kaguya",` it comes after Kaguya's eye.
- **Made by:** Yunho Ding, with Claude. MIT licence.

### Kakera, the splinters

![Five black splinters with straight edges around a pupil on a red iris, first between the lids, then turning](../../../docs/images/patterns/kakera.gif)

Five splinters of flint point outward from the pupil, with straight edges and hard corners and no curve anywhere. No splinter is even on both sides, so you can tell at rest which way round the eye is.

- **File:** [`kakera.py`](kakera.py).
- **Select it:** put `"kakera",` into `ORDER` in `order.py` and run `bake_eyes.py`. At the top it is the eye that the watch shows first; after `"kaguya",` it comes after Kaguya's eye.
- **Made by:** Yunho Ding, with Claude. MIT licence.

### Juzu, the prayer beads

![Four large black beads in the gaps of a wide ring and four small ones on a thin ring, on a red iris, first between the lids, then turning](../../../docs/images/patterns/juzu.gif)

Four large beads sit in the gaps of a wide black ring, each with a red gap around it. Four small ones sit on a thin ring closer to the pupil, between the large ones. In a fast turn the beads melt into their rings, and they come apart again as the eye slows down.

- **File:** [`juzu.py`](juzu.py).
- **Select it:** put `"juzu",` into `ORDER` in `order.py` and run `bake_eyes.py`. At the top it is the eye that the watch shows first; after `"kaguya",` it comes after Kaguya's eye.
- **Made by:** Yunho Ding, with Claude. MIT licence.

### Shibori, the shutter

![Six bowed black blades around a red hexagon with a free pupil, first between the lids, then turning](../../../docs/images/patterns/shibori.gif)

Six bowed blades stand open like the shutter of a camera, and leave a red hexagon in the middle with the pupil free in it. Between the blades run red slits, as thin as a hair at the hexagon and wide at the rim. It is the darkest of the four, with the calmest middle.

- **File:** [`shibori.py`](shibori.py).
- **Select it:** put `"shibori",` into `ORDER` in `order.py` and run `bake_eyes.py`. At the top it is the eye that the watch shows first; after `"kaguya",` it comes after Kaguya's eye.
- **Made by:** Yunho Ding, with Claude. MIT licence.

## Eyes of other worlds

These three have nothing to do with the Sharingan. Each is drawn in the manner of another kind of anime, and brings a shape of the eye (a style) and a way to behave (a character) of its own. They are not on the watch: you choose one and build with it.

A watch has one style and one character, so with one of these every other eye on it gets the same lids and the same habits. Take the lines of the others out of `ORDER` if you do not want that. The animations show the eye living by itself, at real speed.

### Konpeito, the sugar star

![A large round eye with a violet and pink iris, a black pupil with a white star and two white dots in it, looking about and blinking](../../../docs/images/patterns/konpeito.gif)

A large, soft eye in the manner of a romantic comedy. The iris goes from violet to a rosy pink, and three highlights sparkle in a big black pupil: a star with four points and two dots. The highlights are part of the pattern, so they turn with it when a finger turns the eye.

- **Files:** the pattern [`konpeito.py`](konpeito.py), the style [`styles/konpeito.h`](../../../main/apps/app_eyes/styles/konpeito.h) and the character [`characters/konpeito.h`](../../../main/apps/app_eyes/characters/konpeito.h).
- **The style:** large and round, all iris. The iris takes 56 % of the screen, against 42 % in the style of the watch, and the white is a little rosy.
- **The character:** trusting and lively. It looks at you a lot, blinks often and softly, and opens its lids wide when something surprises it.
- **Select it:** put `"konpeito",` at the top of `ORDER` in `order.py` and run `bake_eyes.py`. In [`choice.h`](../../../main/apps/app_eyes/choice.h) write `#define EYES_STYLE konpeito` and `#define EYES_CHARACTER konpeito`.
- **Made by:** Yunho Ding, with Claude. MIT licence.

### Tokage, the lizard

![A slanted eye with a dark ball, a gold and green iris with fine black fibres and an upright slit for a pupil, looking about and blinking slowly](../../../docs/images/patterns/tokage.gif)

The eye of a reptile, in the manner of dark fantasy. An upright slit runs from rim to rim through an iris that is gold in the middle and dark green at the edge, with sixteen fine fibres around it. There is no white: the ball is dark, like wet stone.

- **Files:** the pattern [`tokage.py`](tokage.py), the style [`styles/tokage.h`](../../../main/apps/app_eyes/styles/tokage.h) and the character [`characters/tokage.h`](../../../main/apps/app_eyes/characters/tokage.h).
- **The style:** a long slanted almond with sharp corners. The upper and the lower lid are the same shape, turned upside down.
- **The character:** cold-blooded. It lies in wait, holds you for a long time without a tremble, and then its look is somewhere else at once. It blinks seldom and slowly.
- **Select it:** put `"tokage",` at the top of `ORDER` in `order.py` and run `bake_eyes.py`. In [`choice.h`](../../../main/apps/app_eyes/choice.h) write `#define EYES_STYLE tokage` and `#define EYES_CHARACTER tokage`. To leave out the powers that would spin the slit, write `#define EYES_EFFECTS Afterimage, Glow` in [`effects.h`](../../../main/apps/app_eyes/effects/effects.h).
- **Made by:** Yunho Ding, with Claude. MIT licence.

### Renzu, the lens

![A round lens with a lit core, rings of cyan and amber light and a broken black ring, looking about in straight moves and closing to a slit](../../../docs/images/patterns/renzu.gif)

The lens of a machine. A white core shines in the middle, with rings of cyan and amber light around it, and a broken black ring with twelve marks turns at the edge. In the glare two shutters leave only a slit.

- **Files:** the pattern [`renzu.py`](renzu.py), the style [`styles/renzu.h`](../../../main/apps/app_eyes/styles/renzu.h) and the character [`characters/renzu.h`](../../../main/apps/app_eyes/characters/renzu.h).
- **The style:** a lens that hangs in the dark. It has no white and no corners, and two shutters close it from above and below.
- **The character:** exact. Every blink is like the last one, it never trembles, and its look goes to a point in one straight move and holds it.
- **Select it:** put `"renzu",` at the top of `ORDER` in `order.py` and run `bake_eyes.py`. In [`choice.h`](../../../main/apps/app_eyes/choice.h) write `#define EYES_STYLE renzu` and `#define EYES_CHARACTER renzu`.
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
