# Contributing

Irisling is a personal project, maintained by its owner. Everyone is welcome to open issues and pull requests.

- **Something is broken:** open an issue. Say what you did, what you saw and what you expected. A short film of the watch often says more than a description.
- **An idea:** open an issue first, before you spend much time on it.
- **A change:** fork the repository, make a branch and open a pull request against `main`. One subject for each pull request. Say whether you tried it on a watch, and on which one (C152 or C152-V11).

By opening a pull request you agree that your work is published under the [MIT licence](LICENSE). Do not add pictures, fonts or sounds that may not be passed on, and name the source and licence of those that you add in [THIRD_PARTY.md](THIRD_PARTY.md).

## Something of your own for the eye

Six kinds of things can be added. Five are parts, each a file of its own: an eye, an effect of its power, a change from one eye to another, a shape of the eye, and a character. The sixth is a [pack](main/apps/app_eyes/packs/README.md): a small file of names that says which parts a watch has, so that people can build yours. [The guide of the app](main/apps/app_eyes/README.md#what-you-can-add) has the steps for each. For anything that these cannot do, please open an issue first.

**The quickest way to an eye** is the editor of the [living page](https://yunho7687.github.io/irisling/). Press *Make it yours*, change the colours, the shapes and the pupil, and *For a pull request* gives you the drawing and a pack with this eye alone. [Its README](tools/eyes_web/README.md#make-an-eye) says what it can change. You still run the tool that adds the eye to the table: [Add an eye](main/apps/app_eyes/README.md#add-an-eye).

**The three places.** The app of the eye, [`main/apps/app_eyes/`](main/apps/app_eyes/README.md#the-parts), has an engine and content, as a game has an engine and its maps. `engine/` draws an eye and makes it live, and names none. The content is `packs/`, and the shelves `styles/`, `characters/`, `effects/` and `changes/` with one file for each part. The files beside these folders are the front end of the watch. What you add is content, so your files never go into `engine/`, and the check says so if the engine includes or names something of the content.

- An eye is a famous one, drawn after stills of its series, and so is the shape of the eye that goes with it. [Drawing an eye that people know](main/apps/app_eyes/ART.md) says how that is done, and how an eye becomes deformed when it is made up.
- Put a picture or a GIF of it into the pull request, made with the preview tool: the guide has the commands. A watch is not needed for that.
- Leave `main/apps/app_eyes/packs/uchiha/pack.h` as it is, whatever you add: it says what the watch of everybody has. Your part waits in its folder until a pack names it, and a pack of your own is the place for that.
- The previews and the tests on the computer find your file by themselves, and test it from then on.
- An eye asks for `main/apps/app_eyes/packs/eye_designs.cpp` in the same commit, made by `tools/eyes/bake_eyes.py`.
- If a shape of your eye is made from somebody's drawing, it keeps the licence of that drawing. Name the drawing, its author and its licence in [CREDITS.md](main/apps/app_eyes/CREDITS.md).
- You do not have to make the pictures of the README again.

## Build

[README.md](README.md#build) describes how to build and flash the firmware. It should build without warnings from `main/`.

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

GitHub runs this for every pull request:

- **Folders:** the engine of the eye includes and names nothing of the content, and every link between the pages leads somewhere.
- **Tests:** all of the above, on Linux: with the parts that are on the watch, with those that wait, and for every pack.
- **Drawings:** the table of the eyes is what the drawings in `tools/eyes/patterns/` give, and the drawing tools work. The commands of the README that draw the eyes work in a fresh copy, and every pack has a heading, a sentence and a picture for the page that will offer it as ready firmware.
- **Page:** the [living eye in a browser](tools/eyes_web/README.md) shows the pictures that the tests look at, and its editor writes the eyes that it shows. The page is kept with the run, to be tried. That of `main` is published.
- **Firmware:** it builds without a warning with ESP-IDF v5.5.5, as the watch comes and with every pack, and so do its measurements and its long tests.

One command runs the same on your computer. The tests take most of its time. It leaves out the firmware if ESP-IDF is not active in your shell, and the page if Emscripten is not there, and says so. The first run fetches the components of the firmware, which takes some minutes more:

```bash
python3 tools/check.py
```

It uses all cores. If the computer has other work to do, `CHECK_JOBS=3 python3 tools/check.py` keeps every build and every run of the tests to 3 jobs at a time.

## Style

- The formatting is that of `.clang-format`, with version 22. ESP-IDF does not bring it; pip does, into an environment of its own:

  ```bash
  python3 -m venv build/format && build/format/bin/pip install 'clang-format>=22,<23'
  git add <your files> && PATH="$PWD/build/format/bin:$PATH" git clang-format    # then add them again
  ```

  That changes only the lines that are new since the last commit. Leave the others: some older files, also ones that you may copy, are laid out by hand here and there.
- A comment says why, or what cannot be seen from the code.
- Change M5Stack's files only where you need to, and do not tidy them on the way. Parts that no app here uses have been removed, so their next version is taken over by hand, and small differences make that easier.
