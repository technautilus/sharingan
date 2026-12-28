# Contributing

Irisling is a personal project, maintained by its owner. Everyone is welcome to open issues and pull requests.

- **Something is broken:** open an issue. Say what you did, what you saw and what you expected. A short film of the watch often says more than a description.
- **An idea:** open an issue.
- **A change:** first an issue, then the work, as below. Then fork the repository, make a branch and open a pull request against `main`. One subject for each pull request. Say whether you tried it on a watch, and on which one (C152 or C152-V11).

**First an issue, then the work.** This holds for everybody, also for the maintainer and for an AI agent. Search the [issues](https://github.com/yunho7687/irisling/issues?q=is%3Aissue) before you open one, the closed ones too. The issue says what is wrong or wanted, and when it is done. The first line of the pull request names it: `Closes #n`, or `Part of #n` if something of it stays open. Plans, questions and what stays open go into the issue as comments. If you find something else on the way, open another issue for it. A typing error that you repair needs none.

By opening a pull request you agree that your work is published under the [MIT licence](LICENSE). Do not add pictures, fonts or sounds that may not be passed on, and name the source and licence of those that you add in [THIRD_PARTY.md](THIRD_PARTY.md).

[What you can make your own](docs/MAKE-IT-YOUR-OWN.md) lists everything that can be changed. [How Irisling works](docs/ARCHITECTURE.md) follows a picture from the tap to the panel. [Development](docs/DEVELOPMENT.md) is for changes to the code, and [AGENTS.md](AGENTS.md) is the page for AI agents.

## Two kinds of pull request

Irisling is an engine and its packs. The **engine** draws an eye, any eye, and makes it live. A **pack** says which eyes a watch has, how they look and what they do. So a pull request is one of two kinds. If yours is both, please split it: the engine first, and then the pack that uses it.

### A pack, or something for one

You make a new pack, or change one, or add a part that a pack can name.

- **It may touch** content only: the folder of the pack, your drawings in `tools/eyes/patterns/`, your files in `styles/`, `characters/`, `effects/` and `changes/` with their tests and their entries on the pages, one `#include` each in `effects/effects.h` and `changes/changes.h`, the table `packs/eye_designs.cpp` and the `pack.bin` and `pack.sources` of the pack, and its sums in `tests/pictures/`, which tools write, and the list of eyes in the READMEs with its pictures in `docs/images/eyes/`, which another tool writes.
- **It does not touch** `engine/`, and not `packs/uchiha/`, the watch that everybody gets. [`tests/folders_test.py`](tests/folders_test.py) holds the border: the engine may not name anything of your pack.
- **What proves it:** the tests with the name of your pack pass. The pack has a page that says [who each eye is](#what-an-eye-is-reviewed-by), what is seen, what is missing, and whether a watch has measured it. The pull request has what the [cost sheet](main/apps/app_eyes/README.md#what-a-part-costs) says, and a picture or a GIF. You need no watch.

- **Then one command:** `python3 tools/readme_media/make_media.py list` puts your eyes into the list of the READMEs in all three languages, with their picture. It takes the eyes from `pack.h`, and their names in English, Chinese and Japanese from the table "In the list of the README" on the page of the pack, as that of [`example`](main/apps/app_eyes/packs/example/README.md#in-the-list-of-the-readme) has one. The living page takes its names from the same table, and the name of the pack from the line *The pack* in it: you do not change a file of that page. If you do not know the Chinese or the Japanese name, leave its cell empty: the list and the page have the English one then, and the command says so. No check fails for it. The check stops when the list is not what the packs say. The command needs numpy and Pillow, and builds the previews.

*An example: [`grandline`](main/apps/app_eyes/packs/grandline/README.md) (`221c852`), the hawk eyes of Mihawk. It is one drawing, one style, one character, one effect with its test, the page, and the small file `pack.h`. Not one line of the engine changed.*

### What an eye is reviewed by

An eye is a character, and its traits are its own. A pull request with an eye, or with a character, is reviewed by these points:

- **The profile.** The page of the pack says for each eye who it is, what its signature is, how it behaves when nobody touches it, what it does at a tap and when it is shaken, whether its pattern turns, and what it never does. Each answer names its source: the episode, the chapter or the page. What you did not find says *not known*. For an eye of your own invention you are the source.
- **The pattern covered.** Could one tell who it is without the pattern, by the blinking, the look and the answer to a tap alone? [The character of an eye](docs/DEVELOPMENT.md#the-character-of-an-eye) has the commands for a comparison.
- **The effects.** Each effect of the pack stands for something in the story, and the profile says for what. An effect that is there because another pack has it is taken out. If fewer than two are left, the page says so: the test asks for two that each eye can show.
- **The turning.** The pattern turns by itself only if it does so in the story. A Byakugan does not turn.
- **The numbers.** A value that is the same as that of another eye has a reason.
- **Open questions.** The pull request lists what is not known, and what the engine cannot do yet.

Write the profile before you draw, and ask in an issue if you are not sure about the character. This also applies to an AI assistant: it shows the profile to you before it writes a file, and [AGENTS.md](AGENTS.md#understand-the-character-first) tells it so. That page also says that nothing is taken from the Uchiha: what a pack leaves out is nobody's.

### An improvement of the engine

You give packs something new to say: a field of an eye, a number of a style or of a character, a part of the drawing, a block of the player of effects.

- **It may touch** `engine/`, its tests, the tools that write or show the new thing, and the guide.
- **It does not** name an eye or a series, and does not change how the default looks.
- **The rule:** a pack that does not use the new thing stays the same picture for picture. So the new thing has a default that means "as before". But every watch has the code of it, so the pull request says what it costs every watch, in time and in fast memory.
- **What proves it:** the sums in `tests/pictures/` stay as they are. The cycles of the default and its fast memory are counted before and after. Deliberate faults in the new code are found by its tests. And a maintainer makes a measuring run on a watch: you do not need one, only say that it is open. [How a change is proven](docs/DEVELOPMENT.md#how-a-change-is-proven) has the commands.

*An example: the line along the lids (`3c0038d`). It is a new part of the drawing, `engine/view/lid_line.cpp`, and ten numbers of a style that are all zero or black if a style does not say them. With it came a test of its own and deliberate faults. The pictures of the default stayed the same.*

### How the two meet

Sooner or later your eye needs something that the engine cannot draw. Then do not bend the pack, and do not put a special case for it into the engine. Write under *What is missing* on the page of your pack what the engine lacks, and [open an issue](https://github.com/yunho7687/irisling/issues) with the still that shows it. That is a wish, and it becomes a pull request for the engine, by you or by somebody else. The pack uses it afterwards.

*An example: the page of [`kimetsu`](main/apps/app_eyes/packs/kimetsu/README.md) said what it could not have: *a lid for each eye*. Rengoku's eye is wide open in the series and Muzan's narrow, but a pack had one shape for all. Other packs had the same trouble. It became [a style for single eyes](main/apps/app_eyes/packs/README.md#a-style-for-single-eyes) (`3de1a38`), which every pack can use now, and the default watch pays nothing for it. The line along the lids and the skin around the eye came the same way: a maker cannot draw a face when all beyond the lids is black.*

## Something of your own for the eye

Six kinds of things can be added. Five are parts, each a file of its own: an eye, an effect of its power, a change from one eye to another, a shape of the eye, and a character. The sixth is a [pack](main/apps/app_eyes/packs/README.md): a small file of names that says which parts a watch has, so that people can build yours. [The guide of the app](main/apps/app_eyes/README.md#what-you-can-add) has the steps for each. For anything that these cannot do, open an issue and wait for an answer.

**The quickest way to an eye** is the editor of the [living page](https://yunho7687.github.io/irisling/). Press *Copy and edit*, change the colours, the shapes and the pupil, and *For a pull request* gives you the drawing and a pack with this eye alone. [Its README](tools/eyes_web/README.md#make-an-eye) says what it can change. You still run the tool that adds the eye to the table: [Add an eye](main/apps/app_eyes/README.md#add-an-eye).

**The three places.** The app of the eye, [`main/apps/app_eyes/`](main/apps/app_eyes/README.md#the-parts), has an engine and content, as a game has an engine and its maps. `engine/` draws an eye and makes it live, and names none. The content is `packs/`, and the shelves `styles/`, `characters/`, `effects/` and `changes/` with one file for each part. The files beside these folders are the front end of the watch. What you add is content, so your files never go into `engine/`, and the check says so if the engine includes or names something of the content.

- An eye is a famous one, drawn after stills of its series, and so is the shape of the eye that goes with it. [Drawing an eye that people know](main/apps/app_eyes/ART.md) says how that is done, and how an eye becomes deformed when it is made up.
- Put a picture or a GIF of it into the pull request, made with the preview tool: the guide has the commands. A watch is not needed for that.
- Leave `main/apps/app_eyes/packs/uchiha/pack.h` as it is, whatever you add: it says what the watch of everybody has. Your part waits in its folder until a pack names it, and a pack of your own is the place for that.
- The previews and the tests on the computer find your file by themselves, and test it from then on.
- An eye asks for `main/apps/app_eyes/packs/eye_designs.cpp` in the same commit, made by `tools/eyes/bake_eyes.py`, which also writes the `pack.bin` of the packs. In a merge conflict in one of these files, take either side, run it again, and then `tools/eyes/write_packs.py`.
- If a shape of your eye is made from somebody's drawing, it keeps the licence of that drawing. Name the drawing, its author and its licence in [CREDITS.md](main/apps/app_eyes/CREDITS.md).
- You do not have to film the pictures of the README again, but its list of eyes has to know yours: see [the kinds of pull request](#a-pack-or-something-for-one).

## Build

[README.md](README.md#build) describes how to build and flash the firmware, and [docs/FLASH.md](docs/FLASH.md) what can get in the way. It should build without warnings from `main/`.

## Tests

They run on the computer and need no watch, no ESP-IDF, only CMake, Ninja, zlib and a C++20 compiler. Building them takes about seven minutes on the four cores that GitHub gives them.

```bash
cmake -S tests -B build/tests -G Ninja && cmake --build build/tests
ctest --test-dir build/tests -j 8 --output-on-failure    # as many at a time as your computer has cores
```

The previews that write PNG files also need a component: `python3 fetch_repos.py mooncake-ui` fetches it, once. Then run the first line again.

The slowest ones compare thousands of pictures. All of them together take another seven minutes there. While the computer is busy with other work it can be several times as long, and a single one can take more than a minute. `ctest --test-dir build/tests -R pack` runs only those with `pack` in their name, and `-R _<name>` those of the part `<name>`, in seconds.

To look at the eye instead of testing it, use the previews of `tools/eyes_preview`. The commands are at the top of its `CMakeLists.txt`. The [living page](https://yunho7687.github.io/irisling/) shows the eyes of `main` in a browser, and [`tools/eyes_web`](tools/eyes_web/README.md) builds it with yours.

## The check of a pull request

GitHub runs this for every pull request. For your first one the maintainer has to start it. [When something goes wrong](docs/DEVELOPMENT.md#when-something-goes-wrong) explains the messages of the checks.

- **Folders:** the engine of the eye includes and names nothing of the content, and every link between the pages leads somewhere.
- **Tests:** all of the above, on Linux: with the parts that are on the watch, with those that wait, and for every pack.
- **Drawings:** the table of the eyes is what the drawings in `tools/eyes/patterns/` give, and the drawing tools work. The READMEs list the eyes that the packs have, and the same contributors in each language. The commands of [docs/PREVIEW.md](docs/PREVIEW.md) that draw the eyes work in a fresh copy, and every pack has a heading, a sentence and a picture for the page that will offer it as ready firmware.
- **Page:** the [living eye in a browser](tools/eyes_web/README.md) shows the pictures that the tests look at, its editor writes the eyes that it shows, and it says everything in English, in Chinese and in Japanese. The page is kept with the run, to be tried. That of `main` is published.
- **Firmware:** it builds without a warning with ESP-IDF v5.5.5, as the watch comes and with every pack, and so do its measurements and its long tests.

One command runs the same on your computer. The tests take most of its time. It leaves out the firmware if ESP-IDF is not active in your shell, and the page if Emscripten is not there, and says so. The first run fetches the components of the firmware, which takes some minutes more:

```bash
python3 tools/check.py
```

It uses all cores. If the computer has other work to do, `CHECK_JOBS=3 python3 tools/check.py` keeps every build and every run of the tests to 3 jobs at a time.

## After the merge

The READMEs list the people who worked on Irisling, under [Contributors](README.md#contributors). The list is kept by hand. When the first pull request of a person is merged, the maintainer adds one line to each of the three READMEs: the name on GitHub, the contribution, and the link to the pull request. A pull request does not have to change the list. The authors of the original firmware are listed under [Credits](README.md#credits).

`python3 tools/check.py readme` stops when the three lists do not have the same names in the same order. It does not ask GitHub.

## Style

- The formatting is that of `.clang-format`, with version 22. ESP-IDF does not bring it; pip does, into an environment of its own:

  ```bash
  python3 -m venv build/format && build/format/bin/pip install 'clang-format>=22,<23'
  git add <your files> && PATH="$PWD/build/format/bin:$PATH" git clang-format    # then add them again
  ```

  That changes only the lines that are new since the last commit. Leave the others: some older files, also ones that you may copy, are laid out by hand here and there.
- A comment says why, or what cannot be seen from the code.
- Change M5Stack's files only where you need to, and do not tidy them on the way. Parts that no app here uses have been removed, so their next version is taken over by hand, and small differences make that easier.
