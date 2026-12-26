# Sharingan

The app that turns the round screen into an eye. [The README of the repository](../../../README.md) shows what it does and how to use it. This page is for those who want to read the code, or add something of their own.

Nothing of the eye is a stored picture or a film. For every refresh of the panel, 59 times a second, the app works out a **pose**: where the eye looks, how its lids stand, what its power shows. Then it draws the eye in that pose. A picture has to be ready within one refresh, 16.8 ms, on both cores of an ESP32-S3.

## The parts

| Folder | What it holds |
| --- | --- |
| `model/` | What the eye is and does, without a pixel and without the hardware. |
| `effects/` | What shows the power of the eye: one file for each effect. |
| `view/` | The drawing. |
| `app_eyes.cpp` | The app itself: it reads the keys, the finger and the motion sensor, and sends each picture to the panel in strips. `partner.h` lets the second core do half of the work. |
| `profile.h`, `soak.h` | Measurements and long tests on the watch. They are only built when asked for. |

In `model/`:

| File | What it is |
| --- | --- |
| `eye_design.h`, `eye_designs.cpp` | An eye: its shapes, colours and rings. The 27 eyes are made by [`tools/eyes/bake_eyes.py`](../../../tools/eyes/bake_eyes.py). |
| `life.h` | Somebody behind the eye who decides what it does next, and a body that follows: blinks, glances, the fight, the power. |
| `pose.h` | What the life gives for each picture. It is all that the drawing is told. |
| `feel.h` | Every number that can be felt: times, paces, how far a lid opens, how one eye turns into the next. |
| `turntable.h`, `finger_speed.h`, `circle_finder.h` | The finger: a tap, or a hand on a heavy turntable. |
| `eye_input.h`, `shaking.h` | The two keys, and what counts as shaking the watch. |
| `rhythm.h`, `opening.h` | In which refresh a picture is sent, and how the app gets its memory. |
| `soft.h`, `dice.h` | A number that follows its target softly, and the dice. |

In `view/`:

| File | What it is |
| --- | --- |
| `eye_screen` | The whole screen: it holds the parts below, and makes one picture of them. |
| `eye_figure` | The shapes of an eye, how they turn, and how one eye becomes another. |
| `eye_raster` | Fills the shapes, pixel by pixel. |
| `iris` | The colours, which depend only on the distance from the middle. |
| `lids` | The two lids. They are never drawn: they take the light away where they stand. |
| `eyeball.h` | Puts the flat pattern on a ball that turns with the look. |

A picture is made in four steps. `EyeScreen::update()` moves everything on by the time of one refresh and asks the life for its pose. `prepare()` runs once on each core and makes the colours and the outlines. `finish()` ends that. Then `draw()` fills the 30 strips of 16 rows from the top, each strip half on one core and half on the other, and the app sends every strip just behind the line that the panel is reading.

## Effects of the power

When the eye uses its power, after a tap or now and then by itself, it first looks straight at you. Then something shows the power: its pattern turns once around, or is seen twice for a moment, or its rings are pushed out. Each of these is an **effect**: one file in `effects/` with its own numbers, which knows nothing of the other effects.

The work is shared like this:

- `model/life.h` does the acting: the look, the lids, how long the stare lasts, how tired the eye is afterwards.
- `effects/effects.h` lists all effects and decides which of them one use of the power shows.
- An effect says how it changes the pose, picture by picture, and when it is over.

An effect is a class that answers these questions (`effects/effect.h`):

| Function | What it says or does |
| --- | --- |
| `name()` | Its name, for the films and the tests. |
| `fits(eye)` | Whether this eye can show it. Rings alone cannot be seen to turn, for example. |
| `plan(cue, dice)` | It is going to be used. It throws the dice for how it will be this time, and returns how long it takes. `cue.pace` says how fast this eye does things: a strong eye is slow. |
| `begin()` | It starts. |
| `update(seconds)` | Once for each picture, until it is over. |
| `stop()` | A key, a finger or a fight cuts the power short. What is still seen must end by itself, soon and softly. |
| `over()` | Nothing of it is in the picture any more. |
| `left()` | Seconds until then. |
| `show(pose)` | What it changes in the pose of this picture. |

An effect draws nothing. It changes numbers of the pose, and `view/` draws the pose. These are the numbers an effect may change today:

