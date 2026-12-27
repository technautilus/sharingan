# Changing Irisling, and proving it

For everybody who changes the code, people and AI agents. [AGENTS.md](../AGENTS.md) has the rules in short, [ARCHITECTURE.md](ARCHITECTURE.md) says how the engine works. This page says how a change is proven, what earlier changes have taught us, and how several people work on it at the same time.

The words are in the [glossary](ARCHITECTURE.md#glossary). *The default* is the firmware of a build that names no pack.

## How a change is proven

Two questions decide what you owe:

| | Nothing should look different | Something should look different |
| --- | --- | --- |
| **It should cost nothing** (a new field, a tidier file, a new part that waits on its shelf) | Films the same, objects the same, tests | Films of what changed, objects the same for the default, tests |
| **The drawing works differently** | Films the same, tests, faults, a run on the watch | All of it, and a word from the maintainer first |

And one rule stands above both: **what an old pack does not use costs that pack nothing.** Its films, its code and its memory stay as they were.

### 1. The films are the same, picture for picture

The engine throws its own dice from a fixed seed. So the same code always makes the same film, and two films can be compared byte for byte. Make them before your change and after it:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja
films() {
    cmake --build build/eyes_preview --target eyes_preview gaze_preview && mkdir -p $1 &&
    build/eyes_preview/eyes_preview $1/pictures &&                                   # every eye at rest, and the changes
    build/eyes_preview/gaze_preview film   $1/itachi.rgb  itachi 60 &&               # a minute of life
    build/eyes_preview/gaze_preview film   $1/eternal.rgb sasuke_eternal 60 &&       # the heaviest eye
    build/eyes_preview/gaze_preview effect $1/negative.rgb shisui negative &&
    build/eyes_preview/gaze_preview effect $1/blood.rgb itachi blood
}
films build/films-before      # then make your change
films build/films-after
diff -r build/films-before build/films-after && echo "the same"
```

`eyes_preview` needs one component: `python3 fetch_repos.py mooncake-ui`, once. Beside each film lies a text file with the pose of each picture. If a film differs, compare these first: a pose that differs is a fault of the model, and the same poses with other pixels are one of the drawing.

Some of this is in the tests already. `eye_styles_same` and its neighbours compare what two builds draw, for example a watch whose numbers are constants and one that reads the same numbers from memory.

### 2. The machine code is the same

A film shows what is drawn, not what it costs. For a change that should cost the default nothing, compare the objects that the watch's compiler makes. You need ESP-IDF, and no watch:

```bash
idf.py -DIDF_TARGET=esp32s3 build && cp -R build/esp-idf/main build/objects-before     # before
idf.py build                                                                           # after, in the same folder
python3 tools/compare_objects.py build/objects-before build/esp-idf/main app_eyes      # app_eyes: only the objects of the eye
```

An object that is the same does the same work in the same time. This is the strongest proof there is without a watch, and it is worth some effort to get: see [the empty base class](#lessons). Names and line numbers do not count; the tool knows that.

### 3. The tests find the fault

`python3 tools/check.py tests` runs all tests. A test for a new thing should fail when the thing is broken, and that has to be tried: `tests/eye_faults.py` puts one deliberate fault after the other into a copy of the code and looks whether a test finds it. Add some for what is yours. The whole list takes a long time; with names behind it, only these are tried:

```bash
python3 tests/eye_faults.py "the lids cut the resting iris"
```

### 4. The cost sheet

`build/eyes_preview/eye_cost_test` counts what the default asks of the drawing, and fails if that is more than a watch has ever drawn in time. For a pack or a part, `eye_cost_pack_<name>` and its neighbours only tell. Put what they say into your pull request. [What a part costs](../main/apps/app_eyes/README.md#what-a-part-costs) says how to read them.

### 5. A run on the watch

Counts are not time. Whatever makes the drawing work differently is measured once on a watch, by a maintainer, before it goes into `main`:

- Build it with `-DSTOPWATCH_EYES_PROFILE=ON`. A run takes up to 300 seconds and prints over the serial port.
- **It must say:** no picture late, none torn, `parts outside: none`, and in the `ROOM` line of each scene of the default `bears` of 0.5 ms or more.
- Keep the log of the run before, and compare scene by scene. Mind [the dice](#lessons).

You have no watch? Say so in the pull request. "Not measured" is an honest state, and packs carry it on their page.

## Lessons

The commits have the whole story of each: `git show <id>`.

**Two throws of the dice in one expression** (`672fddd`, `a6080bf`). The side and the distance of a glance were two throws in one list of arguments. C++ does not say which comes first: Clang threw the side first, GCC on Linux the distance, and the eye lived another life there. *One throw for each statement.*

**An empty base class** (`6aeb9c2`, `fb82055`). The parts that wear a style inherited from a class that was empty in a build with one style. It cost nothing, one would think. But the compiler of the watch then chose other registers and other places on the stack in three functions. The pictures were the same, the measured code was not. *Now the members stand in the class itself, by one line, and the objects are byte for byte the old ones. Compare the objects, do not argue.*

**A call for every two pixels** (`c86ce68`). The white of the eye was filled with `std::memcpy`, two pixels at a time. On a computer that is one instruction. The SDK of the chip builds with `-fno-builtin-memcpy`, so there it was a call each time: about 30 cycles for a pixel, more than a pixel of the whole iris. No count and no test on a computer could show it. The skin had the same calls again later (`c10ccdc`). *Use `__builtin_memcpy` in the drawing. The check of the firmware looks for such calls now (`63d5223`).*

**A division in a table** (`f22ecc3`). The chip divides floats in software. A table with two divisions for each of 800 steps made one single picture take 18 ms: the one in which the lids of an eye with rings come for the first time. *Divide before the loop. And count the first picture of a scene too: the meter had left it out.*

**Memory that is called internal** (`e6164ea`). The stack of the task on the other core got a piece of the slow memory of the clock, because no piece of the fast one was left. Nothing failed. That core took up to 1.7 times as long, and 42 to 49 pictures of a run came late. *Read the line `fast memory left` in the log after each change that keeps something in memory.*

**The black that cost most** (`986a9a7`). Pictures were late, and all looked for the reason in the drawing. It was the bus: a black strip is drawn in 60 µs and needs up to 370 µs to be sent, and there are 17 of them. *Measure where the time goes before you make something faster.*

**A scene that changes with the dice.** Each run of the measuring firmware throws other dice, so the same scene of the same code costs more in one run and less in the next, for example when the eye begins to glow by itself in the middle of it. *One scene in one run is no result. Look into its `MOST` lines, at what was on the screen.*

**A good idea that did not help** (`a6082be`, taken back in `a120fe5`). The other core was kept awake between the strips, to save the time of waking it. The run showed that it was awake without work for 0.85 ms of a picture, and that the heavy pictures cost as much as before. *What was to be reached was written down before the run, so it was easy to take back.*

## Several at once

People and agents work here at the same time. This is how it goes without breaking each other's work.

**One task, one branch, one worktree.** `git worktree add ../irisling-<task> -b <task>` gives you a folder of your own with its own `build/`. Never work in somebody else's. The list of `git stash` is shared by all worktrees, so make a commit instead of a stash.

**One joins.** One person brings the branches into `main`, one after the other, and runs the checks after each. The others do not push to `main`. Hand over the head of your branch, what you proved, and what you could not prove.

**One touches the watch.** There is mostly one watch, and somebody wears it. One person flashes and measures. All others hand over a build and a question.

**Say early what you change in a shared place.** These are where branches meet: `effects/effects.h`, `changes/changes.h`, the lists in `engine/kinds/style.h` and `engine/kinds/habits.h`, `tests/eye_faults.py`, `tests/cost_measured.txt`, and the guide. New lines at the end merge by themselves in most cases, but two branches may take the same number for a field: whoever joins second takes the next one.

**The table of the eyes** never gets merged by hand. Take either side of `packs/eye_designs.cpp` and of every `pack.bin`, run `tools/eyes/bake_eyes.py`, and commit what it writes: the table, and the file of each pack.

**A large move** is done by a script and not by hand, so that branches can cross it. When the folders of the app got their form of today (`cd4cee9`), `tools/move_folders.py` moved the files and changed all paths, and nothing else was in that commit. Every open branch then crossed in four steps:

```bash
git merge MOVE^                                       # main as it was just before the move
python3 tools/move_folders.py && git commit -am "..."  # the same move, in this branch
git merge -s ours MOVE                                # the move of main: it is done here already
git merge main                                        # and what came after it
```

The conflicts of the first and the last step are of your work and not of the move. [`tools/move_folders.py`](../tools/move_folders.py) has the details, and goes when the last branch is across.

**A busy computer.** The checks use all cores. `CHECK_JOBS=3 python3 tools/check.py` and `IDF_PY_BUILD_JOBS=3 idf.py build` leave some for others. A test that runs out of time under load is no fault of the code: run it alone.

## Pages are part of the change

A page that is wrong is worse than none, above all for an agent, who believes it. So change it in the same commit. Name files and functions, not line numbers. Say what is measured and when. `python3 tools/check.py folders` finds a link that leads nowhere, and a path in [AGENTS.md](../AGENTS.md) that does not exist.

There is no `llms.txt` here. It is made for websites, and `AGENTS.md` does its work: it ends with a list of all pages. Two lists would have to be kept in step.
