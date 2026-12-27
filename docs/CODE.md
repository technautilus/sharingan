# Around the code

Where things are, and how to see the eyes on your computer. You need no watch for any of it, and no ESP-IDF.

## Draw the eyes on your computer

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
```

It needs numpy and Pillow. All of them take some minutes. The gallery has one eye of each pack: a new pack gets its line in `GALLERY`, at the top of [the script](../tools/readme_media/make_media.py).

## Where things are

| Folder | What is in it |
| --- | --- |
| [`main/apps/app_eyes/`](../main/apps/app_eyes) | The eye. `engine/` draws it and keeps it alive. `packs/`, `styles/`, `characters/`, `effects/` and `changes/` are what a watch shows. [Its guide](../main/apps/app_eyes/README.md) has the steps for adding something. |
| `main/apps/app_launcher/`, `app_setup/`, `common/` | The launcher, Settings, and what the apps share. |
| `main/hal/` | The hardware: display, touch, keys, sound, motion sensor, power. `direct_display.h` is the fast way to the panel, without torn pictures. |
| [`main/assets/`](../main/assets/README.md) | Fonts, icons and the startup sound. |
| `tests/` | Tests that run on the computer. |
| [`tools/eyes/`](../tools/eyes/patterns/README.md) | The drawings of the eyes, and the tool that makes the table of the firmware from them. |
| `tools/eyes_preview/` | The previews from above. |
| [`tools/eyes_web/`](../tools/eyes_web/README.md) | The [living page](https://yunho7687.github.io/irisling/) and its editor. |
| `web/` | A page that is to install a ready firmware from the browser. `tools/make_site.py` makes it. It has not been tried on a watch, and is not public yet. |
