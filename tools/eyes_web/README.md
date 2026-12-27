# The page with the living eye

The eye of the watch in a browser: tap it, drag it, press the arrow keys, shake it. The page holds every pack of the repository.

It is the engine of the watch itself, `main/apps/app_eyes/`, compiled to WebAssembly without a change. No part of an eye is drawn in JavaScript. So what you see here is what the watch draws, but for one thing: the page says nothing about time. A picture that a computer draws in a fifth of a millisecond may be late on the watch.

## Open it

**Without building anything:** every pull request has the page. Open its check on GitHub, go to *Summary*, download the artifact `eyes-page`, unpack it and open `index.html`. It is a folder of plain files and needs no server.

**From the source** you need [Emscripten](https://emscripten.org/docs/getting_started/downloads.html), CMake and Ninja:

```bash
emcmake cmake -S tools/eyes_web -B build/eyes_web -G Ninja && cmake --build build/eyes_web
open build/eyes_web/page/index.html
```

`-DEYES_WEB_PACKS="originals;konpeito"` makes a page of these packs only. A link can name a pack and an eye: `index.html#originals/juzu`.

## How it is made

| File | What it is |
| --- | --- |
| `eye_api.h`, `eye_api.cpp` | The eye behind plain functions of C: open, key, finger, shake, picture. Any other front end can use them too. |
| `engine.h` | The files of the engine that these functions need. [`../eyes_preview/engine.cmake`](../eyes_preview/engine.cmake) says where the engine lies and which files it has. |
| `page/` | The page. It passes on the finger, the keys and the time, and shows the pictures. |
| `test/` | Plays one scene twice, with the page's own module in Node and with the engine as your computer compiles it, and compares every picture. |

`python3 tools/check.py page` builds all of it and runs that test. The two sides agree because both work out a multiplication and an addition in two steps: `-ffp-contract=off`, for everything that is built on the computer. The firmware is built without that option.

## Publish it

The check can publish the page of every commit on `main` with GitHub Pages. That is off. To switch it on:

1. *Settings → Pages → Build and deployment → Source*: **GitHub Actions**.
2. *Settings → Secrets and variables → Actions → Variables*: a new repository variable `PUBLISH_PAGE` with the value `true`.
3. Run the check on `main` again, or push. The job *Publish the page* tells the address.

Without the variable nothing is published. To publish some of the packs only, set the packs that are taken without the option in `CMakeLists.txt`.
