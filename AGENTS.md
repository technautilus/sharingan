# AGENTS.md

For an AI agent, or anybody else, who is about to change this repository. Read this page, then the files that it names for your task. [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) says how the engine works and why, and explains the words of the project in its [glossary](docs/ARCHITECTURE.md#glossary). [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md) says how a change is proven. **If pictures are late, torn or too dear,** go to [docs/PERFORMANCE.md](docs/PERFORMANCE.md) first: it begins with what you see and what to do.

## What this is

- **Irisling** is firmware for the M5Stack StopWatch, a watch with an ESP32-S3 (two cores, 240 MHz) and a round AMOLED screen of 466 x 466 pixels. It turns the screen into a living eye.
- The eye is an app, `main/apps/app_eyes/`. It is an **engine** plus **packs**. The engine draws any eye and makes it live. A pack is a small file of names that says which eyes a watch has, and how they look, behave, show their power and turn into each other.
- No part of an eye is a stored picture. The watch draws the eye anew for every refresh of the panel: 59 times a second, 16.82 ms for each picture. Speed is the hard limit of nearly every change to the engine.
- The **default** is the pack `uchiha`, 27 eyes of Naruto. A build that names no pack has it.
- The same code runs on a computer, as previews and tests, and in a browser: the [living page](https://yunho7687.github.io/irisling/). So most work needs no watch.

## First an issue, then the work

This holds for everybody who works on the repository, and for an agent too.

1. **Search first,** open and closed: `gh issue list --state all --search "<words>"`. If the issue is there, take that one.
2. **Else open one** before you begin. It says what is wrong or wanted, and *Done when*: the points by which one sees that it is finished. An agent that has not been told to write on GitHub shows the text to its person first.
3. **The first line of the pull request names it:** `Closes #n`, or `Part of #n` if something of it stays open.
4. **Plans, questions and what you leave open** go into the issue as comments, so that others can follow.
5. **Something new that you find on the way** gets an issue of its own. Do not do it on the side.

A typing error that you repair needs no issue.

## Two kinds of pull request

First decide which one yours is. One that mixes both should be split: the engine first, the pack that uses it after that.

| | A pack | The engine |
| --- | --- | --- |
| What it is | A new pack, or a change to one: drawings, a `pack.h`, styles, characters, effects and changes, the page of the pack | Something new that a pack may say: a field of an eye, a number of a style or a character, a part of the drawing, a block of the player of effects |
| It touches | `main/apps/app_eyes/packs/<name>/`, a file of your own on a shelf (`styles/`, `characters/`, `effects/`, `changes/`), `tools/eyes/patterns/<name>.py`, their tests and guides, and what tools write: `packs/eye_designs.cpp`, the `pack.bin` and `pack.sources` of your pack, its sums in `tests/pictures/`, and the list of eyes in the READMEs | `main/apps/app_eyes/engine/`, its tests, the guide |
| It never touches | `main/apps/app_eyes/engine/`, and `packs/uchiha/`, which is the watch that everybody gets | `packs/uchiha/`, and any name of an eye or a series in `engine/` |
| What proves it | The [profile](#understand-the-character-first) of each eye, its tests, its page, its cost sheet, a picture or a GIF | The films of the default are the same picture for picture, what it costs every watch is counted, deliberate faults are found, and a maintainer makes a measuring run on a watch |
| The rule | It uses what the engine has | A pack that does not use the new thing stays the same, picture for picture, and the pull request says what the new thing costs every watch |

**How they meet.** If the engine cannot draw what your eye needs, do not bend the pack and do not slip a change into `engine/`. Write under *What is missing* on the page of the pack what the engine lacks, and open an issue with the still that shows it. That wish becomes an engine pull request, by you or by somebody else. [CONTRIBUTING.md](CONTRIBUTING.md#two-kinds-of-pull-request) has a real example of each.

## Understand the character first

**An eye is a character, and its traits are its own.** Do not take over the behaviour of another eye: not its character, not its effects, not its changes, and no single number of them. The turning of the pattern, for example, is a trait of the Sharingan. A Byakugan does not turn.

"Add an eye of X" is therefore not enough to begin with. For an eye, a pack, a character, or an effect for one of them, do this before you write any file:

1. **Look for material.** The series, with episodes or chapters, and stills. How does the character blink, look, get angry, get surprised? What does the eye do in its best-known scene? Open the sources, and do not go by memory. If you have no access to the web, say so and ask the person for material.
2. **Write a profile and show it to the person before you go on.** It answers the questions below, with the source of each answer. An answer that you did not find says *not known*.
3. **Stop and ask** in each of these cases, and do not fill the gap with the values of another pack:
   - It is not clear which form or which season of the character is meant.
   - The sources disagree.
   - A trait has no source.
   - The person wishes something that differs from the series.
   - The eye is the person's own invention. Then only they know who it is: ask three to five short questions.
4. **Write numbers and code after that.** A value that is the same as that of another eye has a reason in the profile.

| The profile answers | |
| --- | --- |
| Who is it? | Name, form or season, and what kind of person |
| What is its signature? | What this eye does and no other does |
| Does its pattern turn? | By itself, with its power, and at a key: for each, yes or no |
| What are its habits? | How it blinks, where it looks, how long it holds a look, when nobody touches it |
| What happens at a tap? | What is seen, and in which mood |
| What happens under a finger? | Whether it lets itself be turned, and what it does if not |
| What happens when it is shaken? | Weakly, and hard |
| Which effects mean something in its story? | For each effect of the pack: what it stands for |
| What does it never do? | Effects, movements and moods that would be wrong |

**From the profile to the lines.** [What suits whom](docs/DEVELOPMENT.md#what-suits-whom) has fifteen kinds of people: what is seen, the line that says it, and an eye that does it. Read it with the profile beside you, and take only what the profile supports. [Whose trait it is](docs/DEVELOPMENT.md#whose-trait-it-is) says the same of each effect and each change, and [an example](docs/DEVELOPMENT.md#from-a-source-to-a-number) goes from three sources to a file.

**When nobody answers.** Research as far as it goes. For what stays unknown, take the quiet value, the one with which less happens: no turn, no glow by itself, no effect without a meaning. [The quiet values](main/apps/app_eyes/characters/README.md#quiet-values) are what `characters/plain.h` has: leave the number out. List each of these as open in the pull request.

**Where the profile goes.** On the page of the pack, `packs/<name>/README.md`, one part for each eye. For a character without a pack it goes into its part of `characters/README.md`, until a pack names it. [The form](main/apps/app_eyes/packs/README.md#the-profile-of-an-eye) can be copied. `python3 tests/profiles_test.py <pack>` says what is missing in it. `tools/check.py folders` runs it for the packs of its list `PROFILED`.

**Nothing is taken from the Uchiha.** What a pack, a style or a character leaves out is nobody's. The pattern of an eye turns only if its character says `Turns = true`: then a finger turns it, and its power and a change may. Any other eye looks at the finger, or does what the row of `On::Finger` says. If one of two eyes does not turn, the change between them does not turn either: [Changes for an eye that does not turn](main/apps/app_eyes/changes/README.md#changes-for-an-eye-that-does-not-turn).

## The map

| Place | What lives there | What must not |
| --- | --- | --- |
| `main/apps/app_eyes/` | The eye: engine, content, front end. See below | |
| `main/apps/app_launcher/`, `main/apps/app_setup/`, `main/apps/common/` | The launcher, Settings, and what the apps share. Mostly M5Stack's code | The eye |
| `main/hal/` | The hardware: display, touch, keys, sound, motion, power. `main/hal/direct_display.h` is the fast way to the panel | Anything about eyes. Tidying of M5Stack's files |
| `main/assets/` | Fonts, icons, the startup sound | Files without a known licence |
| `tests/` | The tests, which run on the computer. `tests/effects/` and `tests/changes/` have one for each part, `tests/packs/` has packs that are only for tests, and `tests/pictures/` the sums of what every pack shows | Anything that needs a watch |
| `tools/eyes/` | The drawings (`tools/eyes/patterns/`), and the tool that bakes them into C++ | |
| `tools/eyes_preview/` | Previews and films, built from the engine and the content as they are | A second copy of any drawing code |
| `tools/eyes_web/` | The living page: the engine as WebAssembly, and the editor for eyes. Its words, in English, Chinese and Japanese, are in `tools/eyes_web/page/words/` | Words in its code |
| `tools/watch_count/` | Counts the cycles of the drawing in a measuring firmware, without a watch | A number that is called measured |
| `tools/check.py` | All checks, the same that GitHub runs. Other tools lie beside it | |
| `tools/asset_baker/`, `tools/icons/`, `tools/readme_media/` | Scripts that make fonts, icons, the GIFs of the README and its list of eyes | |
| `web/` | A page that is to install a ready firmware from the browser. Not public yet | |
| `patches/`, `repos.json` | Which components `fetch_repos.py` fetches into `components/`, and small repairs to them | `components/` is not in git: never commit it |
| `docs/` | These pages. `docs/images/` has the pictures of all guides | Stills of a series: they are never committed |
| `.github/` | The check of a pull request, the release, the forms | |

### The app of the eye

Paths in this table are below `main/apps/app_eyes/`. The app has three places, as a game has an engine, maps and a program window.

| Place | Folder or file | What lives there | What must not |
| --- | --- | --- | --- |
| **Engine** | `engine/model/` | What the eye is and does: the life, the pose, the rhythm, the finger. No pixels | Names of eyes, the chip |
| | `engine/view/` | The drawing: iris, shapes, lids, lid line, skin, halo, blood, negative | Names of eyes. The chip, but for the two seams `engine/view/fast_memory.h` and `engine/view/part_times.h` |
| | `engine/play/` | Plays effects that are descriptions | Code for one single effect |
| | `engine/kinds/` | The types of the parts: what a style, a character, an effect and a change consist of | The parts themselves |
| | `engine/pack/` | The file of a pack: its format, its check, its reader and its writer | The eyes themselves |
| **Content** | `styles/` | Shapes of the eye: lids, white, shadow. Numbers only | Code |
| | `characters/` | How an eye behaves. Numbers only | Code |
| | `effects/` | What shows the power of an eye | Names of eyes |
| | `changes/` | How one eye turns into the next | Names of eyes |
| | `packs/` | One folder for each pack, with the pack as bytes in `pack.bin`, what these were made from in `pack.sources`, and `packs/eye_designs.cpp`, the table of all eyes | Edits by hand in that table, in a `pack.bin` or in a `pack.sources` |
| **Front end** | `app_eyes.cpp`, `app_eyes.h`, `partner.h`, `take_words.h` | The app on the watch: keys, finger, shaking, the two cores, the way to the panel | Anything the computer could test in the engine |
| | `profile.h`, `soak.h`, `by_itself.h` | The measuring firmware, the long tests, and the normal firmware that opens the eyes by itself. Only built when asked for | |
| | `pack_bytes.cpp`, `pack_says.cpp` | The only two files of a firmware that know its pack: its bytes, and its names for the measuring firmware | |
| **Door** | `choice.h`, `choice.cmake` | What the pack of a build names comes into the engine here, and nowhere else | |

`tests/folders_test.py` guards the boundary: the engine includes only itself, standard C++ and `choice.h`, knows nothing of the chip, and names no eye and no series. An effect and a change say in letters which kind or tag they ask for, and never with `kind_of()`: that number is only right for the pack of the build.

## Commands

All from the top of the repository. The path of the repository must not contain a space. `build/` is ignored by git: put everything you make there.

| Command | What it proves | Needs | Time |
| --- | --- | --- | --- |
| `python3 tools/check.py folders` | The boundary of the engine, every link of the pages, every path on this page, what the guide suggests for a character | Python, git | A second |
| `python3 tools/check.py drawings` | The table of the eyes is what the drawings give | Python 3.12 | Under a minute, more the first time |
| `python3 tools/check.py tests` | All tests of the computer: the default, every part and every pack. GitHub deals them out to four machines by itself (`tools/test_shares.py`): a new test needs nothing for it | CMake, Ninja, zlib, a C++20 compiler | On 4 cores half an hour to build, and 10 minutes to run |
| `python3 tools/check.py sheets` | Every pack has a character and a style, no two characters are the same, and no eye does what it says it never does. Names each number that nobody has chosen | The same | A minute |
| `python3 tools/check.py readme` | The READMEs list the eyes that the packs have, and the same contributors, the preview commands of `docs/PREVIEW.md` work in a fresh copy, and the pages give the same commands in English, Chinese and Japanese | The same | Minutes |
| `python3 tools/check.py site` | The install page has what it needs of every pack | Python | Seconds |
| `python3 tools/check.py page` | The living page draws the pictures that the tests look at, and says everything in each of its languages | Emscripten, Node | Minutes |
| `python3 tools/check.py firmware` | The firmware builds without a warning: default, measuring, every pack. No function takes too much of the stack, not even with the largest pack | ESP-IDF v5.5.5 | Many minutes |
| `python3 tools/check.py soak` | The six long tests of the watch compile | ESP-IDF v5.5.5 | Many minutes |
| `python3 tools/check.py` | All of it. Names what it left out for want of a tool | | About ten minutes on 12 cores |

`CHECK_JOBS=3 python3 tools/check.py <part>` keeps to 3 jobs at a time. Do that on a computer on which somebody works.

**Only what concerns you**, much faster than all tests:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja                       # again after you add a file: it finds new parts by itself
cmake --build build/eyes_preview --target gaze_preview_pack_kimetsu eye_pack_test_kimetsu eye_cost_pack_kimetsu
build/eyes_preview/eye_pack_test_kimetsu                                         # what every pack must keep
build/eyes_preview/eye_cost_pack_kimetsu                                         # its cost sheet, beside the default
build/eyes_preview/gaze_preview_pack_kimetsu film build/out.rgb tanjiro 5        # five seconds of an eye, as a film
python3 tools/eyes_preview/sheet.py build/out.png --every 0.25 build/out.rgb     # pictures of the film on one PNG: look at it
build/eyes_preview/gaze_preview_file main/apps/app_eyes/packs/kimetsu/pack.bin film build/out.rgb 1 5    # the same from a pack.bin alone; its target is gaze_preview_file
```

Every part and every pack has targets with its own name; [the guide has the table](main/apps/app_eyes/README.md#tests-and-previews). `ctest --test-dir build/eyes_preview -R _<name>` runs all tests with that name, and calls each one that you have not built *Not Run*, which counts as failed: name them behind `--target` first. Without `--target` everything is built, which takes minutes.

**The drawing tools** need an environment of their own:

```bash
python3 -m venv build/eyes_tool && build/eyes_tool/bin/pip install -r tools/eyes/requirements.txt    # once; 3.12 or newer
build/eyes_tool/bin/python tools/eyes/sketch.py example build/example.svg    # one drawing on its sheet
build/eyes_tool/bin/python tools/eyes/bake_eyes.py                           # writes packs/eye_designs.cpp from all drawings, and pack.bin of the packs
build/eyes_tool/bin/python tools/eyes/bake_eyes.py --check                   # or only says whether it is up to date
```

**The file of a pack.** The watch plays `pack.bin`. If it is older than what it is made from, every build stops and names the command:

```bash
python3 tools/eyes/write_packs.py            # writes pack.bin and pack.sources of all packs; or name one
python3 tools/eyes/write_packs.py --check    # only says whether they are up to date
```

**What the packs show.** `tests/pictures/<pack>.txt` keeps it as sums, to the bit. The tests `pictures_*` name each eye and each effect that shows something else than before. If that was meant, look at it, and write the sums anew:

```bash
python3 tests/pictures.py                    # of all packs; or name one. Commit them with the change
```

**The firmware**, in a shell in which ESP-IDF v5.5.5 is active. Building is safe; flashing is not yours to decide, see below.

```bash
python3 fetch_repos.py                                                           # once: fetches the components
idf.py -DIDF_TARGET=esp32s3 build                                                # the default
idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build           # a pack, in a folder of its own
idf.py -B build/measure -DIDF_TARGET=esp32s3 -DSTOPWATCH_EYES_PROFILE=ON build   # the measuring firmware
python3 tools/compare_objects.py build/objects-before build/esp-idf/main         # what a change did to the machine code
python3 tools/watch_count/count.py build/measure sasuke_eternal Glow             # cycles for each part of a picture: counted, not measured
python3 tools/fast_memory.py build/kimetsu build                                 # what a pack takes of the fast memory, beside the default
```

If the component manager cannot find a component, unset `IDF_COMPONENT_LOCAL_STORAGE_URL` and build again. The options `-DEYES_PACK`, `-DEYES_STYLE` and `-DEYES_CHARACTER` only choose the file that the firmware plays: its engine is the same for every pack. The measuring firmware also takes `-DEYES_PACK=<name>`, and `-DSTOPWATCH_EYES_PROFILE_FROM=<n>` and `-DSTOPWATCH_EYES_PROFILE_TO=<m>` for some eyes of a large pack. `-DSTOPWATCH_EYES_SOAK=1` to `6` builds a long test. `-DSTOPWATCH_EYES_OPENS=ON` builds the normal firmware, whose launcher opens the eyes by itself: [the first start of a firmware](docs/DEVELOPMENT.md#the-first-start-of-a-firmware). All of them print over the serial port of a watch, so they prove nothing until a person flashes them.

**When a command fails**, look for its message in [When something goes wrong](docs/DEVELOPMENT.md#when-something-goes-wrong) before you change anything: what it most likely is, and what to do.

## Rules that every change keeps

**Before all others: an eye is a character.** Its traits come from its own story, and not from another eye. [Understand the character first](#understand-the-character-first) says what is done before a file is written.

1. **The default stays as it is**, unless the pull request says that it changes it. The same pictures, and for a change that should cost nothing the same machine code. *Everybody gets the default, and it is the only one that was measured with nothing late.* Do not touch `main/apps/app_eyes/packs/uchiha/pack.h`.
2. **What a pack does not use changes nothing in its pictures, and what it costs is said.** A new number has a default that means "as before". The watch plays a file that may ask for anything, so every watch has the code of a new thing in the drawing: the pull request says what that costs every watch, in cycles and in bytes of the fast memory. *Else every new idea makes every watch slower, and nobody notices.*
3. **What a pack does not say is nobody's.** It comes from `main/apps/app_eyes/packs/left_out.h`, `styles/plain.h` and `characters/plain.h`: no trait, no effect, and nothing of `uchiha`. A file for single eyes takes what it leaves out from the style or the character of its pack. *Else an eye of another series behaves like an Uchiha, and nobody notices.*
4. **The engine names no eye and no series,** and knows no chip. *It is for packs that nobody has thought of yet, and it has to run on a computer to be tested.*
5. **Never edit `main/apps/app_eyes/packs/eye_designs.cpp`, a `pack.bin` or a `pack.sources` by hand.** Change the drawing and run `tools/eyes/bake_eyes.py`. After a change of a `pack.h`, or of a style, a character, an effect or a change that a pack names, run `tools/eyes/write_packs.py`: a build stops if you forget it. Then `tests/pictures.py`, if the eyes are to look or behave in another way. *The next run of the tool would undo your edit. In a merge conflict take either side and run the tool.*
6. **A number of a field is for ever.** In `engine/kinds/style.h` and `engine/kinds/habits.h` a new line goes to the end, with the next free number. The same for the words of a description in `engine/play/track.h`: channels, curves, motions and the like. *A pack file names the fields by these numbers, and the words of a description by theirs.*
7. **One throw of the dice for each statement.** Never two in one expression or one list of arguments. *C++ leaves their order open: the same eye lived another life on Linux than on a Mac.*
8. **Same dice, same pictures.** No clock, no `rand()`, no state of the hardware in the engine. *The tests compare pictures bit for bit.*
9. **In the loops of `engine/view/`: no division of floats, no `std::memcpy` or `std::memset`, no allocation.** Divide before the loop; use `__builtin_memcpy`. *The chip divides in software, and the SDK makes a call of every memcpy. No test on a computer shows either. `python3 tools/check.py firmware` finds the calls in what lies around the eye (lids, line, skin, halo, blood, negative).*
10. **Fast memory is nearly used up:** 13 KB are left with the default while it is measured, the largest piece 8 KB, and 12 KB with some packs. The stack of the other core is part of it: no large local array in the drawing, and no value on a stack that grows with the pack. The build stops at a function that takes more than 2,560 bytes of it. The build warns if less than 8 KB stay free, and `tools/fast_memory.py` says what takes them. A table that the inner loops read asks for it with `make_fast()`; all else uses `make_slow()`; never a plain `new` for a large one. *In the wrong memory a picture comes late, and nothing says so but one line in the log.*
11. **A test for each new thing, and in the engine a fault that it finds.** Add the fault to `tests/eye_faults.py`. A part on a shelf needs only its test. *A test that cannot fail proves nothing.*
12. **Never write `tests/cost_measured.txt` to make a test pass.** *It holds what a watch has drawn in time.*
13. **Name every source and licence:** `main/apps/app_eyes/CREDITS.md` for shapes, `THIRD_PARTY.md` for all else. Stills of a series are never committed.
14. **The page says what the code does.** Change the guide in the same commit. Say "not measured" when no watch has measured it.
15. **Small commits by file name,** with a title in the way of `git log`: `Eyes: …`, `Test: …`, `Documents: …`. Format C++ with `git clang-format`, version 22, and leave the lines of others alone.

**What must not change in the default firmware** when you add an effect, a style, a pack or any other part: nothing at all. The part waits in its folder until a pack names it. The pictures, the machine code and the counts of `build/eyes_preview/eye_cost_test` stay the same.

## What can be made one's own

The answer to "can a player define X?". [docs/MAKE-IT-YOUR-OWN.md](docs/MAKE-IT-YOUR-OWN.md) has the same for people, with pictures. Files are below `main/apps/app_eyes/` unless they begin with `tools/`; the tests are in `build/eyes_preview/`.

| Thing | File | Line in `pack.h` | Guide | Numbers or code | Test |
| --- | --- | --- | --- | --- | --- |
| Pattern and colours of an eye | `tools/eyes/patterns/<name>.py` | `EYES_ORDER` | [Add an eye](main/apps/app_eyes/README.md#add-an-eye), or the editor of the [living page](https://yunho7687.github.io/irisling/) | Numbers | `eye_pack_test_<pack>`, `eye_change_test_<pack>` |
| Colours of single shapes, and highlights that do not turn | `inks` in the same file, and their `lights` | | [Shapes in a colour](main/apps/app_eyes/README.md#shapes-in-a-colour) | Numbers | `eye_pack_test_<pack>` |
| Which way the pattern stands | `upright` in the same file | | [An eye that stands upright](main/apps/app_eyes/README.md#an-eye-that-stands-upright), or the editor | Numbers | `eye_pack_test_<pack>` |
| Which shape is the pupil that an effect narrows and opens | `slit` in the same file | | [The pupil that narrows and opens](main/apps/app_eyes/README.md#the-pupil), or a tick at the shape in the editor | A name | `eye_pack_test_<pack>` |
| Shape of the eye: lids and their faces (a smile, worry, anger), white, shadow, line around the iris, size of the iris, line along the lids, skin, the shade and the fold on it. The breath of its light, its glow and halo, its blood | `styles/<name>.h` | `EYES_STYLE` | [Make a style](main/apps/app_eyes/README.md#make-a-style) | Numbers | `eye_style_test_<name>` |
| The same for single eyes of a pack | `styles/<name>.h`, which may say only what it changes | `EYES_STYLES` | [A style for single eyes](main/apps/app_eyes/packs/README.md#a-style-for-single-eyes), or the editor | Numbers | `eye_styles_test_<pack>` |
| How the eye behaves, whether its pattern turns, what it does under a finger | `characters/<name>.h` | `EYES_CHARACTER` | [Make a character](main/apps/app_eyes/README.md#make-a-character) | Numbers | `eye_character_test_<name>` |
| The same for single eyes | `characters/<name>.h` | `EYES_CHARACTERS` | [A character for single eyes](main/apps/app_eyes/packs/README.md#a-character-for-single-eyes), or the editor, which chooses one that is there and changes what a tap and shaking do and how it blinks and looks about | Numbers | `eye_characters_test_<pack>` |
| Its powers, also shapes that light up | `effects/<name>.h` | `EYES_EFFECTS` | [Add an effect](main/apps/app_eyes/README.md#add-an-effect) | A description in numbers; code only if tracks cannot say it | `effect_<name>_test`, `effect_effects_test_<pack>` |
| Which of them one eye has, and how often each comes | The row of `On::Tap` in `characters/<name>.h` | `EYES_CHARACTERS` | [The effects of a character](main/apps/app_eyes/README.md#the-effects-of-a-character) | Names and shares | `eye_pack_test_<pack>` |
| What it does at a tap, under a finger, while it is shaken and after each | The table `Events` in `characters/<name>.h` | `EYES_CHARACTERS` | [What it does when something happens](main/apps/app_eyes/README.md#what-it-does-when-something-happens) | Names | `eye_character_test_<name>` |
| What it does by itself now and then: a nod, a twitch | An effect, and the row of `On::Rest` in `characters/<name>.h` | `EYES_EFFECTS`, `EYES_CHARACTERS` | [Gestures](main/apps/app_eyes/README.md#gestures) | Names and shares | `eye_pack_test_<pack>` |
| How one eye turns into the next | `changes/<name>.h` | `EYES_CHANGES` | [Add a change](main/apps/app_eyes/README.md#add-a-change) | Numbers, and one function | `eye_changes_test_<name>` |
| Which change is a single eye's own | The list `Changes` in `characters/<name>.h` | `EYES_CHARACTERS` | [Its own change into the next eye](main/apps/app_eyes/README.md#its-own-change-into-the-next-eye), or the editor, which also sets five of its numbers | Names | `eye_pack_test_<pack>` |
| All of it, and the order of the eyes | `packs/<name>/pack.h` | | [Make a pack](main/apps/app_eyes/packs/README.md#make-a-pack), or the editor for one eye | Names | `ctest -R _<name>` |

**Not possible today.** A pack is chosen when the firmware is built; a watch cannot load one. A lid is one arc, without a corner. The faces of the lids come with shaking and with an effect, not yet with a blink or a glance. How many pictures a second a scene has is set by nobody: the engine draws 59, and settles at an even 30 where that is too much ([the pace](docs/ARCHITECTURE.md#the-pace)). A single eye can have a smaller iris than its pack, not a larger one. No marks on the skin. For anything else that is missing: an issue with a still, and no workaround in the pack.

## Where to begin

Paths are below `main/apps/app_eyes/` unless they begin with `tests/` or `tools/`. The guide of the app, [`main/apps/app_eyes/README.md`](main/apps/app_eyes/README.md), has the steps for each.

**An eye, a pack, a character, an effect for an eye:** the first step is not in this table. It is the profile: [Understand the character first](#understand-the-character-first).

| Task | Read | Touch | Then run |
| --- | --- | --- | --- |
| **A pack** of what is there | [The profile](#understand-the-character-first) of each eye first. Then [packs/README.md](main/apps/app_eyes/packs/README.md), `packs/example/pack.h` | `packs/<name>/pack.h`, `packs/<name>/README.md` with a heading, a first sentence and a picture (the check `site` asks for them) and the table "In the list of the README" with the names of the series, of the pack (its line *The pack*) and of the eyes in English, Chinese and Japanese (the last two may be left out: the English one is shown then, and no check fails). The living page reads this table too, so nothing in `tools/eyes_web/` changes for a pack, the table in `packs/README.md`, the list in the READMEs (by the tool) | `eye_pack_test_<name>`, the other four tests with `_<name>`, `eye_cost_pack_<name>`, `tools/readme_media/make_media.py list`, `check.py folders readme site` |
| **An eye** | [Its profile](#understand-the-character-first) first. Then [Add an eye](main/apps/app_eyes/README.md#add-an-eye), [ART.md](main/apps/app_eyes/ART.md), `tools/eyes/patterns/example.py`, `tools/eyes/drawing.py` | `tools/eyes/patterns/<name>.py`, its entry in `tools/eyes/patterns/README.md`, the table (by the tool), a pack that names it, its names on the page of that pack, the list in the READMEs (by the tool), `CREDITS.md` if a shape is somebody's | `bake_eyes.py --check`, the tests of that pack, `tools/readme_media/make_media.py list` |
| **An effect** | For one eye: [its profile](#understand-the-character-first) first. Then [Add an effect](main/apps/app_eyes/README.md#add-an-effect), [what is dear and what is cheap](docs/PERFORMANCE.md#for-a-maker-what-is-dear-and-what-is-cheap), `effects/glow.h`, `engine/play/track.h` | `effects/<name>.h`, one `#include` in `effects/effects.h`, `tests/effects/<name>_test.cpp`, its entry in `effects/README.md`, and if a pack names it its name and what is seen in the three languages of `tools/eyes_web/page/words/` (the editor offers it by itself) | `effect_<name>_test`, `effect_effects_test_all_effects`, `eye_cost_all_effects` |
| **A change between eyes** | [Add a change](main/apps/app_eyes/README.md#add-a-change), `changes/tomoe.h`, `engine/kinds/change.h` | `changes/<name>.h`, one `#include` in `changes/changes.h`, its entry in `changes/README.md`, its name and what is seen in the three languages of `tools/eyes_web/page/words/` (the editor offers it by itself), a test in `tests/changes/` if it has something special | `eye_changes_test_<name>`, `eye_cost_change_<name>` |
| **A style** (shape of the eye) | [Make a style](main/apps/app_eyes/README.md#make-a-style), `styles/uchiha.h`, `styles/dark.h` for a short one | `styles/<name>.h`, its entry in `styles/README.md` | `eye_style_test_<name>`, `eye_cost_style_<name>` |
| **A character** | [The profile](#understand-the-character-first) first. Then [What suits whom](docs/DEVELOPMENT.md#what-suits-whom), [Make a character](main/apps/app_eyes/README.md#make-a-character), `characters/plain.h` to begin with, `characters/still.h` for a short one | `characters/<name>.h`, its entry in `characters/README.md` | `eye_character_test_<name>`, `eye_cost_character_<name>` |
| **A number of a style or a character** (engine) | `engine/kinds/style.h` or `engine/kinds/habits.h`, and who reads it: `engine/view/lids.cpp`, `engine/view/eyeball.h`, `engine/model/life.h` | One new line at the end of the list, the code that reads it, the guide; for a style its name in the other languages in `tools/eyes_web/page/words/` | `eye_styles_test`, `eye_characters_test`, all tests, the proof below |
| **A field of an eye** (engine) | `engine/model/eye_design.h`, `tools/eyes/drawing.py`, `tools/eyes/bake_eyes.py` | These three, the code that reads the field, `tools/eyes/drawing_test.py`, and the editor in `tools/eyes_web/` if it is to say it | `check.py drawings page tests` |
| **A part of the drawing** (engine) | [How one picture is made](docs/ARCHITECTURE.md#how-one-picture-is-made), [the traps](docs/PERFORMANCE.md#traps), `engine/view/eye_screen.cpp`, and `engine/view/skin.h` or `engine/view/lid_line.h` as the latest examples | A pair of files in `engine/view/`, `engine/view/eye_screen.cpp`, the list `SOURCES` in `tests/eye_faults.py` (the builds find the file by themselves), a count in `tests/eye_cost.h` and its word in the other languages in `tools/eyes_web/page/words/`, a test of its own | All tests, the proof below, a run on a watch by a maintainer |

**The proof for the engine**, step by step, is in [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md#how-a-change-is-proven).

This part is being changed at the moment, so ask in an issue before you build on it: the colours of the shapes ([issue 160](https://github.com/yunho7687/irisling/issues/160)). [The roadmap](docs/ARCHITECTURE.md#the-roadmap) says more.

## Never without a person

Ask, and wait for a clear yes, before you do any of this. A yes for one of them is not a yes for the next.

- **Flash a watch,** open its serial port, or reset it. Somebody may be wearing it, and opening the port can restart it.
- **`erase-flash`, or any command of `esptool.py` that writes or erases.** It deletes the settings of the owner. `partitions.csv` says what lies where.
- **eFuses** (`espefuse.py`, `burn_efuse`, secure boot, flash encryption). They can never be taken back.
- **Read, print or copy the settings or the flash of a watch.** They hold passwords of Wi-Fi networks.
- **Push, tag, publish a release, change the settings of the repository.** A tag starts a release by itself: `.github/workflows/release.yml`.
- **Rewrite history, or drop work that is not yours.**

If you cannot do a step without a watch, say in the pull request that it is open. "Not measured" is a good answer; a guess is not.

## All pages

| Page | What for |
| --- | --- |
| [README.md](README.md), also [in Chinese](README.zh-CN.md) and [in Japanese](README.ja.md) | What the watch does, how to build and flash it, who contributed. The maintainer keeps the list of contributors by hand, see [CONTRIBUTING.md](CONTRIBUTING.md#after-the-merge) |
| [docs/FLASH.md](docs/FLASH.md), also [in Chinese](docs/FLASH.zh-CN.md) and [in Japanese](docs/FLASH.ja.md) | Building and flashing in full: the copy, download mode, the ways back |
| [docs/PREVIEW.md](docs/PREVIEW.md) | The preview commands, and how the pictures of the README are made |
| [CONTRIBUTING.md](CONTRIBUTING.md) | The kinds of pull request, what an eye is reviewed by, the check, the formatting |
| [docs/MAKE-IT-YOUR-OWN.md](docs/MAKE-IT-YOUR-OWN.md) | Every thing that a person can change, where it lives, and what is not possible yet |
| [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md), also [in Chinese](docs/ARCHITECTURE.zh-CN.md) and [in Japanese](docs/ARCHITECTURE.ja.md) | How a picture is made, with diagrams; how the engine works and why; what was dropped; the roadmap; the glossary |
| [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md) | The character of an eye, how a change is proven, what we learnt, how several people work at once |
| [docs/PERFORMANCE.md](docs/PERFORMANCE.md) | What to do when pictures are late, torn or too dear, and what has been tried |
| [main/apps/app_eyes/README.md](main/apps/app_eyes/README.md) | The guide: every kind of part, step by step; what a part costs; how the watch is measured |
| [main/apps/app_eyes/packs/README.md](main/apps/app_eyes/packs/README.md) | The packs, how to build, make and measure one |
| [main/apps/app_eyes/ART.md](main/apps/app_eyes/ART.md) | How to draw an eye that people know |
| [effects](main/apps/app_eyes/effects/README.md), [changes](main/apps/app_eyes/changes/README.md), [styles](main/apps/app_eyes/styles/README.md), [characters](main/apps/app_eyes/characters/README.md), [drawings](tools/eyes/patterns/README.md) | What is on each shelf, with pictures |
| [tools/eyes_web/README.md](tools/eyes_web/README.md) | The living page and its editor |
| [main/assets/README.md](main/assets/README.md) | Fonts, icons, sounds |
| [main/apps/app_eyes/CREDITS.md](main/apps/app_eyes/CREDITS.md), [THIRD_PARTY.md](THIRD_PARTY.md) | Sources and licences |
