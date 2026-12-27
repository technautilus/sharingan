# Build and flash, the long way

**English** | [简体中文](FLASH.zh-CN.md) | [日本語](FLASH.ja.md)

The short way is in the [README](../README.md#build-and-flash). Here is the same with everything that can get in the way, and the two ways back.

## What you need

- An M5Stack StopWatch Dev Kit, C152 or C152-V11.
- A USB-C cable that carries data. Some only charge.
- [ESP-IDF v5.5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32s3/get-started/index.html), Python 3.8 or newer, and Git. To draw an eye of your own you need Python 3.12.

It is built on macOS, and on Linux by the check of every change. Nobody has tried Windows yet. If you do, an issue that says how it went helps the next one.

## Build

In a shell where ESP-IDF is active:

```bash
git clone https://github.com/yunho7687/irisling.git
cd irisling
python3 fetch_repos.py                 # fetches the components into components/, in a few minutes
idf.py -DIDF_TARGET=esp32s3 build
```

That is the Sharingan. For another pack, name it and give it a build folder of its own:

```bash
idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build
```

[The packs](../main/apps/app_eyes/packs/README.md#build-a-pack) has the names, and says how to build one with another shape of the eye or another character.

**It does not build?**

- The path of the folder must not contain a space. M5GFX does not build there.
- The component manager cannot find a component, and the variable `IDF_COMPONENT_LOCAL_STORAGE_URL` is set: unset it and build again. The installer of ESP-IDF may set it to a local mirror that does not hold all of them.

## Find the watch

Connect it and look for its serial port. Below, write that in place of `PORT`.

| | |
| --- | --- |
| macOS | `ls /dev/cu.usbmodem*` |
| Linux | `ls /dev/ttyACM*` |
| Windows | the Device Manager |

**It is not there?** Hold the power button for about 2 seconds until the green LED lights, and let go. Now the watch is in download mode.

A watch that still has an older version of this firmware may hold the port itself: leave its apps Talk and Monitor first.

## Make a copy first

It is the only way back to exactly the state that your watch is in now. This reads the whole flash:

```bash
esptool.py --chip esp32s3 -p PORT read_flash 0 0x1000000 factory-backup.bin
```

The file holds everything the watch has saved, the passwords of its Wi-Fi networks too. Do not share it.

**A badge from the WorkOS conference init()** is the same watch, but its flash is laid out differently. We have not tried whether its profile survives. Do not flash one without a copy.

## Flash

```bash
idf.py -p PORT flash
```

With a build folder of its own, say so here too: `idf.py -B build/kimetsu -p PORT flash`.

The watch starts in its launcher. Open **Irisling** there. The icon is that of the Sharingan for now, whichever pack you build.

Your settings stay. Do not use `erase-flash`: it deletes them.

## The way back

**The easy one: M5Stack's own firmware.** [Their guide](https://docs.m5stack.com/en/guide/restore_factory/stopwatch) puts it on again with their program M5Burner, at any time and without a copy. The watch then begins anew, without your settings.

**The exact one: your copy.** It brings back everything as it was:

```bash
esptool.py --chip esp32s3 -p PORT write_flash \
  --flash_mode keep --flash_freq keep --flash_size keep 0 factory-backup.bin
```

## What else is on the watch then

The launcher and **Settings** are M5Stack's. Their other apps are not in this firmware.

Two apps that were here before now live in [m5stack-stopwatch-addons](https://github.com/yunho7687/m5stack-stopwatch-addons): Talk, which makes the watch a push-to-talk USB microphone, and Monitor, which shows the load of a Mac.
