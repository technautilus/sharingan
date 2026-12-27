# See the eyes on your computer

You need no watch for this, and no ESP-IDF.

## As pictures, and as films

These commands draw the eyes of the default pack, and the changes between them, as PNG files. They use the drawing code of the watch:

```bash
python3 fetch_repos.py mooncake-ui      # once
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja
cmake --build build/eyes_preview --target eyes_preview gaze_preview
build/eyes_preview/eyes_preview build/eyes_preview/out
```

You need CMake, Ninja, zlib and a C++20 compiler. Without `--target` the tests of the eyes are built too, which takes much longer.

`gaze_preview`, built with it, films the living eye: a tap, a key, a finger, shaking. [See a pack without a watch](../main/apps/app_eyes/packs/README.md#see-a-pack-without-a-watch) shows how, and the top of [`gaze_preview.cpp`](../tools/eyes_preview/gaze_preview.cpp) has everything that it can film.

## Make the pictures of the README again

```bash
python3 tools/readme_media/make_media.py                     # all of them
python3 tools/readme_media/make_media.py kimetsu chainsaw    # only these
python3 tools/readme_media/make_media.py list                # the list of all eyes, in both READMEs
```

It needs numpy and Pillow. All of them take some minutes. Run the last one whenever a pack gets a new eye, or there is a new pack: the list is made from the packs, and `python3 tools/check.py readme` says when it is not up to date. A pack that shall also have a moving eye in the gallery gets its line in `GALLERY`, at the top of [the script](../tools/readme_media/make_media.py), and a place in both READMEs.

## Where the code is

[The map](../AGENTS.md#the-map) has every folder, and [How Irisling works](ARCHITECTURE.md) says what goes on inside the engine.
