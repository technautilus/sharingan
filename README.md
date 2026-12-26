# M5StopWatch with Talk, Monitor and Sharingan

Talk turns the M5Stack StopWatch (C152) into a push-to-talk USB microphone. The firmware is based on the official [M5StopWatch-UserDemo](https://github.com/m5stack/M5StopWatch-UserDemo) V1.0. **Monitor** shows the load and temperature of the Mac. **Sharingan** turns the round screen into an eye from Naruto. The firmware holds only the launcher, these three and **Settings**. The upstream README follows below.

The local branch `full-firmware` still has all the official apps and the game Sweep. Their saved data stays on the watch, but no alarm rings: nothing in this firmware reads the saved alarms.

## Talk

Talk turns the watch into a wired USB microphone. It is a normal system microphone: every app on the computer can use it, several at once. The computer hears you only while you talk. Nothing has to be installed.

1. Connect the watch to the Mac with a USB-C data cable and open **Talk** from the launcher (the first app).
2. The first time, macOS asks whether to allow the accessory. Unlock the Mac and choose **Allow**.
3. Check the microphone. macOS makes **StopWatch Mic** the default input by itself while Talk is open, and goes back to the previous one when you leave. If an app such as ChatGPT or the browser has its own microphone setting, choose **StopWatch Mic** there. To set it by hand, use **System Settings → Sound → Input**. On Windows, or if the input has been changed, open the small **STOPWATCH** drive that appears while Talk is open and double-click **Use StopWatch Mic** for Mac or Windows. The script selects the watch as the system input and installs nothing. The Windows script and the watch on Windows have not been tried yet.
4. Leave **System Settings → Sound → Output** on the Mac speakers. The watch has no USB sound output, so it never appears there.
5. Talk, with the screen or with a button.

   **On the screen**, slide the round figure. It rests in the middle, and your finger can start anywhere:
   - **Slide up** to talk. It starts as soon as the figure reaches the top. Lift the finger, or slide back, to stop.
   - **Slide down** to start Listening, which keeps the microphone open without holding anything, or to mute it again.
   - **Slide back**, without lifting, to take back either of them: the watch returns to what it did before.

   **The yellow and the blue button** work the same:
   - **Hold** to talk, and let go when you are done.
   - **Tap** to start Listening, or to mute it again.

   Speak once the start sound and the pulse begin. Hold both buttons to leave.

The figure moves exactly as far as the finger. The top and the bottom are 80 pixels away, about 8 mm, and going back by 30 pixels takes back what was reached there, so one finger can go from one end to the other and change its mind at any time. Let go in between, and the figure springs back. A touch alone changes nothing. It only shows for 2 seconds what a slide up or down does, so a finger may rest on the screen while you hold the watch, and slide from there: one that moves less than 25 pixels in 0.8 seconds counts as resting, and the figure goes back to its place. The distances are constants in `model/talk_slide.h`. While you talk, the screen may lose the finger for up to 0.1 seconds, so a light touch is enough.

For a button, the watch first decides whether a press is a tap or a hold: let go within 0.2 seconds and it is a tap. After 0.2 seconds it is a hold, and push-to-talk begins without waiting for you to let go. No mode, sound, pulse or recording changes until a slide or a press is decided; only the picture answers at once. Push-to-talk also takes over from Listening, with the usual start sound and pulse, and the recording goes on without a gap. Sliding back to Listening keeps the recording going in the same way. What started push-to-talk also ends it: a button does nothing while you talk with the screen, and the other way round. Pressing both buttons cancels.

When the microphone is closed, the watch sends digital silence, so apps that use the default input hear nothing while Talk is open. The start sound and the pulse mean that the computer is reading the microphone. The microphone opens at the moment they begin, so they are clearly heard in the recording: at volume 85 their peak is about −12 dB. To keep them out of the recording, set `OpenMs` in `model/talk_session.h` to 165: the microphone then opens when both have died away. If no app is reading the microphone, nothing starts, there is no sound and no pulse, and the screen says why; if an app starts reading while you still hold, they come then.

When you let go, the watch sends another 0.2 seconds so the last word is complete, and then plays the end sound. A tap or slide that ends Listening closes the microphone at once, and you hear the end sound and feel a second pulse. The sounds come from the speaker of the watch and follow its volume in **Settings → Volume**; at volume 0 only the pulses remain.

While **Muted**, the computer gets digital silence. The microphone still works, and the rings on the screen move with your voice to show it, but the watch only measures how loud it is: no sample leaves it, and nothing is stored. The light at the edge of the screen shines only while the computer gets sound: blue while listening, red while you talk.

Listening has no time limit. It ends when the app stops reading the microphone, when the cable is pulled, and when you leave Talk. Holding is limited to 3 minutes, in case a button is stuck; let go and start again.

Audio only passes through short memory buffers and is never saved. The usual button sound and vibration are off in Talk, because the microphone would pick them up. The picture follows the level of what is sent, so it only moves with your voice while the computer hears you.

While Talk is open, the USB port is a microphone, so logs and flashing over USB are not available. Leaving Talk, or restarting the watch, brings the serial port back. If it does not come back, hold the power button for about 2 seconds until the green LED lights to enter download mode.

The code is in `main/apps/app_talk/`: `usb/` holds the microphone (USB Audio Class 1, 48 kHz mono 16-bit), `scripts/` its files on the drive, `model/` the logic without any hardware (`talk_input` the buttons, `talk_slide` the screen, `talk_controls.h` both together, `talk_session` when the microphone is open), `audio/` the start and end sounds, and `view/` the screen. The sounds are calculated, not recorded: `audio/cue_sound.h` holds three pairs, and `Chosen` selects one. `tools/talk_cues/render_cues.cpp` writes them as WAV files on the computer. The tests `tests/talk_*_test.cpp` run on the computer; the command is at the top of each. `tools/talk_preview` draws every state and transition of the screen on the computer with the watch's own code and checks them; the commands are at the top of its `CMakeLists.txt`.

The screen is `view/state.h` (what it may show), `view/theme.h` (colours, motion, layout), `view/press_gather.h` (the answer to a press), `view/slide_motion.h` (where the slider is), `view/body.h` (how the figure breathes and swells), `view/paint/` (paints only what changed) and five parts: `rim/` (the light around the edge), `visual/` (the rings of dots), `hints/` (what a slide does), `status/` (icon and text) and `stage/` (opening, leaving, brightness). While USB is connected the screen stays on and only dims after a minute. On battery it dims after 20 seconds and turns off after 2 minutes; a press or touch wakes it. Talk draws straight to the panel (`main/hal/direct_display.h`), one frame for each refresh, about 59 per second. The launcher and Settings draw as before.

## Monitor

Monitor shows the Mac at the other end of the cable, once a second: the blue ring is the CPU, the orange one the GPU, and between them stand the temperature of the processor, the power of the whole Mac and the memory in use. It needs a Mac with Apple silicon. **It has not been tried on the watch yet.**

1. Connect the watch to the Mac and open **Monitor** from the launcher. If macOS asks whether to allow the accessory, choose **Allow**.
2. Open the small **STOPWATCH** drive and double-click **Start Monitor - Mac**. A Terminal window says that it runs, and can be closed.

A Mac tells a USB device nothing about itself, so a small program has to run there. It runs in the background until you log out, needs no administrator, leaves no file behind and does nothing while the watch is away. After the next login, double-click it again. To stop it earlier, double-click it and type `s`.

Hold both buttons to leave. Monitor and Talk cannot be open together, and while Monitor is open, logs and flashing over USB are not available. It is no microphone, so the Mac keeps its own. The screen dims after a minute, and turns off after two while the Mac sleeps or the cable is out.

The temperature is the average of all sensors in the processor cores; single spots are up to 20 degrees hotter. Apple documents neither these sensors nor the power, so a new macOS or another chip may hide them. What cannot be read shows "-" or is left out.

The code is in `main/apps/app_monitor/`: `mac/` holds the program for the Mac, `usb/` the serial port, `model/` the format of the data, and `view/` the screen. The build compiles the program and packs it with its start script into the one file on the drive; that needs a Mac with the Xcode command line tools. `main/apps/common/usb/` takes the USB port from the serial port and gives it back, for Talk and Monitor alike. The test is `tests/monitor_stats_test.cpp`, and `tools/monitor_preview` draws the screen on the computer. `docs/mac-monitor-research.md` (in Chinese) compares the ways to do this.

## Sharingan

The round screen is the eye. There are 27, and those that belong together are neighbours: one to three tomoe; the family of Itachi, Sasuke with his Eternal Mangekyo, Sarada and Fugaku; Shisui, Obito and Kakashi, Shin; Naori and Naka, Rai and Baru, Nanashi; Indra, Izuna, and Madara with his Eternal Mangekyo; and at the end the Rinnegan and the Rinne Sharingan.

- The **right key** shows the next eye, the **left key** the one before. After the last comes the first. Quick presses all count.
- **Slide** round the middle to turn the eye like a heavy turntable. Let go while the finger moves, and it runs on as fast as the finger was and slows down by itself: a quick flick spins it fast. Small circles anywhere on the screen turn it too. Touch it to stop it.
- **Tap** to make the eye use its power: it is on you with its lids open further, and then its pattern turns once around by itself, or is seen twice for a moment and goes together again. No two times are quite the same. Until that is over, and for 0.2 seconds after it, more taps do nothing.
- Hold both keys to leave.

The way from one eye to the next depends on both, and the way back is the same in reverse:

| Change | What happens |
| --- | --- |
| 1, 2, 3 tomoe | A calm turn. The new tomoe splits off from an old one. |
| Three tomoe to the first Mangekyo | The strongest one: the tomoe draw together, stretch, join and are flung out into the pattern. |
| One person's Mangekyo to another's | The pattern dissolves into blurred rings, and the new one comes out of them. |
| Sasuke or Madara to the Eternal Mangekyo of the same person | The own pattern stays on the screen and only turns, while the brother's turns in from the rim and joins it. |
| To, between and from Rinnegan and Rinne Sharingan | Ripples run from the pupil to the rim and push the old colours out. The tomoe come with them. |

The screen dims after a minute, and turns off after two on battery; the first press then only wakes it.

Left alone, the eye lives. After 2 to 5 seconds it blinks and glances to both sides, and then it blinks now and then. While somebody shakes the watch it fights: the look jumps from point to point, faster the harder it is shaken, and at the end it stares at you. A key or a finger ends that at once. The lids are never drawn, they only cut the light of the iris, and the iris takes 55 % of the screen to have room to look around. `Alive` in `feel.h` turns all of it off; then the iris fills the screen.

The kind of change comes from the two eyes themselves, their level and their shapes, and not from their numbers: another order needs only another order of `EYES` in `tools/eyes/bake_eyes.py`.

The code is in `main/apps/app_eyes/`: `model/` holds the keys (`eye_input.h`), the finger (`turntable.h`, with `finger_speed.h` and `circle_finder.h`), the times of the pictures (`rhythm.h`), when the eye blinks and where it looks (`life.h`), what counts as shaking (`shaking.h`), the designs, and in `feel.h` the numbers to adjust: the friction of the wheel, the bounce at the end of a change, and one block for each kind of change. `Grip` there goes back to the first, simpler wheel. `view/` holds the picture. There are no stored pictures. An eye is a few outlines of 64 points (`eye_figure`), which spin and turn into those of the next eye point by point; the iris, its rings and the light are a table over the distance from the middle (`iris`); the lids are two edges (`lids`); and `eye_raster` puts all together strip by strip, straight for the panel. In a fast spin it takes the shapes from a table by angle and distance, where a long blur costs as little as a short one; that table stays as long as the outlines do not change. Both cores share the work (`partner.h`), and each picture is sent behind the line that the panel is reading, so that it never shows parts of two pictures. On leaving, the app writes its frames per second to the log. Built with `-DSTOPWATCH_EYES_PROFILE=ON`, the firmware opens only this app, turns the eye and presses the keys by itself for two minutes and prints the times of every change; do not leave that one on the watch. `-DSTOPWATCH_EYES_SOAK=1` to `6` builds the long tests of `soak.h` in the same way: all changes, free turning, mixed input, opening and leaving the app, rest, and rest without power, each for at most five minutes and always with the same input.

`tools/eyes/bake_eyes.py` makes `model/eye_designs.cpp` and the two fonts, and holds the names, colours and shapes. `tools/eyes_preview` draws all eyes and changes on the computer with the watch's own code, and `tools/eyes/overview.py` puts them on one picture. The tests are `tests/eye_input_test.cpp`, `tests/turntable_test.cpp`, `tests/eye_rhythm_test.cpp` and `tests/eye_shaking_test.cpp`, and five that look at pictures and are built with the preview: `tests/eye_spin_test.cpp` turns every eye once around, `tests/eye_rest_test.cpp` lets every eye come to rest, `tests/eye_change_test.cpp` compares every blurred picture of the changes with an exact one, and `tests/eye_screen_test.cpp` checks presses, the bounce, the way back, the finger, the shapes, leaving, and that a person's own pattern stays when the brother's joins it; `tests/eye_life_test.cpp` checks the blinking, the fight, the look, the lids, the power and the tap that asks for it. `tests/eye_faults.py` puts 39 deliberate faults into a copy, one at a time, and tells which of them no test finds. [CREDITS.md](main/apps/app_eyes/CREDITS.md) names the drawings from Wikimedia Commons (CC BY-SA 3.0) behind some of the outlines.

## Set up, build and flash this version

ESP-IDF v5.5.5 was installed outside this repository with Espressif's installer:

```bash
brew tap espressif/eim
brew install cmake ninja dfu-util espressif/eim/eim esptool
eim install -i v5.5.5 -t esp32s3 -n true
```

Build:

```bash
. ~/.espressif/tools/activate_idf_v5.5.5.sh
unset IDF_COMPONENT_LOCAL_STORAGE_URL   # that local mirror lacks some components
python3 ./fetch_repos.py
idf.py -DIDF_TARGET=esp32s3 build
```

Flash the separate images. This keeps the saved settings (NVS at 0x9000) and the badge storage (0xa00000). Do not flash a merged image from 0x0, and do not use `erase-flash`.

```bash
cd build
esptool --chip esp32s3 --port /dev/cu.usbmodem2101 write-flash \
  --flash-mode dio --flash-freq 80m --flash-size 16MB \
  0x0 bootloader/bootloader.bin 0x8000 partition_table/partition-table.bin \
  0xd000 ota_data_initial.bin 0x20000 StopWatch-UserDemo.bin
```

The port can change; `ls /dev/cu.usbmodem*` lists it. If the board does not enter download mode by itself, hold the power button for about 2 seconds until the green LED lights, then release it.

## Restore the original firmware

`backup/factory-2026-12-25.bin` is a full 16 MB copy of the board (firmware V0.5 and its settings) taken before the first change. It is not in git, so keep a copy elsewhere. This command puts the whole board back to that state, including settings and scores saved since:

```bash
(cd backup && shasum -a 256 -c factory-2026-12-25.bin.sha256)
esptool --chip esp32s3 --port /dev/cu.usbmodem2101 write-flash \
  --flash-mode keep --flash-freq keep --flash-size keep 0x0 backup/factory-2026-12-25.bin
```

SHA-256: `357c4579762ffb93793567df3f6e491eaa6987d3c88f3e3fd42bfcd92eb1120b`

---

# M5StopWatch-UserDemo
M5Stack StopWatch user demo for hardware evaluation. The same firmware supports the C152 and C152-V11 touch controllers, with a multitouch test under **Settings → Diagnostics** on the V11.

## Build

### Fetch Dependencies

```bash
python3 ./fetch_repos.py
```

### Tool Chains

[ESP-IDF v5.5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32s3/index.html)

### Build

```bash
idf.py -DIDF_TARGET=esp32s3 build
```

### Flash

```bash
idf.py flash
```

## FluidBox Integration
With genuine thanks to [omiya-bonsai](https://github.com/omiya-bonsai) for the open-source "FluidBox" fluid simulation demo for the M5Stack Stopwatch.
Incorporated into the *M5StopWatch-UserDemo* project by [Simon J. Stuart](https://github.com/LK-Simon)

## Power LED Off while Display On
Incorporated into the *M5StopWatch-UserDemo* project by [Simon J. Stuart](https://github.com/LK-Simon) the green power indicator LED will now switch off when the AMOLED display is on. This will save a small amount of power, but also eliminate the distracting green LED when it is not necessary.

## PlatformIO/PIOArduino build support
Incorporated into the *M5StopWatch-UserDemo* project by [Simon J. Stuart](https://github.com/LK-Simon) you can now load the repository folder in Visual Studio Code with either PlatformIO or PIOArduino installed, and build/upload the demo directly to your M5Stack StopWatch device.

The pinned platform requires Core 6.2 or newer. The command below uses [PIOArduino Core 6.2.0](https://pypi.org/project/pioarduino/6.2.0/).

```bash
pio run -e m5stack-stopwatch
```

See [the SDL simulator instructions](simu/README.md) for desktop builds.