| In the pose | What it means |
| --- | --- |
| `turn` | The pattern turns by itself by this angle in this picture. |
| `split` | The pattern is seen twice, this many radians apart. |
| `near`, `tight` | The ball comes nearer, and its pattern draws together. |
| `look`, `upper`, `lower`, `glare` | Where the eye looks and how its lids stand. The life sets these; an effect should have a good reason to touch them. |

If your effect needs something new in the picture, such as a new light or something drawn over the eye, the pose gets a new number and `view/` learns to draw it. That is a change to the foundation: please open an issue first.

### Add an effect

1. Copy `effects/turn.h` to `effects/<name>.h`, rename the class, and make it yours. Its numbers stay in this file, as constants with a comment each.
2. In `effects/effects.h`, add `#include "<name>.h"` and put the class into `Roster`. This is the one place that knows all effects; nothing else has to change. New effects go to the end of the list: the dice pick by position, and the existing ones stay as they are.
3. Copy `tests/effects/turn_test.cpp` to `tests/effects/<name>_test.cpp`. The build finds it by itself. `check()` from `tests/effects/effect_check.h` tests what every effect must keep; add what is special about yours.
4. Look at it, alone, on any eye that can show it:

   ```bash
   cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
   build/eyes_preview/gaze_preview effect out.rgb "宇智波鼬" <name>
   magick -delay 2 -size 233x233 -depth 8 rgb:out.rgb out.gif    # with ImageMagick
   ```

   The eyes are named as in `tools/eyes/bake_eyes.py`. `out.rgb.txt` holds one line for each picture with the pose.
5. Run the tests: see below.

What every effect must keep:

- It is the same again from the same dice. Throw them only in `plan()`.
- It ends by itself, and soon after `stop()`. It leaves the pose as it found it: a pattern that has turned lies exactly as it lay.
- It tells the truth about its time in `plan()` and `left()`: the lids and the look wait for it.
- It does not call another effect, and it does not read the clock or the hardware.
- It costs no more time than a picture has. `update()` and `show()` run once for a picture, so anything reasonable is fine there. What costs is what the pose asks of the drawing: a pattern that is seen twice is drawn twice.

### Which effect is shown

`Effects::pick()` in `effects/effects.h` decides: one effect that the eye can show, and not the one of the last time. One time in four a second one follows when the first is over. They never run on top of each other. Only the eyes with rings do the same every time: the rings are pushed out, and what can turn turns with that.

## What is whose

If you work on one effect, these files are yours:

- `effects/<name>.h`
- `tests/effects/<name>_test.cpp`
- your two lines in `effects/effects.h`

These are the foundation. Many things depend on them, and the look of the eye is tuned in them, so please open an issue before you change them:

- `model/life.h`, `model/feel.h`, `model/pose.h`: the acting, with the shape of the lids and the way one kind of eye differs from another.
- `view/`: the drawing, which is tuned for speed.
- `effects/effect.h` and the rules in `Effects::pick()`.

## Tests and previews

All tests run on the computer. [CONTRIBUTING.md](../../../CONTRIBUTING.md) has the command that builds and runs them all. Those of this app are `tests/eye_*_test.cpp`, `tests/turntable_test.cpp` and `tests/effects/`.

[`tools/eyes_preview`](../../../tools/eyes_preview/CMakeLists.txt) draws with the code of the watch. `eyes_preview` writes every eye and every change between two eyes as PNG files. `gaze_preview` (see the top of [`gaze_preview.cpp`](../../../tools/eyes_preview/gaze_preview.cpp)) films the living eye: `film` plays some seconds with taps, a key or shaking, `effect` one use of the power with one effect, and `poses` the lids and looks one by one.

`python3 tests/eye_faults.py` puts one fault after the other into a copy of the code and looks whether a test finds it. It takes a long time; give it the names of single faults to try only those.

## On the watch

`idf.py -DSTOPWATCH_EYES_PROFILE=ON build` makes a firmware in which the app presses its own keys and prints how long every picture took. `-DSTOPWATCH_EYES_SOAK=1` to `6` builds one of the long tests in `soak.h`. Both print over the serial port.

## Credits

[CREDITS.md](CREDITS.md) names the drawings that the shapes of the eyes come from, and their licence.
