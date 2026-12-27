# Irisling

**English** | [简体中文](README.zh-CN.md)

A living eye for the round screen of the [M5Stack StopWatch](https://docs.m5stack.com/en/core/StopWatch).

<p align="center"><img src="docs/images/alive.gif" width="300" alt="Itachi's eye on the round screen: it blinks, glances aside, opens wide, and its pattern turns once around"></p>

It blinks, drifts off, and stares at you. Push the pattern with a finger and it spins like a turntable. Tap it, and it uses its power. Shake the watch, and it goes into a fight.

None of this is a video. The watch draws every picture on the spot, 59 of them a second.

No watch? **[Play with it in your browser.](https://yunho7687.github.io/irisling/)** The same code runs there.

## Not only the Sharingan

The Sharingan is what you get first: [27 eyes](main/apps/app_eyes/packs/uchiha/README.md), from a single tomoe to the Rinnegan. Then there are the others, drawn after the anime:

<table align="center">
  <tr>
    <td align="center"><img src="docs/images/gallery/uchiha.gif" width="200" alt="The eye of Obito and Kakashi, alive"><br><a href="main/apps/app_eyes/packs/uchiha/README.md">Obito and Kakashi</a><br>Naruto</td>
    <td align="center"><img src="docs/images/gallery/kimetsu.gif" width="200" alt="Tanjiro's eye, alive"><br><a href="main/apps/app_eyes/packs/kimetsu/README.md">Tanjiro</a><br>Demon Slayer</td>
    <td align="center"><img src="docs/images/gallery/chainsaw.gif" width="200" alt="Makima's eye, alive"><br><a href="main/apps/app_eyes/packs/chainsaw/README.md">Makima</a><br>Chainsaw Man</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/images/gallery/espada.gif" width="200" alt="Ulquiorra's eye, alive"><br><a href="main/apps/app_eyes/packs/espada/README.md">Ulquiorra</a><br>Bleach</td>
    <td align="center"><img src="docs/images/gallery/hollow.gif" width="200" alt="The eye of the Hollow in Ichigo, alive"><br><a href="main/apps/app_eyes/packs/hollow/README.md">Ichigo's Hollow</a><br>Bleach</td>
    <td align="center"><img src="docs/images/gallery/grandline.gif" width="200" alt="Mihawk's eye, alive"><br><a href="main/apps/app_eyes/packs/grandline/README.md">Mihawk</a><br>One Piece</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/images/gallery/byakugan.gif" width="200" alt="The Byakugan, alive"><br><a href="main/apps/app_eyes/packs/byakugan/README.md">Hinata and Neji</a><br>Naruto</td>
    <td align="center"><img src="docs/images/gallery/naruto.gif" width="200" alt="Naruto's own eye, alive"><br><a href="main/apps/app_eyes/packs/naruto/README.md">Naruto</a><br>Naruto</td>
    <td align="center"><img src="docs/images/gallery/orochimaru.gif" width="200" alt="Orochimaru's eye, alive"><br><a href="main/apps/app_eyes/packs/orochimaru/README.md">Orochimaru</a><br>Naruto</td>
  </tr>
</table>

Irisling is an engine with packs. The engine draws an eye and keeps it alive, but it has never heard of Itachi. A pack tells it what the eye looks like, how it behaves and what its power is. Put in another pack, and the watch has other eyes.

### All the eyes so far

Everybody who is here by now, pack by pack. When a new eye arrives, it joins the list.

<!-- The list of the eyes, made by `python3 tools/readme_media/make_media.py list`: do not change it here. -->
<table>
  <tr>
    <td><b>Naruto</b><br><a href="main/apps/app_eyes/packs/uchiha/README.md">uchiha</a></td>
    <td width="400"><img src="docs/images/eyes/uchiha.png" width="372" alt="The eyes of the pack uchiha"></td>
    <td>One tomoe, Two tomoe, Three tomoe, Itachi, Sasuke, Sasuke (Eternal), Sarada, Fugaku, Shisui, Obito and Kakashi, Shin, Naori, Naka, Rai, Baru, Nanashi, Indra, Izuna, Madara, Madara (Eternal), Nagato and Madara, Sasuke (Rinnegan), Momoshiki, Momoshiki (gold), Urashiki, Urashiki (blue), Kaguya</td>
  </tr>
  <tr>
    <td><b>Naruto</b><br><a href="main/apps/app_eyes/packs/byakugan/README.md">byakugan</a></td>
    <td width="400"><img src="docs/images/eyes/byakugan.png" width="250" alt="The eyes of the pack byakugan"></td>
    <td>Byakugan, Byakugan (activated), Tenseigan, Jōgan</td>
  </tr>
  <tr>
    <td><b>Naruto</b><br><a href="main/apps/app_eyes/packs/naruto/README.md">naruto</a></td>
    <td width="400"><img src="docs/images/eyes/naruto.png" width="250" alt="The eyes of the pack naruto"></td>
    <td>Naruto, Naruto (Nine-Tails), Naruto (Sage Mode), Naruto (Nine-Tails and Sage Mode)</td>
  </tr>
  <tr>
    <td><b>Naruto</b><br><a href="main/apps/app_eyes/packs/orochimaru/README.md">orochimaru</a></td>
    <td width="400"><img src="docs/images/eyes/orochimaru.png" width="58" alt="The eyes of the pack orochimaru"></td>
    <td>Orochimaru</td>
  </tr>
  <tr>
    <td><b>Bleach</b><br><a href="main/apps/app_eyes/packs/espada/README.md">espada</a></td>
    <td width="400"><img src="docs/images/eyes/espada.png" width="122" alt="The eyes of the pack espada"></td>
    <td>Ulquiorra, Grimmjow</td>
  </tr>
  <tr>
    <td><b>Bleach</b><br><a href="main/apps/app_eyes/packs/hollow/README.md">hollow</a></td>
    <td width="400"><img src="docs/images/eyes/hollow.png" width="122" alt="The eyes of the pack hollow"></td>
    <td>Ichigo's Hollow, Ulquiorra (second release)</td>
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
    <td width="400"><img src="docs/images/eyes/grandline.png" width="58" alt="The eyes of the pack grandline"></td>
    <td>Mihawk</td>
  </tr>
  <tr>
    <td><b>Original designs</b><br><a href="main/apps/app_eyes/packs/nova/README.md">nova</a></td>
    <td width="400"><img src="docs/images/eyes/nova.png" width="58" alt="The eyes of the pack nova"></td>
    <td>Nova</td>
  </tr>
</table>
<!-- The end of the list. -->

## Play with it

<table align="center">
  <tr>
    <td align="center"><img src="docs/images/key.gif" width="170" alt="Three tomoe turn into Itachi's Mangekyo, and that into Sasuke's"><br><b>Press a key</b><br>for the next eye</td>
    <td align="center"><img src="docs/images/finger.gif" width="170" alt="The pattern of an eye turns, faster and faster, and slows down by itself"><br><b>Slide a finger</b><br>and it spins</td>
    <td align="center"><img src="docs/images/rinnegan.gif" width="170" alt="The rings of the Rinnegan draw together and are pushed out"><br><b>Tap</b><br>and it uses its power</td>
    <td align="center"><img src="docs/images/fight.gif" width="170" alt="Madara's eye jumps from point to point, then glares and glows"><br><b>Shake</b><br>and it fights</td>
  </tr>
</table>

Or leave it alone. It looks around, gets bored, and sometimes tries out its power when nobody asked. Chance decides, so there is no loop to spot.

Hold both keys to get back to the launcher. [Everything else the Sharingan does](main/apps/app_eyes/packs/uchiha/README.md#what-it-does) has a page of its own. Some of its eyes bleed.

## Make it your own

Start in the browser. Open the [living page](https://yunho7687.github.io/irisling/), pick an eye, press *Make it yours*, and change its colours, its shapes and its pupil while it looks at you. If you want to share it, *For a pull request* writes the files.

The eye around the pattern can be yours too. Here is one pattern in four eyes. Only the numbers around it are different:

<p align="center"><img src="docs/images/shapes.png" width="640" alt="Itachi's pattern four times: in a long slanted eye, in a round one, in a large one, and in one with a green ball"></p>

By hand you can go further, and most of it is numbers and names in small files: a new pattern, the lids and the white, how sleepy or restless it is, what a tap does, how one eye turns into the next. A pack then says which eyes live together on a watch. You can look at all of it on your computer first.

**[What you can make your own](docs/MAKE-IT-YOUR-OWN.md)** goes through it one by one, and says what does not work yet.

## Take part

There are two kinds of pull request:

- **A new pack.** An eye you love is missing? Bring it. That is content only, and nobody else's eye changes.
- **A better engine,** so that packs can say more. A pack that does not use the new thing looks the same as before, and pays nothing for it.

If you cannot draw what your eye needs, open an [issue](https://github.com/yunho7687/irisling/issues) with the still that shows it. That wish can become the next change to the engine. [CONTRIBUTING.md](CONTRIBUTING.md#two-kinds-of-pull-request) has the rest.

## Put it on your watch

You need an M5Stack StopWatch (C152 or C152-V11), a USB-C cable that carries data, and [ESP-IDF v5.5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.5/esp32s3/get-started/index.html).

### Build

In a shell where ESP-IDF is active, and in a folder without a space in its path:

```bash
git clone https://github.com/yunho7687/irisling.git
cd irisling
python3 fetch_repos.py
idf.py -DIDF_TARGET=esp32s3 build
```

That is the Sharingan. For another pack, name it in the last line and give it a folder of its own:

```bash
idf.py -B build/kimetsu -DIDF_TARGET=esp32s3 -DEYES_PACK=kimetsu build
```

The Sharingan has been measured on the watch, and no picture came late. Most of the other packs have not been measured yet: [the list](main/apps/app_eyes/packs/README.md) says which.

### Flash

`PORT` is the serial port of the watch, such as `/dev/cu.usbmodem101` on a Mac.

**Make a copy of your watch first.** It is the only way back to exactly what is on it now. Keep the file to yourself, it has your Wi-Fi passwords in it.

```bash
esptool.py --chip esp32s3 -p PORT read_flash 0 0x1000000 factory-backup.bin
```

Then flash, and open **Irisling** in the launcher:

```bash
idf.py -p PORT flash
```

For a pack with its own folder that is `idf.py -B build/kimetsu -p PORT flash`.

> [!WARNING]
> - Never use `erase-flash`. It deletes your settings.
> - A badge from the WorkOS conference init() is the same watch with another layout of its flash. We have not tried whether its profile survives. Do not flash one without a copy.
> - M5Stack's other apps are not in this firmware. Only the launcher and Settings are.

The watch is not found, the build stops, or you want your old watch back? [Build and flash, the long way](docs/FLASH.md) has all of that.

## Look inside

- [How it works](docs/ARCHITECTURE.md): from a tap on the glass to the light on the screen, with diagrams.
- [See the eyes on your computer](docs/PREVIEW.md): as pictures and as films, without a watch.
- [For AI agents](AGENTS.md): the page to give to yours.

## Licence and thanks

The code is under the [MIT licence](LICENSE), © 2026 Yunho Ding and M5Stack Technology CO LTD.

**Not under MIT:** the shapes of the tomoe and of eight Mangekyo eyes. They are made from drawings on Wikimedia Commons by ShounenSuki and Ju gatsu mikka, under [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/), and so are the pictures of these eyes and the launcher icon. [THIRD_PARTY.md](THIRD_PARTY.md) names them all, with the fonts and libraries.

This is a fan's hobby project, made for fun. It has no connection to M5Stack or to the rights holders of Naruto, Boruto and the other series, and is not endorsed by them. The names and designs are theirs.

Thanks to M5Stack for the open [source of the original firmware](https://github.com/m5stack/M5StopWatch-UserDemo), and to Simon J. Stuart (the power LED that goes out with the screen on, PlatformIO) and Rui Xu (the Wi-Fi settings), who contributed to it.
