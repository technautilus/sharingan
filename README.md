# Irisling

**English** | [简体中文](README.zh-CN.md) | [日本語](README.ja.md)

Firmware for the [M5Stack StopWatch](https://docs.m5stack.com/en/core/StopWatch) that draws a living eye on the round screen of the watch. It consists of an engine and of packs of eyes.

<p align="center"><img src="docs/images/alive.gif" width="300" alt="Itachi's eye on the round screen: it blinks, glances aside, its pattern turns once around, and the picture becomes its negative for a moment"></p>

- The watch draws each picture when it is shown, 59 pictures a second, and an even 30 in a scene that is too heavy for that. It uses no stored pictures or videos. The eyes come as numbers from one file, the pack.
- The eye blinks, looks around and reacts to the keys, to touch and to shaking.
- The same code runs in the browser: [yunho7687.github.io/irisling](https://yunho7687.github.io/irisling/).

## Eyes

The default pack, [`uchiha`](main/apps/app_eyes/packs/uchiha/README.md), has 27 eyes from Naruto, from one tomoe to the Rinnegan. Other packs have eyes from Naruto and from other series. One eye of each pack:

<table align="center">
  <tr>
    <td align="center"><img src="docs/images/gallery/uchiha.gif" width="200" alt="The eye of Obito and Kakashi, animated"><br><a href="main/apps/app_eyes/packs/uchiha/README.md">Obito and Kakashi</a><br>Naruto</td>
    <td align="center"><img src="docs/images/gallery/kimetsu.gif" width="200" alt="Tanjiro's eye, animated"><br><a href="main/apps/app_eyes/packs/kimetsu/README.md">Tanjiro</a><br>Demon Slayer</td>
    <td align="center"><img src="docs/images/gallery/chainsaw.gif" width="200" alt="Makima's eye, animated"><br><a href="main/apps/app_eyes/packs/chainsaw/README.md">Makima</a><br>Chainsaw Man</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/images/gallery/espada.gif" width="200" alt="Ulquiorra's eye, animated"><br><a href="main/apps/app_eyes/packs/espada/README.md">Ulquiorra</a><br>Bleach</td>
    <td align="center"><img src="docs/images/gallery/hollow.gif" width="200" alt="The eye of the Hollow in Ichigo, animated"><br><a href="main/apps/app_eyes/packs/hollow/README.md">Ichigo's Hollow</a><br>Bleach</td>
    <td align="center"><img src="docs/images/gallery/grandline.gif" width="200" alt="Mihawk's eye, animated"><br><a href="main/apps/app_eyes/packs/grandline/README.md">Mihawk</a><br>One Piece</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/images/gallery/byakugan.gif" width="200" alt="The Byakugan, animated"><br><a href="main/apps/app_eyes/packs/byakugan/README.md">Hinata and Neji</a><br>Naruto</td>
    <td align="center"><img src="docs/images/gallery/naruto.gif" width="200" alt="Naruto's own eye, animated"><br><a href="main/apps/app_eyes/packs/naruto/README.md">Naruto</a><br>Naruto</td>
    <td align="center"><img src="docs/images/gallery/orochimaru.gif" width="200" alt="Orochimaru's eye, animated"><br><a href="main/apps/app_eyes/packs/orochimaru/README.md">Orochimaru</a><br>Naruto</td>
  </tr>
</table>

- **The engine** draws the eye, moves it, and reads the keys, the finger and the motion sensor. It contains no eyes of its own.
- **A pack** lists the eyes of a watch and sets their shape, their behaviour, their powers and how one eye turns into the next.

A firmware contains one pack. The pack is chosen when the firmware is built.

### List of eyes

<!-- The list of the eyes, made by `python3 tools/readme_media/make_media.py list`: do not change it here. -->
<table>
  <tr>
    <td><b>Naruto</b><br><a href="main/apps/app_eyes/packs/uchiha/README.md">uchiha</a></td>
    <td width="400"><img src="docs/images/eyes/uchiha.png" width="372" alt="The eyes of the pack uchiha"></td>
    <td>One tomoe (Sasuke), Two tomoe (Sasuke), Three tomoe (Sasuke), Itachi, Sasuke, Sasuke (Eternal), Sarada, Fugaku, Shisui, Obito and Kakashi, Shin, Naori, Naka, Rai, Baru, Nanashi, Indra, Izuna, Madara, Madara (Eternal), Nagato and Madara, Sasuke (Rinnegan), Momoshiki, Momoshiki (gold), Urashiki, Urashiki (blue), Kaguya</td>
  </tr>
  <tr>
    <td><b>Naruto</b><br><a href="main/apps/app_eyes/packs/byakugan/README.md">byakugan</a></td>
    <td width="400"><img src="docs/images/eyes/byakugan.png" width="250" alt="The eyes of the pack byakugan"></td>
    <td>Byakugan (Hinata), Activated Byakugan (Neji), Tenseigan (Toneri), Jōgan (Boruto)</td>
  </tr>
  <tr>
    <td><b>Naruto</b><br><a href="main/apps/app_eyes/packs/gaara/README.md">gaara</a></td>
    <td width="400"><img src="docs/images/eyes/gaara.png" width="58" alt="The eyes of the pack gaara"></td>
    <td>Gaara</td>
  </tr>
  <tr>
    <td><b>Naruto</b><br><a href="main/apps/app_eyes/packs/naruto/README.md">naruto</a></td>
    <td width="400"><img src="docs/images/eyes/naruto.png" width="250" alt="The eyes of the pack naruto"></td>
    <td>Naruto, Naruto (Nine-Tails), Naruto (Sage Mode), Naruto (Six Paths Sage Mode)</td>
  </tr>
  <tr>
    <td><b>Naruto</b><br><a href="main/apps/app_eyes/packs/orochimaru/README.md">orochimaru</a></td>
    <td width="400"><img src="docs/images/eyes/orochimaru.png" width="122" alt="The eyes of the pack orochimaru"></td>
    <td>Orochimaru, Sakura</td>
  </tr>
  <tr>
    <td><b>Bleach</b><br><a href="main/apps/app_eyes/packs/espada/README.md">espada</a></td>
    <td width="400"><img src="docs/images/eyes/espada.png" width="122" alt="The eyes of the pack espada"></td>
    <td>Ulquiorra, Ulquiorra (second release)</td>
  </tr>
  <tr>
    <td><b>Bleach</b><br><a href="main/apps/app_eyes/packs/hollow/README.md">hollow</a></td>
    <td width="400"><img src="docs/images/eyes/hollow.png" width="122" alt="The eyes of the pack hollow"></td>
    <td>Ichigo's Hollow, Grimmjow</td>
  </tr>
  <tr>
    <td><b>Chainsaw Man</b><br><a href="main/apps/app_eyes/packs/chainsaw/README.md">chainsaw</a></td>
    <td width="400"><img src="docs/images/eyes/chainsaw.png" width="58" alt="The eyes of the pack chainsaw"></td>
    <td>Makima</td>
  </tr>
  <tr>
    <td><b>Demon Slayer</b><br><a href="main/apps/app_eyes/packs/kimetsu/README.md">kimetsu</a></td>
    <td width="400"><img src="docs/images/eyes/kimetsu.png" width="250" alt="The eyes of the pack kimetsu"></td>
    <td>Tanjiro, Nezuko, Rengoku, Muzan</td>
  </tr>
  <tr>
    <td><b>One Piece</b><br><a href="main/apps/app_eyes/packs/grandline/README.md">grandline</a></td>
    <td width="400"><img src="docs/images/eyes/grandline.png" width="186" alt="The eyes of the pack grandline"></td>
    <td>Mihawk, The shadow of Imu, Imu</td>
  </tr>
  <tr>
    <td><b>Original designs</b><br><a href="main/apps/app_eyes/packs/nova/README.md">nova</a></td>
    <td width="400"><img src="docs/images/eyes/nova.png" width="58" alt="The eyes of the pack nova"></td>
    <td>Nova</td>
  </tr>
</table>
<!-- The end of the list. -->

## Controls

<table align="center">
  <tr>
    <td align="center"><img src="docs/images/key.gif" width="170" alt="Three tomoe turn into Itachi's Mangekyo, and that into Sasuke's"><br>Key</td>
    <td align="center"><img src="docs/images/finger.gif" width="170" alt="The pattern of an eye turns, faster and faster, and slows down by itself"><br>Drag</td>
    <td align="center"><img src="docs/images/rinnegan.gif" width="170" alt="The rings of the Rinnegan draw together and are pushed out"><br>Tap</td>
    <td align="center"><img src="docs/images/fight.gif" width="170" alt="Madara's eye jumps from point to point, then glares and glows"><br>Shake</td>
  </tr>
</table>

| Input | Result |
| --- | --- |
| Press the right key | Changes to the next eye |
| Press the left key | Changes to the previous eye |
| Drag a finger around the middle | Turns the pattern. It keeps turning after the finger is lifted and slows down |
| Tap the screen | The eye uses its power, for example a glow or a turn of the pattern |
| Shake the watch | The eye fights: its look jumps from point to point |
| Hold both keys | Returns to the launcher |
| No input | The eye blinks, looks around, and now and then uses its power. The order is random |

[The page of the default pack](main/apps/app_eyes/packs/uchiha/README.md#what-it-does) describes each reaction of its eyes.

<a name="make-it-your-own"></a>

## Customization

| What | File, below `main/apps/app_eyes/` unless it begins with `tools/` |
| --- | --- |
| Pattern, colours and pupil | `tools/eyes/patterns/<name>.py` |
| Lids, white of the eye, shadow, size of the iris | `styles/<name>.h` |
| Behaviour: blinking, glancing, staring, fighting | `characters/<name>.h` |
| Powers | `effects/<name>.h` |
| Change from one eye to the next | `changes/<name>.h` |
| Selection and order of the eyes | `packs/<name>/pack.h` |

[What you can make your own](docs/MAKE-IT-YOUR-OWN.md) has the steps for each row, and lists what is not possible yet. Every change can be previewed on a computer.

The [living page](https://yunho7687.github.io/irisling/) has an editor for an eye of your own: pattern, colours, pupil, lids and skin, what it does at a tap and when it is shaken, how it blinks and looks about, and how it turns into the next eye. Choose an eye, press *Copy and edit* and change the values. *For a pull request* shows the files to submit.

One pattern in four styles:

<p align="center"><img src="docs/images/shapes.png" width="640" alt="Itachi's pattern four times: in a long slanted eye, in a round one, in a large one, and in one with a green ball"></p>

## Contributing

There are two kinds of pull request:

- **Pack:** adds or changes eyes. It contains content only and does not change the engine or the default pack.
- **Engine:** adds something that packs can use. Packs that do not use it look the same and do not become slower.

An eye behaves like its character and not like another eye. A pull request with an eye contains a [profile](CONTRIBUTING.md#what-an-eye-is-reviewed-by): who it is, what only this eye does, how it reacts, and the sources.

If the engine cannot draw something that an eye needs, open an [issue](https://github.com/yunho7687/irisling/issues) and attach a still that shows it. [CONTRIBUTING.md](CONTRIBUTING.md#two-kinds-of-pull-request) has the rules and the checks.

## Build and flash

Requirements:

- M5Stack StopWatch, C152 or C152-V11
- USB-C cable that carries data
- [ESP-IDF v5.5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32s3/get-started/index.html)

### Build

Run these commands in a shell in which ESP-IDF is active. The path of the folder must not contain a space.

```bash
git clone https://github.com/yunho7687/irisling.git
cd irisling
python3 fetch_repos.py
idf.py -DIDF_TARGET=esp32s3 build
```

This builds the default pack. To build another pack, add its name and a build folder of its own:

```bash
idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build
```

The default pack has been measured on the watch: no picture was late. Five other packs were in time too, two of them with their heavy scenes at 30 pictures a second. The rest have not been measured. [The table of the packs](main/apps/app_eyes/packs/README.md) gives the state of each.

### Flash

Replace `PORT` with the serial port of the watch, for example `/dev/cu.usbmodem101` on macOS.

1. Back up the flash of the watch. The current state can only be restored exactly from this file. It contains your Wi-Fi passwords: do not share it.

```bash
esptool.py --chip esp32s3 -p PORT read_flash 0 0x1000000 factory-backup.bin
```

2. Flash the firmware. For a pack with its own build folder, use `idf.py -B build/kimetsu -p PORT flash`.

```bash
idf.py -p PORT flash
```

3. Open **Irisling** in the launcher.

> [!WARNING]
> - Do not use `erase-flash`. It deletes the settings of the watch.
> - The badge of the WorkOS conference init() is the same watch with a different flash layout. Whether its profile survives flashing has not been tested. Do not flash it without a backup.
> - This firmware contains M5Stack's launcher and Settings, and none of M5Stack's other apps.

[Build and flash in detail](docs/FLASH.md) covers a watch that is not found, build errors, and restoring the original firmware.

## Documentation

- [How Irisling works](docs/ARCHITECTURE.md): architecture, with diagrams
- [Preview](docs/PREVIEW.md): pictures and films of the eyes on a computer
- [Packs](main/apps/app_eyes/packs/README.md): building, making and measuring a pack
- [App guide](main/apps/app_eyes/README.md): the parts of the app, and how to add one
- [AGENTS.md](AGENTS.md): instructions for AI agents

## Licence

The code is under the [MIT licence](LICENSE), © 2026 Yunho Ding and M5Stack Technology CO LTD.

**Not under MIT:** the shapes of the tomoe and of eight Mangekyo eyes. They are made from drawings on Wikimedia Commons by ShounenSuki and Ju gatsu mikka, under [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/). The same licence applies to the pictures of these eyes and to the launcher icon. [THIRD_PARTY.md](THIRD_PARTY.md) lists all sources, fonts and libraries.

This is a fan project. It has no connection to M5Stack or to the rights holders of Naruto, Boruto and the other series, and is not endorsed by them. The names and designs belong to their owners.

## Contributors

This list names the people who worked on Irisling. The original firmware and its authors are listed under [Credits](#credits).

| Name | Contribution |
| --- | --- |
| <img src="https://github.com/yunho7687.png?size=64" width="32" align="middle" alt=""> [yunho7687](https://github.com/yunho7687) | Author and maintainer |
| <img src="https://github.com/ArcueidShiki.png?size=64" width="32" align="middle" alt=""> [ArcueidShiki](https://github.com/ArcueidShiki) | The pack [`nova`](main/apps/app_eyes/packs/nova/README.md) and the effect [Twinkle](main/apps/app_eyes/effects/README.md#twinkle) ([#7](https://github.com/yunho7687/irisling/pull/7)) |

## Credits

- M5Stack: [source of the original firmware](https://github.com/m5stack/M5StopWatch-UserDemo)
- Simon J. Stuart: the power LED that is off while the screen is on, and support for PlatformIO, in the original firmware
- Rui Xu: the Wi-Fi settings of the original firmware
