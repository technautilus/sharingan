# Build and flash in detail

**English** | [简体中文](FLASH.zh-CN.md) | [日本語](FLASH.ja.md)

The short steps are in the [README](../README.md#build-and-flash). This page adds the problems that can occur, and the two ways to restore the watch.

## Requirements

- M5Stack StopWatch Dev Kit, C152 or C152-V11
- USB-C cable that carries data. A cable that only charges does not work.
- [ESP-IDF v5.5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32s3/get-started/index.html), Python 3.8 or newer, and Git. Drawing an eye requires Python 3.12.

The firmware is built on macOS, and on Linux by the check of every change. Windows has not been tested. If you build on Windows, report the result in an issue.

## Build

Run these commands in a shell in which ESP-IDF is active:

```bash
git clone https://github.com/yunho7687/irisling.git
cd irisling
python3 fetch_repos.py                 # fetches the components into components/, in a few minutes
idf.py -DIDF_TARGET=esp32s3 build
```

This builds the default pack, the Sharingan. To build another pack, add its name and a build folder of its own:

```bash
idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build
```

[The page of the packs](../main/apps/app_eyes/packs/README.md#build-a-pack) lists the names, and describes how to build a pack with another shape of the eye or another character.

**If the build fails:**

- The path of the folder must not contain a space. M5GFX does not build in such a folder.
- If the component manager cannot find a component and the variable `IDF_COMPONENT_LOCAL_STORAGE_URL` is set, unset it and build again. The installer of ESP-IDF may set it to a local mirror that does not contain all components.

## Find the serial port

Connect the watch and find the name of its serial port. Replace `PORT` in the commands below with that name.

| | |
| --- | --- |
| macOS | `ls /dev/cu.usbmodem*` |
| Linux | `ls /dev/ttyACM*` |
| Windows | Device Manager |

**If no port appears:** hold the power button for about 2 seconds until the green LED lights, then release it. The watch is then in download mode.

On a watch with an older version of this firmware, the apps Talk and Monitor may occupy the port. Leave these apps first.

## Back up

The current state of the watch can only be restored exactly from this backup. The command reads the whole flash:

```bash
esptool.py --chip esp32s3 -p PORT read_flash 0 0x1000000 factory-backup.bin
```

The file contains all data saved on the watch, including Wi-Fi passwords. Do not share it.

**The badge of the WorkOS conference init()** is the same watch with a different flash layout. Whether its profile survives flashing has not been tested. Do not flash it without a backup.

## Flash

```bash
idf.py -p PORT flash
```

If the pack has its own build folder, name it here too: `idf.py -B build/kimetsu -p PORT flash`.

The watch starts in the launcher. Open **Irisling** there. The icon currently shows the Sharingan for every pack.

The settings of the watch are kept. Do not use `erase-flash`: it deletes them.

## Restore

**M5Stack's firmware.** Follow [M5Stack's guide](https://docs.m5stack.com/en/guide/restore_factory/stopwatch) and flash it with M5Burner. No backup is needed. The watch returns to its initial state, and the previous settings are lost.

**The backup.** This restores the exact state at the time of the backup:

```bash
esptool.py --chip esp32s3 -p PORT write_flash \
  --flash_mode keep --flash_freq keep --flash_size keep 0 factory-backup.bin
```

## Other apps on the watch

The launcher and **Settings** come from M5Stack. M5Stack's other apps are not in this firmware.

Two apps that were part of it have moved to [m5stack-stopwatch-addons](https://github.com/yunho7687/m5stack-stopwatch-addons). Talk turns the watch into a push-to-talk USB microphone. Monitor shows the load of a Mac.
