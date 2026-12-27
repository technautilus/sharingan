# What you can make your own

Everything that a person can change about the eye of an Irisling watch, on one page: what it is, where it lives, how to do it, and what is not possible yet. Paths are below `main/apps/app_eyes/`, unless they begin with `tools/`.

**Almost all of it is numbers and names.** You write them into a small file of your own, and the engine reads them. You need no watch to try it: everything can be seen on a computer first.

| I want to change ... | It is called | Where it lives | How | Code? |
| --- | --- | --- | --- | --- |
| [The pattern and the colours](#the-pattern-and-the-colours) | an **eye** | `tools/eyes/patterns/<name>.py` | In the [editor](https://yunho7687.github.io/irisling/), or [by hand](../main/apps/app_eyes/README.md#add-an-eye) | No: a drawing in numbers |
| [Which way the pattern stands](#which-way-the-pattern-stands) | `upright`, `turns` | Two lines of the same drawing | In the editor, or [by hand](../main/apps/app_eyes/README.md#an-eye-that-stands-upright) | No |
| [The shape of the eye](#the-shape-of-the-eye): lids, white, shadow, lines, skin | a **style** | `styles/<name>.h` | In the editor, or [by hand](../main/apps/app_eyes/README.md#make-a-style) | No: numbers |
| [How it behaves](#how-it-behaves): blinking, glancing, staring | a **character** | `characters/<name>.h` | [By hand](../main/apps/app_eyes/README.md#make-a-character) | No: numbers |
| [What it does when you tap it](#its-powers) | an **effect** | `effects/<name>.h` | [By hand](../main/apps/app_eyes/README.md#add-an-effect) | Mostly not: a description in numbers |
| [How one eye turns into the next](#from-one-eye-to-the-next) | a **change** | `changes/<name>.h` | [By hand](../main/apps/app_eyes/README.md#add-a-change) | A little: numbers, and one function that says for which eyes it is |
| [All of it together](#a-pack-puts-it-together), also different for single eyes | a **pack** | `packs/<name>/pack.h` | In the editor for one eye, or [by hand](../main/apps/app_eyes/packs/README.md#make-a-pack) | No: names |

You do not need all of them. A pack of two lines, which chooses other eyes and another character from what is there, is already a watch of your own. What a pack leaves out is as in the default watch.

## The pattern and the colours

<img src="images/patterns/tanjiro.gif" width="200" alt="Tanjiro's eye: a crimson iris that is nearly black in its upper part, with a jagged edge and a white pupil">

**What it is.** The iris: its colours from the middle to the rim, thin rings, the pupil, and black shapes, each repeated around the middle as often as you say.

**How.** The quickest way is the editor of the [living page](https://yunho7687.github.io/irisling/): choose an eye, press *Make it yours*, change it, and take the files from *For a pull request*. Its shapes are those that are drawn already. A new shape is drawn by hand: the path of an SVG file, in a small Python file. [Add an eye](../main/apps/app_eyes/README.md#add-an-eye) has the steps, and [Drawing an eye that people know](../main/apps/app_eyes/ART.md) says how to make it look right.

**Not yet:** every shape is black. A colour for the shapes, highlights that lie over the iris, and an iris that is taller than wide are in work.

## Which way the pattern stands

**What it is.** A finger can turn every pattern, and most may stay as they lie. A slit may not: aslant it looks broken. `upright` says in how many positions a pattern stands as it should; it swings back to the nearest. `turns=False` says that the power of the eye may not spin it.

**How.** Two lines in the drawing: [An eye that stands upright](../main/apps/app_eyes/README.md#an-eye-that-stands-upright). The editor has both.

## The shape of the eye

![The same pattern in four shapes of the eye: the long, low eye of the default watch; a round one; one with a coloured line along the lids; one with a dark line and skin around it](images/style-parts.png)

**Yes, the shape of the eye is yours too, and the engine reads it from your file.** The picture shows one pattern in four styles.

**What it is.** A style is all that lies around the pattern:

- **the outline**: the two corners, and the arcs of the upper and the lower lid when they rest, stand wide open, glare and are shut
- **where the lids stand** when the eye is calm, awake after a fight, or bored
- **the white**, in any one colour, also a dark one, and **the shadow** under the upper lid
- **the line around the iris**, and how large the iris is
- **a line along the lids**, in one colour, as wide as you like from corner to corner
- **a skin around the eye**: one colour, to the rim of the screen or fading into the night
- **the ball**: how far the eye turns when it looks aside

**How.** In the editor of the [living page](https://yunho7687.github.io/irisling/), under *The eye around it*: drag the corners and the lids, choose the colours, and *For a pull request* writes a style that says only what you changed. Or by hand: copy `styles/uchiha.h`, change the numbers, and look at it with the preview: [Make a style](../main/apps/app_eyes/README.md#make-a-style). For a narrower or a wider eye change the arcs in `Shape`, above all the two of rest: a lid that rests always lies on its arc of rest. To choose one that is there, name it in your pack: `#define EYES_STYLE round`. [The styles](../main/apps/app_eyes/styles/README.md) shows them.

**For single eyes.** A pack has one style, and may give single eyes another: `#define EYES_STYLES (dark, madara), (cold, itachi, sasuke)`. Such a style may be two lines long. [A style for single eyes](../main/apps/app_eyes/packs/README.md#a-style-for-single-eyes) has more.

**Not yet:**

- The editor cannot change how large the iris is, and its skin goes to the rim in one tone. By hand both are free.
- A lid is one arc. A lid with a corner in it is a wish.
- A skin works, but is still slow on the watch: the heaviest pictures may stutter. Its repair is in work.
- All eyes of a pack have irises of one size. A size for single eyes is in work.
- Nothing can be drawn on the skin: no marks, no tears of ink, no veins.

## How it behaves

<img src="images/character-single.gif" width="312" alt="Two eyes side by side: the left one looks to one side and the other and blinks, the right one stays on you">

**What it is.** How often the eye blinks, and how. How long it looks at you, how often it glances aside, loses interest, stares or glows by itself. How it fights when you shake it, and how fast all of that is. The two eyes above differ in nothing else.

**How.** By hand: copy `characters/uchiha.h`, or the short `characters/still.h` if you change only a few numbers: [Make a character](../main/apps/app_eyes/README.md#make-a-character). [The characters](../main/apps/app_eyes/characters/README.md) shows those that are there. It works for single eyes as well: `EYES_CHARACTERS`.

**Not yet:** new kinds of behaviour. A character says how often and how fast, and not that the eye does something it has never done.

## Its powers

<img src="images/heartbeat.gif" width="200" alt="Three tomoe: the iris thumps twice, a strong beat and a weaker one">

**What it is.** What you see when you tap the eye: it glows, thumps, turns once around, is seen twice, becomes its negative.

**How.** By hand. Most effects are a description: a few moments, and where a value stands at each. `effects/glow.h` is one, and all of it is numbers. [Add an effect](../main/apps/app_eyes/README.md#add-an-effect) has the steps, and [the effects](../main/apps/app_eyes/effects/README.md) shows those to choose from. A pack names its effects in `EYES_EFFECTS`.

**Not yet:** an effect moves what the engine can draw: glow, distance, tightness, turn, double image. It cannot draw something new, such as a cut across the screen.

## From one eye to the next

<img src="images/changes/dilate.gif" width="200" alt="The pupil opens over the pattern until a thin red ring is left, and closes on the next eye">

**What it is.** How the old eye becomes the new one when you press a key.

**How.** By hand: numbers for the spin, the blur and the colours, and one short function that says for which two eyes it is. [Add a change](../main/apps/app_eyes/README.md#add-a-change), and [those to choose from](../main/apps/app_eyes/changes/README.md). A pack names its changes in `EYES_CHANGES`.

## A pack puts it together

**What it is.** The choice for one watch: which eyes, in which order, with which style, character, effects and changes. This is a whole one:

```c
#define EYES_STYLE     round
#define EYES_CHARACTER curious
#define EYES_EFFECTS   Heartbeat, Glow
#define EYES_ORDER     tanjiro, nezuko, example
```

**How.** Copy `packs/example/`, and follow [Make a pack](../main/apps/app_eyes/packs/README.md#make-a-pack). The editor writes a pack for one eye.

**Not yet:** a pack is chosen when the firmware is built. So another pack means to build and flash again. A pack that a watch loads as a file is on [the roadmap](ARCHITECTURE.md#the-roadmap).

## If it cannot be done yet

Then the engine lacks something, and we would like to know. Do not bend your eye until it fits. [Open an issue](https://github.com/yunho7687/irisling/issues) with the still that shows it, and say who drew the still. The line along the lids, the skin and the styles for single eyes all began as something that a maker of a pack could not do. [Two kinds of pull request](../CONTRIBUTING.md#two-kinds-of-pull-request) says how such a wish becomes a part of the engine.

Who wants to know what the engine does with all these files finds it in [How Irisling works](ARCHITECTURE.md#how-a-pack-plugs-into-this).
