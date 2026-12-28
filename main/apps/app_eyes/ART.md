# Drawing an eye that people know

An eye of this app is a famous eye: one that a professional designed for a series, and that somebody who has seen the series knows at a glance. You do not invent it. You measure it from a still and write down what you measured. This page says how, and what goes wrong when it is done another way.

[Add an eye](README.md#add-an-eye) and [Make a style](README.md#make-a-style) say how the files are written. This page is about what to write in them. How the eye behaves is not measured from a still: it comes from [its profile](packs/README.md#the-profile-of-an-eye), which is written first. Both are content, a drawing in [`tools/eyes/patterns/`](../../../tools/eyes/patterns) and a file of numbers in [`styles/`](styles): the engine, `engine/`, stays as it is.

![Five eyes at rest, each with the size of the wrist in a corner: Itachi's of the watch as it comes, Tanjiro's, Rengoku's, Muzan's and Makima's](../../../docs/images/art/good.png)

## Why the eyes of the series hold

Every eye above was designed by somebody whose work it is, and they have the same few things in common:

- **One motif.** Three tomoe, one slit, two rings. It is repeated or it stands alone, and nothing else competes with it.
- **Room.** Most of the iris is colour. In Itachi's eye about seven tenths are red and three tenths are black, and the pupil is a sixth of the iris.
- **Few tones.** Red, black and a white. A second colour is rare, and when it is there it has a clean edge.
- **One weight of line.** Strokes of one eye have one width, or two that differ clearly.
- **Lids that were drawn, too.** The upper lid is the heavier and longer line, it lies on the iris or over the top of it, and white is seen at the sides of the iris and not above or below it. The lids are half of the character: Itachi's eye is his without its pattern.

An eye that somebody makes up in an afternoon has none of this behind it, and it shows.

## The way of working

1. **Choose a famous eye.** The test: would somebody who knows the series name the character from the eye alone, without the face? An eye that is one plain colour fails it. Then read [what the watch cannot draw today](README.md#add-an-eye). If the thing that makes the eye known is on that list, it is not an eye for today: say so in an issue, and do not fake it.
2. **Gather references.** Two or more stills in which the eye is seen from the front and large, the iris sixty pixels wide or more. The pages of the characters on the official site of a series are the best source. Keep them outside the repository: they are not yours, and they are never committed. Note where each came from.
3. **Measure before you draw.** Crop the eye and write down, as parts of the radius of the iris:
   - the iris: round or tall, and how much of the opening of the eye it takes;
   - the pupil: its shape and its size;
   - the marks: how many, where each begins and ends, how wide it is;
   - the colours: pick them from the still, in the middle, half way out and at the rim, and the colour of the outline, which is seldom black;
   - the lids: where the corners lie, how much of the iris the upper lid covers, and where white is seen.

   A drawing is 150 units from the middle to the rim, so a part of the radius times 150 is the number that you write.
4. **Draw it, and put it beside the reference.** At the same size, on one screen. `gaze_preview poses` gives the eye at rest, staring, looking into a corner and glaring, and [`sheet.py`](../../../tools/eyes_preview/sheet.py) puts them on one picture:

   ```bash
   build/preview_<pack>/gaze_preview poses build/poses.rgb <name>
   python3 tools/eyes_preview/sheet.py build/poses.png --size 466 --pictures 0,5,1,6 build/poses.rgb
   ```

5. **Look at the size of the wrist first.** Shrink the picture to about 110 pixels: that is near to what the wrist shows. What cannot be read there is not there. A line thinner than 3 units is gone, and a gap narrower than 4 closes.
6. **Correct one thing, and compare again.** Three rounds are usual. Stop when somebody who knows the series names the eye without being told.
7. **Look at it alive.** A film of twenty seconds: the blink, the look aside, the glare. A pattern that is right at rest can be wrong when a lid cuts it.

## How an eye becomes deformed

![Five weak eyes at rest: white all around a violet iris, a green iris with sixteen equal strokes, a red one with marks of three sizes, one that is mostly black, and one whose dark upper part runs into the lid](../../../docs/images/art/weak.png)

These five were in this repository, or on the way to it. Each stands for a mistake that is easy to make.

- **White all around the iris.** At rest the lids touch the iris or cover a part of it. An iris that floats in white is a stare: right for a moment, and for the few characters who are drawn so, and startled as the rest of everybody else.
- **The lemon.** Two equal bows between two pointed corners are the sign for an eye, not an eye. In a still the two lids differ, and so do the two corners. Measure them.
- **The face of a clock.** Equal strokes at equal distances all around. A designer draws strokes of uneven length at uneven distances, or one motif that can be counted.
- **Marks of several sizes.** Beads, a ring, more beads, a second ring. Nothing leads, and at the size of the wrist it is a lump.
- **More black than colour.** The eye becomes a dark hole. Keep six tenths of the iris in colour.
- **A bite out of the eye.** A dark shape that reaches the rim meets a lid that is dark too, and the two run together. Leave a ring of the iris free around it: [`tanjiro.py`](../../../tools/eyes/patterns/tanjiro.py) keeps 11 units.
- **A target where the still has a glow, or a glow where it has rings.** The colours are measured like the shapes: two that lie 0.02 apart make an edge, and two that lie far apart make a glow.
- **Pure black and pure white.** A series seldom uses them. The outline of Rengoku's iris is a dark brown and the white of the Uchiha is a cool grey. Pick the colours from the still.
- **What the still does not have.** A star in the pupil, a second outline, a sparkle. If it is not in the reference, it is not in the eye.
- **A trick for what the watch cannot draw.** A highlight that is cut out of a shape turns with the pattern (draw it as [a light](README.md#lights)), and a tall iris that is drawn as a round one with black sides is a mask. What the watch cannot draw, leave out, say in the README of your pack what is missing, and ask for it in an issue.

## The lids

The shape of the eye is measured like its pattern, in radii of the iris: how far the corners are from the middle, how much higher the outer one lies, how high the upper lid stands. [`styles/kimetsu.h`](styles/kimetsu.h) and [`styles/makima.h`](styles/makima.h) say in their comments what was measured, and are better to begin with than a style that was not made after a still.

- At rest the lids touch the iris above and below, or the upper one lies over its top. White is at the sides.
- The upper lid covers more than the lower one. In most eyes it takes a tenth to a quarter of the iris.
- A lid cannot meet its corner more steeply than about three to one: the test of a style fails for it. So a round eye cannot be made today.
- A pack has one shape for all its eyes. Put eyes of one build into one pack.

## In a pull request

- Say which stills you measured: the series, and where the picture is. Add your render, at rest and at the size of the wrist. Do not add the still.
- The README of your pack says what is not certain, and what the still shows that the watch cannot draw.
- [CREDITS.md](CREDITS.md) names the series and whose design the eye is.
