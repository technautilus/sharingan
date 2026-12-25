# M5StopWatch with Sweep and Talk

The official M5Stack StopWatch firmware ([M5StopWatch-UserDemo](https://github.com/m5stack/M5StopWatch-UserDemo) V1.0) for the C152, plus two extra apps: **Sweep**, a one-button timing game, and **Talk**, a push-to-talk USB microphone. The upstream README follows below.

## Sweep

Open **Sweep** from the launcher (after LuckyWheel). A needle sweeps around the rim; press the yellow or blue button, or tap the screen, while it is inside the green arc. Each hit reverses the needle, moves the arc, and makes the needle faster and the arc smaller. Pressing outside the arc, or letting the needle pass it, ends the round. The best score is saved. Hold both buttons to leave, as in the other apps. The start and game-over screens dim after 20 seconds.

The code is in `main/apps/app_sweep/`; the icon is `main/assets/images/icon_sweep.pam`. It is registered in `main/main.cpp`, `main/apps/apps.h` and `tools/asset_baker/assets.cmake`.

## Talk

Talk turns the watch into a wired USB microphone. It is a normal system microphone: every app on the computer can use it, several at once. The computer hears you only while you talk. Nothing has to be installed.

1. Connect the watch to the Mac with a USB-C data cable and open **Talk** from the launcher (after Sweep).
2. The first time, macOS asks whether to allow the accessory. Unlock the Mac and choose **Allow**.
3. Check the microphone. macOS makes **StopWatch Mic** the default input by itself while Talk is open, and goes back to the previous one when you leave. If an app such as ChatGPT or the browser has its own microphone setting, choose **StopWatch Mic** there. To set it by hand, use **System Settings → Sound → Input**. On Windows, or if the input has been changed, open the small **STOPWATCH** drive that appears while Talk is open and double-click **Use StopWatch Mic** for Mac or Windows. The script selects the watch as the system input and installs nothing. The Windows script and the watch on Windows have not been tried yet.
4. Leave **System Settings → Sound → Output** on the Mac speakers. The watch has no USB sound output, so it never appears there.
5. Talk. The yellow button, the blue button and the touch screen all work the same:
   - **Hold** to talk, and let go when you are done.
   - **Tap** to keep the microphone open without holding anything. Tap again to close it. Hold while it is open, and it closes when you let go.

   Speak after the start sound and the light pulse. Hold both buttons to leave.

The microphone opens on the press itself. If you let go within 0.4 seconds it stays open (Listening); after a longer hold it closes when you let go. A press longer than 0.4 seconds always means push-to-talk. During Listening it takes over without a gap, and without a start sound, which would be recorded. A tap within 0.2 seconds of the last touch is ignored, so a shaky finger does not switch twice; the buttons have no such pause. One press counts at a time: a short touch while you hold a button does nothing, but if you keep it down it takes over when you let go of the button. Pressing both buttons cancels.

When the microphone is closed, the watch sends digital silence, so apps that use the default input hear nothing while Talk is open. The start sound and the pulse mean that the computer is reading the microphone and hears everything you say after them, about 0.18 seconds after the press. The microphone opens when both have died away, so the computer does not hear them. If no app is reading the microphone, nothing starts, there is no sound and no pulse, and the screen says why; if an app starts reading while you still hold, they come then.

When you let go, the watch sends another 0.2 seconds so the last word is complete, and then plays the end sound. A tap that ends Listening closes the microphone at once, and you hear the end sound and feel a second pulse. The sounds come from the speaker of the watch and follow its volume in **Settings → Volume**; at volume 0 only the pulses remain.

Listening has no time limit. It ends when the app stops reading the microphone, when the cable is pulled, when you leave Talk, and when an alarm rings. Holding is limited to 3 minutes, in case a button is stuck; let go and press again.

Audio only passes through short memory buffers and is never saved. The usual button sound and vibration are off in Talk, because the microphone would pick them up. The picture follows the level of what is sent, so it only moves with your voice while the computer hears you.

While Talk is open, the USB port is a microphone, so logs and flashing over USB are not available. Leaving Talk, or restarting the watch, brings the serial port back. If it does not come back, hold the power button for about 2 seconds until the green LED lights to enter download mode.

The code is in `main/apps/app_talk/`: `usb/` holds the USB device (TinyUSB, USB Audio Class 1, 48 kHz mono 16-bit, and the read-only drive), `scripts/` the files on that drive, `model/` the buttons, touch and talk logic without any hardware, `audio/` the start and end sounds, and `view/` the screen. The sounds are calculated, not recorded: `audio/cue_sound.h` holds three pairs, and `Chosen` selects one. `tools/talk_cues/render_cues.cpp` writes them as WAV files on the computer. The tests `tests/talk_*_test.cpp` run on the computer; the command is at the top of each. `tools/talk_preview` draws every state and transition of the screen on the computer with the watch's own code and checks them; the commands are at the top of its `CMakeLists.txt`.

The screen is `view/state.h` (what it may show), `view/theme.h` (colours, motion, layout) and three parts: `visual/` (the rings of dots), `status/` (icon and text) and `stage/` (opening, leaving, brightness). While USB is connected the screen stays on and only dims after a minute. On battery it dims after 20 seconds and turns off after 2 minutes; a press or touch wakes it. Talk draws straight to the panel (`main/hal/direct_display.h`), one frame for each refresh, about 59 per second. The other apps draw as before.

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
