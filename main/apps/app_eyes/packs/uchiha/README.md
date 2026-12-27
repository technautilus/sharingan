# uchiha: Sharingan, the watch as it comes

<p align="center"><img src="../../../../../docs/images/alive.gif" width="300" alt="Itachi's eye on the round screen: it blinks for the first time, glances aside, opens wide, turns its pattern once around, is seen twice for a moment and calms down again"></p>

The eyes of the Uchiha and the Rinnegan: 27 eyes of the series, from the first tomoe to the eye of Kaguya, in a long, low, slanted eye that rests on you, calm and sure of itself. This is the pack of every build that names no other.

![All 27 eyes with their names](../../../../../docs/images/eyes.png)

## What it does

<p align="center">
  <img src="../../../../../docs/images/changes.gif" width="260" alt="Ten eyes that turn into each other, from one tomoe to the eye of Obito and Kakashi"><br>
  The right key, nine times: one eye turns into the next
</p>

<table align="center">
  <tr>
    <td align="center"><img src="../../../../../docs/images/rest.gif" width="240" alt="Three tomoe at rest: the first blink lights the white of the eye, then it looks around"><br>Left alone</td>
    <td align="center"><img src="../../../../../docs/images/fight.gif" width="240" alt="Madara's Eternal Mangekyo jumps from point to point while the watch is shaken, and glares and glows at the end"><br>Shaken</td>
    <td align="center"><img src="../../../../../docs/images/rinnegan.gif" width="240" alt="The rings of Sasuke's Rinnegan draw together and are pushed out, while its tomoe turn"><br>A tap: the power of the Rinnegan</td>
  </tr>
  <tr>
    <td align="center"><img src="../../../../../docs/images/glow.gif" width="240" alt="Madara's eye opens wide and glows, with a soft red light around its iris"><br>A tap: the eye glows</td>
    <td align="center"><img src="../../../../../docs/images/negative.gif" width="240" alt="Shisui's eye turns into its negative from the pupil outward, and comes back"><br>Sometimes after the power: the negative</td>
    <td align="center"><img src="../../../../../docs/images/blood.gif" width="240" alt="Blood runs in two streaks from the lower lid of Sasuke's Eternal Mangekyo to the edge of the screen"><br>Sometimes in three of the eyes: blood</td>
  </tr>
</table>

**The keys.** The right one takes you to the next eye, the left one back, and after the last eye comes the first. How one eye turns into another depends on the two. A new tomoe splits off from an old one. The three tomoe draw together and are flung out into the first Mangekyo. A brother's pattern turns in from the rim and joins the own one to make the Eternal Mangekyo. The Rinnegan pushes the old colours out with ripples. The way back is the same in reverse.

**A finger.** Slide round the middle, and the eye turns like a heavy turntable. Let go while the finger moves, and it runs on and slows down by itself. Touch it to stop it.

