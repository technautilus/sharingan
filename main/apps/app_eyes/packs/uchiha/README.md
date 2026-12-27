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

**Left alone,** the pattern rests for 2 to 5 seconds and then blinks. From then on it is a whole eye with lids. It blinks, sometimes fast, sometimes slowly, sometimes only half. It glances aside, loses interest, stares at you, and now and then begins to glow by itself. Nothing repeats in a loop: chance decides what comes next.

**Its power.** When you tap, and now and then by itself, the eye looks straight at you. Its lids stay about as they were, or narrow, or, seldom, open wide. Then something shows its power: the pattern turns once around, or is seen twice for a moment, or the eye glows. In the Rinnegan the rings draw together and are pushed out. Sometimes a second one of these follows.

When that is over, the whole picture sometimes becomes its negative for a moment, from the pupil outward. And three eyes sometimes bleed, Itachi's and Sasuke's two Mangekyo: they have Amaterasu, which costs an eye its blood.

**A shake.** The eye fights: its look jumps from point to point, faster the harder you shake. When you stop, it finds you, glares, and glows.

The screen dims after a minute, and turns off after two on battery. The first press then only wakes it.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`uchiha`](../../styles/README.md): measured from a picture of Itachi's eye. |
| Its character | [`uchiha`](../../characters/README.md): it rests on you, and now and then does something sudden. |
| What its power shows | `Turn, Afterimage, RingPush, Glow, Negative, Blood`: [the effects](../../effects/README.md). |
| How one eye turns into another | `Ripples, Tomoe, Awakening, Eternal, Rings`: [the changes](../../changes/README.md). |
| The eyes | [The 27 eyes of the series](../../../../../tools/eyes/patterns/README.md#the-eyes-of-the-series), and the watch begins with the first tomoe. |

Every other pack takes from [`pack.h`](pack.h) what it leaves out. So a line that changes here changes all of them, and the watch of everybody: please open an issue first.

## Build it

```bash
idf.py -DIDF_TARGET=esp32s3 build
idf.py -p PORT flash
```

In a build folder that was given another pack, `-DEYES_PACK=uchiha` goes back to this one.

## Measured on the watch

**Yes.** In the measuring run of the firmware no picture of this pack is late. Its heaviest pictures cost about as much as a refresh of 16.8 ms, and one may cost a little more without being late: [On the watch](../../README.md#on-the-watch) says why, and how such a run tells the room that is left. [`tests/cost_measured.txt`](../../../../../tests/cost_measured.txt) holds what the drawing was asked for in that run, and `eye_cost_test` fails when this pack comes to ask for more: [What a part costs](../../README.md#what-a-part-costs).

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

## Profiles

Who each eye is, in the form of [The profile of an eye](../README.md#the-profile-of-an-eye). The profiles say how the eyes should behave. **The watch does not do so yet:** today all 27 eyes share one character and one list of effects. Five of the 27 are written, the others follow.

All sources were opened on 27 December 2026. A sentence without a number is a conclusion or a choice, and says so where it matters. No source that could be opened describes how one of these people blinks.

Set for all eyes of this pack by its maker, and the same in every profile: the eye is calm and sure of itself, no two blinks are alike, and now and then it glows by itself.

| | Rests on you | Blinks | Looks aside | A tap | Shaken |
| --- | --- | --- | --- | --- | --- |
| Itachi | Very long | Seldom, mostly slow | Hardly | The lids do not move, and the negative comes | Unmoved |
| Sasuke | Short | Quick ones among them | Often and briefly | The lids narrow at once, a hard stare, blood | Fights, then a long glare |
| Sasuke (Eternal) | Long | Seldom, whole, even | Seldom, and exactly | A steady stare, two patterns become one | Fights exactly, then rests |
| Shisui | Ordinary | Ordinary, soft | Now and then, very fast | Nothing seems to happen: the pattern turns almost unseen | Follows every blow, faster than the others |
| Obito and Kakashi | Long, lids half down | Slow, some only half | Slowly | The lids stay half down, the pattern winds into the pupil | The blows pass through |

### Itachi, `itachi`

| | |
| --- | --- |
| Who | A man who wants peace and plays the murderer for it. He is "usually poker-faced", and gentle only in front of his brother. [1] At the end he is ill [1] and nearly blind. [2] |
| Signature | Tsukuyomi. One look into the eyes is enough, and seconds become days for the victim, in a world of inverted greys. [2] The eye looks at you, the pattern turns once, slowly, and the picture becomes its negative. It stays so longer than you expect, and nothing moves in it. Then the picture is back, and the lids are where they were. |
| Turning | By itself: no. With its power: once around, slowly. At a key: yes. It is a Sharingan. |
| Habits | Rests on you for a long time and hardly looks aside. Few blinks, more slow ones than quick ones, never two in a row. Now and then the upper lid sinks a little and comes back: he is tired. The habits are a conclusion from [1] and [2]. |
| A tap | Does not startle him. The lids do not move, there is a short stillness, and the power comes. |
| A finger | Turns the pattern. It runs on for long and slows down by itself. |
| Shaking | Weakly and hard: unmoved. The look stays on you, and when it is over comes one slow blink. A conclusion from the poker face [1] and from his first fight, in which he "does not make any remarkable move". [3] |
| Effects | `Turn` and `Negative` together: Tsukuyomi, most of the time. `Blood`: Amaterasu, which more often than not made his eye bleed [4], seldom. One streak instead of two is a choice. |
| Never | Haste, wide lids, trembling, a glare, two blinks in a row. No `Afterimage`, no `Heartbeat`. |
| Not known | How he blinks. |
| Not possible yet | A negative that comes with every use of Tsukuyomi and stays longer: today it closes one power in six at most, for 0.2 to 0.4 seconds. A negative in greys. Blood in one streak. An eye that stays unmoved however hard it is shaken. |

**Sources.** [1] [Birthday column on Itachi](https://naruto-official.com/en/news/01_1814), the official site of the series; the poker face stands beside chapter 576, the illness beside chapter 393. [2] [Tsukuyomi, Explained](https://gamerant.com/naruto-tsukuyomi-explained/), Game Rant. [3] [Itachi Uchiha](https://en.wikipedia.org/wiki/Itachi_Uchiha), Wikipedia, which quotes a reader of IGN. [4] [Amaterasu, Explained](https://gamerant.com/naruto-amaterasu-explained/), Game Rant.

### Sasuke, `sasuke`

| | |
| --- | --- |
| Who | Sasuke between the death of his brother and the brother's eyes: an avenger who grows "increasingly callous". [1] At the summit of the five Kage he is "arguably the angriest and most evil" that he ever is. [2] The author made him less emotional than Naruto, a "cool genius". [3] So the anger is cold: it is in the stare, not in haste. |
| Signature | Amaterasu, the black flames that appear where his eye looks. [4] The lids narrow at once, the look is fixed on you and held hard, and then blood runs from the lid. After it he shuts the eye once, heavily: the power takes his sight. [5] |
| Turning | By itself: no. With its power: a quick turn when he catches you in an illusion. At a key: yes. |
| Habits | Rests on you only briefly, then a short look aside and back, as if he searches for somebody. Quick blinks among the ordinary ones. The lids are a little lower than those of Itachi. A conclusion from [1] and [2]. |
| A tap | He takes it as an attack: the lids narrow without a pause, and the stare comes before the power. |
| A finger | Turns the pattern, which comes to rest sooner than that of Itachi. A choice. |
| Shaking | Weakly: the lids narrow, and the look stays on you. Hard: he fights with short, hard jumps and glares for a long time after it. At the summit he fights the Raikage and then the other Kage, one after the other. [5] |
| Effects | `Blood`: Amaterasu, most of the time. `Turn`: his illusions, which are weak and short beside those of Itachi, but catch at one glance. [6] |
| Never | Playful looks, wide lids, a soft blink. No `Negative`: Tsukuyomi is his brother's. No `Heartbeat`. |
| Not known | How he blinks. A source for the blood on Sasuke himself: a fan page says it of both brothers [7], a better one only of Itachi. |
| Not possible yet | Blood after most uses of the power: today it closes one in four at most, and never one with a glow or the negative. The black flames. The heavy blink after the power. |

**Sources.** [1] [Birthday column on Sasuke, part 2](https://naruto-official.com/en/news/01_1858), the official site. [2] [Why the Five Kage Summit Is the Best Arc in Naruto](https://www.cbr.com/naruto-five-kage-summit-arc-underrated/), CBR. [3] [Sasuke Uchiha](https://en.wikipedia.org/wiki/Sasuke_Uchiha), Wikipedia. [4] [Amaterasu, Explained](https://gamerant.com/naruto-amaterasu-explained/), Game Rant. [5] Naruto: Shippuden, episodes 202 to 204, as told in the [list of season 10](https://en.wikipedia.org/wiki/Naruto:_Shippuden_season_10); episode 214 there has him going blind. [6] [うちはサスケ](https://ja.wikipedia.org/wiki/%E3%81%86%E3%81%A1%E3%81%AF%E3%82%B5%E3%82%B9%E3%82%B1), Japanese Wikipedia. [7] [Why Do Itachi's Eyes Bleed](https://myotakuworld.com/naruto/why-do-itachis-eyes-bleed-when-he-uses-amaterasu), MyOtakuWorld.

### Sasuke (Eternal), `sasuke_eternal`

| | |
| --- | --- |
| Who | The same person with the eyes of his brother. He sees again: "These eyes see the darkness... quite well." [1] The hatred is still there, but he begins to ask instead of striking: he follows Itachi for answers, and then decides to protect the village. [1] |
| Signature | Two patterns that become one: his own and that of his brother lie over each other in this eye. [2] The eye looks at you steadily, his brother's three blades come loose from his own pattern, turn once around it and lock into it again. |
| Turning | By itself: no. With its power: his brother's part only. At a key: yes. |
| Habits | Quieter than before. Long, clear looks at you, few whole blinks, no heavy ones. When he looks aside he goes straight to a point and comes straight back. A conclusion from the sight that has come back. [1] |
| A tap | The lids hardly move. The stare is steady and shorter than that of the first Mangekyo, because the power costs him nothing now. [2] |
| A finger | Turns the pattern, heavier than the first one. A choice. |
| Shaking | Weakly: unmoved. Hard: he fights with few, exact jumps. When it is over he looks at you and rests, with a short glare or none. |
| Effects | `Afterimage`, until the two patterns can turn against each other: the pattern is seen twice and closes into one. `Turn`, seldom. |
| Never | A tired lid, a heavy blink, trembling. No `Negative`, no `Heartbeat`. |
| Not known | Whether this eye still bleeds. The transplanted eye has no risk and loses no sight [2], which speaks against `Blood`; a fan page says that it bleeds all the same, without harm. [3] The watch lets it bleed today. |
| Not possible yet | One part of a pattern that turns against the other within an effect. The change `Eternal` draws it already, between two eyes only. |

**Sources.** [1] [Birthday column on Sasuke, part 2](https://naruto-official.com/en/news/01_1858), the official site; the sentence is from chapter 574, the questions and the decision from chapters 590 to 627. [2] [NARUTO -ナルト-](https://ja.wikipedia.org/wiki/NARUTO_-%E3%83%8A%E3%83%AB%E3%83%88-), Japanese Wikipedia, on the Eternal Mangekyo. [3] [Why Do Itachi's Eyes Bleed](https://myotakuworld.com/naruto/why-do-itachis-eyes-bleed-when-he-uses-amaterasu), MyOtakuWorld.

### Shisui, `shisui`

| | |
| --- | --- |
| Who | "Shisui the Teleporter", the friend whom Itachi looks up to like an older brother: feared by other lands for his speed, and a man who says that a true ninja protects from the shadows. [1] He is "unwavering in his determination to stop the fighting". [2] |
| Signature | Kotoamatsukami, which changes the will of others "without them realizing that anything is amiss". [1] The pattern turns by one step of its star so slowly that you notice it only when it is over. No stare before it, no light, no movement of the lids. Then the eye goes on as before. |
| Turning | By itself: no. With its power: a quarter turn, hardly to be seen. At a key: yes. |
| Habits | Open and steady, with ordinary, soft blinks. Now and then a look aside that is there and back faster than that of any other eye: the Teleporter. A conclusion from [1]. |
| A tap | Seems to do nothing: he goes on looking at you, and the signature has begun. |
| A finger | Turns the pattern easily, and it runs on lightly. A choice. |
| Shaking | Weakly: he follows without effort. Hard: he follows every blow, faster than all others, and is back on you as soon as it ends. No glare. A conclusion from his speed. [1] |
| Effects | His own slow turn: most of the time. `Afterimage`: his speed, seldom, and together with a fast look aside. |
| Never | A warning before the power, a glare, menace. No `Negative`, no `Blood`, no `Heartbeat`. No glow together with the signature. |
| Not known | How he blinks. Relaxed or gentle lids: no source says so. |
| Not possible yet | A turn of a quarter, over four seconds or so: `Turn` always goes once around. A power without the stare before it. |

**Sources.** [1] [Birthday column on Shisui](https://naruto-official.com/en/news/01_1625), the official site, with chapters 459, 550 and 590. [2] Naruto: Shippuden, episode 454, on the [official site](https://naruto-official.com/en/anime/naruto2/list/01_898), which counts it as 674.

### Obito and Kakashi, `obito_kakashi`

| | |
| --- | --- |
| Who | One pair of eyes, shared by two friends: Obito gave Kakashi the left one. [1] Kakashi is easygoing, "unfazed by the actions of others", with eyes that look "half-asleep". [2] Obito says of himself: "There is nothing in my heart. I don't even feel pain anymore." [1] What both share is distance. The habits are those of Kakashi, because only his eye is described. |
| Signature | Kamui, which swallows what the eye looks at in a swirl and takes it to another place. [3] The pattern winds into the pupil, the iris is empty for a moment, and the pattern winds out of it again. |
| Turning | By itself: no. With its power: yes, into the pupil and out. At a key: yes, by the change `Kamui`. |
| Habits | The lids stand half down. Long looks at you that do not seem to mean you, slow blinks, some of them only half. When he loses interest he looks away slowly and takes his time to come back. |
| A tap | He is not in a hurry: the lids stay half down, and the pattern begins to wind. After it one long blink, because Kamui tires Kakashi so much that he has to lie in hospital. [4] |
| A finger | Turns the pattern. A quick push winds it a little into the pupil. A choice. |
| Shaking | Weakly: unmoved. Hard: the blows pass through, as the attacks on Obito do. [5] With each hard blow the pattern draws a little towards the pupil and is back, while the look stays where it is. |
| Effects | Kamui, his only one. |
| Never | Wide lids, eagerness, a glare. No `Glow` with Kamui, no `Negative`, no `Blood`, no `Heartbeat`. |
| Not known | How Obito looks when nothing happens: he wears a mask for most of the story. |
| Not possible yet | Kamui as an effect: an effect draws the pattern together by a fifth at most, and the change `Kamui` runs between two eyes only. A pattern that answers a blow. The test asks for two effects, and this eye has one. |

**Sources.** [1] [Birthday column on Obito](https://naruto-official.com/en/news/01_1706), the official site: the gift in chapter 243, his words in chapter 629. [2] [Kakashi Hatake](https://en.wikipedia.org/wiki/Kakashi_Hatake), Wikipedia, on what the author kept of his first design. [3] [Kamui, Explained](https://gamerant.com/naruto-kamui-explained/), Game Rant. [4] [はたけカカシ](https://ja.wikipedia.org/wiki/%E3%81%AF%E3%81%9F%E3%81%91%E3%82%AB%E3%82%AB%E3%82%B7), Japanese Wikipedia. [5] Naruto: Shippuden, episode 139, as told in the [list of season 6](https://en.wikipedia.org/wiki/Naruto:_Shippuden_season_6).

## Made by

Yunho Ding. MIT licence. The shapes of some eyes come from drawings on Wikimedia Commons under CC BY-SA 3.0: [CREDITS.md](../../CREDITS.md) names them and their authors.
