# Development

This page is for people and AI agents who change the code. It describes what comes before a new eye, how a change is proven, the lessons of earlier changes, and how several people work at the same time. [AGENTS.md](../AGENTS.md) has the rules in short, and [ARCHITECTURE.md](ARCHITECTURE.md) describes the engine.

The terms are in the [glossary](ARCHITECTURE.md#glossary). *The default* is the firmware of a build that names no pack.

## The character of an eye

An eye is a character. How it blinks, looks, answers a tap and shows its power comes from its own story, and not from another eye. A turning pattern belongs to the Sharingan: a Byakugan does not turn. Blood belongs to Amaterasu, and the negative to Tsukuyomi.

This applies to people and to AI agents. An AI agent that is asked for an eye tends to copy the nearest pack. The result has the pattern of one character and the behaviour of another. So the order of work is fixed:

1. **Material.** Look for the series, the scenes and stills, and open them. Whoever has no access asks for it.
2. **Profile.** Write down who it is, its signature, its habits, its answers to a tap, a finger and shaking, whether its pattern turns, and what it never does. Each answer has a source, or says *not known*. In the file of the character the signature is the first name of the list `Effects`, also when another effect comes more often.
3. **Questions.** Show the profile to the person who wants the eye. Stop and ask when the character is not clear, the sources disagree, a trait has no source, or the eye is that person's own invention.
4. **Numbers and code.**

[AGENTS.md](../AGENTS.md#understand-the-character-first) has the full rule: the questions of the profile and what to do when nobody answers.

**The test: the pattern covered.** Could one tell who it is without the pattern? To see it, film one plain eye with two characters and compare:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja
cmake --build build/eyes_preview --target gaze_preview_character_hyuga gaze_preview_character_curious
for character in hyuga curious; do
    build/eyes_preview/gaze_preview_character_$character count three_tomoe      # how often it does what in a minute
    build/eyes_preview/gaze_preview_character_$character film build/$character.rgb three_tomoe 30
    magick -delay 2 -size 233x233 -depth 8 rgb:build/$character.rgb build/$character.gif    # with ImageMagick
done
```

Both films have the same eye, and only the habits differ. Look at the films and not at single pictures: pauses say more than positions. If the film of your character could be that of another one, the character is not finished.

### What suits whom

This table is a place to begin, not a choice to take over. Two characters of one kind still differ. Read about yours first, and where the material says something else, the material is right.

The names in code are numbers of a character, a file in `characters/`. [`characters/uchiha.h`](../main/apps/app_eyes/characters/uchiha.h) explains each of them. *In work* and *not possible yet* mark what the engine cannot do today.

| Kind of character | For example | Suggested | Numbers to begin with | Rather not |
| --- | --- | --- | --- | --- |
| Calm, in control | Itachi, Makima | Few and slow blinks, a long look at you, small movements. Shaken: unmoved | `HoldFrom`, `HoldTo` and `SlowOf` up; `GlanceOf` and `TinyJump` down; `StillOf` near 100; `TapWaitFrom` and `TapWaitTo` for one who lets you wait | Wide lids, trembling, `Heartbeat` |
| Proud, enjoys a fight | Madara, Grimmjow | Lids half lowered, a slow look, then one strong push. Shaken: fights and glares | [`Droop`](../main/apps/app_eyes/README.md#a-lid-that-hangs) for the lids at rest. `JumpEach`, `GlareFrom` and `GlareTo` up; `GlarePace` down | Dizziness |
| Hot-headed, warm | Naruto, Rengoku | Fast blinks, wide open, looks about. A grin with the lower lid (`SmileMost`). Shaken: dizzy, or fights first and is then knocked out | `QuickOf`, `GlanceOf`, `StareOf` and `OpenOf` up; `HoldTo` down | A long, cold stare |
| Gentle, kind | Tanjiro, Sakura | Soft, ordinary blinks, a warm look, and a clear change to a focused one at a tap. Shaken: fights or gets dizzy, the material decides | `LidOpen` up; `GlareGlow` 0 and `GlareTo` down; `OpenOf` and `StillOf` low, so that the lids narrow for the power | `Negative`, `Blood` |
| Childlike, sleepy | Nezuko | Lids that sink, short curious looks. A nod, as a [gesture](../main/apps/app_eyes/README.md#gestures). Shaken: rocked to sleep, or dizzy | `HalfOf`, `SlowOf` and `LidOpen` up; `SideLockTo` down | Menace, a hard glare |
| Hunter, animal | Orochimaru, Mihawk | Hardly blinks, waits, then strikes at once. A slit that narrows (*not possible yet*). Shaken: keeps its target | `HoldTo` and `LongOf` up; `TinyJump` near 0; `LockFrom` and `LockTo` up. The effects `Strike`, `HawkStrike` | Restless looks |
| Empty, without feeling | Ulquiorra | Nothing moves without need, and the lids take no part in the power. Shaken: unmoved | `StillOf` 100; `StareOf` 0; `GlanceOf` low | Trembling, a grin |
| Mad, out of control | Hollow Ichigo | Uneven blinks, sudden jumps. An iris that shakes with laughter. Shaken: likes it | `BlinkVaries`, `GlanceOf` and `TinyJump` up; `TwiceOf` and `HoldFrom` down | A regular rhythm, rest |
| Does not sleep, on guard | Gaara | No blink for a long time, a fixed look, closes in slowly | `HoldFrom`, `HoldTo` and `LongTo` up; `HalfOf` 0. [No blink at all](../main/apps/app_eyes/README.md#when-it-blinks) if the source says so | Half-shut lids |
| Not human, divine | Kaguya | Long, slow waves, no human blinks. A look past you (*not possible yet*) | `JumpLeast`, `JumpEach`, `LidShut` and `LidOpen` up; `TinyJump` 0 | Small, nervous movements |

**Shaking.** A fight is a trait, and only a character that says `OnShake = Shake::Fight` has it. A character names its answer to weak shaking, to hard shaking, and what it does when that is over: `OnShake`, `OnShakeHard` and `AfterShake`. [What it does when the watch is shaken](../main/apps/app_eyes/README.md#make-a-character) lists them. How far the lids slant in anger or worry while it is shaken is a trait too: `FightSlant`, `ShakenSlant` and `RestSlant`. An eye that names none is a little disturbed, and that is nobody's trait. An X in the eye suits only somebody whom it does not make ridiculous.

### Whose trait it is

An effect or a change stands for something: a power, a feeling, a kind of eye. Name one in a pack if that is part of the story of your eye.

| What is seen | Part | Whose trait, or what for | Not for |
| --- | --- | --- | --- |
| The pattern turns by itself | `Turn` | Tomoe and Mangekyo of the Sharingan | The Byakugan, a slit, an eye with an above and a below. Only a character with `Turns = true` can show it |
| Blood runs from the lid | `Blood` | Amaterasu: Itachi and Sasuke. Only eyes with the tag `bleeds` can show it | Everybody else |
| The picture becomes its negative | `Negative` | Another world: Tsukuyomi, Itachi | An ending for any eye |
| The rings are pushed out | `RingPush` | The Rinnegan. Only eyes without a white can show it | Eyes with a white |
| The pattern is seen twice | `Afterimage` | Great speed, such as that of Ulquiorra | Calm eyes, eyes without shapes |
| The iris shines | `Glow` | A power that is seen as light in the story | What every eye does |
| Comes nearer in two pulls | `Farsight` | Sees far: the Byakugan | |
| Draws back behind closing lids, then is there with wide ones | `Strike` | A snake: Orochimaru | Kind characters |
| The lids close in slowly until a narrow gap looks at you | `KillingIntent` | Somebody who fixes you, and you cannot move: Orochimaru | Lively eyes |
| Takes aim, then one thrust | `HawkStrike` | A hawk: Mihawk | Kind characters |
| The lids narrow, and the look follows something from one side to the other | `Quarry`, as a gesture | A hunter: Mihawk | Imu, sleepy eyes |
| The look and the upper lid sink slowly, and rise again | `FromAbove`, as a gesture | A ruler before whom others kneel: Imu | Warm and lively eyes |
| Three waves run out inside the iris | `RingWave` | An eye with rings and a white, made for Mihawk | The Rinnegan, which has `RingPush` |
| The iris thumps | `Heartbeat` | Fear, love, life, or a beast that wakes | Cold and empty characters |
| A worried look aside and back, the lids turn firm and angry, one hard thump | `SingleBlow` | A decision and a fist: Sakura | Calm eyes |
| The iris closes in slowly under calm lids, then one hard press of iris and lids | `SandCoffin` | Sand that closes around somebody: Gaara | Eyes without a white |
| A gesture: looks up for some seconds without a move | `MoonGaze` | Somebody who sits awake at night: Gaara | Lively eyes |
| A gesture: a small smile with narrowed lids, slowly | `Relish` | Somebody who enjoys it: Orochimaru | Kind characters |
| A gesture: a worried look aside, then a small smile | `Concern` | Somebody who worries about others: Sakura | Cold characters |
| The iris shrinks and trembles | `Clench` | Rage held back | Calm eyes |
| Light gathers and is shot | `Cero` | The Hollows of Bleach | Other series |
| Shakes with laughter, then is there | `Laugh` | The Hollow in Ichigo | Cold and gentle characters |
| Crouches under low lids, then leaps | `Pounce` | A big cat: Grimmjow | Kind characters |
| Looks you over in three jumps, then the iris draws together | `Appraise`, as a gesture | Somebody who measures: Ulquiorra | Warm characters |
| The upper lid sinks and slants with the inner corner up | `Sorrow`, as a gesture | Sadness: the second release of Ulquiorra | Proud characters |
| Looks aside, grins and shakes a few times | `Snicker`, as a gesture | Mockery: the Hollow in Ichigo | Cold and gentle characters |
| Grins under a low lid, for long | `Smirk`, as a gesture | Sure of himself: Grimmjow | Kind characters |
| The iris draws far back and returns slowly | `Recede` | Despair: the second release of Ulquiorra. Only eyes with a white can show it | An eye whose power is an attack |
| Light gathers in three waves | `ChakraSurge` | Chakra that wells up: Naruto | |
| The lower lid comes up, then the eye is wide open | `Grin` | Naruto himself | Cold and calm characters |
| The lower lid comes up, with a light in the look | `Beam`, as a gesture | Rengoku | Cold and calm characters |
| The iris shrinks and trembles, breaks open and stands still | `Outbreak` | Rage that breaks out and is stopped: Naruto with the Nine-Tails | Calm eyes |
| The pattern draws together, then the lids open once, slowly | `Gather` | Strength out of stillness: Naruto in Sage Mode | Restless eyes |
| The look is up and aside at once, then back on you | `Sense` | Notices what nobody sees: Naruto in Six Paths Sage Mode | An eye that never leaves you |
| A blink, a laugh with shut lids, a grin | `Cheer`, as a gesture | Naruto himself, who wants to be noticed | Cold and calm characters |
| The lower lid creeps up under an angry upper one | `Sneer`, as a gesture | Naruto with the Nine-Tails | Gentle eyes, and level lids: there it is a smile |
| The lid sinks half way and rises, slowly | `DeepBreath`, as a gesture | Stillness: Naruto in Sage Mode | Restless eyes |
| The look goes up and aside, with narrower lids, and is back | `Notice`, as a gesture | Naruto in Six Paths Sage Mode | An eye that never leaves you |
| Two glints | `Twinkle` | Light, playful, magic: `nova` | |
| A new tomoe, the first Mangekyo, the Eternal one | the changes `Tomoe`, `Awakening`, `Eternal` | The Sharingan | |
| Ripples push the old eye out | the change `Ripples` | The Rinnegan | |
| The pattern is sucked into the pupil | the change `Kamui` | Obito and Kakashi. It is bound to their eye | Everybody else |
| The pattern spins into rings | the change `Rings` | One Mangekyo to another | An eye that does not turn: it never gets this change, also if its pack names it |
| A glare with a light in it after shaking, and a glow by itself | `GlareGlow`, `GlareLight` and `EmberOf` in the character | The Uchiha | Eyes whose power is no light: leave them out |

A slit that narrows, the trait of a snake, a cat and a fox, does not exist yet. What each effect does exactly is on [the page of the effects](../main/apps/app_eyes/effects/README.md), and what a change does on [that of the changes](../main/apps/app_eyes/changes/README.md). What a part costs in time is in [the guide](../main/apps/app_eyes/README.md#what-a-part-costs).

### From a source to a number

An example: Makima of *Chainsaw Man*. The pack [`chainsaw`](../main/apps/app_eyes/packs/chainsaw/README.md) does not behave like this yet. It still names no character, and has `Glow`, `Heartbeat` and `Negative`.

| What the source says | What it means for the eye | What it becomes |
| --- | --- | --- |
| "Usually quiet and stoic", and an "extremely stoic and calm demeanor" while she kills. [Slashfilm on episode 9](https://www.slashfilm.com/1129269/chainsaw-man-episode-9-finally-unleashes-makimas-power/) | She rests on you, blinks seldom and slowly, and a tap does not startle her. That she blinks seldom is a conclusion: no source says how she blinks. | `HoldFrom` 6, `HoldTo` 12, `SlowOf` 100, `GlanceOf` 4, `StillOf` 100 |
| Shot on the way to Kyoto, she survives, and "she denies getting shot at all". [List of episodes](https://en.wikipedia.org/wiki/List_of_Chainsaw_Man_episodes), Slashfilm | Shaking does not move her. | `OnShake` `Shake::Unmoved` |
| She has prisoners recite names and makes signs with her hands. Far away her enemies are crushed, and the prisoners fall dead "one by one". The same two pages | Her signature is a grip: the rings draw in around the pupil in steps, and nothing else moves. There is no light in the scene. | An effect of her own with the channel `Tight`, not made yet. No `Glow`, no `Heartbeat`, no `Negative`; `EmberOf` 0, `GlareGlow` 0 |

As a file of `characters/`:

```c++
#pragma once
#include "../engine/kinds/character.h"

namespace eyes::feel {

inline constexpr float HoldFrom   = 6.0f;   // She rests on you for so long,
inline constexpr float HoldTo     = 12.0f;
inline constexpr int GlanceOf     = 4;      // hardly ever looks aside,
inline constexpr int AwayOf       = 0;      // never loses interest,
inline constexpr int StareOf      = 0;      // and never tears her lids open.
inline constexpr int QuickOf      = 0;      // Every blink is slow and whole,
inline constexpr int HalfOf       = 0;
inline constexpr int SlowOf       = 100;
inline constexpr int BriefOf      = 0;      // and comes alone.
inline constexpr int TwiceOf      = 1000;
inline constexpr int LongTwiceOf  = 1000;
inline constexpr int OpenOf       = 0;      // A tap does not move her lids.
inline constexpr int StillOf      = 100;
inline constexpr int EmberOf      = 0;      // No light by itself, and none in the glare.
inline constexpr float GlareGlow  = 0.0f;
inline constexpr Shake OnShake    = Shake::Unmoved;     // Shaking does not move her,
inline constexpr After AfterShake = After::SlowBlink;  // and after it she blinks once, slowly.

}  // namespace eyes::feel
```

`eye_character_test` passes with it, and `count` gives 6.1 blinks and 0.4 glances aside in a minute. The Uchiha have 11 and 7.

## How a change is proven

Two questions decide which proofs a change needs:

| | Nothing should look different | Something should look different |
| --- | --- | --- |
| **It should cost nothing** (a new field, a tidier file, a new part that waits on its shelf) | Films the same, objects the same, tests | Films of what changed, objects the same for the default, tests |
| **The drawing works differently** | Films the same, tests, faults, a run on the watch | All of it, and the agreement of the maintainer beforehand |

One rule applies to all changes: **what an old pack does not use costs that pack nothing.** Its films, its code and its memory stay as they were.

### 1. Compare the films

The engine throws its own dice from a fixed seed. The same code always makes the same film, so two films can be compared byte for byte. Make them before and after the change:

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

`eyes_preview` needs one component: `python3 fetch_repos.py mooncake-ui`, once. Beside each film is a text file with the pose of each picture. If a film differs, compare these first: a pose that differs is a fault of the model, and the same poses with other pixels are one of the drawing.

Some of this is in the tests already. `eye_styles_same` and its neighbours compare what two builds draw, for example a watch whose numbers are constants and one that reads the same numbers from memory.

### 2. Compare the machine code

A film shows what is drawn, not what it costs. For a change that should cost the default nothing, compare the objects that the compiler for the watch makes. This needs ESP-IDF, but no watch:

```bash
idf.py -DIDF_TARGET=esp32s3 build && cp -R build/esp-idf/main build/objects-before     # before
idf.py build                                                                           # after, in the same folder
python3 tools/compare_objects.py build/objects-before build/esp-idf/main app_eyes      # app_eyes: only the objects of the eye
```

An object that is the same does the same work in the same time. This is the strongest proof that is possible without a watch: see [the empty base class](#lessons). The tool ignores names and line numbers.

### 3. Test with deliberate faults

`python3 tools/check.py tests` runs all tests. GitHub runs them in four shares side by side, `tests 1/4` to `tests 4/4`; `tools/test_shares.py` deals them out by itself, and the job *Tests* fails if a test is in none. A test for something new must fail when it is broken. `tests/eye_faults.py` checks this: it puts one deliberate fault after the other into a copy of the code and looks whether a test finds it. Add faults for a new part of the engine. The whole list takes a long time. With names behind the command, only these faults are tried:

```bash
python3 tests/eye_faults.py "the lids cut the resting iris"
```

### 4. The cost sheet

`build/eyes_preview/eye_cost_test` counts what the default asks of the drawing, and fails if that is more than a watch has ever drawn in time. For a pack or a part, `eye_cost_pack_<name>` and the similar programs only report. Put their output into the pull request. [What a part costs](../main/apps/app_eyes/README.md#what-a-part-costs) says how to read them.

**The work of the processor, without a watch.** The cost sheet counts edges and pixels, and not what the compiler of the watch makes of the code. `tools/watch_count/count.py` takes the objects of a measuring firmware and runs one eye with one power on a machine that knows the instructions of the chip. It says how many cycles each part of a picture takes, and writes beside each instruction how often it is done. You need ESP-IDF and a C++ compiler, and nothing is installed:

```bash
python3 tools/watch_count/count.py build/measure sasuke_eternal Glow     # the folder of the build, an eye, and a power or "fight"
```

For `fight` take an eye that fights at once when the watch is shaken, such as `indra`. One whose character is not moved by that (`OnShake`) only shows its pattern.

Use it to compare two builds, and to find the instructions that cost. It leaves out the waiting for the slow memory: where it was compared, for the edges and the pixels of the outlines, a watch took up to a fifth more. So its number is a count and not a measurement, and the run on the watch still has the last word. An instruction that it does not know yet stops it, with the place: add it in `machine.cpp`.

### 5. A run on the watch

The counts of the cost sheet are not times. A change that makes the drawing work differently is measured once on a watch, by a maintainer, before it goes into `main`:

- Build it with `-DSTOPWATCH_EYES_PROFILE=ON`. A run takes up to 300 seconds and prints over the serial port.
- A pack of the tests builds in the same way: `-DEYES_PACK=../../../../tests/packs/two_skins`. The build writes the file of such a pack by itself.
- `-DSTOPWATCH_EYES_FROM_FILE=ON` builds a watch whose eyes wear the styles and the characters of the file of their pack, and not those that were compiled. It is off, because constants are faster: by the count of the cycles a picture takes 0.1 to 0.2 ms longer without them. Not measured on a watch yet.
- **Required result:** no picture late, none torn, `parts outside: none`, and in the `ROOM` line of each scene of the default `bears` of 0.5 ms or more.
- Keep the log of the run before, and compare scene by scene. The [dice](#lessons) change the numbers from run to run.

If you have no watch, say so in the pull request. Packs that have not been measured say "not measured" on their page.

## When something goes wrong

What tools say, what it most likely is, and what to do. The messages are those of the tools in December 2026. A picture that comes late is another matter: [What a part costs](../main/apps/app_eyes/README.md#what-a-part-costs).

### A pack or an eye

| What you see | What it most likely is | What to do |
| --- | --- | --- |
| `README.zh-CN.md does not list, or not as the pack says now: …` and `There is no docs/images/eyes/<pack>.png` | The pack is new, or its eyes or their names have changed. The list in the READMEs was not made again. This also comes when a name was taken out of one language only. | `python3 tools/readme_media/make_media.py list`, which needs numpy and Pillow. Commit the READMEs and the picture |
| `packs/<name>/README.md: it must begin with '# <name>: ' and what the pack is called` | The pack has no page, or its page is a copy that still has the heading of the other pack | Write the page: [Make a pack](../main/apps/app_eyes/packs/README.md#make-a-pack) |
| The check *Page* fails with `zh, the shelf: "…" is left in "…"` | A word of the living page is missing or still English in Chinese (`zh`) or Japanese (`ja`) | Translate it in `tools/eyes_web/page/words/`. The name of a pack or of an eye is not this case: without a translation the page shows the English one. |
| `eye_designs.cpp is not what the drawings give: run the tool without --check, and commit what it writes` | A drawing has changed and the table was not baked again, or somebody edited the table by hand | `build/eyes_tool/bin/python tools/eyes/bake_eyes.py` |
| `packs/<name>/pack.h names an eye that has no file in patterns/: …` | A name in `EYES_ORDER` is misspelt, or the drawing is not in the commit | Compare it with the files of `tools/eyes/patterns/`, without `.py` |
| `Not kept: EYES_EFFECTS has only one effect that the eye … can show first. It needs two` | The other effects are not for this eye, or they only close the power, such as `Negative` | Look at *Which eyes* on [the page of the effects](../main/apps/app_eyes/effects/README.md) |
| `engine/…: it names the eye …: only a pack does that` | Something for one eye was written into the engine | Move it into the pack or a part. If the engine lacks something: [How the two meet](../CONTRIBUTING.md#how-the-two-meet) |

### A build or a check on the computer

| What you see | What it most likely is | What to do |
| --- | --- | --- |
| Another pack than expected, and `Irisling: the pack kimetsu. This build folder keeps that choice until another one is given.` | The build folder was given a pack earlier. It keeps it, also when the command does not name one. | A folder for each pack (`-B build/<pack>`), or `-DEYES_PACK=uchiha` to go back |
| `EYES_PACK=…: there is no …/pack.h. The packs are: …` | The name is misspelt, or the folder of the pack has no `pack.h` | Take a name from the list in the message |
| `The page needs Emscripten (emcc)`, or at the end `Not checked: page` | Emscripten is not installed or not active. Only this part needs it. | Leave this check to GitHub, and say so in the pull request. Or install it: [the page of the living page](../tools/eyes_web/README.md) |
| `The firmware needs a shell where ESP-IDF v5.5.5 is active` | The shell does not know ESP-IDF | Activate it, or leave the check to GitHub |
| `ModuleNotFoundError: No module named 'numpy'` | A drawing tool was started with the Python of the system | The environment of the drawing tools: [Add an eye](../main/apps/app_eyes/README.md#add-an-eye), step 2 |
| `ninja: error: unknown target 'eyes_preview'` | The component that writes PNG files is missing. CMake said so in a line: `Without eyes_preview, which writes PNG files`. | `python3 fetch_repos.py mooncake-ui`, then run CMake again |
| `(Not Run)` behind the names of tests, and `tests failed` | These tests were not built. `ctest` counts them as failed. | Name them behind `--target`, or build everything |
| M5GFX does not build, or the component manager does not find a component | A space in the path, or `IDF_COMPONENT_LOCAL_STORAGE_URL` is set | [If the build fails](FLASH.md#build) |

### Git and GitHub

| What you see | What it most likely is | What to do |
| --- | --- | --- |
| `CONFLICT (content): Merge conflict in main/apps/app_eyes/packs/eye_designs.cpp` | Two branches each added or changed an eye. A tool writes this file. | Solve a conflict in a drawing by hand first. Of `eye_designs.cpp` take either side, run `tools/eyes/bake_eyes.py`, which writes the whole file anew, and `git add` it. |
| The Check of a pull request does not start, and GitHub says that a maintainer has to approve it | It is the first pull request of its author. GitHub waits then. Nothing is wrong with the change. | Wait. The maintainer starts it. |

### The watch

An AI agent stops here and asks: flashing, opening the port and resetting need [a clear yes](../AGENTS.md#never-without-a-person) each time.

| What you see | What it most likely is | What to do |
| --- | --- | --- |
| No serial port | The cable only charges, an older firmware uses the port for Talk or Monitor, or the firmware on the watch gives no port | [Find the serial port](FLASH.md#find-the-serial-port): leave these apps, or start the download mode with the power button |
| The port is listed, but `esptool.py` says `No serial data received` | The connection hangs on the side of the computer. Seen on macOS on 26 December 2026: the watch was in order. | Connect the device anew. Do not take the watch for broken, and do not erase it. |
| The watch restarts when a log is opened, or its screen stays dark and the log is empty | Opening the port sets two lines that can reset the chip or start the download mode. Seen on macOS with `pyserial` on 26 and 27 December 2026. | Open the port only when nobody uses the watch, and expect a restart |

## Lessons

If pictures are late or torn, begin with [When a picture takes too long](PERFORMANCE.md): it is ordered by what you see.

`git show <id>` shows the commit with the details of each.

**Two throws of the dice in one expression** (`672fddd`, `a6080bf`). The side and the distance of a glance were two throws in one list of arguments. C++ does not say which comes first: Clang threw the side first, GCC on Linux the distance, and the eye behaved differently there. *One throw for each statement.*

**An empty base class** (`6aeb9c2`, `fb82055`). The parts that wear a style inherited from a class that was empty in a build with one style. This was expected to cost nothing. But the compiler of the watch then chose other registers and other places on the stack in three functions. The pictures were the same, the measured code was not. *Now one line puts the members into the class itself, and the objects are byte for byte the old ones. Compare the objects instead of assuming.*

**A number that only some builds have** (`a7fcbb6`, `6ca8d14`). The height of a tall iris is a number of the pose, and a build without such an iris must not hold it. A member that holds nothing was not the way: it changed the code of the watch as it comes, as the empty base class had. A line of the preprocessor was not the way either: a build with one style can be tall, and the preprocessor cannot ask the style. *The number stands beside `press`, in a pair that is read and written as the float that it replaces (`engine/model/sized.h`). A build without a tall iris has the plain float, and its objects are the old ones. A test asks every reader and writer of `press` for the number that it was.*

**A number that passes a test and is seen** (`6ca8d14`). The height of an iris first came with its white, by the same part. Every test passed. The film showed the open eye stretching its iris for a sixth of a second after the first blink. *Look at the film at the pace of the watch before a hand-in. Now the height comes behind the lids of the first blink, as the size of an eye does.*

**A call for every two pixels** (`c86ce68`). The white of the eye was filled with `std::memcpy`, two pixels at a time. On a computer that is one instruction. The SDK of the chip builds with `-fno-builtin-memcpy`, so there it was a call each time: about 30 cycles for a pixel, more than a pixel of the whole iris. No count and no test on a computer could show it. The skin had the same calls again later (`c10ccdc`). *Use `__builtin_memcpy` in the drawing. The check of the firmware looks for such calls now (`63d5223`).*

**A division in a table** (`f22ecc3`). The chip divides floats in software. A table with two divisions for each of 800 steps made one picture take 18 ms: the one in which the lids of an eye with rings appear for the first time. *Divide before the loop. Also count the first picture of a scene: the measurement had left it out.*

**More numbers than registers.** The drawing of the outlines was one large function, and its loops had more numbers in work than the chip has registers: many instructions in them only fetched a number from the stack or put it back. The first version that did less work was hardly faster than the old one. *A function of its own for each loop that goes over every edge or every pixel, and one more for what is rare. Look at what the compiler of the watch makes of it, and not at the C++.*

**Memory that is called internal** (`e6164ea`). The stack of the task on the other core got a piece of the slow memory of the clock, because no piece of the fast one was left. Nothing failed. That core took up to 1.7 times as long, and 42 to 49 pictures of a run came late. *Read the line `fast memory left` in the log after each change that keeps something in memory.*

**Sending black strips** (`986a9a7`). Pictures were late, and the reason was first sought in the drawing. It was the bus: a black strip is drawn in 60 µs and needs up to 370 µs to be sent, and there are 17 of them. *Measure where the time goes before you make something faster.*

**A scene that changes with the dice.** Each run of the measuring firmware throws other dice, so the same scene of the same code costs more in one run and less in the next, for example when the eye begins to glow by itself in the middle of it. *One scene in one run is not a result. Its `MOST` lines show what was on the screen.*

**Keeping the other core awake** (`a6082be`, taken back in `a120fe5`). The other core was kept awake between the strips, to save the time of waking it. The run showed that it was awake without work for 0.85 ms of a picture, and that the heavy pictures cost as much as before. *Write down the goal before the run. Then the result decides whether the change stays.*

## Working in parallel

People and agents work on this repository at the same time. These rules keep their work apart.

**One task, one branch, one worktree.** `git worktree add ../irisling-<task> -b <task>` makes a separate folder with its own `build/`. Do not work in the folder of somebody else. The list of `git stash` is shared by all worktrees, so make a commit instead of a stash.

**One person joins the branches.** One person brings the branches into `main`, one after the other, and runs the checks after each. The others do not push to `main`. They hand over the head of their branch, what is proven, and what is not.

**One person uses the watch.** Usually there is one watch, and somebody wears it. One person flashes and measures. The others hand over a build and a question.

**Announce changes in shared places early.** Several branches change these: `effects/effects.h`, `changes/changes.h`, the lists in `engine/kinds/style.h` and `engine/kinds/habits.h`, `tests/eye_faults.py`, `tests/cost_measured.txt`, and the guide. New lines at the end merge by themselves in most cases, but two branches may take the same number for a field: whoever joins second takes the next one.

**The table of the eyes** is never merged by hand. Take either side of `packs/eye_designs.cpp` and of every `pack.bin`, run `tools/eyes/bake_eyes.py`, and commit what it writes: the table, and the file of each pack.

**A large move** is done by a script and not by hand, so that branches can cross it. When the folders of the app got their present form (`cd4cee9`), `tools/move_folders.py` moved the files and changed all paths, and nothing else was in that commit. Every open branch then crossed in four steps:

```bash
git merge MOVE^                                       # main as it was just before the move
python3 tools/move_folders.py && git commit -am "..."  # the same move, in this branch
git merge -s ours MOVE                                # the move of main: it is done here already
git merge main                                        # and what came after it
```

Conflicts in the first and the last step come from the branch and not from the move. [`tools/move_folders.py`](../tools/move_folders.py) has the details. It will be removed when the last branch has crossed.

**A busy computer.** The checks use all cores. `CHECK_JOBS=3 python3 tools/check.py` and `IDF_PY_BUILD_JOBS=3 idf.py build` leave some for others. A test that runs out of time under load is not a fault of the code: run it alone.

## Documentation

Change the pages in the same commit as the code. People and agents rely on them. Name files and functions, not line numbers. Say what is measured and when. `python3 tools/check.py folders` finds a link that leads nowhere, and a path in [AGENTS.md](../AGENTS.md) that does not exist.

There is no `llms.txt`. It is meant for websites, and `AGENTS.md` serves the same purpose: it ends with a list of all pages. A second list would have to be kept up to date, too.
