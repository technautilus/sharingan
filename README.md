# Irisling

**English** | [简体中文](README.zh-CN.md)

An eye engine for the [M5Stack StopWatch](https://docs.m5stack.com/en/core/StopWatch): firmware that turns its round screen into a living eye. The eye turns under your finger, shows its power when you tap it, and looks around when you leave it alone.

Which eyes a watch has is decided by its **pack**. The default pack is the Sharingan, with 27 eyes from Naruto and Boruto. [Other packs](main/apps/app_eyes/packs/README.md) have well-known eyes of Demon Slayer, Chainsaw Man, Bleach and One Piece, and more of Naruto. You can [make an eye of your own](#make-it-your-own), too. The engine names none of them.

**[See it live in your browser](https://yunho7687.github.io/irisling/):** the code of the watch with every pack, and an editor for your own eye. You need no watch for it.

<p align="center"><img src="docs/images/alive.gif" width="300" alt="Itachi's eye on the round screen: it blinks for the first time, glances aside, opens wide, turns its pattern once around, is seen twice for a moment and calms down again"></p>

No part of an eye is a stored picture or a film. The watch draws the eye anew for every refresh of the panel, about 59 times a second. When the default pack was measured on the watch, no picture came late and none was torn. The animations on this page are not filmed: the preview tool renders them on a computer with the drawing code of the firmware, at real speed.

## The eyes

This is the default pack. The keys, the finger and the shaking do the same in every pack; the eyes, their powers and their changes are its own.

<p align="center">
  <img src="docs/images/changes.gif" width="260" alt="Ten eyes that turn into each other, from one tomoe to the eye of Obito and Kakashi"><br>
  The right key, nine times: one eye turns into the next
</p>

<table align="center">
  <tr>
    <td align="center"><img src="docs/images/rest.gif" width="240" alt="Three tomoe at rest: the first blink lights the white of the eye, then it looks around"><br>Left alone</td>
    <td align="center"><img src="docs/images/fight.gif" width="240" alt="Madara's Eternal Mangekyo jumps from point to point while the watch is shaken, and glares and glows at the end"><br>Shaken</td>
    <td align="center"><img src="docs/images/rinnegan.gif" width="240" alt="The rings of Sasuke's Rinnegan draw together and are pushed out, while its tomoe turn"><br>A tap: the power of the Rinnegan</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/images/glow.gif" width="240" alt="Madara's eye opens wide and glows, with a soft red light around its iris"><br>A tap: the eye glows</td>
    <td align="center"><img src="docs/images/negative.gif" width="240" alt="Shisui's eye turns into its negative from the pupil outward, and comes back"><br>Sometimes after the power: the negative</td>
    <td align="center"><img src="docs/images/blood.gif" width="240" alt="Blood runs in two streaks from the lower lid of Sasuke's Eternal Mangekyo to the edge of the screen"><br>Sometimes in three of the eyes: blood</td>
  </tr>
</table>

![All 27 eyes with their names](docs/images/eyes.png)

| Do this | and this happens |
| --- | --- |
| Press the **right key** | The next eye. After the last comes the first. |
| Press the **left key** | The eye before. |
| **Slide** round the middle | The eye turns like a heavy turntable. Let go while the finger moves, and it runs on and slows down by itself. Touch it to stop it. |
| **Tap** | The eye looks at you and uses its power. |
| **Shake** the watch | The eye fights: its look jumps from point to point, faster the harder you shake. When you stop, it finds you, glares, and glows. |
| **Hold both keys** | Back to the launcher. |

**Changing.** How one eye turns into the next depends on the two. A new tomoe splits off from an old one. The three tomoe draw together and are flung out into the first Mangekyo. A brother's pattern turns in from the rim and joins the own one to make the Eternal Mangekyo. The Rinnegan pushes the old colours out with ripples. The way back is the same in reverse.

**Living.** Left alone, the pattern rests for 2 to 5 seconds and then blinks. From then on it is a whole eye with lids. It blinks, sometimes fast, sometimes slowly, sometimes only half. It glances aside, loses interest, stares at you, and now and then begins to glow by itself. Nothing repeats in a loop: chance decides what comes next.

**Its power.** When you tap, and now and then by itself, the eye looks straight at you. Its lids stay about as they were, or narrow, or, seldom, open wide. Then something shows its power: the pattern turns once around, or is seen twice for a moment, or the eye glows. In the Rinnegan the rings draw together and are pushed out. Sometimes a second one of these follows.

When that is over, the whole picture sometimes becomes its negative for a moment, from the pupil outward. And three eyes sometimes bleed, Itachi's and Sasuke's two Mangekyo: they have Amaterasu, which costs an eye its blood. No two times are quite the same.

The screen dims after a minute, and turns off after two on battery. The first press then only wakes it.

## More to choose from

<p align="center"><img src="docs/images/patterns/tanjiro.gif" width="233" alt="A large eye with a crimson iris that is nearly black in its upper part, with a jagged edge and a white pupil, looking about and blinking"></p>

A watch is built with one pack, and [the page of the packs](main/apps/app_eyes/packs/README.md) shows them all, how to build one, and which of them have been measured on a watch.

A pack puts together parts that lie ready: [shapes of the eye](main/apps/app_eyes/styles/README.md), [characters](main/apps/app_eyes/characters/README.md), [effects of its power](main/apps/app_eyes/effects/README.md), [changes from one eye to the next](main/apps/app_eyes/changes/README.md), and [eyes](tools/eyes/patterns/README.md). Many of the eyes are no Sharingan at all: they are famous eyes of other series, drawn after stills of the anime. The one you see here is Tanjiro's, of Demon Slayer. Each page shows what there is, and says how to choose it.

## Make it your own

**The quickest way to an eye** is the editor of the [living page](https://yunho7687.github.io/irisling/). Choose an eye, press *Make it yours*, and change its colours, its shapes and its pupil. *For a pull request* writes the two files that the repository needs: the drawing, and a pack with this eye alone. The shapes to choose from are those that are drawn already; a new one is a drawing of your own.

You can add something of your own in a file of its own. An effect and a change need one more line, beside those of the others. You do not have to change anybody else's code, and you can look at the result on the computer, without a watch.

| What | Your file | Steps |
| --- | --- | --- |
| **An eye:** a pattern with its colours. One shape is enough, the watch repeats it around the middle. | `tools/eyes/patterns/<name>.py` | [Add an eye](main/apps/app_eyes/README.md#add-an-eye) |
| **An effect:** another way to show the power. | `main/apps/app_eyes/effects/<name>.h` | [Add an effect](main/apps/app_eyes/README.md#add-an-effect) |
| **A change:** how one eye turns into another. | `main/apps/app_eyes/changes/<name>.h` | [Add a change](main/apps/app_eyes/README.md#add-a-change) |
| **A shape of the eye:** its outline, lids, white and shadow, and if you like a line along the lids and a skin around them. All numbers, no code. | `main/apps/app_eyes/styles/<name>.h` | [Make a style](main/apps/app_eyes/README.md#make-a-style) |
| **A character:** how often it blinks, glances, stares and glows, and how fast. All numbers, no code. | `main/apps/app_eyes/characters/<name>.h` | [Make a character](main/apps/app_eyes/README.md#make-a-character) |
| **A pack:** which eyes your watch has, in which shape, with which character and powers, for all of them or for single eyes. A few names, no code. | `main/apps/app_eyes/packs/<name>/pack.h` | [Make a pack](main/apps/app_eyes/packs/README.md#make-a-pack) |

A pack is what you build and flash: the watch as it comes is one, and [the packs](main/apps/app_eyes/packs/README.md) shows the others. So a watch with your own choice of what is there already needs one file and no drawing.

The whole drawing of the smallest eye is [`example.py`](tools/eyes/patterns/example.py), a blade that stands three times around a pupil. If you want to share what you made, see [CONTRIBUTING.md](CONTRIBUTING.md).

## The other apps

The firmware is based on M5Stack's own, with the launcher and **Settings** from there. The other official apps are not in it.

Two more apps were here before and live in [m5stack-stopwatch-addons](https://github.com/yunho7687/m5stack-stopwatch-addons) now: Talk, which makes the watch a push-to-talk USB microphone, and Monitor, which shows the load of a Mac.

## What you need

- An M5Stack StopWatch Dev Kit (C152 or C152-V11): ESP32-S3, 16 MB flash, 8 MB PSRAM, round AMOLED screen with 466 x 466 pixels.
- A USB-C cable that carries data.
- [ESP-IDF v5.5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32s3/get-started/index.html), Python 3.8 or newer, and Git. Drawing an eye of your own takes Python 3.12.

It is built on macOS, and on Linux by the [check of every change](CONTRIBUTING.md#the-check-of-a-pull-request). Windows has not been tried.

## Build

```bash
git clone https://github.com/yunho7687/irisling.git
cd irisling
python3 fetch_repos.py                 # fetches the components into components/, in a few minutes
idf.py -DIDF_TARGET=esp32s3 build      # in a shell where ESP-IDF is active
```

The path of the folder must not contain a space: M5GFX does not build there.

If the component manager reports that it cannot find a component, and the variable `IDF_COMPONENT_LOCAL_STORAGE_URL` is set, unset it and build again. The installer of ESP-IDF may set it to a local mirror that does not hold all of them.

## Flash

Connect the watch and find its serial port: `ls /dev/cu.usbmodem*` on macOS, `ls /dev/ttyACM*` on Linux, the Device Manager on Windows. Write it in place of `PORT` below.

**First keep a copy of what is on the watch.** It is the only way back to exactly the state it is in now. This reads the whole flash:

```bash
esptool.py --chip esp32s3 -p PORT read_flash 0 0x1000000 factory-backup.bin
```

The file holds everything the watch has saved, the passwords of its Wi-Fi networks too. Do not share it.

Then flash:

```bash
idf.py -p PORT flash
```

The watch starts in its launcher. Open **Irisling** there. For now the app has the icon of the default pack, whichever pack you build.

Your settings stay. Do not use `erase-flash`: it deletes them.

**A badge from the WorkOS conference init() is another case.** It is the same watch, but its flash is laid out differently. We have not tried whether its profile survives: make the copy from above first.

If the watch is not found, hold the power button for about 2 seconds until the green LED lights, and let go. It is then in download mode. On a watch that still has an older firmware, leave the apps Talk and Monitor first: they use the USB port themselves.

The easy way back is M5Stack's own firmware: [their guide](https://docs.m5stack.com/en/guide/restore_factory/stopwatch) puts it on again with their program M5Burner, at any time and without a copy. The watch then begins anew, without your settings.

To go back to your copy instead:

```bash
esptool.py --chip esp32s3 -p PORT write_flash \
  --flash_mode keep --flash_freq keep --flash_size keep 0 factory-backup.bin
```

## How the code is laid out

| Folder | What it holds |
| --- | --- |
| [`main/apps/app_eyes/`](main/apps/app_eyes) | The eye: the app that the launcher calls Irisling. `engine/` draws an eye and makes it live, and names none. `packs/`, `styles/`, `characters/`, `effects/` and `changes/` are the content: what a watch shows. The files beside them are the front end of the watch. [Its guide](main/apps/app_eyes/README.md) explains the parts, and how to add an eye, an effect, a change, a shape, a character or a pack. |
| `main/apps/app_launcher/`, `app_setup/`, `common/` | The launcher, Settings, and what the apps share. |
| `main/hal/` | The hardware: display, touch, keys, sound, motion sensor, power. `direct_display.h` is the fast way to the panel, without torn pictures. |
| [`main/assets/`](main/assets/README.md) | Fonts, icons and the startup sound. |
| `tests/` | Tests that run on the computer. |
| `tools/` | The drawings of the eyes (`eyes/`), previews that draw the screens on the computer with the watch's own code, the page with the living eye (`eyes_web/`), and scripts that make the fonts and icons. |
| `web/` | A page that is to install a ready firmware from the browser. `tools/make_site.py` makes it. It has not been tried on a watch, and is not public yet. |

You do not need a watch to see the eye alive, or to work on it. The [living page](https://yunho7687.github.io/irisling/) has the eye of the watch, for any browser: tap it, drag it, shake it. [`tools/eyes_web`](tools/eyes_web/README.md) is its source. The commands below draw the eyes of the default pack, and the changes between them, as PNG files. `gaze_preview`, built with it, films the living eye:

```bash
python3 fetch_repos.py mooncake-ui      # once
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja
cmake --build build/eyes_preview --target eyes_preview gaze_preview
build/eyes_preview/eyes_preview build/eyes_preview/out
```

It needs CMake, Ninja, zlib and a C++20 compiler, and no ESP-IDF. Without `--target` the tests of the eyes are built too, which takes much longer.

`python3 tools/readme_media/make_media.py` makes the animations of this page again. It needs numpy and Pillow, and takes some minutes.

## Contributing

Bug reports, ideas and pull requests are welcome. [CONTRIBUTING.md](CONTRIBUTING.md) says how, and how to run the tests.

## Licence

The code is under the [MIT licence](LICENSE), © 2026 Yunho Ding and M5Stack Technology CO LTD.

**Not under MIT:** the shapes of the tomoe and of eight Mangekyo eyes are made from drawings on Wikimedia Commons by ShounenSuki and Ju gatsu mikka, and are under [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/). So are the pictures of these eyes on this page and the launcher icon. [THIRD_PARTY.md](THIRD_PARTY.md) names the drawings, and the fonts and libraries with their licences.

This is a personal hobby project by a fan, made for fun. It is not affiliated with or endorsed by M5Stack or the rights holders of Naruto and Boruto or of the other series, to whom the names and designs belong.

## Thanks

To M5Stack for the open [source of the original firmware](https://github.com/m5stack/M5StopWatch-UserDemo), and to those who contributed to it: Simon J. Stuart (the power LED that goes out with the screen on, PlatformIO) and Rui Xu (the Wi-Fi settings).