**Left alone,** the pattern rests for 2 to 5 seconds and then blinks. From then on it is a whole eye with lids. It blinks, sometimes fast, sometimes slowly, sometimes only half. It glances aside, loses interest, stares at you, and now and then begins to glow by itself. Nothing repeats in a loop: chance decides what comes next. How often each of it comes depends on whose eye it is: [ten eyes have a character of their own](#ten-eyes-with-a-character-of-their-own).

**Its power.** When you tap, and now and then by itself, the eye looks straight at you. Its lids stay about as they were, or narrow, or, seldom, open wide. Then something shows its power: the pattern turns once around, or is seen twice for a moment, or the eye glows. In the Rinnegan the rings draw together and are pushed out. Sometimes a second one of these follows. An eye with a character of its own shows only what is on its list.

When that is over, the whole picture sometimes becomes its negative for a moment, from the pupil outward: of the ten, only Itachi's, and there every second time. And three eyes sometimes bleed, Itachi's and Sasuke's two Mangekyo: they have Amaterasu, which costs an eye its blood.

**A shake.** The eye fights: its look jumps from point to point, faster the harder you shake. When you stop, it finds you, glares, and glows. Not everybody does: Itachi, Sasuke with the eternal eye and Madara with his fight only when the shaking is hard, and Obito and Kakashi, Nagato and Kaguya are not moved at all.

The screen dims after a minute, and turns off after two on battery. The first press then only wakes it.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`uchiha`](../../styles/README.md): measured from a picture of Itachi's eye. |
| Its character | [`uchiha`](../../characters/README.md): it rests on you, and now and then does something sudden. |
| Characters of single eyes | Ten: [see below](#ten-eyes-with-a-character-of-their-own). |
| What its power shows | `Turn, Afterimage, RingPush, Glow, Negative, Blood`: [the effects](../../effects/README.md). |
| How one eye turns into another | `Ripples, Tomoe, Awakening, Eternal, Rings`: [the changes](../../changes/README.md). |
| The eyes | [The 27 eyes of the series](../../../../../tools/eyes/patterns/README.md#the-eyes-of-the-series), and the watch begins with the first tomoe. |

Every other pack takes from [`pack.h`](pack.h) what it leaves out, except for the characters of the ten eyes. So a line that changes here changes all of them, and the watch of everybody: please open an issue first.

## Ten eyes with a character of their own

| Eye | Its character |
| --- | --- |
| `itachi` | `itachi` |
| `one_tomoe`, `two_tomoe`, `three_tomoe` | `sasuke_boy`, `sasuke_team`, `sasuke_leaving`: Sasuke at three ages |
| `sasuke_eternal` | `sasuke_eternal` |
| `shisui` | `shisui` |
| `obito_kakashi` | `kakashi` |
| `madara_eternal` | `madara` |
| `nagato` | `nagato` |
| `kaguya` | `kaguya` |

[The characters](../../characters/README.md#for-the-eyes-of-the-pack-uchiha) says what each of them is like, which effects are its own, and what it cannot do yet. The other 17 eyes have the character `uchiha`, and every effect of the pack that they can show. A build with `-DEYES_CHARACTER=<name>` has that one character in all 27.

## Build it

```bash
idf.py -DIDF_TARGET=esp32s3 build
idf.py -p PORT flash
```

In a build folder that was given another pack, `-DEYES_PACK=uchiha` goes back to this one.

## Measured on the watch

**Not since ten of its eyes have characters of their own.** The last measuring run was before that. The cost sheet asks for at most 2 % more now than in that run.

In that run no picture of this pack was late. Its heaviest pictures cost about as much as a refresh of 16.8 ms, and one may cost a little more without being late: [On the watch](../../README.md#on-the-watch) says why, and how such a run tells the room that is left. [`tests/cost_measured.txt`](../../../../../tests/cost_measured.txt) holds what the drawing was asked for in that run, and `eye_cost_test` fails when this pack comes to ask for more: [What a part costs](../../README.md#what-a-part-costs).

## In the list of the README

| Eye | Naruto | 火影忍者 | NARUTO -ナルト- |
| --- | --- | --- | --- |
| The pack | Uchiha | 写轮眼 | 写輪眼 |
| `one_tomoe` | One tomoe | 一勾玉 | 一つ巴 |
| `two_tomoe` | Two tomoe | 二勾玉 | 二つ巴 |
| `three_tomoe` | Three tomoe | 三勾玉 | 三つ巴 |
| `itachi` | Itachi | 鼬 | うちはイタチ |
| `sasuke` | Sasuke | 佐助 | うちはサスケ |
| `sasuke_eternal` | Sasuke (Eternal) | 佐助（永恒） | うちはサスケ（永遠の万華鏡） |
| `sarada` | Sarada | 佐良娜 | うちはサラダ |
| `fugaku` | Fugaku | 富岳 | うちはフガク |
| `shisui` | Shisui | 止水 | うちはシスイ |
| `obito_kakashi` | Obito and Kakashi | 带土和卡卡西 | オビトとカカシ |
| `shin` | Shin | 信 | うちはシン |
| `naori` | Naori | 治里 | うちはナオリ |
| `naka` | Naka | 南贺 | うちはナカ |
| `rai` | Rai | 雷 | うちはライ |
| `baru` | Baru | 巴鲁 | うちはバル |
| `nanashi` | Nanashi | 无名 | ナナシ |
| `indra` | Indra | 因陀罗 | 大筒木インドラ |
| `izuna` | Izuna | 泉奈 | うちはイズナ |
| `madara` | Madara | 斑 | うちはマダラ |
| `madara_eternal` | Madara (Eternal) | 斑（永恒） | うちはマダラ（永遠の万華鏡） |
| `nagato` | Nagato and Madara | 长门和斑 | 長門とマダラ |
| `sasuke_rinnegan` | Sasuke (Rinnegan) | 佐助（轮回眼） | うちはサスケ（輪廻眼） |
| `momoshiki` | Momoshiki | 桃式 | 大筒木モモシキ |
| `momoshiki_gold` | Momoshiki (gold) | 桃式（金色） | 大筒木モモシキ（金色） |
| `urashiki` | Urashiki | 浦式 | 大筒木ウラシキ |
| `urashiki_blue` | Urashiki (blue) | 浦式（蓝色） | 大筒木ウラシキ（青色） |
| `kaguya` | Kaguya | 辉夜 | 大筒木カグヤ |

## Made by

Yunho Ding. MIT licence. The shapes of some eyes come from drawings on Wikimedia Commons under CC BY-SA 3.0: [CREDITS.md](../../CREDITS.md) names them and their authors.
