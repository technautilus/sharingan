# How Irisling works

**English** | [简体中文](ARCHITECTURE.zh-CN.md) | [日本語](ARCHITECTURE.ja.md)

This page has two parts. [Part one](#part-one-how-a-picture-is-made-step-by-step) describes in order what happens between a tap on the screen and the changed picture. It requires no knowledge of the code. [Part two](#part-two-reference) is a reference: each mechanism of the engine with its reasons, what was tried and dropped, the roadmap, and a [glossary](#glossary).

The steps for making something are in [the guide of the app](../main/apps/app_eyes/README.md). Paths on this page are below `main/apps/app_eyes/`, unless they begin with another folder of the repository.

# Part one: how a picture is made, step by step

## Overview

Irisling shows an eye on a round screen of 466 x 466 pixels. It uses no film and no stored picture. A program decides what the eye does and draws it 59 times a second.

The program has three parts. They correspond to the parts of a game: the engine, the maps, and the window in which the game runs.

```mermaid
flowchart LR
    subgraph content["Content: what this watch shows"]
        pack["a pack<br/>packs/name/pack.h"]
        shelves["shelves<br/>styles, characters,<br/>effects, changes"]
        eyes["the eyes of the pack<br/>packs/name/pack.bin"]
        pack -- names --> shelves
        pack -- names --> eyes
    end
    subgraph engine["Engine: draws any eye"]
        model["engine/model<br/>what the eye does"]
        view["engine/view<br/>how it is drawn"]
        play["engine/play<br/>plays effects"]
        kinds["engine/kinds<br/>what a part consists of"]
    end
    subgraph front["Front end: the app on the watch"]
        app["app_eyes.cpp<br/>keys, finger, shaking,<br/>two cores"]
    end
    content -- "choice.h, the one door" --> engine
    app -- "what the hand does" --> model
    model -- "the pose" --> view
    view -- "strips of pixels" --> app
    app --> panel(["the panel"])
```

- The **engine** draws an eye and moves it. It is independent of single eyes and of the chip, with the exceptions named in [Files of the engine](#files-of-the-engine).
- The **content** defines which eyes there are and how they look and behave. A **pack** is the choice for one watch: a small file of names.
- The **front end** is the app on the watch. It passes the input to the engine, and the finished pixels to the panel.

Because the engine does not depend on the chip, the same code also runs on a computer and in a browser. The tests use this.

## Handling a tap

1. **Finger.** The touch chip reports a finger. The app reads what the finger did since the last picture and passes it to `EyeScreen::touch()`.
2. **Tap or turn.** `Turntable` decides. A finger that moves turns the pattern like a heavy record, if the character of the eye says that it turns. Any other eye looks at the finger, or does what its character says. A finger that touches for a short time and hardly moves is a tap.
3. **Request.** A tap calls `Life::cast()`, which asks the eye to use its power. The eye may refuse, for example during a fight or shortly after the last use.
4. **Plan.** `Life` is the actor that decides what the eye does. It throws dice and writes a short list of steps: jump to the middle, open or narrow the lids, hold still, show an effect, let go, blink. Because of the dice the list differs from time to time.
5. **Pose.** For every picture the actor gives the state of the eye as 17 numbers, for example "looks 0.3 to the right, upper lid 20 % shut, glows at 0.8". This is the **pose**. The drawing gets no other information.
6. **Picture.** The drawing turns the pose into pixels, strip by strip, and the panel shows them.

Steps 5 and 6 repeat 59 times a second, with or without a tap. The rest of part one describes them.

## Model and view

The engine is divided into two halves:

| | `engine/model/` | `engine/view/` |
| --- | --- | --- |
| Question | *What does the eye do?* | *What does that look like?* |
| Knows | time, dice, moods, the finger | pixels, colours, edges |
| Does not know | that there are pixels | why the eye looks to the left |

The only thing passed between them is the pose (`engine/model/pose.h`):

| In the pose | What it means |
| --- | --- |
| `look` | Where the eye looks, from the middle |
| `upper`, `lower` | How far each lid is shut: 0 wide open, 1 shut |
| `glare`, `follow` | How far the lids narrow in anger, and how far they go up and down with the look |
| `white` | How much of the white of the eye is lit. 0 before the first blink: then only the iris is seen |
| `press` | A shut lid presses the ball a little flat |
| `near`, `tight` | The ball comes nearer; the pattern draws together around the pupil |
| `split`, `turn`, `glow` | The pattern is seen twice; it turns by itself; it glows |
| `negative`, `blood` | From where to where the picture is its negative; how far blood has run |

This division also helps to locate a fault. If the pose is wrong, the fault is in the model. If the pose is right and the picture is wrong, the fault is in the view. The preview tool writes the pose of each picture into a text file beside the film.

<a name="how-one-picture-is-made"></a>

## The four steps of a picture

A picture is made in four steps. The watch has two processor cores, and the work is divided so that neither waits for long.

```mermaid
sequenceDiagram
    participant A as Core with the app
    participant B as The other core
    participant P as Panel
    Note over A: wait until it is time to begin
    A->>A: read keys, finger, shaking
    A->>A: move(): the actor acts, the pose is known
    A->>B: start: tables of the colours, four jobs
    par at the same time
        A->>A: pose(): lids, ball, halo, blood
    and
        B->>B: tint(): jobs, one after the other
    end
    A->>A: take the jobs that are left
    par at the same time
        A->>A: outline(0): edges of the shapes
    and
        B->>B: outline(1): the other half
    end
    A->>A: finish()
    loop each of the 30 strips that has changed
        par at the same time
            A->>A: draw the upper 8 rows
        and
            B->>B: draw the lower 8 rows
        end
        A->>P: wait for the reading line, then send
    end
```

1. **Move** (`EyeScreen::move()`). Everything advances by the time of one refresh: the spin, the wheel under the finger, the actor. After this step the pose of the picture is fixed.
2. **Prepare** (`tint()`, `pose()`, `outline()`). Nothing is drawn yet. Tables are filled: the colour of the iris at each distance from the middle, the row at which each lid ends in each column, the position of the edges of the black shapes. Drawing a pixel is then mostly a look into a table, which is fast enough. The colours take the most work and need nothing from the lids, so the other core starts with them at once.
3. **Finish** (`finish()`). The two halves of the outlines are put together.
4. **Draw** (`draw()`). The screen is filled from the top to the bottom, in strips.

## Strips

A **strip** is 16 rows of the screen, over its whole width. The screen has 30 strips. Each is drawn in memory and sent to the panel before the picture is complete, for three reasons:

- **Memory.** A whole picture has 466 x 466 pixels of 2 bytes: 434 KB. The fast memory of the chip has 512 KB for everything, and most of it is taken. A strip needs 15 KB. There is memory for two: one is sent to the panel while the next is drawn.
- **Two cores.** Each core draws 8 of the 16 rows. They never write the same pixel, so neither waits for the other's permission.
- **No tearing.** The panel reads its own memory from the top to the bottom, one line in 34.9 µs, and turns it into light. Writing into the part that it is about to read would show the top of the old picture and the bottom of the new one in the same refresh, with a visible edge. So each strip is sent *behind* the line that is being read. The panel shows the whole new picture in its next pass.

**Most strips are not sent.** Above and below the eye the screen is black. The panel keeps what it received, so a strip that is black and was black before is neither drawn nor sent. `EyeScreen::ground()` tells whether a strip is one even background, and `Night` records what the panel has. For a whole eye 17 of the 30 strips are black. Leaving them out saves about 4 ms in each picture. A strip with nothing on it but skin and paint is kept in the same way while the lids stand still. As a safeguard, one such strip is sent again with every second picture.

## Order of drawing

The parts lie over each other like sheets. Each changes the pixels that the sheets before it have left. This is `EyeScreen::draw()`:

```mermaid
flowchart TD
    A["1. Iris, white and pattern<br/>EyeRaster, colours from Iris, shapes from EyeFigure<br/>bent by the ball: Eyeball"]
    B["2. Lids and their shadow<br/>Lids: take light away"]
    C["3. Lid line<br/>LidLine: only if the style has one"]
    D["4. Halo<br/>Halo: light around a glowing iris"]
    E["5. Skin<br/>Skin: only if the style has one"]
    F["6. Blood<br/>Tears: hangs from the lower lid"]
    G["7. Negative<br/>Inversion: turns finished pixels over"]
    H(["the strip is sent"])
    A --> B --> C --> D --> E --> F --> G --> H
```

1. **Iris, white and pattern.** For each pixel between the lids, the distance from the middle of the eye gives the colour from the table of the iris. The black shapes, for example three tomoe, lie on top, and above them the shapes that have a colour, one ink after the other. `EyeRaster` calculates how much of each pixel at an edge is covered, so that edges are smooth.
   The **ball** is not a sheet of its own. When the eye looks to the side, the flat pattern is laid on a ball that has turned (`engine/view/eyeball.h`): points move, and the round iris becomes a narrow oval. The raster asks the ball for the place of each point.
2. **Lids.** The lids are not painted. They remove the light where they stand and leave the colour of the night, black. Under the upper lid lies a shadow with a clean edge.
3. **Lid line.** Some styles have a line along the lids. The default watch has none.
4. **Halo.** If the eye glows, the light of the iris lies around it. It also reaches beyond the lids, much weaker.
5. **Skin.** Some styles have a colour around the eye, to the rim of the screen or fading into the night. It lies outside the opening of the lids and their line. Without a skin this area is black. A style can paint two things on it that move with the lids: a shade around the line, and a fold above the upper lid.
6. **Blood.** It hangs from the lower lid and runs over everything below.
7. **Negative.** It comes last, because it inverts the finished pixels, whatever they are.

Before the first blink, and whenever the lids do not matter, only the first sheet is drawn: the flat round pattern. The fast spin between two eyes shows it, too. For that spin the raster has a second method: it puts the shapes into a table by distance and angle, and blurs that table along the angle. A long blur costs no more than a short one.

## Time per picture

The panel begins a new pass every 16.82 ms: a **refresh**. That is 59 times a second. Movement is smooth if each refresh gets a new picture. So a picture may take 16.82 ms, including deciding, drawing and sending.

**A late picture.** If its first strip is not ready in time, the picture is shown one refresh later, and the panel shows the old one twice. The movement stops for 1/59 of a second and then continues. A single late picture is hardly visible. Several in a row are a stutter. The movement does not become slower: the next picture advances by two refreshes (`Rhythm`, `engine/model/rhythm.h`).

**A picture may take longer than a refresh and still be in time.** Its work begins a little before its refresh, which leaves a reserve. A picture that takes slightly too long only delays the start of the next one. A row of them uses up the reserve. For this reason the measurement gives not only whether a picture was late, but also how much more work the pictures could bear: see [How speed is measured](#how-speed-is-measured).

**A scene that is too heavy.** <a name="the-pace"></a>The engine finds the pace by itself. It draws 59 pictures a second. When a row of pictures takes a third of a refresh more than it has, all together, the rest of the scene gets a new picture in every *second* refresh: 30 a second. An even, slower rhythm looks smoother than an uneven one, and the reserve is not used up yet at that moment. The rule is the same for everything that an eye does:

- **A scene** lasts from the moment in which something begins (a finger, a power, a fight, a light, a change of eyes) until the eye is calm again. The pace goes down once in it at most, and never up before its end.
- **A calm eye** that is too heavy has 30 until the next scene is over. Then it tries 59 again.
- **One single picture** that is held up changes nothing, however long it takes.
- **The movement** is as fast as before: each picture goes on by two refreshes. A press is still answered in the next picture.

Nobody who makes an eye sets or measures anything for this. It is a few lines in `Rhythm::next()`, `engine/model/rhythm.h`, and `EyeScreen::scene()` says whether something goes on.

<a name="how-a-pack-plugs-into-this"></a>

## Building a pack into the firmware

A pack is chosen when the firmware is built, not when the watch runs:

```mermaid
flowchart TD
    opt["EYES_PACK=kimetsu<br/>(nothing: uchiha)"] --> cmake["choice.cmake<br/>is there such a pack?"]
    cmake --> choice["choice.h"]
    packh["packs/kimetsu/pack.h<br/>EYES_STYLE, EYES_ORDER, ..."] --> choice
    def["packs/left_out.h<br/>nobody's, for each line that is left out"] --> choice
    choice --> lids["styles/tanjiro.h"]
    choice --> habits["characters/plain.h"]
    choice --> powers["effects/effects.h<br/>the list of the effects"]
    choice --> ways["changes/changes.h<br/>the list of the changes"]
    packh -- "EYES_ORDER" --> order["packs/kimetsu/pack.bin<br/>the eyes that are named"]
    draw["tools/eyes/patterns/*.py<br/>drawings"] -- "bake_eyes.py, by hand,<br/>before the build" --> order
    lids & habits & powers & ways & order --> fw(["one firmware"])
```

The watch plays a file. `tools/eyes/write_packs.py` makes `pack.bin` from the names in the pack: its eyes, styles, characters, effects and changes. The build puts this file into the firmware as it is, and the app checks and reads it when it is first opened. [`FORMAT.md`](../main/apps/app_eyes/engine/pack/FORMAT.md) describes it. If the file is older than what it was made from, the build stops and says what to run. What the keys and a finger do is still code (`app_eyes.cpp`), and so is the rule of each change that says for which two eyes it is. Another pack still needs another build: loading one into a watch is [still to come](#the-roadmap).

The engine of the watch is the same for every pack. `-DEYES_PACK`, `-DEYES_STYLE` and `-DEYES_CHARACTER` only choose the file that goes into the firmware. For a style or a character of its own a build writes such a file itself. The previews and most tests on the computer still compile a pack into the engine.

### What can be changed, and which step reads it

[What you can make your own](MAKE-IT-YOUR-OWN.md) has the steps for making each of these. This table shows where they are used. The numbers of the sheets are those of the [order of drawing](#order-of-drawing).

| What can be changed | Its file, and its line in `pack.h` | What reads it, and when |
| --- | --- | --- |
| **Pattern and colours of an eye** | `tools/eyes/patterns/<name>.py`, baked into the `pack.bin` of the packs that name it. `EYES_ORDER` | *Prepare:* `Iris` makes its tables from the colours, rings and pupil. `EyeFigure` and `EyeRaster` take the outlines of the shapes. Seen in sheet 1, and in the colour of the halo, sheet 4 |
| **How the pattern stands** (`upright`) | The same drawing | *Move:* `Turntable` lets the eye swing back. Whether a pattern turns at all is a matter of the character: `Turns`. For an eye that does not turn, the list of the effects leaves out those that would turn it |
| **Shape of the eye** (a style): outline and rest of the lids, shadow | `styles/<name>.h`. `EYES_STYLE` | *Move:* `Life` asks where the lids rest and how far the look may go. *Prepare:* `Lids` makes its edges from the outline. Sheet 2 |
| ... the white, the line around the iris | The same file | *Prepare:* `Iris` puts both into its tables, beyond the rim. Sheet 1 |
| ... the size of the iris, how round the ball is | The same file | *Prepare:* `Eyeball` and `EyeRaster`: where each point lies. Sheet 1 |
| ... the line along the lids | The same file | *Prepare:* `Lids` with `LidLine`. Sheet 3 |
| ... the skin | The same file | *Prepare:* `Skin`. Sheet 5 |
| ... the shade and the fold on the skin | The same file | *Prepare:* `Paint`. The end of sheet 5 |
| **A style for single eyes** | `EYES_STYLES` | The same stages. It is put on in a picture that shows no lids |
| **How it behaves** (a character), also for single eyes | `characters/<name>.h`. `EYES_CHARACTER`, `EYES_CHARACTERS` | *Move:* only `Life`. The drawing never sees it |
| **Its powers** (effects) | `effects/<name>.h`. `EYES_EFFECTS` | *Move:* `Life` asks the list for one that this eye can show. The player moves the pose with it. Then it is seen in the sheets that read that number: `Glow` in 1 and 4, `Split` and `Turn` in 1, the blood in 6, the negative in 7 |
| **How one eye turns into the next** (changes) | `changes/<name>.h`. `EYES_CHANGES` | *A key:* the first change that fits the two eyes is taken. *Move and prepare:* `EyeFigure` and `Iris` go its way. Sheet 1 |
| **The order of the eyes** | `EYES_ORDER`, `EYES_FIRST` | *A key*, and the start of the app |

# Part two: reference

## Files of the engine

[The guide](../main/apps/app_eyes/README.md#the-parts) lists every file in `engine/` with one line each. The names on this page are classes. A class is in the file of its name: `EyeScreen` is in `engine/view/eye_screen.h`.

The engine includes only itself, standard C++ and `choice.h`. Two files are seams to the chip: `engine/view/fast_memory.h` and `engine/view/part_times.h`. On a computer they do nothing. `tests/folders_test.py` checks this. The engine is for eyes of any series, and names no eye and no series: the test checks this too. The kinds of the eyes and their tags are words of the pack, `EYES_KINDS` and `EYES_TAGS`. See [The words of a pack](../main/apps/app_eyes/packs/README.md#the-words-of-a-pack).

## The actor

`Life` (`engine/model/life.h`) has a list of at most 20 steps: wait, jump, shut the lids, open them, begin an effect, and so on. When the list is done, `plan()` writes a new one. The engine has its own dice (`engine/model/dice.h`): the same seed gives the same life on a watch, on a computer and in a browser. All tests that compare pictures rely on this.

It has four moods. *Calm:* rest, glance, lose interest, stare, glow a little. *Fight:* while the watch is shaken, one jump after another. *Won:* after a fight a **glare** with narrowed lids. An eye that does not fight answers in another way: its character names the answer, and `engine/kinds/events.h` lists them. *Power:* after a tap, or now and then by itself, a **stare** and then an effect. After a key or while a finger turns it, the eye is a flat pattern without lids until its first blink. An eye that never blinks is whole again as soon as the pattern is there and turns slowly.

`held()` in `engine/model/pose.h` keeps the numbers within what the drawing can follow, for example `near` from -0.5 to 0.5. The stare and two effects together may ask for more than each of them alone.

## The player of effects

Most **effects** are values that rise and return. So an effect is a **description** and not code: a constant that the player (`engine/play/played.h`) carries out. `effects/glow.h` is an example:

- An effect has one to four **tracks**. A track is one value that rests at 0 and moves through up to 8 **keys**: *from this moment on, go to this target, at this pace*.
- A track goes to up to 4 **outs**. An out names a **channel**, one of the numbers that an effect may move: of the pose, or how far it takes the lids and the look from where they are, and how it is mixed in: added, the larger of the two, or by steps.
- Two effects are of another kind: the negative and the blood are a **motion** of the engine with its numbers (`engine/play/moved.h`).

| Channel | An effect may take it to | What happens |
| --- | --- | --- |
| `Split` | 0 to 1 radian | The pattern is seen twice, so far apart |
| `Glow` | 0 to 1 | The iris and its halo light up |
| `Near` | -0.5 to 0.3 | The whole ball comes nearer |
| `Tight` | -0.2 to 0.2 | The pattern draws together, the rim stays |
| `Turn` | 12.6 radians to each side | The pattern turns |
| `Pupil` | -1 to 1 | The pupil gets narrower, or opens to a circle |
| `Ink1` to `Ink4` | 0 to 1 | The shapes that have this colour light up in another one |

**Why the compiler checks the limits.** `sound()` in `engine/play/track.h` checks a description while the firmware is compiled: whether it ends, stays in the limits, and fits its time. If not, the build stops with a message. A faulty effect does not reach a watch.

**Why there are no scripts.** A small language in the firmware could do more, but the time that a script takes, and whether it ends, could not be stated beforehand.

## Styles and characters

A **style** is what lies around the pattern: outline and rest of the lids, white, shadow, how round the ball is, lid line, skin. A **character** is how the eye behaves. Both are only numbers.

In the engine each is one plain value, `Style` (`engine/kinds/style.h`) and `Habits` (`engine/kinds/habits.h`), made from a list with one line for each number: its number in the table, its type, its name, its default, its unit, its limits, and a sentence. The value, the checks and the reading of a file are all made from that list, so they always agree. **A new number is one new line at the end, whose default means "as before".** Existing files of styles need no change.

A pack names one style for all its eyes with `EYES_STYLE`, and others for single eyes with `EYES_STYLES (dark, madara), (cold, itachi, sasuke)`. `EYES_CHARACTER` and `EYES_CHARACTERS` work the same way.

**What is left out.** The defaults in these lists are nobody's: a plain shape, quiet habits, no trait and no effect. A pack that names no character, or a character that leaves out a number, gets them. What an eye is comes from [its profile](../main/apps/app_eyes/packs/README.md#the-profile-of-an-eye), and its character says that and nothing else.

**What it costs.** A watch that plays its file reads every number through a pointer. By the count of the cycles a picture takes 0.1 to 0.2 ms longer than with constants. In a program on the computer that is built for one style every number is a constant in the machine code. The line `EYES_WEARS_A_STYLE` in a class selects one or the other. A style is only put on in a picture without lids, so the lids of one eye are never shown with the numbers of another.

The round pattern of all eyes of a pack has one size, because its tables have a fixed size. A style for single eyes can say a smaller iris: the whole eye is then drawn smaller, from its first blink on ([A smaller eye](../main/apps/app_eyes/packs/README.md#a-smaller-eye)). A style can also say that its iris is a tall oval: the ball of the whole eye is stretched from above, and the pattern alone stays round ([A tall iris](../main/apps/app_eyes/packs/README.md#a-tall-iris)).

## The table of the eyes

An eye is drawn in a small Python file, `tools/eyes/patterns/<name>.py`: shapes as the path of an SVG file, colours, rings, pupil. `tools/eyes/bake_eyes.py` turns all drawings into one C++ file, `packs/eye_designs.cpp`. Each shape becomes an outline of exactly 64 points, stored once with the number of times it is repeated around the middle. From this table the tool then writes the eyes of each pack into its file, `packs/<name>/pack.bin`, and that is what a build shows. The table itself is not in the firmware.

- **Why always 64 points:** any shape can turn into any other, point by point. A **change** between two eyes works this way.
- **Why the table is in the repository** and not made in each build: building the firmware needs no Python libraries, and all builds have the same outlines.
- **What it costs:** only the eyes that the pack names are in its file, and so in the firmware.

## Changes between eyes

A change (`changes/`) is a set of numbers, `Change` in `engine/kinds/change.h`: how far the eye spins, when the outlines begin to become the new ones, how strong the blur is, what the colours do. It also says for which two eyes it is. The first change in `EYES_CHANGES` that fits the two is used. The last fits every pair. The way back is the same change, run backward. If one of the two eyes does not turn (`Turns` of its character), the changes that live by their turn are passed over, and the others run without it.

## Lids, line and skin

`Lids` knows for each column at which row the upper lid ends, where the lower one begins, and where the shadow ends, in steps of 1/64 pixel. The arcs are only worked out anew if one of these answers has changed.

The **lid line** (`LidLine`) lies along the outside of the opening. The **skin** (`Skin`) is a round patch of one colour around the middle of the screen. It must be larger than the eye: a smaller one looks like a hole in the dark. It does not move when the lids move, so a strip that contains only skin is the same in the next picture and is not sent again. When the eye wakes, the skin appears in eight steps and not gradually in every picture, because each step sends the whole patch.

On the skin lies what a style paints there (`Paint`): a **shade** around the lid line and a **fold** above the upper lid. Both are made from the outer edges of the line, so they follow it. Paint only takes light away: a pixel keeps a part of each of its colours, so the light of a halo stays visible on it. `Skin` says in which rows of each piece of the lid line there is nothing but skin. There `Paint` fills the area, and it asks pixel by pixel only where an edge runs. Its tables and its code are not in the fast memory.

All of these cost nothing in a watch whose styles have none: the code is not built. A skin takes less time than it did, but the heaviest pictures with one are still late. Such scenes run at 30 pictures a second by themselves: [the pace](#the-pace).

## Fast memory

Three memories are available. The names in the code decide which one is used:

| Memory | Size | Who gets it |
| --- | --- | --- |
| **Fast memory**, inside the chip | 512 KB for everything, 11 KB left with the default in the measuring firmware, by count | `make_fast()`: the tables that the inner loops read, and the stack of the task on the other core. `FAST_CODE`: the inner loops themselves |
| PSRAM, a chip of its own | 8 MB | `make_slow()`: everything else, including the screen object itself |
| Memory of the clock (RTC) | 8 KB | Not to be used. The SDK allocates it as "internal", and it is several times slower |

A table in the wrong memory still works, but slowly. So the app writes one line into the log when it opens: `fast memory left: …, largest piece …, parts outside: none`. It must end with `none`. A lid line adds 2 KB to the table of the lids, a skin takes 3 KB of its own, and the code of both 6.7 KB more. The build counts all of it, and warns if less than 8 KB stay free: [Too little fast memory](PERFORMANCE.md#too-little-fast-memory).

## How speed is measured

Time can only be measured on a watch. There are two instruments.

**The cost sheet** runs on a computer (`tests/eye_cost_test.cpp`). It counts what the drawing is asked for: pixels, edges, strips, bytes. It compares them with `tests/cost_measured.txt`, the largest counts that a watch has drawn in time. It shows what to look at, but gives no times.

**The measuring firmware** (`-DSTOPWATCH_EYES_PROFILE=ON`, `profile.h`) presses its own keys and plays **scenes**: one eye, one effect or one fight, about eleven seconds each. The default is measured in two of its eyes. A pack with up to four eyes is measured in all of them, a larger one in two, or in one eye of each style if it has several styles. It prints over the serial port:

| Line | What it says |
| --- | --- |
| `SCENES` | Which eyes were measured |
| `POWER` | For each scene: how many pictures were late or torn, and how much work they were |
| `PARTS` | Where the time went: iris, outlines, lids, halo, waiting |
| `ROOM` | How near the scene came to a late picture. `bears` is the important number |
| `MOST`, `NEAR` | The three heaviest pictures, and the one that came nearest to being late |
| `fast memory left` | The memory, as above |

**What `bears` means.** `bears=2.25 ms`: if every picture of this scene took 2.25 ms longer, none would be late yet. It is calculated from the pictures of the run (`engine/model/room.h`), in steps of 0.25 ms, up to 4 ms.

**Rule.** An addition to the default must leave 0.5 ms in every scene. No picture may be late or torn.

**Influence of the dice.** Two runs of the same firmware throw different dice, so the numbers of a scene vary from run to run. `bears` of a scene can change, for example, if the eye begins to glow by itself during it. The glow and the fight of the first eye are played three times: compare these before judging a difference.

## Tried and dropped

| What | Why not |
| --- | --- |
| Keeping the other core awake between two strips, so that it need not be woken (`a6082be`, taken back in `a120fe5`) | The heaviest pictures did not become cheaper, and the core was awake without work for 0.85 ms of each picture. The wait between the cores comes from halves that are not equally heavy, not from waking |
| Making the tables of the colours in two halves (until `e004cf4`) | One core waited for the other. Four jobs, and whoever is free takes the next |
| Sending every strip in every picture (until `986a9a7`) | A black strip is drawn in 60 µs, but the bus needs up to 370 µs to carry it |
| A library call for each pair of pixels, a division in a loop | See [the lessons](DEVELOPMENT.md#lessons) |
| Shapes for the negative, or curves for one single effect | They would make every picture heavier, or be of use to one eye only |
| A language for scripts in the firmware; packs that bring code for pixels | Their cost could not be stated, and a foreign file could stop the watch |
| Text on the watch while the eye is shown | Only the eye is to be shown |

## The roadmap

State of December 2026. `git log` has the current state.

| | What |
| --- | --- |
| **Done** | Effects as descriptions. Packs as files of names. Engine and content apart, with a test at the border. The cost sheet, and the room in the measuring run. Styles and characters as values, also for single eyes. Patterns that stand upright. The lid line. The skin, as a first version. Limits for effects and for the pose. Kinds and tags: a pack has its own words for its eyes. Eyes from bytes: the watch reads its eyes from the file of the pack, with their styles, characters, effects and changes. A smaller iris for single eyes. An iris that is a tall oval. Effects for single eyes, by a list in the character. Effects that move the lids and the look. What a pack does not say is nobody's, and no longer the Uchiha's. A character says how it answers to shaking, whether its pattern turns, and what it does under a finger. Changes that do not turn a pattern. Gestures: an eye nods or twitches by itself. An answer of its own to a tap, and a point where the look rests. The engine finds the pace of each scene by itself, 59 or an even 30 pictures a second. Shapes with a colour, highlights that do not turn, and shapes that light up with an effect. One table in the character for what the eye does at each event, also in the file of the pack. The [living page](https://yunho7687.github.io/irisling/) with its editor, in English, Chinese and Japanese. |
| **Not there** | Colours and highlights of a shape in the editor of the living page: they are made in the drawing ([issue 160](https://github.com/yunho7687/irisling/issues/160)). The faces of the lids in the calm life of an eye, beyond an effect, a gesture and shaking ([issue 9](https://github.com/yunho7687/irisling/issues/9)). The controls in the file of the pack. One way through the engine on the computer, where the tests and previews also compile a pack ([issue 162](https://github.com/yunho7687/irisling/issues/162)). **A pack without a new build:** the watch looks for the file of another pack in the partition `packs` of `partitions.csv`, but nothing writes one there. |

## Glossary

| Word | What it means here |
| --- | --- |
| **bears** | How much more work every picture of a scene could take before one is late, in ms |
| **ball** | The eyeball. The flat pattern is laid on it when the eye looks aside |
| **bake** | Turn the drawings of the eyes into the C++ table |
| **change** | How one eye turns into the next one after a key |
| **channel** | A number of the pose that an effect may move |
| **character** | How an eye behaves, in numbers. In code: `Habits` |
| **content** | Packs, styles, characters, effects, changes, eyes |
| **cost** | What a picture takes of its refresh, without the waiting for the reading line |
| **default**, or *the watch as it comes* | The build without a pack: the pack `uchiha`. It is a pack like any other: no other pack takes anything from it |
| **nobody's**, or *plain* | What an eye has that its pack does not say: a level shape, quiet habits, no effect, no trait. `packs/left_out.h`, `styles/plain.h`, `characters/plain.h` |
| **design** | One eye as data: `EyeDesign` |
| **dice** | The random numbers of the engine. The same seed gives the same life |
| **effect** | What shows the power of an eye |
| **engine** | `engine/`: all that draws and moves an eye, and names none |
| **fast memory** | The memory inside the chip |
| **film** | The pictures of some seconds, one after the other, drawn on a computer |
| **front end** | The app on the watch, around the engine |
| **glare** | Narrowed lids after a fight |
| **halo** | The light around an iris that glows |
| **late** | A picture that is shown one refresh after its own |
| **life** | The actor behind the eye |
| **lids, line, skin** | What lies around the opening of the eye |
| **motion** | An effect that is built into the engine: the negative and the blood |
| **mirror** | A right eye, made from the style of a left one |
| **night** | The black around the eye |
| **pack** | The choice of eyes, looks and behaviour for one watch |
| **part** | In content: a style, a character, an effect or a change, a file on its shelf. In the drawing: a sheet of the picture, such as the lids |
| **pose** | The numbers that say how the eye stands in one picture |
| **power** | What the eye does after a tap |
| **refresh** | One pass of the panel: 16.82 ms |
| **room** | The time that a scene has left. Measured as `bears` |
| **scene** | One eye with one effect or one fight in a measuring run |
| **shelf** | A folder of parts: `styles/`, `characters/`, `effects/`, `changes/` |
| **stare** | The look straight ahead before the power: the ball a little nearer, the pattern tighter |
| **strip** | 16 rows of the screen. A picture has 30 |
| **style** | The shape and the colours around the pattern, in numbers |
| **tomoe** | The comma of the Sharingan |
| **torn** | A picture whose top and bottom come from two moments |
| **track, key, out** | Of what the description of an effect is made |
| **upright** | Of an eye that swings back when the finger lets go, such as a slit |
| **white** | The white of the eye, also when a style gives it another colour |
