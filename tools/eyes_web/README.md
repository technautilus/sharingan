# The page with the living eye

The eye of the watch in a browser: tap it, drag it, press the arrow keys, shake it. The page holds every pack of the repository. *Copy and edit* copies the eye that you see and opens the editor.

It is the engine of the watch itself, `main/apps/app_eyes/engine/`, with the packs and their parts, compiled to WebAssembly without a change. Two options of the build are for the page: with `EYES_STYLES_LIVE` ([`styles/styles.h`](../../main/apps/app_eyes/styles/styles.h)) and `EYES_CHARACTERS_LIVE` an eye can be given a style and a character while it runs, where a watch has those that its pack names. No part of an eye is drawn in JavaScript. So what you see here is what the watch draws, but for one thing: the page says nothing about time. A picture that a computer draws in a fifth of a millisecond may be late on the watch.

## Open it

**The eyes of `main`** are at [yunho7687.github.io/irisling](https://yunho7687.github.io/irisling/), also [in Chinese](https://yunho7687.github.io/irisling/?lang=zh) and [in Japanese](https://yunho7687.github.io/irisling/?lang=ja).

**Those of a pull request,** without building anything: each one has the page. Open its check on GitHub, go to *Summary*, download the artifact `eyes-page`, unpack it and open `index.html`. It is a folder of plain files and needs no server.

**From the source** you need [Emscripten](https://emscripten.org/docs/getting_started/downloads.html), CMake and Ninja:

```bash
emcmake cmake -S tools/eyes_web -B build/eyes_web -G Ninja && cmake --build build/eyes_web
open build/eyes_web/page/index.html
```

`-DEYES_WEB_PACKS="kimetsu;chainsaw"` makes a page of these packs only. A link can name a pack and an eye: `index.html#kimetsu/nezuko`. Put into the address of the open page, it leads there too. With `?rate` the page says how evenly its pictures come: `index.html?rate`, or `index.html?rate#kimetsu/nezuko`.

**The language.** `?lang=zh` in a link gives the page in Chinese, `?lang=ja` in Japanese and `?lang=en` in English: `index.html?lang=zh#kimetsu/nezuko`. A link without it gives the language that the visitor chose on the page last time, and else the first one of the browser that the page has. The switch at the top right changes only the words: the eye lives on, and the editor stays as it is.

## Shake the eye

| | What it does | Strength for the eye |
| --- | --- | --- |
| Press *Shake* briefly | Shakes weakly, until the eye has fought for a moment | about 0.25 |
| Hold *Shake*, or the space bar on it | Grows from 0.3 seconds on, is at the hardest after 1.5 seconds, and stays there until you let go | up to about 0.95 |
| *Use the motion sensor*, on a phone | You shake the phone itself | what the sensor says |

The button fills with blue as the strength grows, from 0 to 1. This is the number that the life of the eye gets on the watch, and it comes from the same class, [`shaking.h`](../../main/apps/app_eyes/engine/model/shaking.h): the button stands for a hand that moves the watch to and fro four times a second, with 0.8 to 3 g. How hard a real hand shakes has not been measured.

![Tanjiro's eye on the page, twice: on the left the button Shake is filled to a quarter, on the right nearly full](../../docs/images/shaking.png)

The browser gives the motion sensor only to a page with an `https` address, and an iPhone asks its owner first. So the button for it is there on a phone at the published address, and not on a computer or in a page that is opened from the disk. The page keeps nothing of what the sensor says and sends it nowhere. While a finger lies on the eye, or while the eye still turns after a key, shaking does nothing, as on the watch.

## Make an eye

- **What can be changed:** the colours of the iris, the black shapes, the pupil and the rings, and how the eye stands. A click on the colour bar adds a colour, and a drag moves it. While you hold a slider or choose a colour, the large eye stays as it is and a small picture beside it shows the change; the large eye turns into it when you let go. A shape comes from a shelf with every shape that is drawn in the repository; you say how often it goes around, how far out it lies and at which angle. *This shape is the pupil* is a tick at a shape that goes around once: an effect that moves the pupil then narrows and opens it. If the shape has a hole, the hole is the pupil. No pack has such an effect today, so nothing of it is seen on the page yet: [the pupil that narrows and opens](../../main/apps/app_eyes/README.md#the-pupil). *Upright* says in how many positions the pattern stands as it should: turned by a finger, it swings back to the nearest one. Without the tick at *Its pattern may turn* neither a finger nor its power turns it, and all else is as its character says. For a pull request that is a file for `characters/`. With a character that lets no pattern turn, the page says so in place of these controls. A slit wants it, and [an eye that stands upright](../../main/apps/app_eyes/README.md#an-eye-that-stands-upright) says more.
- **The eye around it:** the lids, the white, the shadow, the line around the iris, how large the iris is and how much higher than wide, a line along the lids and a skin. Drag the points on the picture: the two corners, and the middle of each lid as it lies at rest, wide open, in the glare and shut. The controls are made from the table of the styles in the engine ([`engine/kinds/style.h`](../../main/apps/app_eyes/engine/kinds/style.h)), with its names and its limits, so a new number is there by itself. The build has rules for the lids: wide open, they stay clear of the iris, for example. If a point or a slider would break one, the page moves what stands in its way, and names it below the picture. If nothing helps, it stops at the limit and says why. An eye that breaks a rule already, as one made in another pack can, has a button *Repair*. The iris can be smaller than that of the pack, down to 0.6 of it, and not larger: it is seen when the white of the eye comes, and the round pattern alone keeps the size of the pack. Your eye has all of this itself, and takes nothing of it from the pack that is open: it looks the same in every pack that has room for its iris. A skin is one tone up to the rim, and takes the watch much more time to draw.
- **Character:** how the eye behaves, and which powers it has. A copy has the character of the eye that it was copied from. The list has every eye of every pack: your eye gets the character of the one that you choose, and the page says in three sentences what is typical of it, what it never does, and what it does when it is shaken. Your eye keeps its character in whatever pack you look at it. With *No character* it is nobody ([`characters/plain.h`](../../main/apps/app_eyes/characters/plain.h)): it looks about and blinks, a tap makes it look at you, and it has no power. The line under its name says which of the two it is. A power that needs something that your eye has not, as *Ring push* needs rings, is not shown. An eye of a file that you have opened keeps the character that the file gives it.
- **How it behaves:** what is otherwise than its character says. It begins with that character, and the file of the eye keeps only what you changed.
  - *Tap* chooses what a tap shows: any power of its character, only a look at you, or one power out of all packs, with a sentence that says what is seen. A power that lives of a smile or of anger brings along how far the lids go in it. If the drawing of your eye lacks what a power moves, as rings, the page says so. Every tap begins with a look at you: the engine has no tap that does nothing.
  - *Light shaking* and *Hard shaking* choose what the eye does meanwhile, and the lists *After it* what follows. The eye shows each choice at once.
  - The sliders say how often and how long it blinks, how long it rests on you, how often it looks aside and how fast, and how far its upper lid hangs. Below them the page says how often it blinks and looks aside in ten minutes. The engine has counted that: it has lived through ten minutes with these numbers. What a build would refuse is refused here, with the reason.
  - *All as its character does* takes all of it back. Another character begins without it.
- **Undo and redo:** the two arrows beside the name, or Ctrl+Z and Ctrl+Shift+Z (Cmd on a Mac), for everything in the editor. The steps are kept until you go to another eye.
- **How it comes and goes:** how the eye turns into the next one, and back. The buttons are the changes of [`changes/`](../../main/apps/app_eyes/changes/README.md), whatever the open pack names. One that this eye can have with neither of its neighbours is not offered: *Rings* needs two eyes that turn, for example. A click shows the change at once, to an eye beside it and back. Its duration, how far it turns, how far that swings over, how much the iris lights up and how dark it gets can be changed. All else stays as it is in that change. A number that a file would be refused for goes back, and the page says why. If you choose nothing, the eye has a quiet change, in which the pupil opens and closes and nothing turns. The changes of the open pack belong to its eyes, so they are never taken over. Where both eyes name a change, the lesser one is asked first ([Its own change into the next eye](../../main/apps/app_eyes/README.md#its-own-change-into-the-next-eye)): the page says so if that is the other eye.
- **What you see:** what you do to the pattern and to the eye around it is shown as the watch goes from one eye to another. What you have not changed around the eye is as in the pack that is chosen above it: choose another pack, and your eye looks out of that one. Its character and its powers stay.
- **On a watch:** the cost sheet of [`tests/eye_cost_test.cpp`](../../tests/eye_cost_test.cpp), counted beside the page. It plays the scenes of the test with your eye, as on a watch that has it alone, and sets the largest counts beside those of the watch as it comes, which has been measured. The first words come soon, and the whole sheet takes half a minute or more. An eye that asks for more than that watch may run at an even 30 pictures a second there in its heavy scenes, which the watch finds out by itself ([the pace](../../docs/ARCHITECTURE.md#the-pace)). The page itself always shows 59.
- **Save** writes a small JSON file, and **Open** reads it, in the pack in which it was made. This form is a **trial**: a later version of the page may not read it. This one still reads the files of the five versions before it. An eye out of one of the first three has no character, as none of them named one. Before version 5 a file said only what was not as in its pack: the rest comes from that pack. [`page/own.js`](page/own.js) says what is in it. An eye that breaks a rule of the open pack, as one made in another pack can, is saved and opened as well, and the page says the reason. The browser also keeps your eyes until you delete them.
- **For a pull request** gives the files that the repository wants of a new eye: its drawing, `tools/eyes/patterns/<name>.py`, and a pack with this eye alone, `packs/<name>/pack.h`. If you have changed what is around it, there is a third one, `styles/<name>.h`: it says only what is not as in the style of the pack, and the pack names it ([a style for single eyes](../../main/apps/app_eyes/packs/README.md#a-style-for-single-eyes)). If the open pack has no room for the iris, that file has the whole style, and is the style of the new pack. A pack file does the same: the eye with the largest iris gives it its style then. The pack names the character that you chose and its effects. That character is written as a file of its own, `characters/<name>.h`, if you changed how the eye behaves, if you stopped the pattern, or if it names a change of its own, which would stand before the one that you chose. The pack also names the change that you have chosen, or `Dilate` if that one needs another eye beside it. Numbers that you changed in it are written there as a comment: a pack has no line for them, so they need a file of their own in `changes/`. An eye of a series needs a character of its own: [the profile of an eye](../../main/apps/app_eyes/packs/README.md#the-profile-of-an-eye). Put the files into your copy and run `tools/eyes/bake_eyes.py`. [Add an eye](../../main/apps/app_eyes/README.md#add-an-eye) says what is left to do.
- **Save a pack file** writes this eye, or all of yours, as one file: the form that a watch reads ([`FORMAT.md`](../../main/apps/app_eyes/engine/pack/FORMAT.md)). The eyes are in it as the open pack shows them, each with what is around it, with its own character and its powers, and with its own change. The title, the author and the licence are yours to write, and may stay empty: the page never chooses a licence for you. Where a shape comes from somebody's drawing, the credits and the licence of that drawing are in the file without a question.

![The page with the editor: on the left an eye with skin and a dark line along its lids, on the right the controls for the eye around the iris, with four points to drag on a small picture of it](../../docs/images/editor-style.png)

*A trial made in the editor: rounder lids, a line along them and a skin, around the iris of Nezuko. It is an example of the controls, not a drawing of the character.*

![The editor with an iris at 0.6 of the size of its pack: the whole eye is smaller on the watch and on the picture with the points](../../docs/images/editor-iris.png)

![The part of the editor that is called Character: a list in which Rengoku is chosen, and three sentences that say what is typical, what never happens, and what shaking does](../../docs/images/editor-character.png)

![The part of the editor that is called How it behaves: lists for a tap, light and hard shaking and what follows, six sliders, and a sentence that says how often the eye blinks and looks aside in ten minutes](../../docs/images/editor-behaviour.png)

![The part of the editor that is called How it comes and goes: a button for each change, one of them chosen, a sentence that says what is seen, and five sliders](../../docs/images/editor-change.png)

![What the page says of an eye with a skin: it takes more work to draw than the default watch](../../docs/images/editor-heavy.png)

A shape of your own cannot be drawn here: that is a file of [`tools/eyes/patterns/`](../eyes/patterns/README.md).

## Open a pack file

*Open a pack file*, or a file dropped on the page, is a `pack.bin`: that of a pack of the repository, or one that somebody has saved here. It gets a tab beside the packs, with its title, its author, its licence and the credits.

- **From the file** come its eyes, their kinds and tags, the shape of the eye and the character, its powers and its changes, and the lists that say which eye has which of them. A file from before there were powers in it has those of the pack that is open beside it. One without changes has a quiet one for all of its eyes. The page says both. A power or a change that neither the file nor the pack has is left out.
- **Change an eye:** *Change this eye* opens the same editor. The shapes of the file are on the shelf too, for as long as it is open. A changed eye keeps its place, its id and its character. It also keeps the change that the file gives it, until you choose another one. *Undo the changes* brings back the one of the file.
- **Save it:** the panel names the eyes that were changed and has the button *Save a pack file*. The new file has all eyes, and the title, the author, the licence and the credits of the old one, which can be changed there. If you took a shape from a drawing of this repository, its credits are added. The engine writes the file, and reads it again before you get it. The file that you opened stays as it is, and the page does not keep the changes: it asks before it closes a file with changes that are not saved.
- **A file from a later version** may have parts that this page does not know. They are left out when it is saved, and the panel says so.
- **A file may come from anybody.** The reader of the watch, [`check.h`](../../main/apps/app_eyes/engine/pack/check.h), goes through all of it before anything of it is used. The rules for the shape of an eye are asked too, those that a build asks in its tests. Its texts are put into the page as text, and never as HTML.
- **What is refused** is refused as a whole, with the reason and the place in the file.
- **The iris** is as large as the file says, from 0.27 to 0.76 of the screen: the pattern takes the size of the first look of the file (`pattern_size()` in [`engine/model/sized.h`](../../main/apps/app_eyes/engine/model/sized.h)).
- **The pack that shows it:** which eyes a change is meant for is still said by the code of a pack: a change that the pack does not have goes only to eyes that name it. So the page goes to a pack with the same kinds and tags, as its changes know them, and best to one whose iris has the same size too. It says so when that is another pack than the open one. If no pack has these kinds and tags, the open pack shows the file.
- **Its cost sheet** is counted as soon as the file is open: the eye on the screen first, then the others, each with the scenes of the editor's sheet. An eye takes a quarter of a minute to a minute, and a file with 27 eyes as many times that. The panel says how many are counted, names every eye that is heavier than the default watch, and has the largest count of all eyes under *The whole sheet*. A scene may go by without what it is about, as the fight of an eye that never fights: it counts as far as it goes. After a change this eye and its two neighbours are counted again. While a pack is shown nothing is counted, and what was counted stays until the file is closed. The powers and the changes are those of the file, as on the screen. Nobody is refused for the cost: where a scene is too much for 59 pictures a second, the watch settles at an even 30 by itself.
- **The names** of its eyes are those that the file has, in every language. The ones of this repository have their name in the language of the page: an eye is taken for one of them if its id and its name are both those of a drawing in `tools/eyes/patterns/`.

![A pack file in the page: the panel names the changed eye and has the button for saving, and the editor is open beside the eye](../../docs/images/page-pack-file.png)

## The words of the page

A language is one file of [`page/words/`](page/words/), and no word stands in the code. The words describe plainly: a sentence names what is done and what comes of it. To add a language, copy `en.js`, name it by the code of the language, such as `ko.js`, and translate it: the build finds it, and the switch and `?lang=ko` have it.

- **The packs, the eyes and the series** are called as the page of each pack says: the build reads its table *In the list of the README*, through [`eye_list.py`](../readme_media/eye_list.py). A new pack needs nothing in `page/words/`. A name that the table leaves out, and a language without a column there, show the English name; `test/languages.mjs` says in a line which names are missing, and does not fail for them. It fails for a word of the page itself that a language does not have, or has in English.
- **Who an eye is** stands under its name, in three sentences: its signature, what it never does, and how it takes being shaken. They come from the table *On the living page* on the page of its pack, as that of [`example`](../../main/apps/app_eyes/packs/example/README.md#on-the-living-page). A pack without the table says nothing. Neither does an eye that was made in the page or comes from a file, as that is somebody else.
- **A drawing that no pack has,** as `plain_shapes.py`, is on the shelf of the editor all the same. English shows the name of its file, and other languages have theirs under `drawings`.
- **The cost sheet** counts by the names in [`tests/eye_cost.h`](../../tests/eye_cost.h). Other languages have their words for them under `counts`: a new count wants a line there.
- **The style:** the names of its numbers and what each of them is come from the table in [`style.h`](../../main/apps/app_eyes/engine/kinds/style.h), and the reasons of a refusal from [`tests/eye_style_rules.h`](../../tests/eye_style_rules.h). The page has its own sentences for the reasons under `refusals`, in every language, as those of the tests name things as the code does. Other languages have the names of the numbers under `fields`; English has only those there that the page calls otherwise. A new number, or a new sentence of a rule, wants a line there, and a new rule wants a way out in [`page/help.js`](page/help.js).
- **A pack file that is refused:** the reasons are the sentences of [`engine/pack/`](../../main/apps/app_eyes/engine/pack/), which are for whoever reads its code. Every language has its own for them under `reasons`, English too: a new reason wants a line in each.
- **The files for a pull request** are the same in every language.

![An eye of the pack example with its name, and under it the sentences Signature, Never and Shaken](../../docs/images/page-who-the-eye-is.png)

`test/languages.mjs` finds a word that is missing in one language, and one that the page does not change with the language.

## How it is made

| File | What it is |
| --- | --- |
| `eye_api.h`, `eye_api.cpp` | The eye behind plain functions of C: open, key, finger, shake, motion sensor, picture. Any other front end can use them too. |
| `engine.h` | The files of the engine that these functions need. [`../eyes_preview/engine.cmake`](../eyes_preview/engine.cmake) says where the engine lies and which files it has. |
| `own_eyes.h`, `own_eyes.cpp` | The table of the eyes. The engine asks for its eyes through `designs()` alone, so this file gives it those of the pack, or of the file of a visitor, and those that are made in the page. |
| `own_character.h`, `own_character.cpp` | The character of an eye that is made in the page. The module of a pack has only what that pack names. So the module of the pack that has the character writes it into bytes, in the form of a pack file, and the one that is shown reads them with the reader of the watch. It has room for 32 powers of others. When they are used up, the page takes only those of the eye on the screen again. |
| `own_style.h`, `own_style.cpp` | The style of an eye that is made in the page: the table of the engine for the controls, what the build and its tests would refuse ([`tests/eye_style_rules.h`](../../tests/eye_style_rules.h)), and the picture with the points. |
| `pack_api.cpp` | The file of a pack: checks and reads one, writes one of the eyes that were made here, and writes one again with other eyes in it, with [`engine/pack/`](../../main/apps/app_eyes/engine/pack/). |
| `cost.cpp` | The cost sheet of one eye, from the code of the test. With `pack_api.cpp` beside it, it counts the eyes of a file too. |
| `page/` | The page. `page.js` passes on the finger, the keys and the time, and shows the pictures. `editor.js` is the editor, `behaviour.js` its part *How it behaves*, `help.js` finds what has to move along when a part of the style is moved, and `own.js` the eye that it changes: its JSON file and the files for a pull request. `visitor.js` opens and saves pack files, and `packfile.js` has the texts around them. `cost.js` has the cost sheets counted in a worker, for the editor and for a file. `language.js` puts the words into the page. |
| `page/favicon.ico` | The icon: the eye of the pack `example`, drawn by the engine. [`../icons/favicon.mjs`](../icons/favicon.mjs) makes it. |
| `words.py` | Writes the words of all languages, the names of the eyes, and the iris and the words of each pack into one file of the page. |
| `test/same_pictures.mjs` | Plays one scene twice, with the page's own module in Node and with the engine as your computer compiles it, and compares every picture. |
| `test/styles.mjs` | Shows that styles which can change draw what the ordinary build draws: every pack is compiled with the option and without it, and the pictures of the scene are the same, bit for bit. Then it changes every number of a style in each pack, gives the eye another change, and the character of another pack, has the editor write the files, compiles them, and compares the pictures again. |
| `test/stands_upright.mjs` | Turns an eye with a finger, lets go, and looks how it lies then. |
| `test/shaking.mjs` | Presses the button for the shaking briefly and for long, with the finger and with the keys, and shakes a phone: how hard the eye is shaken has to be what the table above says. |
| `test/editor.mjs` | Moves the controls of the editor, saves an eye and opens it, and puts other addresses into the open page: what is done has to be seen, and nothing may be lost. |
| `test/characters.mjs` | Copies an eye with each character of a pack: it lives as that eye, picture for picture. Takes the character of every eye into another pack, where it has the same powers. Then it chooses characters in the editor and looks at the files, the cost sheet, and an eye that has none. |
| `test/behaviour.mjs` | Gives an eye each power of every pack, other answers to shaking and other habits: its life has to be so, and the same from the file of a pack, picture for picture. Then it moves the controls on the page, and goes all steps back and on again. |
| `test/old_files.mjs` | Opens an eye that was saved with an older version of the page, and files that are no eye. |
| `test/whole_style.mjs` | Shows the eyes of each pack in all other packs that have room for their iris: they look the same there. Then it writes the files of an eye whose iris is too large for the open pack, and opens eyes that an older page has kept. |
| `test/written_files.mjs` | Lets the drawing tool read what the editor writes, for two eyes of every drawing, and compares the outlines with those in the page. |
| `test/help.mjs` | Drags every point of a new copy to the edges of the picture in three packs: no eye is refused, the page says why a point stopped, and what went with it comes back with it. A larger iris takes the corners along, and *Repair* repairs. Every rule has a way out or is a limit. |
| `test/pack_files.mjs` | Reads the `pack.bin` of every pack and writes it again, byte for byte, and shows each beside its pack: every picture is the same. Shown in another pack with the same changes it lives as in its own, with its own powers. Then it changes random bytes of them and cuts off their ends, some twelve thousand times: each has to be refused with a reason that every language can say, or be a sound pack with other eyes. Then it changes eyes of every file and saves them: opened again they live as before, picture for picture, and all else in the file is the same. The same is asked of an eye with a change of its own, on the way to another eye and back. The two changes of an eye cost the same from the file and from the build, a power costs the same in another pack, and the worker of the cost sheet counts the eyes in the order that the page asks for. |
| `test/languages.mjs` | Visits the page in every language, in a browser that is only as large as the test needs (`test/small_browser.mjs`): every picture has to be the same, and every word another. |

`python3 tools/check.py page` builds all of it and runs the tests. The two sides of the first agree because both work out a multiplication and an addition in two steps: `-ffp-contract=off`, for everything that is built on the computer. The firmware is built without that option.

## Publish it

The check can publish a site with GitHub Pages: this page, of every commit on `main`, and in the folder `install/` the page that puts a ready firmware on a watch, of the newest release. That is on, at [yunho7687.github.io/irisling](https://yunho7687.github.io/irisling/), and still without `install/`. A copy of the repository has it off. To switch it on there:

1. *Settings → Pages → Build and deployment → Source*: **GitHub Actions**.
2. *Settings → Secrets and variables → Actions → Variables*: a new repository variable `PUBLISH_PAGE` with the value `true`.
3. Run the check on `main`: *Actions → Check → Run workflow*, or push. The job *Publish the page* tells the address.

Without the variable nothing is published. To publish some of the packs only, set the packs that are taken without the option in `CMakeLists.txt`.

A tag such as `v0.1.0` on `main` makes a release, and [`release.yml`](../../.github/workflows/release.yml) then runs the check once more, which brings the new page into the site. Until the first release the site has no `install/`.
