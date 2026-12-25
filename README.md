# M5StopWatch with Sweep

The official M5Stack StopWatch firmware ([M5StopWatch-UserDemo](https://github.com/m5stack/M5StopWatch-UserDemo) V1.0) for the C152, plus one extra app: **Sweep**, a one-button timing game. The upstream README follows below.

## Sweep

Open **Sweep** from the launcher (after LuckyWheel). A needle sweeps around the rim; press the yellow or blue button, or tap the screen, while it is inside the green arc. Each hit reverses the needle, moves the arc, and makes the needle faster and the arc smaller. Pressing outside the arc, or letting the needle pass it, ends the round. The best score is saved. Hold both buttons to leave, as in the other apps. The start and game-over screens dim after 20 seconds.

The code is in `main/apps/app_sweep/`; the icon is `main/assets/images/icon_sweep.pam`. It is registered in `main/main.cpp`, `main/apps/apps.h` and `tools/asset_baker/assets.cmake`.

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
