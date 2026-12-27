# How Irisling works

**English** | [简体中文](ARCHITECTURE.zh-CN.md)

This page has two parts. [The first](#part-one-from-a-tap-to-the-light) can be read from top to bottom by anybody who is curious, also without having seen the code: it follows a tap on the glass until the light on the panel changes. [The second](#part-two-for-looking-things-up) is for looking things up: each mechanism of the engine with its reasons, what was tried and dropped, the roadmap, and a [glossary](#glossary) with the words of the project.

Steps for making something are not here: they are in [the guide of the app](../main/apps/app_eyes/README.md). Paths on this page are below `main/apps/app_eyes/`, unless they begin with another folder of the repository.

# Part one: from a tap to the light

## The big picture

Irisling shows an eye on a round screen of 466 x 466 pixels. There is no film and no stored picture in it. There is a small program that plays a living eye, and draws what it does 59 times a second.

That program has three places. Think of a game: there is an engine, there are maps, and there is the window in which it runs.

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

- The **engine** can draw an eye and make it live. It knows no eye by name, and nothing about the chip.
- The **content** says which eyes there are and how they look and behave. A **pack** is the choice for one watch: a small file of names.
- The **front end** is the app on the watch. It tells the engine what the hand does, and carries the finished pixels to the panel.

Because the engine knows no chip, the same code also runs on a computer and in a browser. That is how it is tested.

## You tap: what happens

1. **The finger.** The touch chip reports a finger. The app reads what it did since the last picture and passes it on: `EyeScreen::touch()`.
2. **A tap or a hand?** `Turntable` decides. A finger that moves turns the pattern like a heavy record. A finger that was there only for a moment and hardly moved is a tap.
3. **The wish.** A tap calls `Life::cast()`: *use your power.* The eye may refuse, for example in the middle of a fight, or when it has only just done so.
4. **The plan.** `Life` is the actor behind the eye. It throws dice and writes itself a short list of steps: jump to the middle, open or narrow the lids, hold still, show an effect, let go, blink. The dice make each time a little different.
5. **The pose.** For every picture the actor says how the eye stands right now: 17 numbers, for example "looks 0.3 to the right, upper lid 20 % shut, glows at 0.8". This is the **pose**, and it is all that the drawing gets to know.
6. **The picture.** The drawing turns the pose into pixels, strip by strip, and the panel shows them.

Steps 5 and 6 repeat 59 times a second, whether you tap or not. The rest of this part is about them.

## Who decides, and who draws

The most important line in the engine runs between two halves:

| | `engine/model/` | `engine/view/` |
| --- | --- | --- |
| Asks | *What does the eye do?* | *What does that look like?* |
| Knows | time, dice, moods, the finger | pixels, colours, edges |
| Does not know | that there are pixels | why the eye looks to the left |

Between them stands the pose (`engine/model/pose.h`):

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

This makes it easy to follow a fault. If the pose is wrong, look in the model. If the pose is right and the picture wrong, look in the view. The preview tool writes the pose of each picture into a text file beside the film.

## How one picture is made

A picture is made in four steps. The watch has two processor cores, and the work is cut so that neither waits for long.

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

1. **Move** (`EyeScreen::move()`). Everything goes on by the time of one refresh: the spin, the wheel under the finger, the actor. At the end the pose of this picture is fixed.
2. **Prepare** (`tint()`, `pose()`, `outline()`). Nothing is drawn yet, but tables are filled: which colour the iris has at each distance from the middle, at which row each lid ends in each column, where the edges of the black shapes run. A pixel is then mostly a look into a table, and that is why this is fast enough. The colours are the most work and need nothing from the lids, so the other core starts with them at once.
3. **Finish** (`finish()`). The two halves of the outlines are put together.
4. **Draw** (`draw()`). The screen is filled from the top to the bottom, in strips.

## Why strips

A **strip** is 16 rows of the screen, over its whole width. There are 30 of them. Each is drawn in memory and sent to the panel before the picture is complete. There are three reasons:

- **Memory.** A whole picture has 466 x 466 pixels of 2 bytes: 434 KB. The fast memory of the chip has 512 KB for everything, and most of that is taken. A strip needs 15 KB, and there are two of them: one is on its way to the panel while the next is drawn.
- **Two cores.** Each core draws 8 of the 16 rows. They never touch the same pixel, so nobody has to wait for permission.
- **No tearing.** The panel reads its own memory from the top to the bottom, one line in 34.9 µs, and turns it into light. If we wrote into the part that it is about to read, one refresh would show the top of the old picture and the bottom of the new one: a visible crack. So each strip is sent just *behind* the line that is being read. The panel sees all of the new picture in its next pass.

**Most strips are not sent at all.** Above and below the eye the screen is black. The panel remembers what it got, so a strip that is black and was black before is neither drawn nor sent. `EyeScreen::ground()` says of a strip whether it is one even background, and `Night` remembers what the panel has. For a whole eye 17 of the 30 strips are black, and leaving them out saves about 4 ms in each picture. To be safe, with every second picture one black strip is sent again.

## What is drawn in a strip, and in which order

The parts lie over each other like sheets. Each works on the pixels that the ones before it have left. This is `EyeScreen::draw()`:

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

1. **Iris, white and pattern.** For each pixel between the lids: how far is it from the middle of the eye? The table of the iris knows the colour for that distance. The black shapes, for example three tomoe, lie on top: `EyeRaster` works out how much of each pixel at an edge is covered, so that edges are smooth.
   The **ball** is no sheet of its own. When the eye looks to the side, the flat pattern is laid on a ball that has turned (`engine/view/eyeball.h`): points move, and the round iris becomes a narrow oval. The raster asks the ball where each point goes.
2. **Lids.** They are not painted. They take away the light where they stand, in the colour of the night, black. Under the upper lid lies a shadow with a clean edge.
3. **Lid line.** Some styles have a drawn line along the lids. The watch as it comes has none.
4. **Halo.** If the eye glows, the light of the iris lies around it, and, much weaker, also beyond the lids.
5. **Skin.** Some styles have a colour around the eye, to the rim of the screen or fading into the night. It lies outside the opening of the lids and their line, where else there is only black.
6. **Blood.** It hangs from the lower lid and runs over everything below.
7. **Negative.** It comes last, because it turns the finished pixels over, whatever they are.

Before the first blink, and whenever the lids do not matter, only the first sheet is drawn: the flat round pattern. It is also what you see in a fast spin between two eyes. For that spin the raster has a second method: it puts the shapes into a table by distance and angle, and blurs that table along the angle. A long blur then costs no more than a short one.

## Why everything is about 16.82 milliseconds

The panel begins a new pass every 16.82 ms: a **refresh**. That is 59 times a second. If each refresh gets a new picture, movement is smooth. So a picture may take 16.82 ms, with everything: thinking, drawing and sending.

**When a picture is late.** If its first strip is not ready in time, the picture goes out one refresh later, and the panel shows the old one twice. The movement stops for 1/59 of a second and then goes on. Once is hardly seen. In a row it is a stutter. The movement does not become slower in this case: the next picture goes on by two refreshes (`Rhythm`, `engine/model/rhythm.h`).

**A picture may cost more than a refresh and still be in time.** Its work begins a little before its refresh, so there is something to spare. A picture that is a bit too long only makes the next one begin later. It takes a row of them to use that up. This is why we measure not only "was one late?" but also "how much more could it bear?": see [How speed is measured](#how-speed-is-measured).

**When a change is too heavy.** While one eye spins into another, two pictures in a row that take more than 7/6 of a refresh switch the rest of that spin to a new picture in every *second* refresh. An even, slower rhythm looks better than one that stumbles.

## How a pack plugs into this

A pack is chosen when the firmware is built, not when the watch runs. This is what happens then:

```mermaid
flowchart TD
    opt["EYES_PACK=kimetsu<br/>(nothing: uchiha)"] --> cmake["choice.cmake<br/>is there such a pack?"]
    cmake --> choice["choice.h"]
    packh["packs/kimetsu/pack.h<br/>EYES_STYLE, EYES_ORDER, ..."] --> choice
    def["packs/uchiha/pack.h<br/>for each line that is left out"] --> choice
    choice --> lids["styles/kimetsu.h"]
    choice --> habits["characters/uchiha.h"]
    choice --> powers["effects/effects.h<br/>the list of the effects"]
    choice --> ways["changes/changes.h<br/>the list of the changes"]
    packh -- "EYES_ORDER" --> order["packs/kimetsu/pack.bin<br/>the eyes that are named"]
    draw["tools/eyes/patterns/*.py<br/>drawings"] -- "bake_eyes.py, by hand,<br/>before the build" --> order
    lids & habits & powers & ways & order --> fw(["one firmware"])
```

So most of a pack is not something that the engine opens and reads. Its names decide which files the compiler sees, and the numbers of those files become part of the program. That is fast, and it is why another pack needs another build. Only the eyes are data already: the build puts the file `pack.bin` into the firmware as it is, and the app checks and reads it when it is first opened. [`FORMAT.md`](../main/apps/app_eyes/engine/pack/FORMAT.md) describes that file. A whole pack as a file that a watch can load is [still to come](#the-roadmap).

### What you can make your own, and which stage reads it

[What you can make your own](MAKE-IT-YOUR-OWN.md) says how to make each of these. Here is where they go. The sheets are those of [the strip](#what-is-drawn-in-a-strip-and-in-which-order).

| Your own ... | Its file, and its line in `pack.h` | Who reads it, and when |
| --- | --- | --- |
| **Pattern and colours of an eye** | `tools/eyes/patterns/<name>.py`, baked into the `pack.bin` of the packs that name it. `EYES_ORDER` | *Prepare:* `Iris` makes its tables from the colours, rings and pupil. `EyeFigure` and `EyeRaster` take the outlines of the shapes. Seen in sheet 1, and in the colour of the halo, sheet 4 |
| **How the pattern stands** (`upright`, `turns`) | The same drawing | *Move:* `Turntable` lets the eye swing back. The list of the effects leaves out those that would turn it |
| **Shape of the eye** (a style): outline and rest of the lids, shadow | `styles/<name>.h`. `EYES_STYLE` | *Move:* `Life` asks where the lids rest and how far the look may go. *Prepare:* `Lids` makes its edges from the outline. Sheet 2 |
| ... the white, the line around the iris | The same file | *Prepare:* `Iris` puts both into its tables, beyond the rim. Sheet 1 |
| ... the size of the iris, how round the ball is | The same file | *Prepare:* `Eyeball` and `EyeRaster`: where each point lies. Sheet 1 |
| ... the line along the lids | The same file | *Prepare:* `Lids` with `LidLine`. Sheet 3 |
| ... the skin | The same file | *Prepare:* `Skin`. Sheet 5 |
| **A style for single eyes** | `EYES_STYLES` | The same stages. It is put on in a picture that shows no lids |
| **How it behaves** (a character), also for single eyes | `characters/<name>.h`. `EYES_CHARACTER`, `EYES_CHARACTERS` | *Move:* only `Life`. The drawing never sees it |
| **Its powers** (effects) | `effects/<name>.h`. `EYES_EFFECTS` | *Move:* `Life` asks the list for one that this eye can show. The player moves the pose with it. Then it is seen in the sheets that read that number: `Glow` in 1 and 4, `Split` and `Turn` in 1, the blood in 6, the negative in 7 |
| **How one eye turns into the next** (changes) | `changes/<name>.h`. `EYES_CHANGES` | *A key:* the first change that fits the two eyes is taken. *Move and prepare:* `EyeFigure` and `Iris` go its way. Sheet 1 |
| **The order of the eyes** | `EYES_ORDER`, `EYES_FIRST` | *A key*, and the start of the app |

That is the whole path: a hand, an actor, a pose, a few tables, thirty strips, and light.

# Part two: for looking things up

## Files of the engine

[The guide](../main/apps/app_eyes/README.md#the-parts) lists every file in `engine/` with one line each. The names on this page are classes; a class is in the file of its name: `EyeScreen` in `engine/view/eye_screen.h`.

The engine includes itself, standard C++ and `choice.h`, and nothing else. Two files are seams to the chip: `engine/view/fast_memory.h` and `engine/view/part_times.h`. On a computer they do nothing. `tests/folders_test.py` checks this, and that the engine is for eyes of any series: it names no eye and no series. The kinds of its eyes and their tags are words of the pack: `EYES_KINDS` and `EYES_TAGS`, see [The words of a pack](../main/apps/app_eyes/packs/README.md#the-words-of-a-pack).

## The actor

`Life` (`engine/model/life.h`) has a list of at most 20 steps: wait, jump, shut the lids, open them, begin an effect, and so on. When the list is done, `plan()` writes a new one. Its dice are its own (`engine/model/dice.h`): the same seed gives the same life, on a watch, on a computer and in a browser. All tests that compare pictures stand on that.

What it does falls into four moods. *Calm:* rest, glance, lose interest, stare, glow a little. *Fight:* while the watch is shaken, one jump after another. *Won:* after a fight a **glare** with narrowed lids. *Power:* after a tap, or now and then by itself, a **stare** and then an effect. After a key or while a finger turns it, the eye is a flat pattern without lids until its first blink.

`held()` in `engine/model/pose.h` keeps the numbers within what the drawing can follow, for example `near` from -0.5 to 0.5. The stare and two effects together may ask for more than any of them alone.

## The player of effects

Most **effects** are values that come and go. So an effect is not code but a **description**, a constant that the player (`engine/play/played.h`) carries out. `effects/glow.h` is one:

- An effect has one or two **tracks**. A track is one value that rests at 0 and moves through up to 8 **keys**: *from this moment on, go to this target, at this pace*.
- A track goes to up to 4 **outs**. An out names a **channel**, one of the numbers of the pose that an effect may move, and how it is mixed in: added, the larger of the two, or by steps.
- Two effects are of another kind: the negative and the blood are a **motion** of the engine with its numbers (`engine/play/moved.h`).

| Channel | An effect may take it to | What happens |
| --- | --- | --- |
| `Split` | 0 to 1 radian | The pattern is seen twice, so far apart |
| `Glow` | 0 to 1 | The iris and its halo light up |
| `Near` | -0.5 to 0.3 | The whole ball comes nearer |
| `Tight` | -0.2 to 0.2 | The pattern draws together, the rim stays |
| `Turn` | 12.6 radians to each side | The pattern turns |

**Why the limits are in the compiler.** `sound()` in `engine/play/track.h` looks through a description while the firmware is compiled: does it end, does it stay in the limits, does its time fit? One that does not is refused with a message. So a mistake in an effect cannot reach a watch.

**Why no scripts.** A small language in the firmware could do more, but nobody could say beforehand what a script costs, or that it ends.

## Styles and characters

A **style** is what lies around the pattern: outline and rest of the lids, white, shadow, how round the ball is, lid line, skin. A **character** is how the eye behaves. Both are only numbers.

In the engine each is one plain value, `Style` (`engine/kinds/style.h`) and `Habits` (`engine/kinds/habits.h`), made from a list with one line for each number: its number in the table, its type, its name, its default, its unit, its limits, and a sentence. The value, the checks and the way a file is read all come from that list, so they cannot disagree. **A new number is one new line at the end, whose default means "as before".** No file of a style has to change then.

A pack names one style for all its eyes with `EYES_STYLE`, and others for single eyes with `EYES_STYLES (dark, madara), (cold, itachi, sasuke)`. `EYES_CHARACTER` and `EYES_CHARACTERS` work the same way.

**What it costs.** With one style in the build, every number is a constant in the machine code, as if it had been written there. With more, the parts read them through a pointer. The line `EYES_WEARS_A_STYLE` in a class does the one or the other. So a watch with one style pays nothing for the fact that others could have several. A style is only put on in a picture without lids: so the lids of one eye are never seen with the numbers of another.

All styles of a pack have one size of the iris today, because the tables have a fixed size. More than one is in work.

## The table of the eyes

An eye is drawn in a small Python file, `tools/eyes/patterns/<name>.py`: shapes as the path of an SVG file, colours, rings, pupil. `tools/eyes/bake_eyes.py` turns all drawings into one C++ file, `packs/eye_designs.cpp`. Each shape becomes an outline of exactly 64 points, stored once with the number of times it is repeated around the middle. From this table the tool then writes the eyes of each pack into its file, `packs/<name>/pack.bin`, and that is what a build shows. The table itself is not in the firmware.

- **Why 64 points always:** any shape can then turn into any other, point by point. This is how a **change** between two eyes works.
- **Why a table in the repository,** when it could be made in each build: nobody needs Python and its libraries to build the firmware, and all builds have the same outlines.
- **What it costs:** only the eyes that the pack names are in its file, and so in the firmware.

## Changes between eyes

A change (`changes/`) is a set of numbers, `Change` in `engine/kinds/change.h`: how far the eye spins, when the outlines begin to become the new ones, how strong the blur is, what the colours do. It also says for which two eyes it is. The first change in `EYES_CHANGES` that takes the two is theirs, and the last takes every pair. The way back is the same change, run backward.

## Lids, line and skin

`Lids` knows for each column at which row the upper lid ends, where the lower one begins, and where the shadow ends, in steps of 1/64 pixel. The arcs are only worked out anew if one of these answers has changed.

The **lid line** (`LidLine`) lies along the outside of the opening. The **skin** (`Skin`) is a round patch of one colour around the middle of the screen. It has to be larger than the eye: a smaller one looks like a hole in the dark. It stands still while the lids move over it, for a reason: a strip that has nothing but skin is the same in the next picture and is not sent again. When the eye wakes it comes in eight steps, and not a little in every picture, because each step sends the whole patch.

Both cost nothing in a watch whose styles have none: the code is not even built. The skin works but is still too slow for the heaviest pictures: its repair is in work.

## Fast memory

The chip has three memories, and the names in the code matter:

| Memory | Size | Who gets it |
| --- | --- | --- |
| **Fast memory**, inside the chip | 512 KB for everything, about 20 KB left when the default was measured | `make_fast()`: the tables that the inner loops read, and the stack of the task on the other core. `FAST_CODE`: the inner loops themselves |
| PSRAM, a chip of its own | 8 MB | `make_slow()`: all else, also the screen object itself |
| Memory of the clock (RTC) | 8 KB | Nobody, please. The SDK hands it out as "internal", and it is several times slower |

A table that lies in the wrong memory still works, only slowly. So the app writes one line into the log when it opens: `fast memory left: …, largest piece …, parts outside: none`. `none` is what it must say. A lid line adds 1.3 KB to the table of the lids, a skin takes 1.5 KB of its own, and the code of both 2.5 KB more.

## How speed is measured

Only a watch can say how long something takes. There are two instruments.

**The cost sheet** runs on a computer (`tests/eye_cost_test.cpp`). It counts what the drawing is asked for: pixels, edges, strips, bytes. It sets that beside `tests/cost_measured.txt`, the largest counts that a watch has drawn in time. It says what to look at, and cannot tell time.

**The measuring firmware** (`-DSTOPWATCH_EYES_PROFILE=ON`, `profile.h`) presses its own keys and plays **scenes**: one eye, one effect or one fight, about eleven seconds each. The default is measured in two of its eyes. A pack with up to four eyes is measured in all of them, a larger one in two, or in one eye of each style if it has several styles. It prints over the serial port:

| Line | What it says |
| --- | --- |
| `SCENES` | Which eyes were measured |
| `POWER` | For each scene: how many pictures were late or torn, and how much work they were |
| `PARTS` | Where the time went: iris, outlines, lids, halo, waiting |
| `ROOM` | How near the scene came to a late picture. `bears` is the important number |
| `MOST`, `NEAR` | The three heaviest pictures, and the one that was nearest to being late |
| `fast memory left` | The memory, as above |

**What "bears" means.** `bears=2.25 ms` says: if every picture of this scene took 2.25 ms longer, none would be late yet. It is calculated from the pictures of the run (`engine/model/room.h`), in steps of 0.25 ms, up to 4 ms.

**The rule.** What is added to the default must leave 0.5 ms in every scene. Late or torn pictures: none.

**Mind the dice.** Two runs of the same firmware throw different dice, so the numbers of a scene move from run to run. `bears` of one scene can change if, for example, the eye happens to glow by itself just then. Compare the glow and the fight of the first eye, which are played three times, before you believe in a difference.

## Tried and dropped

| What | Why not |
| --- | --- |
| Keeping the other core awake between two strips, so that it need not be woken (`a6082be`, taken back in `a120fe5`) | The heaviest pictures did not become cheaper, and the core was awake without work for 0.85 ms of each picture. The wait between the cores comes from halves that are not equally heavy, not from waking |
| Making the tables of the colours in two halves (until `e004cf4`) | One core waited for the other. Four jobs, and whoever is free takes the next |
| Sending every strip in every picture (until `986a9a7`) | A black strip is drawn in 60 µs, but the bus needs up to 370 µs to carry it |
| A library call for each pair of pixels, a division in a loop | See [the lessons](DEVELOPMENT.md#lessons) |
| Shapes for highlights and for the negative, or curves for one single effect | They would make every picture heavier, or serve one eye only |
| A language for scripts in the firmware; packs that bring code for pixels | Nobody could say what they cost, and a foreign file could stop the watch |
| Text on the watch while the eye is shown | It is an eye |

## The roadmap

State of December 2026. `git log` knows better.

| | What |
| --- | --- |
| **Done** | Effects as descriptions. Packs as files of names. Engine and content apart, with a test at the border. The cost sheet, and the room in the measuring run. Styles and characters as values, also for single eyes. Patterns that stand upright. The lid line. The skin, as a first version. Limits for effects and for the pose. Kinds and tags: a pack has its own words for its eyes. Eyes from bytes: the watch reads its eyes from the file of the pack. The living page with its editor. |
| **In work** | **The skin:** the same picture for less time. A size of the iris for each eye, irises that are taller than wide, shapes in other colours than black, highlights on the iris. |
| **To come** | The shapes of the eye, the characters, the lists of effects and changes, and the controls in the file of the pack too. Then **the pack file**: one file with all of a pack, loaded by a watch without a new build. The partition `packs` in `partitions.csv` is reserved for it, and nothing reads it yet. A page that puts such a pack on a watch from the browser. |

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
| **default**, or *the watch as it comes* | The build without a pack: the pack `uchiha` |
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
| **mirror** | A right eye, made from the style of a left one |
| **night** | The black around the eye |
| **pack** | The choice of eyes, looks and behaviour for one watch |
| **part** | In content: a style, a character, an effect or a change, a file on its shelf. In the drawing: a sheet of the picture, such as the lids |
| **pose** | The numbers that say how the eye stands in one picture |
| **power** | What the eye does when you tap it |
| **refresh** | One pass of the panel: 16.82 ms |
| **room** | The time that a scene has left. Measured as `bears` |
| **scene** | One eye with one effect or one fight in a measuring run |
| **shelf** | A folder of parts: `styles/`, `characters/`, `effects/`, `changes/` |
| **stare** | Eyes on you, before the power: the ball a little nearer, the pattern tighter |
| **strip** | 16 rows of the screen. A picture has 30 |
| **style** | The shape and the colours around the pattern, in numbers |
| **tomoe** | The comma of the Sharingan |
| **torn** | A picture whose top and bottom come from two moments |
| **track, key, out** | Of what the description of an effect is made |
| **upright** | Of an eye that swings back when the finger lets go, such as a slit |
| **white** | The white of the eye, also when a style gives it another colour |
