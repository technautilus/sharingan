# Sharingan

**English** | [简体中文](README.zh-CN.md)

Firmware that turns the round screen of the [M5Stack StopWatch](https://docs.m5stack.com/en/core/StopWatch) into an eye from Naruto. There are 27 of them. They turn under your finger, change into each other, and look around when you leave them alone.

<p align="center"><img src="docs/images/alive.gif" width="300" alt="Itachi's eye on the round screen: it blinks for the first time, glances aside, opens wide, turns its pattern once around, is seen twice for a moment and calms down again"></p>

No part of an eye is a stored picture or a film. The watch draws the eye anew for every refresh of the panel, about 59 times a second. The animations on this page are not filmed: the preview tool renders them on a computer with the drawing code of the firmware, at real speed.

## The eyes

<p align="center">
  <img src="docs/images/changes.gif" width="260" alt="Ten eyes that turn into each other, from one tomoe to the eye of Obito and Kakashi"><br>
  The right key, nine times: one eye turns into the next
</p>

<table align="center">
  <tr>
    <td align="center"><img src="docs/images/rest.gif" width="240" alt="Three tomoe at rest: the first blink lights the white of the eye, then it looks around"><br>Left alone</td>
    <td align="center"><img src="docs/images/rinnegan.gif" width="240" alt="Sasuke's Rinnegan uses its power and its rings draw together"><br>A tap: the power of the Rinnegan</td>
    <td align="center"><img src="docs/images/fight.gif" width="240" alt="Madara's eye jumps from point to point while the watch is shaken, and glares at the end"><br>Shaken</td>
  </tr>
</table>

![All 27 eyes with their names](docs/images/eyes.png)

| Do this | and this happens |
| --- | --- |
| Press the **right key** | The next eye. After the last comes the first. |
| Press the **left key** | The eye before. |
| **Slide** round the middle | The eye turns like a heavy turntable. Let go while the finger moves, and it runs on and slows down by itself. Touch it to stop it. |
| **Tap** | The eye uses its power. |
| **Shake** the watch | The eye fights: its look jumps from point to point, faster the harder you shake. |
| **Hold both keys** | Back to the launcher. |

**Changing.** How one eye turns into the next depends on the two. A new tomoe splits off from an old one. The three tomoe draw together and are flung out into the first Mangekyo. A brother's pattern turns in from the rim and joins the own one to make the Eternal Mangekyo. The Rinnegan pushes the old colours out with ripples. The way back is the same in reverse.

**Living.** Left alone, the pattern rests for 2 to 5 seconds and then blinks. From then on it is a whole eye with lids. It blinks, glances aside, loses interest, and sometimes stares at you. Nothing repeats in a loop: chance decides what comes next.

**Its power.** When you tap, and now and then by itself, the eye looks straight at you, its lids further open, as they were, or narrowed. Then its pattern turns once around, or is seen twice for a moment and goes together again. No two times are quite the same.

The screen dims after a minute, and turns off after two on battery. The first press then only wakes it.

## The other apps

The firmware is based on M5Stack's own, with the launcher and **Settings** from there. The other official apps are not in it. Two more are:

- **[Talk](main/apps/app_talk/README.md)** makes the watch a push-to-talk USB microphone. The computer needs no driver.
- **[Monitor](main/apps/app_monitor/README.md)** shows the load, temperature, memory and power of a Mac with Apple silicon. It has not been tried on the watch yet.

## What you need

- An M5Stack StopWatch Dev Kit (C152 or C152-V11): ESP32-S3, 16 MB flash, 8 MB PSRAM, round AMOLED screen with 466 x 466 pixels.
- A USB-C cable that carries data.
- [ESP-IDF v5.5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32s3/get-started/index.html), Python 3.8 or newer, and Git.

It has been built on macOS only. On another system the build leaves out the small program that Monitor needs on the Mac.

## Build

```bash
git clone https://github.com/yunho7687/sharingan.git
cd sharingan
python3 fetch_repos.py                 # fetches the components into components/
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

Your settings stay. Do not use `erase-flash`: it deletes them.

If the watch is not found, hold the power button for about 2 seconds until the green LED lights, and let go. It is then in download mode. While Talk or Monitor is open, the USB port belongs to the app: leave the app first.

To go back to your copy:

```bash
esptool.py --chip esp32s3 -p PORT write_flash \
  --flash_mode keep --flash_freq keep --flash_size keep 0 factory-backup.bin
```

## How the code is laid out

| Folder | What it holds |
| --- | --- |
| [`main/apps/app_eyes/`](main/apps/app_eyes) | Sharingan. [Its guide](main/apps/app_eyes/README.md) explains the parts and how to add an effect. |
| `main/apps/app_talk/`, `app_monitor/` | Talk and Monitor, each with its own README. |
| `main/apps/app_launcher/`, `app_setup/`, `common/` | The launcher, Settings, and what the apps share. |
| `main/hal/` | The hardware: display, touch, keys, sound, motion sensor, power. `direct_display.h` is the fast way to the panel, without torn pictures. |
| [`main/assets/`](main/assets/README.md) | Fonts, icons and the startup sound. |
| `tests/` | Tests that run on the computer. |
| `tools/` | Previews that draw the screens on the computer with the watch's own code, and scripts that make the fonts, icons and shapes. |
| [`simu/`](simu/README.md) | M5Stack's simulator of the launcher and Settings (its README is in Chinese). |

You do not need a watch to work on the eyes. This draws all of them, and the changes between them, as PNG files:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
build/eyes_preview/eyes_preview build/eyes_preview/out
```

`python tools/readme_media/make_media.py` makes the animations of this page again. It needs numpy and Pillow.

`platformio.ini` comes from M5Stack's source and has not been tried with this version.

## Contributing

Bug reports, ideas and pull requests are welcome. [CONTRIBUTING.md](CONTRIBUTING.md) says how, and how to run the tests.

## Licence

The code is under the [MIT licence](LICENSE), © 2026 Yunho Ding and M5Stack Technology CO LTD.

**Not under MIT:** the shapes of the tomoe and of eight Mangekyo eyes are made from drawings on Wikimedia Commons by ShounenSuki and Ju gatsu mikka, and are under [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/). So are the pictures of these eyes on this page and the launcher icon. [THIRD_PARTY.md](THIRD_PARTY.md) names the drawings, and the fonts and libraries with their licences.

This is a personal hobby project by a fan, made for fun. It is not affiliated with or endorsed by M5Stack or the rights holders of Naruto and Boruto, to whom the names and designs belong.

## Thanks

To M5Stack for the open [source of the original firmware](https://github.com/m5stack/M5StopWatch-UserDemo), and to those who contributed to it: Simon J. Stuart (the power LED that goes out with the screen on, PlatformIO) and Rui Xu (the Wi-Fi settings).
