# The page with the living eye

The eye of the watch in a browser: tap it, drag it, press the arrow keys, shake it. The page holds every pack of the repository. *Make it yours* copies the eye that you see and opens the editor.

It is the engine of the watch itself, `main/apps/app_eyes/engine/`, with the packs and their parts, compiled to WebAssembly without a change. No part of an eye is drawn in JavaScript. So what you see here is what the watch draws, but for one thing: the page says nothing about time. A picture that a computer draws in a fifth of a millisecond may be late on the watch.

## Open it

**The eyes of `main`** are at [yunho7687.github.io/irisling](https://yunho7687.github.io/irisling/), also [in Chinese](https://yunho7687.github.io/irisling/?lang=zh) and [in Japanese](https://yunho7687.github.io/irisling/?lang=ja).

**Those of a pull request,** without building anything: each one has the page. Open its check on GitHub, go to *Summary*, download the artifact `eyes-page`, unpack it and open `index.html`. It is a folder of plain files and needs no server.

**From the source** you need [Emscripten](https://emscripten.org/docs/getting_started/downloads.html), CMake and Ninja:

```bash
emcmake cmake -S tools/eyes_web -B build/eyes_web -G Ninja && cmake --build build/eyes_web
open build/eyes_web/page/index.html
```

`-DEYES_WEB_PACKS="kimetsu;chainsaw"` makes a page of these packs only. A link can name a pack and an eye: `index.html#kimetsu/nezuko`. With `?rate` the page says how evenly its pictures come: `index.html?rate`, or `index.html?rate#kimetsu/nezuko`.

**The language.** `?lang=zh` in a link gives the page in Chinese, `?lang=ja` in Japanese and `?lang=en` in English: `index.html?lang=zh#kimetsu/nezuko`. A link without it gives the language that the visitor chose on the page last time, and else the first one of the browser that the page has. The switch at the top right changes only the words: the eye lives on, and the editor stays as it is.

## Shake the eye

| | What it does | Strength for the eye |
| --- | --- | --- |
| Press *Shake* briefly | Shakes weakly, until the eye has fought for a moment | about 0.25 |
| Hold *Shake*, or the space bar on it | Grows from 0.3 seconds on, is at the hardest after 1.5 seconds, and stays there until you let go | up to about 0.95 |
| *Use the motion sensor*, on a phone | You shake the phone itself | what the sensor says |

The bar on the button shows the strength, from 0 to 1. This is the number that the life of the eye gets on the watch, and it comes from the same class, [`shaking.h`](../../main/apps/app_eyes/engine/model/shaking.h): the button stands for a hand that moves the watch to and fro four times a second, with 0.8 to 3 g. How hard a real hand shakes has not been measured.

The browser gives the motion sensor only to a page with an `https` address, and an iPhone asks its owner first. So the button for it is there on a phone at the published address, and not on a computer or in a page that is opened from the disk. The page keeps nothing of what the sensor says and sends it nowhere. While a finger lies on the eye, or while the eye still turns after a key, shaking does nothing, as on the watch.

## Make an eye

- **What can be changed:** the colours of the iris, the black shapes, the pupil and the rings, and how the eye stands. A click on the colour bar adds a colour, and a drag moves it. A shape comes from a shelf with every shape that is drawn in the repository; you say how often it goes around, how far out it lies and at which angle. *Upright* says in how many positions the pattern stands as it should: turned by a finger, it swings back to the nearest one. A slit wants it, and [an eye that stands upright](../../main/apps/app_eyes/README.md#an-eye-that-stands-upright) says more.
- **What you see:** every change is shown as the watch goes from one eye to another. The lids, the white, the character and the power are those of the pack that is chosen above the eye: choose another pack, and your eye looks out of that one.
- **On a watch:** the cost sheet of [`tests/eye_cost_test.cpp`](../../tests/eye_cost_test.cpp), counted beside the page. It plays the scenes of the test with your eye, as on a watch that has it alone, and sets the largest counts beside those of the watch as it comes, which has been measured. The first words come soon, and the whole sheet takes half a minute or more.
- **Save** writes a small JSON file, and **Open** reads it. This form is a **trial**: a later version of the page may not read it. [`page/own.js`](page/own.js) says what is in it. The browser also keeps your eyes until you delete them.
- **For a pull request** gives the two files that the repository wants of a new eye: its drawing, `tools/eyes/patterns/<name>.py`, and a pack with this eye alone, `packs/<name>/pack.h`. Put them into your copy and run `tools/eyes/bake_eyes.py`. [Add an eye](../../main/apps/app_eyes/README.md#add-an-eye) says what is left to do.

A shape of your own cannot be drawn here: that is a file of [`tools/eyes/patterns/`](../eyes/patterns/README.md).

## The words of the page

A language is one file of [`page/words/`](page/words/), and no word stands in the code. To add a language, copy `en.js`, name it by the code of the language, such as `ko.js`, and translate it: the build finds it, and the switch and `?lang=ko` have it.

- **The packs, the eyes and the series** are called as the page of each pack says: the build reads its table *In the list of the README*, through [`eye_list.py`](../readme_media/eye_list.py). A new pack needs nothing in `page/words/`. A name that the table leaves out, and a language without a column there, show the English name; `test/languages.mjs` says in a line which names are missing, and does not fail for them. It fails for a word of the page itself that a language does not have, or has in English.
- **The cost sheet** counts by the names in [`tests/eye_cost.h`](../../tests/eye_cost.h). Other languages have their words for them under `counts`: a new count wants a line there.
- **The files for a pull request** are the same in every language.

`test/languages.mjs` finds a word that is missing in one language, and one that the page does not change with the language.

## How it is made

| File | What it is |
| --- | --- |
| `eye_api.h`, `eye_api.cpp` | The eye behind plain functions of C: open, key, finger, shake, motion sensor, picture. Any other front end can use them too. |
| `engine.h` | The files of the engine that these functions need. [`../eyes_preview/engine.cmake`](../eyes_preview/engine.cmake) says where the engine lies and which files it has. |
| `own_eyes.h`, `own_eyes.cpp` | The table of the eyes. The engine asks for its eyes through `designs()` alone, so this file gives it those of the pack and those that are made in the page. |
| `cost.cpp` | The cost sheet of one eye, from the code of the test. |
| `page/` | The page. `page.js` passes on the finger, the keys and the time, and shows the pictures. `editor.js` is the editor, and `own.js` the eye that it changes: its JSON file and the files for a pull request. `language.js` puts the words into the page. |
| `words.py` | Writes the words of all languages and the names of the packs and the eyes into one file of the page. |
| `test/same_pictures.mjs` | Plays one scene twice, with the page's own module in Node and with the engine as your computer compiles it, and compares every picture. |
| `test/stands_upright.mjs` | Turns an eye with a finger, lets go, and looks how it lies then. |
| `test/shaking.mjs` | Presses the button for the shaking briefly and for long, with the finger and with the keys, and shakes a phone: how hard the eye is shaken has to be what the table above says. |
| `test/written_files.mjs` | Lets the drawing tool read what the editor writes, for two eyes of every drawing, and compares the outlines with those in the page. |
| `test/languages.mjs` | Visits the page in every language, in a browser that is only as large as the test needs (`test/small_browser.mjs`): every picture has to be the same, and every word another. |

`python3 tools/check.py page` builds all of it and runs the five tests. The two sides of the first agree because both work out a multiplication and an addition in two steps: `-ffp-contract=off`, for everything that is built on the computer. The firmware is built without that option.

## Publish it

The check can publish a site with GitHub Pages: this page, of every commit on `main`, and in the folder `install/` the page that puts a ready firmware on a watch, of the newest release. That is on, at [yunho7687.github.io/irisling](https://yunho7687.github.io/irisling/), and still without `install/`. A copy of the repository has it off. To switch it on there:

1. *Settings → Pages → Build and deployment → Source*: **GitHub Actions**.
2. *Settings → Secrets and variables → Actions → Variables*: a new repository variable `PUBLISH_PAGE` with the value `true`.
3. Run the check on `main`: *Actions → Check → Run workflow*, or push. The job *Publish the page* tells the address.

Without the variable nothing is published. To publish some of the packs only, set the packs that are taken without the option in `CMakeLists.txt`.

A tag such as `v0.1.0` on `main` makes a release, and [`release.yml`](../../.github/workflows/release.yml) then runs the check once more, which brings the new page into the site. Until the first release the site has no `install/`.
