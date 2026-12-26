# Contributing

This is a personal project, maintained by its owner. Everyone is welcome to open issues and pull requests.

- **Something is broken:** open an issue. Say what you did, what you saw and what you expected. A short film of the watch often says more than a description.
- **An idea:** open an issue first, before you spend much time on it.
- **A change:** fork the repository, make a branch and open a pull request against `main`. One subject for each pull request. Say whether you tried it on a watch, and on which one (C152 or C152-V11).

By opening a pull request you agree that your work is published under the [MIT licence](LICENSE). Do not add pictures, fonts or sounds that may not be passed on, and name the source and licence of those that you add in [THIRD_PARTY.md](THIRD_PARTY.md).

## Build

[README.md](README.md#build) describes how to build and flash the firmware. It should build without warnings from `main/`.

## Tests

They run on the computer and need no watch, no ESP-IDF, only CMake, Ninja, zlib and a C++20 compiler. They have been run on macOS only.

```bash
python3 fetch_repos.py      # once
cmake -S tests -B build/tests -G Ninja && cmake --build build/tests
ctest --test-dir build/tests -j 4 --output-on-failure
```

The slowest ones compare thousands of pictures and take about half a minute. `ctest --test-dir build/tests -R talk` runs only those with `talk` in their name.

To look at a screen instead of testing it, use the previews: `tools/eyes_preview`, `tools/talk_preview` and `tools/monitor_preview`. The commands are at the top of each `CMakeLists.txt`.

## Style

- The formatting is that of `.clang-format` (version 22). Format only the lines that you change.
- A comment says why, or what cannot be seen from the code.
- Please leave M5Stack's files as they are where you can. That keeps it easy to take over their next version.
- A new effect or eye: see [the guide of the Sharingan app](main/apps/app_eyes/README.md).
