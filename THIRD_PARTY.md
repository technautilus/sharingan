# Third-party parts

The code of this project is under the [MIT licence](LICENSE). These parts come from others and keep their own licences.

## In this repository

| Part | From | Licence |
| --- | --- | --- |
| The firmware this one is based on, with its pictures and startup sound | [m5stack/M5StopWatch-UserDemo](https://github.com/m5stack/M5StopWatch-UserDemo) V1.0, © 2026 M5Stack Technology CO LTD | MIT |
| `main/hal/utils/button/` | [m5stack/M5Unified](https://github.com/m5stack/M5Unified), © 2021 M5Stack | MIT |
| `main/hal/utils/settings/` | [78/xiaozhi-esp32](https://github.com/78/xiaozhi-esp32) v2.1.0, © 2025 Shenzhen Xinzhi Future Technology Co., Ltd. and project contributors | MIT |
| `main/hal/utils/wear_levelling/wear_levelling.c` | An example of [ESP-IDF](https://github.com/espressif/esp-idf) | Public domain or CC0 |
| `web/esptool-js/` | [esptool-js](https://github.com/espressif/esptool-js) 0.8.0 by Espressif, unchanged. [What it carries inside](web/esptool-js/LICENSES-OF-PARTS.txt) | [Apache 2.0](web/esptool-js/LICENSE) |
| Montserrat, Commissioner and Maple Mono, and the font headers made from them | See [main/assets/README.md](main/assets/README.md) | [SIL Open Font License 1.1](main/assets/fonts), one file beside each font |
| Shapes of the eyes | Wikimedia Commons, see below | CC BY-SA 3.0 |

The text of the MIT licence is in [LICENSE](LICENSE). It is the same for all of the parts above that name it.

## Shapes of the eyes

These drawings were changed: one part of each symmetric drawing is repeated exactly, the colours and the border are different, and every outline has 64 points. What is made from them is under [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/) as well: the outlines of these eyes in `main/apps/app_eyes/`, the paths of these drawings in `tools/eyes/drawing.py` (the tomoe) and `tools/eyes/patterns/`, the launcher icon `main/assets/images/icon_eyes.pam`, and the pictures in `docs/images/`.

| Eye | Drawing on Wikimedia Commons | Author |
| --- | --- | --- |
| Tomoe of all eyes that have them | [Sharingan simple.svg](https://commons.wikimedia.org/wiki/File:Sharingan_simple.svg) | Ju gatsu mikka |
| Itachi | [Mangekyou Sharingan Itachi.svg](https://commons.wikimedia.org/wiki/File:Mangekyou_Sharingan_Itachi.svg) | ShounenSuki |
| Obito, Kakashi | [Mangekyou Sharingan Kakashi.svg](https://commons.wikimedia.org/wiki/File:Mangekyou_Sharingan_Kakashi.svg) | ShounenSuki |
| Shisui | [Mangekyou Sharingan Shisui.svg](https://commons.wikimedia.org/wiki/File:Mangekyou_Sharingan_Shisui.svg) | ShounenSuki |
| Sasuke | [Mangekyou Sharingan Sasuke.svg](https://commons.wikimedia.org/wiki/File:Mangekyou_Sharingan_Sasuke.svg) | ShounenSuki |
| Sasuke, Eternal | [Mangekyou Sharingan Sasuke (Eternal).svg](https://commons.wikimedia.org/wiki/File:Mangekyou_Sharingan_Sasuke_(Eternal).svg) | ShounenSuki |
| Madara | [Mangekyou Sharingan Madara.svg](https://commons.wikimedia.org/wiki/File:Mangekyou_Sharingan_Madara.svg) | ShounenSuki |
| Madara, Eternal | [Mangekyou Sharingan Madara (Eternal).svg](https://commons.wikimedia.org/wiki/File:Mangekyou_Sharingan_Madara_(Eternal).svg) | ShounenSuki |
| Izuna | [Mangekyou Sharingan Izuna.svg](https://commons.wikimedia.org/wiki/File:Mangekyou_Sharingan_Izuna.svg) | ShounenSuki |

[CREDITS.md](main/apps/app_eyes/CREDITS.md) of the app says where the shapes of the other eyes come from.

## Fetched by the build

These are not in the repository. A built firmware contains them, so whoever passes one on must pass on their notices too.

| Licence | Parts |
| --- | --- |
| MIT | [mooncake](https://github.com/Forairaaaaa/mooncake), [mooncake_log](https://github.com/Forairaaaaa/mooncake_log), [mooncake-ui](https://github.com/Forairaaaaa/mooncake-ui), [M5GFX](https://github.com/m5stack/M5GFX), [ArduinoJson](https://github.com/bblanchon/ArduinoJson), [M5IOE1](https://github.com/m5stack/M5IOE1), [M5PM1](https://github.com/m5stack/M5PM1), [BMI270_BMM150_Sensor](https://github.com/lbuque/BMI270_BMM150_Sensor), [esp-wifi-connect](https://github.com/78/esp-wifi-connect), [TinyUSB](https://github.com/hathach/tinyusb) |
| Apache 2.0 | [ESP-IDF](https://github.com/espressif/esp-idf), esp-dsp, esp_codec_dev, i2c_bus and cmake_utilities by Espressif; the picture decoders by BitBank Software inside mooncake-ui |
| BSD | The sensor drivers by Bosch inside BMI270_BMM150_Sensor (3-clause); LovyanGFX and the Adafruit fonts inside M5GFX (2-clause) |
