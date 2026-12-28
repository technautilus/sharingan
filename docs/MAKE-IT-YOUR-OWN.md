# What you can make your own

This page lists everything that can be changed about the eye: what it is, where its file is, how to change it, and what is not possible yet. Paths are below `main/apps/app_eyes/`, unless they begin with `tools/`.

Almost all of it is numbers and names in small files, which the engine reads. Every change can be previewed on a computer. No watch is needed.

**An eye is a character.** How it behaves and what its power shows come from its own story, and not from another eye. For an eye of a series, write [its profile](../main/apps/app_eyes/packs/README.md#the-profile-of-an-eye) before any file: who it is, what only this eye does, whether its pattern turns, how it answers, what it never does, with sources. [What suits whom](DEVELOPMENT.md#what-suits-whom) and [whose trait it is](DEVELOPMENT.md#whose-trait-it-is) help with the choice.

| What | Name | File | How | Code |
| --- | --- | --- | --- | --- |
| [The pattern and the colours](#the-pattern-and-the-colours) | an **eye** | `tools/eyes/patterns/<name>.py` | In the [editor](https://yunho7687.github.io/irisling/), or [by hand](../main/apps/app_eyes/README.md#add-an-eye) | No: a drawing in numbers |
| [Which way the pattern stands](#which-way-the-pattern-stands) | `upright` | One line of the same drawing | In the editor, or [by hand](../main/apps/app_eyes/README.md#an-eye-that-stands-upright) | No |
| [The shape of the eye](#the-shape-of-the-eye): lids, white, shadow, lines, skin, glow, blood | a **style** | `styles/<name>.h` | In the editor, or [by hand](../main/apps/app_eyes/README.md#make-a-style) | No: numbers |
| [How it behaves](#how-it-behaves): blinking, glancing, staring | a **character** | `characters/<name>.h` | In the editor: choose one that is there and change how it behaves. Or make one [by hand](../main/apps/app_eyes/README.md#make-a-character) | No: numbers |
| [Its powers](#its-powers): what a tap shows | an **effect** | `effects/<name>.h` | [By hand](../main/apps/app_eyes/README.md#add-an-effect) | Mostly no: a description in numbers |
| [How one eye turns into the next](#from-one-eye-to-the-next) | a **change** | `changes/<name>.h` | In the editor, for one eye. Or [by hand](../main/apps/app_eyes/README.md#add-a-change) | A little: numbers, and one function that says for which eyes it is |
| [All of it together](#a-pack-puts-it-together), also different for single eyes | a **pack** | `packs/<name>/pack.h` | In the editor for one eye, or [by hand](../main/apps/app_eyes/packs/README.md#make-a-pack) | No: names |

None of these is required. A pack may consist of two lines that choose other eyes and another character from those that exist. What a pack leaves out is nobody's: a plain shape, quiet habits, no effect. It is never taken from another pack.

## The pattern and the colours

<img src="images/patterns/tanjiro.gif" width="200" alt="Tanjiro's eye: a crimson iris that is nearly black in its upper part, with a jagged edge and a white pupil">

**What it is.** The iris: its colours from the middle to the rim, thin rings, the pupil, and shapes, each repeated around the middle a given number of times. A shape is black or has one of four colours of the eye, which may let the iris shine through.

**How.** In the editor of the [living page](https://yunho7687.github.io/irisling/): choose an eye, press *Copy and edit*, change it, and take the files from *For a pull request*. The editor offers the shapes that are drawn already. A new shape is drawn by hand: the path of an SVG file, in a small Python file. [Add an eye](../main/apps/app_eyes/README.md#add-an-eye) has the steps. [Drawing an eye that people know](../main/apps/app_eyes/ART.md) describes how to match an eye of a series.

**Not yet:** a colour of a shape and a highlight are made in the drawing ([Shapes in a colour](../main/apps/app_eyes/README.md#shapes-in-a-colour), [Lights](../main/apps/app_eyes/README.md#lights)), not in the editor. A shape that lights up with an effect is in work. An iris that is taller than wide is a number of [the shape of the eye](#the-shape-of-the-eye).

## Which way the pattern stands

**What it is.** A finger can turn a pattern, if [the character of the eye](#how-it-behaves) lets it turn. Most patterns may stay in any position, but some, such as a slit, must return to an upright one. `upright` gives the number of positions in which a pattern stands correctly; it swings back to the nearest.

**How.** One line in the drawing: [An eye that stands upright](../main/apps/app_eyes/README.md#an-eye-that-stands-upright). The editor has it too, and beside it whether the pattern may turn at all, which it writes into the character.

## The shape of the eye

![The same pattern in four shapes of the eye: the long, low eye of the default watch; a round one; one with a coloured line along the lids; one with a dark line and skin around it](images/style-parts.png)

The picture shows one pattern in four styles. The engine reads the shape of the eye from the file of the style.

**What it is.** A style is everything around the pattern:

- **the outline**: the two corners, and the arcs of the upper and the lower lid when they rest, stand wide open, glare and are shut. Or no corners at all: an opening that ends round, up to a circle
- **where the lids stand** when the eye is calm, awake after a fight, or bored
- **the white**, in any one colour, also a dark one, and **the shadow** under the upper lid
- **the line around the iris**, how large the iris is, and whether it is round or a tall oval
- **a line along the lids**, in one colour, with a width that can vary from corner to corner
- **a skin around the eye**: one colour, to the rim of the screen or fading into the night
- **a shade and a fold on that skin**: a band of another colour around the lids, and the thin line above the upper one
- **the ball**: how far the eye turns when it looks aside
- **the light**: how it breathes, how strong a glow is and how far its halo reaches
- **the blood, or tears**: the colour, one to four streaks, where they stand and how wide they are
- **the faces of the lids**: a smile, a laugh with shut eyes, worry and anger. Every style has them, and may give one of them an arc of its own

**How.** In the editor of the [living page](https://yunho7687.github.io/irisling/), under *The eye around it*: drag the corners and the lids and choose the colours. *For a pull request* writes a style that says only what you changed. Or by hand: copy `styles/uchiha.h`, change the numbers, and look at it with the preview: [Make a style](../main/apps/app_eyes/README.md#make-a-style). For a narrower or a wider eye, change the arcs in `Shape`, above all the two of rest: a resting lid always lies on its arc of rest. To use an existing style, name it in the pack: `#define EYES_STYLE round`. [The styles](../main/apps/app_eyes/styles/README.md) shows them.

![Six eyes: a third of a smile, a whole smile, a laugh with shut eyes, worry, anger](images/faces.gif)

A smile brings the lower lid up in a bow, worry and anger turn the upper lid, and a smile with shut lids is a laugh. The laugh needs a line along the lids: without one a shut eye is black. [The faces of the lids](../main/apps/app_eyes/README.md#make-a-style) says more.

**For single eyes.** A pack has one style, and may give single eyes another: `#define EYES_STYLES (dark, madara), (cold, itachi, sasuke)`. Such a style may be two lines long. [A style for single eyes](../main/apps/app_eyes/packs/README.md#a-style-for-single-eyes) has more.

**Not yet:**

- In the editor a skin goes to the rim in one tone. By hand it can fade before that.
- A lid is one arc. A lid with a corner is not possible yet.
- A skin still takes much time on the watch: a scene that is too heavy has 30 pictures a second and not 59. The engine sees to that by itself: [the pace](ARCHITECTURE.md#the-pace).
- A single eye can have a smaller iris than its pack ([A smaller eye](../main/apps/app_eyes/packs/README.md#a-smaller-eye)), but not a larger one.
- Nothing that stands still can be drawn on the skin, such as marks or veins.
- The faces can be seen on the sheet of the poses only. The life of an eye does not use them yet.

## How it behaves

<img src="images/character-single.gif" width="312" alt="Two eyes side by side: the left one looks to one side and the other and blinks, the right one stays on you">

**What it is.** How often and how the eye blinks, like a clock or never, how long it looks straight ahead, how often it glances aside, loses interest, stares or glows by itself, what it does when the watch is shaken, and how fast all of this is. The two eyes above differ only in their character.

**How.** In the editor of the [living page](https://yunho7687.github.io/irisling/), under *Character*, an eye of your own gets the character of any eye that is there, with its powers. Under *How it behaves* you change it: what a tap shows, what light and hard shaking do, how often and how slowly it blinks, how it looks aside, and how far its lid hangs. For one of its own, begin with the profile: [What suits whom](DEVELOPMENT.md#what-suits-whom) says for fifteen kinds of people what is seen and which line says it. By hand: copy `characters/plain.h`, which is nobody, and add the lines of your eye. `characters/uchiha.h` explains every number, but its traits are those of an Uchiha: [Make a character](../main/apps/app_eyes/README.md#make-a-character). [The characters](../main/apps/app_eyes/characters/README.md) shows those that are there. It works for single eyes as well: `EYES_CHARACTERS`.

It can also have [gestures](../main/apps/app_eyes/README.md#gestures) of its own, small things that it does by itself now and then, such as a nod, and [an upper lid that hangs](../main/apps/app_eyes/README.md#a-lid-that-hangs), and [an answer of its own to a tap](../main/apps/app_eyes/README.md#the-answer-to-a-tap-and-where-the-look-rests).

For shaking it chooses among [eight answers](../main/apps/app_eyes/README.md#make-a-character).

## Its powers

<img src="images/heartbeat.gif" width="200" alt="Three tomoe: the iris thumps twice, a strong beat and a weaker one">

**What it is.** What the eye shows after a tap: it glows, thumps, turns once around, is seen twice, or becomes its negative.

**Whose they are.** The character of an eye has a list of its own effects, with a share for each: `Effects[] = {{"HawkStrike", 6}, {"Clench"}}`. The eye shows these and no others, and mostly the first. Two eyes of one pack can so have quite different powers: [The effects of a character](../main/apps/app_eyes/README.md#the-effects-of-a-character).

**How.** By hand. Most effects are a description: a few moments, and the value at each. `effects/glow.h` is an example and consists of numbers only. [Add an effect](../main/apps/app_eyes/README.md#add-an-effect) has the steps, and [the effects](../main/apps/app_eyes/effects/README.md) shows the existing ones. A pack names its effects in `EYES_EFFECTS`. Choose those that stand for something in the story of the eye: [Whose trait it is](DEVELOPMENT.md#whose-trait-it-is).

**Not yet:** an effect moves what the engine can draw: glow, distance, tightness, turn, double image, the light of the iris, a [pupil that narrows and opens](../main/apps/app_eyes/README.md#the-pupil). It cannot draw something new, such as a cut across the screen.

## From one eye to the next

<img src="images/changes/dilate.gif" width="200" alt="The pupil opens over the pattern until a thin red ring is left, and closes on the next eye">

**What it is.** How the old eye becomes the new one after a key is pressed.

**How.** For one eye in the editor of the [living page](https://yunho7687.github.io/irisling/), under *How it comes and goes*: choose one of the changes, and set its duration, its turn and its light. A pack file that you save there has it. Or make a new one by hand: numbers for the spin, the blur and the colours, and one short function that says for which two eyes it is. [Add a change](../main/apps/app_eyes/README.md#add-a-change) has the steps, and [the changes](../main/apps/app_eyes/changes/README.md) shows the existing ones. A pack names its changes in `EYES_CHANGES`. A single eye can have its own, by a line in its character: [Its own change into the next eye](../main/apps/app_eyes/README.md#its-own-change-into-the-next-eye).

<a name="a-pack-puts-it-together"></a>

## The pack

**What it is.** The choice for one watch: which eyes, in which order, with which style, character, effects and changes. This is a complete pack:

```c
#define EYES_STYLE     round
#define EYES_CHARACTER curious
#define EYES_EFFECTS   Heartbeat, Glow
#define EYES_ORDER     tanjiro, nezuko, example
```

**How.** Copy `packs/example/`, and follow [Make a pack](../main/apps/app_eyes/packs/README.md#make-a-pack). The editor writes a pack for one eye.

**Not yet:** a pack is chosen when the firmware is built. Another pack requires a new build and flashing. A pack that a watch loads as a file is on [the roadmap](ARCHITECTURE.md#the-roadmap).

## Missing features

If the engine cannot draw what an eye needs, [open an issue](https://github.com/yunho7687/irisling/issues), attach the still that shows it, and name the source of the still. Do not work around it in the pack. The line along the lids, the skin, the shade and the fold on it, and the styles for single eyes were added after such reports. [Two kinds of pull request](../CONTRIBUTING.md#two-kinds-of-pull-request) describes how a request becomes a part of the engine.

[How Irisling works](ARCHITECTURE.md#building-a-pack-into-the-firmware) describes what the engine does with these files.
