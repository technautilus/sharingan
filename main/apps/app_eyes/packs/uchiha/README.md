# uchiha: Sharingan, the watch as it comes

<p align="center"><img src="../../../../../docs/images/alive.gif" width="300" alt="Itachi's eye on the round screen: it blinks for the first time, glances aside, turns its pattern once around, becomes its negative for a moment and rests again"></p>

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
    <td align="center"><img src="../../../../../docs/images/rinnegan.gif" width="240" alt="Sasuke's Rinnegan looks aside and is back without a way between; at a tap its rings draw together and are pushed out"><br>A tap: the power of the Rinnegan</td>
  </tr>
  <tr>
    <td align="center"><img src="../../../../../docs/images/glow.gif" width="240" alt="Madara's eye opens wide and glows, with a soft red light around its iris"><br>A tap: the eye glows</td>
    <td align="center"><img src="../../../../../docs/images/negative.gif" width="240" alt="Itachi's eye turns into its negative from the pupil outward, and comes back"><br>Sometimes after the power: the negative</td>
    <td align="center"><img src="../../../../../docs/images/blood.gif" width="240" alt="Blood runs in two streaks from the lower lid of Sasuke's Eternal Mangekyo to the edge of the screen"><br>Sometimes in three of the eyes: blood</td>
  </tr>
</table>

**The keys.** The right one takes you to the next eye, the left one back, and after the last eye comes the first. How one eye turns into another depends on the two. A new tomoe splits off from an old one. The three tomoe draw together and are flung out into the first Mangekyo. A brother's pattern turns in from the rim and joins the own one to make the Eternal Mangekyo. The Rinnegan pushes the old colours out with ripples. The way back is the same in reverse.

**A finger.** Slide round the middle, and the eye turns like a heavy turntable. Four eyes that are nothing but rings do not turn: Nagato and the blue eye of Urashiki look at the finger, the red one of Momoshiki draws its rings in, and the golden one answers when the finger has gone. Let go while the finger moves, and it runs on and slows down by itself. Touch it to stop it.

**Left alone,** the pattern rests for 2 to 5 seconds and then blinks. From then on it is a whole eye with lids. It blinks, sometimes fast, sometimes slowly, sometimes only half. It glances aside, loses interest, stares at you, and now and then begins to glow by itself. Nothing repeats in a loop: chance decides what comes next. How often each of it comes depends on whose eye it is: [22 eyes have a character of their own](#22-eyes-with-a-character-of-their-own).

**Its power.** When you tap, and now and then by itself, the eye looks straight at you. Its lids stay about as they were, or narrow, or, seldom, open wide. Then something shows its power: the pattern turns once around, or is seen twice for a moment, or the eye glows. In the Rinnegan the rings draw together and are pushed out. Sometimes a second one of these follows. An eye with a character of its own shows only what is on its list.

When that is over, the whole picture sometimes becomes its negative for a moment, from the pupil outward: of the 22 with a character of their own, only Itachi's, there every second time, and seldom Nanashi's. And three eyes sometimes bleed, Itachi's and Sasuke's two Mangekyo: they have Amaterasu, which costs an eye its blood.

**A shake.** The eye fights: its look jumps from point to point, faster the harder you shake. When you stop, it finds you, glares, and glows. Not everybody does. Itachi, Sasuke from his first Mangekyo on, Madara with the eternal eye, Izuna, Indra and the blue eye of Urashiki fight only when the shaking is hard. So does Nanashi, who is disturbed by a weak one. Obito and Kakashi, Fugaku, Nagato, Kaguya and Momoshiki are not moved at all. What each does after it is its own too: many only blink.

The screen dims after a minute, and turns off after two on battery. The first press then only wakes it.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`uchiha`](../../styles/README.md): measured from a picture of Itachi's eye. |
| Its character | [`uchiha`](../../characters/README.md): it rests on you, and now and then does something sudden. |
| Characters of single eyes | 22: [see below](#22-eyes-with-a-character-of-their-own). |
| What its power shows | `Turn, Afterimage, RingPush, Glow, Negative, Blood`: [the effects](../../effects/README.md). |
| How one eye turns into another | `Ripples, Waves, Tomoe, Awakening, Eternal, Rings`: [the changes](../../changes/README.md). |
| The eyes | [The 27 eyes of the series](../../../../../tools/eyes/patterns/README.md#the-eyes-of-the-series), and the watch begins with the first tomoe. |

This is the watch of everybody: please open an issue before you change a line of [`pack.h`](pack.h). No other pack takes anything from it.

## 22 eyes with a character of their own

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
| `sasuke`, `sasuke_rinnegan` | of the same name: Sasuke with his first Mangekyo, and with the Rinnegan |
| `izuna`, `indra`, `fugaku`, `sarada`, `shin`, `nanashi` | of the same name |
| `momoshiki`, `momoshiki_gold`, `urashiki`, `urashiki_blue` | of the same name |

[The characters](../../characters/README.md#for-the-eyes-of-the-pack-uchiha) says what each of them is like, which effects are its own, and what it cannot do yet. The other five, `madara`, `naori`, `naka`, `rai` and `baru`, have the character `uchiha`, and every effect of the pack that they can show. A build with `-DEYES_CHARACTER=<name>` has that one character in all 27.

## Build it

```bash
idf.py -DIDF_TARGET=esp32s3 build
idf.py -p PORT flash
```

In a build folder that was given another pack, `-DEYES_PACK=uchiha` goes back to this one.

## Measured on the watch

**Measured** on 28 December 2026, at commit 2089fcc3, in one run of the measuring firmware on a C152. Not measured on a C152-V11. It played 12 scenes in three of its eyes, Sasuke's eternal eye, Nagato and Indra, and the changes between all 27, `Waves` among them. No picture was late or torn. The heaviest took 16.19 ms, in Nagato's push of the rings. In every scene each picture could have borne 4 ms more work or more. 28,463 bytes of the fast memory were left, the largest piece 16,384 bytes.

The heaviest picture known is from the run before that, on 27 December 2026 at commit 6b5ffe76, with 15 scenes in Sasuke's eternal eye, Indra and both of Urashiki. None was late or torn. The heaviest took 18.05 ms, in Urashiki's push of the rings, and the least room was left in his glow: every picture could have borne 2.75 ms more work. Since then he looks aside before his power, and nothing else is drawn in it. With that he is **not measured**.

A picture may cost more than a refresh of 16.8 ms without being late: [On the watch](../../README.md#on-the-watch) says why, and how such a run tells the room that is left. [`tests/cost_measured.txt`](../../../../../tests/cost_measured.txt) holds what the drawing was asked for in that run, and `eye_cost_test` fails when this pack comes to ask for more: [What a part costs](../../README.md#what-a-part-costs).

## In the list of the README

| Eye | Naruto | 火影忍者 | NARUTO -ナルト- |
| --- | --- | --- | --- |
| The pack | Uchiha | 写轮眼 | 写輪眼 |
| `one_tomoe` | One tomoe (Sasuke) | 一勾玉（佐助） | 一つ巴（サスケ） |
| `two_tomoe` | Two tomoe (Sasuke) | 二勾玉（佐助） | 二つ巴（サスケ） |
| `three_tomoe` | Three tomoe (Sasuke) | 三勾玉（佐助） | 三つ巴（サスケ） |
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

## On the living page

The [living page](https://yunho7687.github.io/irisling/) says under an eye who it is, with these sentences. They say only what the eye does today, and [the page of the example](../example/README.md#on-the-living-page) says what the lines are. `naori`, `naka`, `rai`, `baru` and `madara` have no character of their own, and no sentences.

| Eye | | English | Chinese | Japanese |
| --- | --- | --- | --- | --- |
| `one_tomoe` | Signature | It is frightened: it blinks fast, often twice, and looks everywhere. When you tap it, its lids open wide. | 它很害怕：快速眨眼，常常连眨两次，四处张望。点它一下，眼睛就睁得很大。 | おびえています。素早く、よく二度続けてまばたきし、あちこちを見ます。タップすると目を大きく見開きます。 |
| | Never | Blinks slowly. | 慢慢眨眼。 | ゆっくりまばたきすること。 |
| | Shaken | Light shaking is enough: its look jumps to all sides. When it is hard, it gets dizzy: its look swims. | 轻轻摇晃就够了：视线向四处跳动。用力摇晃时它会头晕，视线打转。 | 軽く揺さぶるだけで、視線があちこちへ跳びます。強く揺さぶると目を回し、視線が泳ぎます。 |
| `two_tomoe` | Signature | It is alert: quick blinks, and short looks aside, always back to you. Its power turns the pattern once, or the eye glows. | 它很警觉：快速眨眼，短暂看向别处，总会回到你身上。发动瞳力时，花纹转一圈，或者眼睛发光。 | 油断なく見ています。素早くまばたきし、短く目をそらしては必ずあなたに戻ります。瞳力を使うと、模様が一回転するか、目が光ります。 |
| | Never | Blinks slowly, or only half way. | 慢慢眨眼，或者只眨到一半。 | ゆっくりまばたきすることや、途中までしか閉じないこと。 |
| | Shaken | Its look jumps from point to point. Then it blinks once. | 视线从一点跳到另一点。停下后眨一次眼。 | 視線が点から点へ跳びます。収まると一度まばたきします。 |
| `three_tomoe` | Signature | It is angry and sure of itself, and seldom looks aside. When you tap it, its lids narrow and its power is there at once. | 它愤怒而自信，很少看别处。点它一下，眼睛眯起，瞳力立刻发动。 | 怒りと自信に満ち、めったに目をそらしません。タップすると目を細め、すぐに瞳力を使います。 |
| | Never | Uses its power without a tap. | 没有被点到就发动力量。 | タップされていないのに力を使うこと。 |
| | Shaken | Its look jumps from point to point. Then it narrows its lids and glows. | 视线从一点跳到另一点。停下后，它眯起眼睛并发光。 | 視線が点から点へ跳びます。収まると目を細めて光ります。 |
| `itachi` | Signature | It rests on you for long and blinks about six times a minute. Its power turns the pattern once, and every second time the colours then turn into their negative. | 它长久地注视你，一分钟大约眨眼六次。发动瞳力时花纹转一圈，之后每两次有一次画面变成负片。 | 長くあなたを見つめ、まばたきは一分間に六回ほどです。瞳力を使うと模様が一回転し、そのあと二回に一回は画面の色が反転します。 |
| | Never | Opens its lids wider for its power. | 为发动瞳力而把眼睛睁大。 | 瞳力を使うために目を見開くこと。 |
| | Shaken | Light shaking does not move it. When it is hard, its look jumps from point to point, and then it blinks once, slowly. | 轻轻摇晃时它不动。用力摇晃时，视线从一点跳到另一点，然后慢慢眨一次眼。 | 軽く揺さぶっても動きません。強く揺さぶると、視線が点から点へ跳び、そのあと一度ゆっくりまばたきします。 |
| `sasuke` | Signature | It looks aside often, always briefly. A tap narrows its lids and turns the pattern, and every second time blood runs from the eye. | 它常看别处，但每次都很短。点它一下，眼睛眯起，花纹转动，每两次有一次眼睛流血。 | よく目をそらしますが、いつも短い間です。タップすると目を細めて模様が回り、二回に一回は目から血が流れます。 |
| | Never | Uses its power without a tap. | 没有被点到就发动力量。 | タップされていないのに力を使うこと。 |
| | Shaken | Light shaking does not move it. When it is hard, its look jumps from point to point. After both it looks at you with narrow lids. | 轻轻摇晃时它不动。用力摇晃时，视线从一点跳到另一点。两种情况之后，它都会眯着眼睛看你。 | 軽く揺さぶっても動きません。強く揺さぶると、視線が点から点へ跳びます。どちらのあとも、目を細めてあなたを見ます。 |
| `sasuke_eternal` | Signature | It is quiet and exact. When you tap it, it looks at you steadily, and mostly its pattern is seen twice for a moment. | 它安静而精准。点它一下，它会稳稳地看着你，多半会有一瞬能看到两重花纹。 | 静かで正確です。タップするとあなたをじっと見据え、たいてい一瞬、模様が二重に見えます。 |
| | Never | Blinks slowly, or only half way. | 慢慢眨眼，或者只眨到一半。 | ゆっくりまばたきすることや、途中までしか閉じないこと。 |
| | Shaken | Light shaking does not move it. When it is hard, its look makes few, exact jumps, and then it blinks once. | 轻轻摇晃时它不动。用力摇晃时，视线跳动少而精准，然后它眨一次眼。 | 軽く揺さぶっても動きません。強く揺さぶると、視線が少ない回数で正確に跳び、そのあと一度まばたきします。 |
| `sarada` | Signature | It blinks about 16 times a minute. When you tap it, its lids go up, the pattern draws together, and then it mostly turns. | 它一分钟大约眨眼 16 次。点它一下，眼睑抬起，花纹收拢，然后多半会转动。 | まばたきは一分間に 16 回ほどです。タップすると目を見開き、模様が縮まり、たいていそのあと回ります。 |
| | Never | Blinks slowly. | 慢慢眨眼。 | ゆっくりまばたきすること。 |
| | Shaken | Its look jumps from point to point, and keeps coming back to you. Then it blinks once. | 视线从一点跳到另一点，不断回到你身上。停下后眨一次眼。 | 視線が点から点へ跳び、何度もあなたに戻ります。収まると一度まばたきします。 |
| `fugaku` | Signature | It is stern: its looks aside are slow and few. With its power its pattern is mostly seen twice for a moment. | 它很严厉：很少看别处，看过去时也很慢。发动瞳力时，多半有一瞬能看到两重花纹。 | 厳しい目です。めったに目をそらさず、そらすときもゆっくりです。瞳力を使うと、たいてい一瞬、模様が二重に見えます。 |
| | Never | Opens its lids wider for its power. | 为发动瞳力而把眼睛睁大。 | 瞳力を使うために目を見開くこと。 |
| | Shaken | Nothing moves it, however hard you shake. When it is over, it blinks once, slowly. | 无论摇得多用力，它都不动。摇晃停下后，慢慢眨一次眼。 | どれだけ強く揺さぶっても動きません。収まると、一度ゆっくりまばたきします。 |
| `shisui` | Signature | It is open and steady, and a look aside is over almost at once. Its power turns the pattern, very slowly. | 它坦然而稳定，看向别处几乎一瞬就结束。它的瞳力让花纹非常慢地转动。 | おだやかで落ち着いていて、よそ見はほとんど一瞬です。瞳力を使うと、模様がとてもゆっくり回ります。 |
| | Never | Uses its power without a tap. | 没有被点到就发动力量。 | タップされていないのに力を使うこと。 |
| | Shaken | Its look jumps from point to point. Then it blinks once. | 视线从一点跳到另一点。停下后眨一次眼。 | 視線が点から点へ跳びます。収まると一度まばたきします。 |
| `obito_kakashi` | Signature | It is distant: its upper lid hangs half down, and its look drifts away slowly. With its power its pattern is mostly seen twice for a moment. | 它很疏离：上眼睑半垂，视线慢慢飘走。发动瞳力时，多半有一瞬能看到两重花纹。 | どこかよそよそしく、上まぶたは半ば下がり、視線がゆっくり離れます。瞳力を使うと、たいてい一瞬、模様が二重に見えます。 |
| | Never | Blinks fast. | 快速眨眼。 | 素早くまばたきすること。 |
| | Shaken | Its look does not move. Hard shaking draws its pattern in a little, again and again. | 它的视线不动。用力摇晃时，花纹一次次微微收拢。 | 視線は動きません。強く揺さぶると、模様が繰り返し少し縮まります。 |
| `shin` | Signature | It looks at place after place, always with short stops. With its power its pattern is mostly seen twice for a moment. | 它看过一处又一处，每处都只停一下。发动瞳力时，多半有一瞬能看到两重花纹。 | 次から次へとあちこちを見て、どこでも短くしか止まりません。瞳力を使うと、たいてい一瞬、模様が二重に見えます。 |
| | Never | Blinks slowly, or only half way. | 慢慢眨眼，或者只眨到一半。 | ゆっくりまばたきすることや、途中までしか閉じないこと。 |
| | Shaken | Its look jumps from point to point. Then it narrows its lids and glows. | 视线从一点跳到另一点。停下后，它眯起眼睛并发光。 | 視線が点から点へ跳びます。収まると目を細めて光ります。 |
| `nanashi` | Signature | It is guarded: its lids often sink a little, and after a while it looks away. Its power turns the pattern slowly. | 它有所戒备：眼睑常常微微下沉，过一会儿就移开视线。它的瞳力让花纹慢慢转动。 | 警戒しています。まぶたがよく少し下がり、しばらくすると目をそらします。瞳力を使うと、模様がゆっくり回ります。 |
| | Never | Stares at you of its own accord. | 主动盯着你看。 | 自分からあなたをじっと見据えること。 |
| | Shaken | Light shaking makes its look slip a little. When it is hard, its look jumps from point to point. After both it blinks slowly. | 轻轻摇晃时，视线微微滑动。用力摇晃时，视线从一点跳到另一点。两种情况之后，它都会慢慢眨一次眼。 | 軽く揺さぶると、視線が少しずれます。強く揺さぶると、視線が点から点へ跳びます。どちらのあとも、ゆっくりまばたきします。 |
| `indra` | Signature | It often looks past you, for three to six seconds. Its power turns the pattern slowly. | 它常常看向你身旁，一看就是三到六秒。它的瞳力让花纹慢慢转动。 | よくあなたの横へ目をやり、三秒から六秒そのままです。瞳力を使うと、模様がゆっくり回ります。 |
| | Never | Opens its lids wider for its power. | 为发动瞳力而把眼睛睁大。 | 瞳力を使うために目を見開くこと。 |
| | Shaken | Light shaking does not move it. When it is hard, its look jumps from point to point. After both it looks at you for a long time. | 轻轻摇晃时它不动。用力摇晃时，视线从一点跳到另一点。两种情况之后，它都会久久地看着你。 | 軽く揺さぶっても動きません。強く揺さぶると、視線が点から点へ跳びます。どちらのあとも、長くあなたを見つめます。 |
| `izuna` | Signature | It keeps you in sight and seldom looks aside. Before its power its lids draw together to a slit for two seconds. | 它一直盯着你，很少看别处。发动瞳力之前，眼睛先眯成一条缝，约两秒。 | あなたから目を離さず、めったによそを見ません。瞳力を使う前に、二秒ほど目を細い隙間まで細めます。 |
| | Never | Blinks slowly, or only half way. | 慢慢眨眼，或者只眨到一半。 | ゆっくりまばたきすることや、途中までしか閉じないこと。 |
| | Shaken | Light shaking does not move it. When it is hard, its look jumps from point to point. After both it looks at you with narrow lids. | 轻轻摇晃时它不动。用力摇晃时，视线从一点跳到另一点。两种情况之后，它都会眯着眼睛看你。 | 軽く揺さぶっても動きません。強く揺さぶると、視線が点から点へ跳びます。どちらのあとも、目を細めてあなたを見ます。 |
| `madara_eternal` | Signature | It takes its time. When you tap it, its lids rise slowly, the eye comes nearer, and mostly it glows. | 它从容不迫。点它一下，眼睑慢慢抬起，眼睛靠近，多半会发光。 | 急ぎません。タップするとまぶたがゆっくり上がり、目が近づき、たいてい光ります。 |
| | Never | Blinks fast. | 快速眨眼。 | 素早くまばたきすること。 |
| | Shaken | Light shaking does not move it. When it is hard, its look jumps from point to point, and then it narrows its lids and glows. | 轻轻摇晃时它不动。用力摇晃时，视线从一点跳到另一点，然后它眯起眼睛并发光。 | 軽く揺さぶっても動きません。強く揺さぶると、視線が点から点へ跳び、そのあと目を細めて光ります。 |
| `nagato` | Signature | It is weary: it hardly moves, and blinks about four times a minute. Its power mostly draws the rings together slowly and pushes them out at once. | 它很疲惫：几乎不动，一分钟大约眨眼四次。它的瞳力多半是把圆环慢慢收拢，再一下子推开。 | 疲れていて、ほとんど動かず、まばたきは一分間に四回ほどです。瞳力を使うと、たいてい輪がゆっくり縮まり、一気に押し広げられます。 |
| | Never | Opens its lids wider for its power. | 为发动瞳力而把眼睛睁大。 | 瞳力を使うために目を見開くこと。 |
| | Shaken | Nothing moves it while you shake. After weak shaking it blinks once, slowly. After hard shaking its rings draw together and are pushed out once. | 摇晃时它一动不动。轻摇之后，它慢慢眨一次眼。用力摇晃之后，圆环收拢，再一下子推开。 | 揺さぶられている間は動きません。弱い揺れのあとは一度ゆっくりまばたきします。強い揺れのあとは、輪が縮まり、一気に押し広げられます。 |
| `sasuke_rinnegan` | Signature | When it looks aside, its look is there at once, with no movement between. Its power pushes the rings out. | 它看向别处时，视线直接出现在那里，中间没有移动。它的瞳力把圆环向外推开。 | よそを見るとき、視線は途中の動きなしに、いきなりそこへ移ります。瞳力を使うと、輪が外へ押し広げられます。 |
| | Never | Blinks slowly, or only half way. | 慢慢眨眼，或者只眨到一半。 | ゆっくりまばたきすることや、途中までしか閉じないこと。 |
| | Shaken | Light shaking does not move it. When it is hard, its look is suddenly somewhere else, again and again. | 轻轻摇晃时它不动。用力摇晃时，视线一次次突然出现在别处。 | 軽く揺さぶっても動きません。強く揺さぶると、視線が何度も、いきなり別の場所へ移ります。 |
| `momoshiki` | Signature | It rests on you for 12 to 22 seconds. When you tap it, the rings draw in, and then it glows. | 它注视你 12 到 22 秒。点它一下，圆环收拢，然后发光。 | 12 秒から 22 秒あなたを見つめます。タップすると輪が縮まり、それから光ります。 |
| | Never | Blinks fast. | 快速眨眼。 | 素早くまばたきすること。 |
| | Shaken | Light shaking does not move it. When it is hard, the rings draw in further and further, and then it glows. | 轻轻摇晃时它不动。用力摇晃时，圆环越收越紧，然后它会发光。 | 軽く揺さぶっても動きません。強く揺さぶると輪がどんどん縮まり、そのあと光ります。 |
| `momoshiki_gold` | Signature | It rests on you for 13 to 24 seconds. When you tap it, or hold a finger on it and let go, it mostly pushes its rings out. | 它注视你 13 到 24 秒。点它一下，或者按住再松开，它多半会把圆环向外推开。 | 13 秒から 24 秒あなたを見つめます。タップするか、指を置いてから離すと、たいてい輪を外へ押し広げます。 |
| | Never | Turns its pattern, by itself or under a finger. | 让花纹转动，无论是自己转，还是被手指拨转。 | 模様が回ること。ひとりでに回ることも、指で回ることもありません。 |
| | Shaken | Its look does not move. When you shake hard, it pushes its rings out a little, again and again. | 它的视线不动。用力摇晃时，它一次次把圆环稍稍向外推。 | 視線は動きません。強く揺さぶると、輪を何度も少し外へ押し広げます。 |
| `urashiki` | Signature | It is playful: it looks everywhere, and is suddenly close to you. Its power mostly pushes the rings out. | 它很爱玩：到处看，又会突然靠近你。它的瞳力多半是把圆环向外推开。 | 遊び好きです。あちこちを見て、急に近づいてきます。瞳力を使うと、たいてい輪が外へ押し広げられます。 |
| | Never | Stays still for five seconds. | 连续五秒不动。 | 五秒間、動かずにいること。 |
| | Shaken | Its look jumps from point to point. Then it blinks once. | 视线从一点跳到另一点。停下后眨一次眼。 | 視線が点から点へ跳びます。収まると一度まばたきします。 |
| `urashiki_blue` | Signature | It waits: when you tap it, it answers more than a second later, and mostly pushes the rings out. When you drag, it looks at your finger at once. | 它会等：点它一下，过一秒多它才回应，多半把圆环向外推开。拖动时，它立刻看向手指。 | 待ちます。タップすると一秒以上たってから応え、たいてい輪を外へ押し広げます。ドラッグすると、すぐに指を見ます。 |
| | Never | Uses its power without a tap. | 没有被点到就发动力量。 | タップされていないのに力を使うこと。 |
| | Shaken | Light shaking does not move it. When it is hard, its look jumps from point to point, and then it blinks once. | 轻轻摇晃时它不动。用力摇晃时，视线从一点跳到另一点，然后眨一次眼。 | 軽く揺さぶっても動きません。強く揺さぶると、視線が点から点へ跳び、そのあと一度まばたきします。 |
| `kaguya` | Signature | Its lids go down and come up very slowly, about three times a minute, and its look glides. Its power is a glow. | 眼睑非常慢地落下又抬起，一分钟大约三次，视线缓缓滑动。它的瞳力是发光。 | まぶたはとてもゆっくり閉じて開き、一分間に三回ほどです。視線は滑るように動きます。瞳力は光です。 |
| | Never | Blinks fast. | 快速眨眼。 | 素早くまばたきすること。 |
| | Shaken | Nothing moves it, however hard you shake. When it is over, it looks at you for a long time. | 无论摇得多用力，它都不动。停下后，它久久地看着你。 | どれだけ強く揺さぶっても動きません。収まると、長くあなたを見つめます。 |

## Profiles

Who each eye is, in the form of [The profile of an eye](../README.md#the-profile-of-an-eye). The profiles say how the eyes should behave. **The watch does so for 22 of them**, as far as numbers can say it: [22 eyes with a character of their own](#22-eyes-with-a-character-of-their-own). The other five share the character of the pack and one list of effects. Of Naori, Naka, Rai and Baru hardly anything is told, and their profiles are short. What the first Mangekyo of Madara can do is not known.

All sources were opened on 27 December 2026. A sentence without a number is a conclusion or a choice, and says so where it matters. No source that could be opened describes how one of these people blinks.

Set for all eyes of this pack by its maker, and the same in every profile: the eye is calm and sure of itself, no two blinks are alike, and now and then it glows by itself. One eye is an exception: the boy with one tomoe is frightened.

![Five eyes shaken hard for three seconds: the look of the boy goes round, the pattern of Obito and Kakashi draws in with each blow, the rings of the red Momoshiki draw in further and further and he glows, those of the golden one are pushed out with each blow, and Madara fights and glows](../../../../../docs/images/shaken-uchiha.gif)

*Shaken as hard as can be, from the left: Sasuke as a boy, Obito and Kakashi, Momoshiki red and golden, and Madara with the Eternal Mangekyo.*

| | Rests on you | Blinks | Looks aside | A tap | Shaken |
| --- | --- | --- | --- | --- | --- |
| Itachi | Very long | Seldom, mostly slow | Hardly | The lids do not move, and the negative comes | Weakly: unmoved. Hard: few, exact jumps |
| Sasuke | Short | Quick ones among them | Often and briefly | The lids narrow at once, a hard stare, blood | Fights, then a long glare |
| Sasuke (Eternal) | Long | Seldom, whole, even | Seldom, and exactly | A steady stare, two patterns become one | Fights exactly, then rests |
| Shisui | Ordinary | Ordinary, soft | Now and then, very fast | One soft blink, and the pattern turns almost unseen | Follows every blow, faster than the others |
| Obito and Kakashi | Long, lids half down | Slow, some only half | Slowly | The lids stay half down, the pattern winds into the pupil | The blows pass through |
| Madara | Ordinary, on watch | Ordinary, a slow one now and then | To one side, and back to you | He faces you, and the lids narrow a little | Fights blow for blow, then one long blink |
| Madara (Eternal) | Long, from above | Few and slow | Slowly, at his ease | Lets you wait, then the lid rises and one heavy push comes | Enjoys it: wide open, no blink, a glow at the end |
| Izuna | Does not let go of you | Quick, whole, far apart | Hardly, and back at once | The lids narrow and stay narrow | Fights closely, then watches you |
| Indra | Seldom and short: he looks past you | Few, all of one kind | Most of the time, into the distance | One straight look, and the spiral turns evenly | Weakly: does not look. Hard: no movement too many |
| Fugaku | Long and level | Ordinary, the lids quite shut | Seldom and slowly | Holds it back, then shows what will happen | Does not strike back |
| Sarada | Open and direct | Ordinary, rather quick | Short, while she thinks | A short tremble, then everything stands firm | Fights with all she has, two quick blinks after it |
| Naori | Patient | Soft, not often | Hardly | A small scene that plays twice | Waits until it is over |
| Nagato | The longest of all | Slow, far apart | To a place where nothing is | The rings draw in, stillness, one push | Does not jump, pushes it all away at the end |
| Sasuke (Rinnegan) | One look, then rest | Seldom, whole, quick | Without a way: there, and here | Stands somewhere else at once | Is never where the blow lands |
| Momoshiki | Straight ahead, measuring | Hardly ever | Hardly ever | The rings only draw in, and the light goes with them | Takes each blow in, and glows with it at the end |
| Urashiki | Short, playful | Uneven, some only half | Often, to all sides | Looks away to tease you, then is close in front of you | A game, wide awake after it |
| Kaguya | Over you, and up | No human blink: slow down, slow up | Up, for a long time | Nothing for a while, then a slow wave through the rings | Does not move, one wave, stillness |
| One tomoe (Sasuke as a boy) | Never long, frightened | Fast, sometimes two in a row | Quickly, to all sides and up | Startles, then the tomoe turns and stops on the way | Gets dizzy |
| Two tomoe (Sasuke in his team) | Closely, alert | Quick, none while he watches | To both sides, always back | Looks at the place, and copies you | One jump for each blow, and better each time |
| Three tomoe (Sasuke when he leaves) | Hard and straight | Quick and whole | Seldom, fast and exactly | No surprise, the turn begins at once | Strikes back ahead of the blow, a short glare |
| Shin | Stares, in short stops | Quick, seldom | To his marks | Marks the place, then the pattern jerks | Hard, short jerks, then a glare |
| Naka | Quietly | Ordinary | Hardly | A turn that is undone behind a blink, twice | Waits until it is over |
| Rai | Quietly | Ordinary | Hardly | Comes nearer, and everything is as before | Few, heavy jumps |
| Baru | Quietly | Ordinary | Hardly | A long pause, then it did not happen | Waits until it is over |
| Nanashi | Guarded | Ordinary | When you have looked for long | A distrustful look, one slow turn | Fights, then shuts her eyes for a moment |
| Momoshiki (gold) | Longer, from above | Hardly ever | Hardly ever | The rings are pushed out at once | Gives each blow back |
| Urashiki (blue) | Waits | Uneven, some only half | Less than the red one | Lets it happen, and undoes it | Fights, and the last jump runs back |

### Itachi, `itachi`

| | |
| --- | --- |
| Who | A man who wants peace and plays the murderer for it. He is "usually poker-faced", and gentle only in front of his brother. [1] At the end he is ill [1] and nearly blind. [2] |
| Signature | Tsukuyomi. One look into the eyes is enough, and seconds become days for the victim, in a world of inverted greys. [2] The eye looks at you, the pattern turns once, slowly, and the picture becomes its negative. It stays so longer than you expect, and nothing moves in it. Then the picture is back, and the lids are where they were. |
| Turning | By itself: no. With its power: once around, slowly. At a key: yes. It is a Sharingan. |
| Habits | Rests on you for a long time and hardly looks aside. Few blinks, more slow ones than quick ones, never two in a row. Now and then the upper lid sinks a little and comes back: he is tired. The habits are a conclusion from [1] and [2]. |
| A tap | Does not startle him. The lids do not move, there is a short stillness, and the power comes. |
| A finger | Turns the pattern. It runs on for long and slows down by itself. |
| Shaking | Weakly: unmoved, the look stays on you. A conclusion from the poker face [1] and from his first fight, in which he "does not make any remarkable move". [3] Hard: his eye follows with few, exact jumps, and when it is over comes no glare, but one slow blink. That a shaken eye moves fast is set by the maker of the pack for the Sharingan. |
| Effects | `Turn` and `Negative` together: Tsukuyomi, most of the time. `Blood`: Amaterasu, which more often than not made his eye bleed [4], seldom. One streak instead of two is a choice. |
| Never | Haste, wide lids, trembling, a glare, two blinks in a row. No `Afterimage`, no `Heartbeat`. |
| Not known | How he blinks. |
| Not possible yet | A negative that comes with every use of Tsukuyomi and stays longer: today it closes one power in six at most, for 0.2 to 0.4 seconds. A negative in greys. Blood in one streak. The end of a fight without the short narrowing of the lids before the blink. |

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
| Not possible yet | Blood after most uses of the power: today it closes one in four at most, and never one with a glow or the negative. The black flames. |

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
| Effects | `Afterimage`, until the two patterns can turn against each other: the pattern is seen twice and closes into one. `Blood`: Amaterasu, which he still uses with this eye, seldom. A choice of the maker of the pack. `Turn`, seldom. |
| Never | A tired lid, a heavy blink, trembling. No `Negative`, no `Heartbeat`. |
| Not known | Whether this eye really still bleeds. A fan page says that it does, without harm. [3] The transplanted eye carries no risk and loses no sight [2], which does not say that it never bleeds. |
| Not possible yet | One part of a pattern that turns against the other within an effect. The change `Eternal` draws it already, between two eyes only. |

**Sources.** [1] [Birthday column on Sasuke, part 2](https://naruto-official.com/en/news/01_1858), the official site; the sentence is from chapter 574, the questions and the decision from chapters 590 to 627. [2] [NARUTO -ナルト-](https://ja.wikipedia.org/wiki/NARUTO_-%E3%83%8A%E3%83%AB%E3%83%88-), Japanese Wikipedia, on the Eternal Mangekyo. [3] [Why Do Itachi's Eyes Bleed](https://myotakuworld.com/naruto/why-do-itachis-eyes-bleed-when-he-uses-amaterasu), MyOtakuWorld.

### Shisui, `shisui`

| | |
| --- | --- |
| Who | "Shisui the Teleporter", the friend whom Itachi looks up to like an older brother: feared by other lands for his speed, and a man who says that a true ninja protects from the shadows. [1] He is "unwavering in his determination to stop the fighting". [2] |
| Signature | Kotoamatsukami, which changes the will of others "without them realizing that anything is amiss". [1] The pattern turns by half a step of its star, in eight to ten seconds: not to be seen at a glance, but by somebody who watches. No stare before it and no light. When it is over the star stands otherwise than before, and the next use completes the step. |
| Turning | By itself: no. With its power: an eighth of a turn, which is half a step of a star with four points, hardly to be seen. At a key: yes. |
| Habits | Open and steady, with ordinary, soft blinks. Now and then a look aside that is there and back faster than that of any other eye: the Teleporter. A conclusion from [1]. |
| A tap | One of his ordinary, soft blinks at once, so that you know that the tap was taken. The signature begins behind it. The blink is a choice. |
| A finger | Turns the pattern easily, and it runs on lightly. A choice. |
| Shaking | Weakly: he follows without effort. Hard: he follows every blow, faster than all others, and is back on you as soon as it ends. No glare. A conclusion from his speed. [1] |
| Effects | His own slow turn: most of the time. `Afterimage`: his speed, seldom, and together with a fast look aside. |
| Never | A warning before the power, a glare, menace. No `Negative`, no `Blood`, no `Heartbeat`. No glow together with the signature. |
| Not known | How he blinks. Relaxed or gentle lids: no source says so. |
| Not possible yet | An eighth of a turn: `Turn` always goes once around. |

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
| Not possible yet | Kamui as an effect: an effect draws the pattern together by a fifth at most, and the change `Kamui` runs between two eyes only. The test asks for two effects, and this eye has one. |

**Sources.** [1] [Birthday column on Obito](https://naruto-official.com/en/news/01_1706), the official site: the gift in chapter 243, his words in chapter 629. [2] [Kakashi Hatake](https://en.wikipedia.org/wiki/Kakashi_Hatake), Wikipedia, on what the author kept of his first design. [3] [Kamui, Explained](https://gamerant.com/naruto-kamui-explained/), Game Rant. [4] [はたけカカシ](https://ja.wikipedia.org/wiki/%E3%81%AF%E3%81%9F%E3%81%91%E3%82%AB%E3%82%AB%E3%82%B7), Japanese Wikipedia. [5] Naruto: Shippuden, episode 139, as told in the [list of season 6](https://en.wikipedia.org/wiki/Naruto:_Shippuden_season_6).

### Madara, `madara`

| | |
| --- | --- |
| Who | Madara before he has his brother's eyes: the young head of the clan in the Era of Warring States, "when ninja repay blood with blood". [1] He once wanted to end that era together with Hashirama, and now fights him. [1] Izuna is his last living brother, and he leaves a battle to bring him to safety. [2] |
| Signature | Not known. This eye is seen only briefly, and its scenes stay "shrouded in mystery". [2] What is told of it is that he goes blind from using it too much. [2] So the profile has no power of its own, only what the use costs: the pattern turns, and after it the lids close slowly, stay shut for a moment and open again a little lower than before. |
| Turning | By itself: no. With its power: once around. At a key: yes. |
| Habits | He keeps watch. The look goes to one side, always to the same one, stays there for a moment and comes back to you: his brother stands there. Ordinary blinks, now and then a slow one. The side look is a choice, made from [2]. |
| A tap | He faces you: a look that was aside is back on you at once, the lids narrow a little, and then the pattern turns. |
| A finger | Turns the pattern, a little against its weight. A choice. |
| Shaking | Weakly: the look goes once to his side and back. Hard: he fights, blow for blow, and is tired after it: one long blink. No pleasure in it yet. A choice. |
| Effects | `Turn`: most of the time. `Glow`, alone and seldom: the Mangekyo at its full strength. A choice. |
| Never | The pleasure and the contempt of the later Madara. No `Negative`, no `Blood`, no `Heartbeat`. |
| Not known | What this Mangekyo can do. How he blinks. A video scene made for a game lets the pattern turn against the clock and time go back by some seconds [3]; the main story does not have it. |
| Not possible yet | A side to which an eye looks more often than to the other. A long blink that belongs to the power. Lids that stay lower after it. |

**Sources.** [1] [Birthday column on Madara](https://naruto-official.com/en/news/01_1663), the official site of the series; the dream of the two is beside chapters 622 and 623. [2] [Every Madara Uchiha Form In Naruto, Ranked By Strength](https://www.cbr.com/naruto-every-madara-uchiha-form-ranked-by-strength/), CBR. [3] [What Was Madara Uchiha's Mangekyo Sharingan Ability?](https://gamerant.com/naruto-madara-uchiha-mangekyo-sharingan-ability/), Game Rant, which calls it a "game-only moment".

### Madara (Eternal), `madara_eternal`

| | |
| --- | --- |
| Who | The legend. He faces the five Kage alone, is "unimpressed" by their blows, finds that five on one is a good match, and makes 25 copies of himself so that each of them has five opponents. [1] He "loved to fight more than anything else" [2], and grins when he attacks. [3] |
| Signature | He enjoys it. The upper lid rises slowly, not from fright but from pleasure, the eye rests on you wide open for a moment, and then comes one single heavy push: the whole eye moves towards you and back. One blow has to be enough: his favourite words mean to defeat somebody with a single hit. [2] |
| Turning | By itself: no. With its power: seldom, slowly and heavily. At a key: yes. From his first Mangekyo by the change `Eternal`, in which his brother's three bars come in. |
| Habits | Looks down on you: the upper lid is half lowered while nothing happens. Long, slow looks. When he looks away he takes his time, because nothing here is a danger to him. Few, slow blinks. A conclusion from [1]. |
| A tap | First nothing: he measures you with lowered lids. Then the lid rises, and the push follows. |
| A finger | Turns the pattern, heavily: it takes more to move it than any other, and it comes to rest soon. A choice. |
| Shaking | Weakly: unimpressed, the lid stays where it is. Hard: now it is worth his while. The lids open slowly, he does not blink while it lasts, he answers each blow with a heavier one, and at the end he glows. Hashirama, and later Guy, are the two who excite him so. [4] |
| Effects | A single push: most of the time. `Glow`: his Susanoo, the "main use" of these eyes [5], seldom. `Turn`: very seldom. |
| Never | Haste, trembling, fright, dizziness, a blink while he is shaken. No `Negative`, no `Blood`: this eye takes no harm from its use. [5] No `Heartbeat`: his heart does not beat faster for you. |
| Not known | How he blinks. |
| Not possible yet | The push as an effect of an eye with shapes: `RingPush` is for rings. It can be written as a description. A glow in the blue of his Susanoo [5]: the glow is red with a red iris. |

**Sources.** [1] Naruto: Shippuden, episodes 332 and 333, as told in the [list of season 15](https://en.wikipedia.org/wiki/Naruto:_Shippuden_season_15). [2] [Things You Didn't Know About Madara](https://screenrant.com/naruto-madara-uchiha-facts-trivia/), Screen Rant. The official site says the same of him: "[the rival he delights in fighting](https://naruto-official.com/en/news/01_1663)". [3] Episode 391, in the [list of season 18](https://en.wikipedia.org/wiki/Naruto:_Shippuden_season_18). [4] Episode 420, in the [list of season 20](https://en.wikipedia.org/wiki/Naruto:_Shippuden_season_20). [5] [What Was Madara Uchiha's Mangekyo Sharingan Ability?](https://gamerant.com/naruto-madara-uchiha-mangekyo-sharingan-ability/), Game Rant.

### Izuna, `izuna`

| | |
| --- | --- |
| Who | Madara's younger brother, the only one who lived that long. [1] He never understood a friendship with the Senju [1], is remembered for his "loathing hatred" of Tobirama [2], and dies of a wound from him. [3] He leaves his eyes to Madara to protect the clan. [3] |
| Signature | He does not trust you. The eye does not strike: the lids draw together from both sides to a narrow slit, and the look stays on you, unmoving, longer than is pleasant. Then the pattern turns quickly and stops hard. A conclusion from the warning that he leaves to Madara, never to trust the Senju. [4] |
| Turning | By itself: no. With its power: quickly, with a hard stop. At a key: yes. |
| Habits | He keeps you in sight. Hardly a look aside, and when there is one, it is short and ends exactly on you. Quick, whole blinks with long pauses between them, as if he did not want to miss anything. Lids a little narrow all the time. |
| A tap | The lids narrow at once and stay narrow for a long time after the power: he does not forget it. |
| A finger | Turns the pattern. It does not run on: it stops soon after the finger has gone. A choice. |
| Shaking | Weakly: the lids narrow. Hard: he fights quickly and closely, with small jumps, and afterwards his look stays on you, narrow, until he is sure. |
| Effects | `Turn`: most of the time. `Afterimage`, seldom: what is left when he has given his eyes away. The second one is a choice. |
| Never | Pleasure, a look from above, a relaxed lid. No `Negative`, no `Blood`, no `Heartbeat`. |
| Not known | What his Mangekyo can do. How he blinks. His temper: one source says that he first had "a deep desire for peace" and became bitter in the endless war [4], another that he never looked for peace. [2] Both agree on how it ends, and the profile shows that. |
| Not possible yet | Lids that stay narrow long after the power. A turn that stops hard: `Turn` runs out slowly. |

**Sources.** [1] [10 Best Members Of The Uchiha Clan, Ranked By Power](https://screenrant.com/naruto-uchiha-clan-ranked-power/), Screen Rant. [2] [Best Uchiha Characters in Naruto](https://gamerant.com/naruto-best-uchiha-characters/), Game Rant. [3] Naruto: Shippuden, episode 368, as told in the [list of season 17](https://en.wikipedia.org/wiki/Naruto:_Shippuden_season_17). [4] [Naruto Officially Revives 1 of the Uchiha Clan's Most Forgotten Legends](https://www.cbr.com/izuna-uchiha-naruto-mobile-video/), CBR.

### Indra, `indra`

| | |
| --- | --- |
| Who | The elder son of the Sage, from whom the Uchiha come. A genius who invents seals and jutsu, and who grows "harsher, more isolated". [1] He does everything alone, holds his power for something that others do not have, and thinks that peace needs power. [2] He judges: who has done wrong must be punished. [3] |
| Signature | His will becomes yours. He used his Sharingan to control the minds of a whole village. [4] The spiral turns once, evenly and without a pause, from the pupil out to the rim, so that it seems to draw you in, and the look does not let go of you while it lasts. When it is done, he looks away: the matter is settled. |
| Turning | By itself: no. With its power: once around, evenly. At a key: yes. In a spiral each turn looks like a movement inwards or outwards. |
| Habits | Alone. He looks past you more often than at you, up and into the distance, for a long time. When he does look at you, it is straight and short: he has seen enough. Few blinks, and all of the same kind: he is about "efficiency". [4] The maker's rule still holds, so the pauses between them differ. A conclusion from [1], [2] and [4]. |
| A tap | You have disturbed him. The look comes to you in one straight movement, without hurry, stops exactly, and the spiral begins. |
| A finger | Turns the pattern, evenly and lightly, and it runs for a long time. A choice. |
| Shaking | Weakly: he does not look. Hard: he looks at you, fights with few straight movements, no more of them than are needed, and then looks away again. |
| Effects | `Turn`: most of the time. `Glow`: his Susanoo, seldom. |
| Never | A look that searches for somebody, warmth, pleasure in a fight, a half-shut lid. No `Afterimage`, because there is nobody beside him. No `Negative`, no `Blood`, no `Heartbeat`. |
| Not known | What his Mangekyo itself can do: the village fell to his first Sharingan. How he blinks. |
| Not possible yet | A turn at an even pace: `Turn` begins fast and runs out. A look aside that belongs to the end of the power. |

**Sources.** [1] Naruto: Shippuden, episode 465, as told in the [list of season 21](https://en.wikipedia.org/wiki/Naruto:_Shippuden_season_21); the [official page](https://naruto-official.com/en/anime/naruto2/list/01_909) calls him a genius of ninshu. [2] [NARUTO -ナルト-の登場人物](https://ja.wikipedia.org/wiki/NARUTO_-%E3%83%8A%E3%83%AB%E3%83%88-%E3%81%AE%E7%99%BB%E5%A0%B4%E4%BA%BA%E7%89%A9), Japanese Wikipedia, on Ōtsutsuki Indra. [3] Episode 466, in the same list as [1]. [4] [One of Naruto's Most Underrated Characters Has a Tragic Backstory](https://www.cbr.com/naruto-indra-tragic-backstory/), CBR.

### Fugaku, `fugaku`

| | |
| --- | --- |
| Who | The father of Itachi and Sasuke, head of the clan and of the police of the village. A strict father, who shows "a cold front" to everyone but his wife. [1] In war he was "Wicked Eye Fugaku", and people trembled at his name. [2] At the end he waits for Itachi without a fight and says that he is proud of him. [1] [3] |
| Signature | He shows you what will happen. He let Itachi see in an illusion how a revolt would end. [3] The pattern is there twice for a moment: as it is, and as it will be, a little further on. Then the first one follows, and the eye has arrived where the second one was. |
| Turning | By itself: no. With its power: a short way, to where the second image already is. At a key: yes. |
| Habits | Stern and level. Rests on you without moving, looks aside seldom and slowly, like somebody who has to keep an eye on many. Blinks ordinarily, and closes the lids fully. The upper lid is level and a little low, and does not sink, unlike that of Itachi. A conclusion from [1]. |
| A tap | He holds it back: he has kept this eye a secret, so that the clan does not go to war because of it. [3] For a moment only the look becomes firmer. Then the image of what will happen comes, and it is short. |
| A finger | Turns the pattern, heavily. A choice. |
| Shaking | Weakly: unmoved. Hard: he does not strike back. He closes the lids once, slowly, opens them and looks at you. A conclusion from his end. [3] |
| Effects | `Afterimage`: what will happen, most of the time. `Glow`: the Wicked Eye, very seldom and never for long. |
| Never | Haste, a stare full of hate, a show of power. No `Negative`: that is Itachi's. No `Blood`, no `Heartbeat`. |
| Not known | How he blinks. Whether the manga gives him a Mangekyo at all: the anime shows it [3], and a novel tells of it. [2] [4] |
| Not possible yet | An `Afterimage` in which one image follows the other: today the two part to both sides and meet in the middle. An eye that does not fight when it is shaken hard. |

**Sources.** [1] [10 Best Members Of The Uchiha Clan, Ranked By Likability](https://www.cbr.com/naruto-best-uchiha-clan-members-likability/), CBR. [2] [Why Fugaku Uchiha Deserves More Attention](https://gamerant.com/naruto-fugaku-uchiha-forgotten-character/) and [Fugaku Uchiha Had An Overpowered Mangekyo Sharingan](https://gamerant.com/naruto-fugaku-uchiha-mangekyo-sharingan-abilities/), Game Rant. [3] Naruto: Shippuden, episode 455, as told in the [list of season 20](https://en.wikipedia.org/wiki/Naruto:_Shippuden_season_20). [4] [NARUTO -ナルト-の登場人物](https://ja.wikipedia.org/wiki/NARUTO_-%E3%83%8A%E3%83%AB%E3%83%88-%E3%81%AE%E7%99%BB%E5%A0%B4%E4%BA%BA%E7%89%A9), Japanese Wikipedia, on Uchiha Fugaku: the novel Itachi Shinden.

### Sarada, `sarada`

| | |
| --- | --- |
| Who | The daughter of Sasuke and Sakura, who wants to become Hokage and cares for everyone in the village as for a family. [1] Her author wanted her "slightly dark but strong-hearted rather than cute". [2] She is the one in her team who makes the plan. [1] |
| Signature | The eye wakes from a feeling. Her first Sharingan came from the joy of meeting her father at last [3], this one "on the brink of despair", when she begs him to save Boruto. [1] The lids open, the iris draws together and trembles for a moment, and then everything stands firm at once: she has decided. |
| Turning | By itself: no. With its power: once around, after the trembling. At a key: yes. |
| Habits | Awake and direct. Looks at you openly, with ordinary, rather quick blinks. Now and then a short look aside and back while she thinks, and after it the lids narrow a little: she has a plan. A conclusion from [1]. |
| A tap | She is touched first, and strong after that: the lids go up a little, and then the power comes. |
| A finger | Turns the pattern easily. A choice. |
| Shaking | Weakly: the lids open, and she finds you again at once. Hard: she fights with her whole heart, up to the end, and is out of breath after it: two quick blinks, and then a firm look. She does not glare. A conclusion from [1], and from the use of her power that failed because she was exhausted. [4] |
| Effects | `Clench`, short: the feeling that wakes the eye, most of the time. `Glow`: Ohirume, her own power, four black spheres that pull everything towards them. [4] Seldom, because it wears her out. |
| Never | Menace, contempt, a cold stare. No `Negative`: Tsukuyomi is not hers. No `Blood`. |
| Not known | How she blinks. What the second eye can do. |
| Not possible yet | Ohirume itself: spheres that are black and draw the pattern towards them. `Clench` is not in the list of this pack. A trembling that ends in one single moment. |

**Sources.** [1] [Birthday column on Sarada](https://naruto-official.com/en/news/01_1750), the official site: the plan beside chapters 40 to 42, the awakening beside chapter 80. [2] [Sarada Uchiha](https://en.wikipedia.org/wiki/Sarada_Uchiha), Wikipedia, on what her author wanted. [3] Boruto, episode 20, as told in the [list of episodes 1 to 52](https://en.wikipedia.org/wiki/Boruto:_Naruto_Next_Generations_episodes_1%E2%80%9352). [4] [8 Mangekyo Sharingan Abilities Weaker than Sarada's Ohirume](https://gamerant.com/naruto-mangekyo-sharingan-abilities-weaker-than-sarada-ohirume/), Game Rant.

### Naori, `naori`

| | |
| --- | --- |
| Who | An Uchiha of an earlier time who stopped a friend. Naka used Izanagi, which undoes what has happened, and killed people of his own clan with it. Naori caught him in Izanami until he accepted what was real. [1] Little more is told. |
| Signature | Izanami, a loop from which only those get out who accept the truth about themselves. [2] The eye makes a small scene: a look aside, a half blink, the way back, a short turn of the pattern. Then the same scene plays once more, exactly alike, so that you doubt what you see. The second time it ends differently: the look stays on you. |
| Turning | By itself: no. With its power: a short way there, and in the second scene the same way again. At a key: yes. |
| Habits | Few, with the [quiet values](../../characters/README.md#quiet-values), because hardly anything is told; only the glow of this pack comes now and then. Rests on you and waits. Ordinary, soft blinks, not often. That Naori is patient is a conclusion from Izanami: first something has to be repeated, and only then it holds. [2] |
| A tap | No answer for a moment, as if nothing had been touched. Then the scene begins. |
| A finger | Turns the pattern. Nothing special, because nothing is known. |
| Shaking | Weakly and hard: waits until it is over. No glare after it. The quiet value. |
| Effects | The scene that plays twice: most of the time. `Turn`: seldom. |
| Never | Anger, haste, a hard stare. No `Glow` with the signature, no `Negative`, no `Blood`, no `Heartbeat`. |
| Not known | Nearly everything about the person: age, temper, how the lids move. Whether the loop turns anything in the eye that casts it. |
| Not possible yet | A scene that plays twice in the same way: the watch throws the dice anew for each movement. The price of Izanami: the eye that casts it goes blind. [3] The pattern could be left without colour for a while. |

**Sources.** [1] [10 Weakest Uchiha in Naruto, Ranked](https://www.cbr.com/naruto-weakest-uchiha-clan-members-ranked-list/), CBR, on Naka. [2] [The Izanagi and Izanami, Explained](https://gamerant.com/naruto-izanagi-and-izanami-explained/), Game Rant, and Naruto: Shippuden, episode 338, on the [official site](https://naruto-official.com/en/anime/naruto2/list/01_782), which counts it as 558: Izanami was made to keep the Uchiha from abusing Izanagi. [3] [The Uchiha Forbidden Jutsu Of Izanami and Izanagi, Explained](https://gamerant.com/naruto-uchiha-forbidden-jutsu-izanami-izanagi/), Game Rant.

### Nagato and Madara, `nagato`

| | |
| --- | --- |
| Who | The profile is that of Nagato, because the well-known scenes of this eye are his. An orphan of war who once was gentle and now wants the world to know pain. [1] [2] He cannot walk any more, moves only with a machine, and sees and acts through six dead bodies from far away. [1] His manner is calm. [2] At the end he believes in peace again and gives his life for it. [2] |
| Signature | Almighty Push. The rings draw in slowly, everything is still for a moment, and then they are pushed outwards all at once, while the lids do not move at all. After it there is a long pause, in which nothing can come: the power has to recover. [3] |
| Turning | By itself: no. With its power: no. At a key: no, the rings change by waves (`Waves`). Nobody could see a turn: the rings are the same all around. |
| Habits | Weary, and hardly any movement. The longest rests of all eyes of this pack, slow blinks far apart, lids that are heavy but do not sink. Now and then the look goes to a place where nothing is and stays there: he sees something through other eyes. A conclusion from [1]. |
| A tap | No fright and no hurry. The lids stay, and the rings begin to draw in. |
| A finger | The rings do not turn: they are the same all around. His look goes to the finger, late and slowly, and not all the way. A choice of the maker of the pack. |
| Shaking | Weakly: unmoved. Hard: he does not jump. He lets it happen for a while, and then he pushes it all away with a single push of the rings. |
| Effects | `RingPush`: Almighty Push, nearly always. `Glow`: Planetary Devastation, his greatest [3], very seldom and slowly. |
| Never | Hurry, quick looks, jumps, a glare. No `Negative`, no `Blood`. |
| Not known | How he blinks. "Weary" is a conclusion from his body, not a word of a source. |
| Not possible yet | A pause of the power that is as long as his. |

**Sources.** [1] [暁 (NARUTO)](https://ja.wikipedia.org/wiki/%E6%9A%81_(NARUTO)), Japanese Wikipedia, on Nagato. [2] [Nagato Uzumaki](https://en.wikipedia.org/wiki/Nagato_Uzumaki), Wikipedia. [3] Naruto: Shippuden, episodes 164 and 167, as told in the [list of season 8](https://en.wikipedia.org/wiki/Naruto:_Shippuden_season_8): "the Deva Path's recovering Almighty Push".

### Sasuke (Rinnegan), `sasuke_rinnegan`

| | |
| --- | --- |
| Who | The same person at the end of the war and after it. The Sage gave him this eye. [1] First he wants to bear the hatred of the world alone: "I alone can bear the weight of all the hatred now." [2] Later he is a grown man, and more mature. [3] |
| Signature | He changes places. With Amenotejikara two things swap their places in an instant, without a way between them. [4] The eye looks at one side of you and, with the next picture, stands on the other side. No movement can be seen, not even a fast one. |
| Turning | By itself: no. With its power: no. At a key: yes, a little, with the waves. |
| Habits | One look that takes in everything, and then rest. Seldom a blink, whole and quick. When he looks aside there is no way: he looks there, and then he looks here. The lids are level and relaxed, neither narrow as in his first Mangekyo nor wide. A conclusion from [2] to [4]. |
| A tap | At first nothing. In the next moment he is somewhere else, and looks at you from there. |
| A finger | Turns the six tomoe, heavily. A choice. |
| Shaking | Weakly: unmoved. Hard: he is never where the blow lands. He stands somewhere else at each blow, still each time, and without a jump. After it he looks at you, calmly. |
| Effects | The change of places: most of the time. `RingPush`, seldom: he has the powers of an ordinary Rinnegan too. [1] After a strong use the six tomoe fade for a while and come back: the eye has to recover. [1] [5] |
| Never | A glare, haste, searching looks. No `Blood`, though he still has Amaterasu [5]: this eye is that of the Sage's gift. No `Negative`. |
| Not known | How he blinks. How long the tomoe are gone. |
| Not possible yet | An effect that changes places: at a tap his look does it, there with the next picture. Tomoe that fade and come back. |

**Sources.** [1] [The Different Kinds Of Rinnegan, Explained](https://gamerant.com/naruto-different-kind-rinnegan-explained/), Game Rant. [2] [Birthday column on Sasuke, part 2](https://naruto-official.com/en/news/01_1858), the official site. [3] [Sasuke Uchiha](https://en.wikipedia.org/wiki/Sasuke_Uchiha), Wikipedia, on how he was received. [4] [7 Best Rinnegan Abilities, Ranked](https://gamerant.com/naruto-best-rinnegan-abilities/), Game Rant. [5] [うちはサスケ](https://ja.wikipedia.org/wiki/%E3%81%86%E3%81%A1%E3%81%AF%E3%82%B5%E3%82%B9%E3%82%B1), Japanese Wikipedia: after too much use the eye hurts and the tomoe vanish.

### Momoshiki, `momoshiki`

| | |
| --- | --- |
| Who | One of the Otsutsuki, who go from world to world and harvest them. [1] He holds himself for something better, and is "very calm, collected, and calculated", and cruel. [2] |
| Signature | He takes. This eye is not in his face, it is in the palm of his hand [3], and it swallows every power that is thrown at it. [4] The rings draw in, one after the other, and the light goes with them until the eye is a little darker than before. Nothing is pushed out: he gives it back with the other hand. [4] Then the light comes back slowly, stronger than it was. |
| Turning | By itself: no. With its power: no. At a key: no, by waves. Nobody could see a turn: the rings are the same all around. |
| Habits | A hand that is held out to you. The eye looks straight ahead and hardly ever aside, and measures you for a long time. Blinks as seldom as an eye may: a palm does not tire. A conclusion from [2] and [3]. |
| A tap | What touches him, he takes: the rings begin to draw in at the place and in the moment of the tap, without a stare before it. |
| A finger | The rings do not turn: they are the same all around. They draw in while the finger is there: what touches him, he takes. A choice. |
| Shaking | Weakly: takes no notice. Hard: he takes that too. With each blow the rings draw in a little further, the look does not move, and at the end the eye glows with all that he has gathered. |
| Effects | The rings that only draw in: most of the time. `Glow`: what he has taken, seldom, and best after hard shaking. |
| Never | Fright, tiredness, lids that sink, a look that searches. No `RingPush`: that is Nagato's, and this hand does not push. No `Negative`, no `Blood`. |
| Not known | How an eye in a palm closes. No source that could be opened says it. |
| Not possible yet | An eye that becomes darker: the light can only grow. Rings that draw in without being pushed out after it. |

**Sources.** [1] [List of Naruto characters](https://en.wikipedia.org/wiki/List_of_Naruto_characters), Wikipedia, on Momoshiki. [2] [Every Major Villain Ranked By Likability](https://www.cbr.com/boruto-villains-ranked-best-worst-likable/), CBR. [3] [The 10 Best Villains From The Naruto Movies, Ranked](https://www.cbr.com/naruto-best-movie-villains-ranked/), CBR. [4] [Every Otsutsuki And Their Ultimate Jutsu, Explained](https://gamerant.com/naruto-otsutsuki-ultimate-jutsu-explained/), Game Rant.

### Urashiki, `urashiki`

| | |
| --- | --- |
| Who | One of the Otsutsuki, and unlike them "jovial and upbeat": he "cuts loose at every opportunity" and has fun with his task. [1] He is laid-back and cheerful, and cruel when he is bored. [2] |
| Signature | He plays with you. The eye looks away, as if you bored it, with the lids half down. Then it is suddenly back and close in front of you, holds still for a moment, and goes back with a wink-like half blink. With this red eye he opens ways through space, Yomotsu Hirasaka [3], so he may come from another side than the one to which he went. |
| Turning | By itself: no. With its power: now and then a quick turn, and back again: for fun. At a key: yes, a little, with the waves. |
| Habits | The most movement of all eyes with a Rinnegan. Many short, curious looks, to all sides and back to you, uneven blinks, some of them only half. When nobody touches him for long he is bored: the lids sink, until something new comes. A conclusion from [1] and [2]. |
| A tap | He likes it: the lids go up, a short look aside as if to tease you, and then he is close in front of you. |
| A finger | Turns the pattern very easily, and it goes a little further than you pushed it. A choice. |
| Shaking | Weakly: he is curious, and the lids go up. Hard: he makes a game of it, with light, wide jumps, and at the end he looks at you wide awake. No glare: he had fun. |
| Effects | Going away and coming close: most of the time. `RingPush`: a push for fun, seldom. `Glow`: seldom. |
| Never | Dignity, a long and solemn look, weariness. No `Negative`, no `Blood`. |
| Not known | How he blinks. |
| Not possible yet | Boredom that grows while nobody touches the watch. |

The going back in time that is told of him belongs to his other eye, `urashiki_blue`: "the blue Rinnegan allowed Urashiki to manipulate time". [3]

**Sources.** [1] [Review of Boruto, episode 55](https://www.animenewsnetwork.com/review/boruto-naruto-next-generations/episode-55/.130859), Anime News Network. [2] [Every Major Villain Ranked By Likability](https://www.cbr.com/boruto-villains-ranked-best-worst-likable/), CBR. [3] [The Overpowered Blue Rinnegan, Explained](https://gamerant.com/naruto-overpowered-blue-rinnegan-explained/), Game Rant.

### Kaguya, `kaguya`

| | |
| --- | --- |
| Who | The mother of all chakra, and not a human being. She shows hardly any feeling, "positively robotic at times", but for one scene in which she weeps. [1] She does not answer an "insignificant ant" [2], and holds her sons for something that belongs to her. [3] |
| Signature | This is the third eye, on her forehead. [4] It does not look at you, it shines on you, as the moon does: with it she casts the Infinite Tsukuyomi, a dream for everybody. [4] A slow wave goes through the three rings, from the inside to the outside, and moves the tomoe of each ring a little, one ring after the other. The light grows and goes with it. The lids take no part. |
| Turning | By itself: no. With its power: each ring a little, one after the other. At a key: yes, with the waves. |
| Habits | Looks over you and up, for a long time: her sons know her as somebody who often looks to the sky. [5] The movements are the longest and slowest of this pack. No human blink: now and then the lids go down very slowly and come up again, both in the same time. The last sentence is a choice. |
| A tap | An ant has touched her. For a while nothing happens. Then comes the wave, and it is not an answer to you. |
| A finger | Turns the pattern, very heavily, and it comes to rest slowly. A choice. |
| Shaking | Weakly: she does not notice it. Hard: the look does not move either. One wave goes through the rings, and everything is still. In the story she does not dodge, but changes the world around the others. [2] |
| Effects | The wave through the rings: most of the time. `Glow`: the light of the Infinite Tsukuyomi, slowly, seldom and alone. |
| Never | A quick blink, haste, curiosity, a glare, a fight. No `RingPush`: a push is a blow, and she does not strike with this eye. No `Blood`, no `Heartbeat`. |
| Not known | How the lids of the third eye move. |
| Not possible yet | The slow wave: `RingWave` is for eyes with a white, and is faster. Rings that turn one after the other. The tears of the one scene. An eye that does not fight. |

The drawing is also that of the Ten-Tails and of Madara at the end. The profile is that of Kaguya.

**Sources.** [1] [10 Ways Kaguya Is The Worst Naruto Villain](https://www.cbr.com/kaguya-worst-naruto-villain/), CBR. [2] Naruto: Shippuden, episode 459, as told in the [list of season 21](https://en.wikipedia.org/wiki/Naruto:_Shippuden_season_21). [3] [NARUTO -ナルト-の登場人物](https://ja.wikipedia.org/wiki/NARUTO_-%E3%83%8A%E3%83%AB%E3%83%88-%E3%81%AE%E7%99%BB%E5%A0%B4%E4%BA%BA%E7%89%A9), Japanese Wikipedia, on Ōtsutsuki Kaguya, also for the tears. [4] [10 Powers That Make Kaguya Otsutsuki An Absolute God](https://screenrant.com/naruto-kaguya-otsutsuki-powers/), Screen Rant. [5] Episode 461, in the same list as [2].

### Three ages of Sasuke

Many Uchiha have the eyes with one, two and three tomoe. Here they are one person who grows up: Sasuke at three ages, because the sources tell for each of these eyes when he got it. That they are his is a choice, decided by the coordinator of the pack. The boy is frightened, the second is alert and new to his eye, the third is angry and sure. The first sees a movement late, the second copies it, the third knows it before it comes.

### One tomoe (Sasuke as a boy), `one_tomoe`

| | |
| --- | --- |
| Who | Sasuke as a child, who looks up to his father and his brother. [1] The eye opens in the night in which his brother kills the family [2]: a "nightmarish new reality" for a boy who is "deeply scarred" by it. [1] He forgets that he ever had this eye. [2] He is frightened, the only one of the pack who is. |
| Signature | He sees more than he can bear. The lids go up, the iris becomes small and trembles, the single tomoe begins to turn, stops in fright, and then runs the rest of the way too fast. This is the weakest eye of the clan, with only a part of its power. [2] |
| Turning | By itself: no. With its power: once around, with the stop on the way. At a key: yes. |
| Habits | The lids are high. He looks to one side and the other, quickly and never long, and up, as a child looks at grown-up people, and back to you. Fast blinks, sometimes two in a row. A conclusion from [1]. |
| A tap | He startles: the lids fly up, and the look jumps to you. Only then comes the power. |
| A finger | Turns the pattern most easily of all, and it runs for long: one tomoe weighs little. A choice. |
| Shaking | Weakly: startles, and looks for what it was. Hard: dizzy. The look goes round in circles, the tomoe sways, and he needs some blinks until he finds you again. He does not fight. |
| Effects | `Turn` with the stop: most of the time. `Clench`, short: the fright. The glow that all eyes have now and then is weak here. |
| Never | A long stare, a glare, menace, contempt, lids half down. No `Negative`, no `Blood`. |
| Not known | How he blinks. |
| Not possible yet | A tomoe that sways while he is dizzy: his look goes round, and the pattern keeps still in it. A turn that stops on the way. `Clench` is not in the list of this pack. |

**Sources.** [1] [Birthday column on Sasuke, part 1](https://naruto-official.com/en/news/01_1856), the official site, beside chapters 220 to 225. [2] [All Eyes Of Sasuke Uchiha, Ranked](https://www.cbr.com/naruto-sasuke-uchiha-eyes-sharingan-rinnegan-ranked/), CBR.

### Two tomoe (Sasuke in his team), `two_tomoe`

| | |
| --- | --- |
| Who | Sasuke in Team Seven, who does not want to fall behind Naruto. [1] He gets this eye in the fight with Haku, when Naruto's life is in danger. [2] He is alert, and the eye is new to him. |
| Signature | He copies you. With this eye he reads the movements of Rock Lee and then uses them himself. [2] What you did last is repeated: after a tap he looks to the place that you touched and gives one short thrust back, and after a turn of the finger the pattern makes the same turn once more by itself. |
| Turning | By itself: no. With its power: as you turned it, or once around. At a key: yes. |
| Habits | He watches you closely. Short looks to one side and the other, always back to you, as if he learned something. Quick blinks, but none while he watches. The lids are level and open. A conclusion from [2]. |
| A tap | A short, sharp look to the place of the tap, and then the answer. |
| A finger | Turns the pattern, and he remembers how far. |
| Shaking | Weakly: follows exactly. Hard: he fights with quick jumps, one for each of your blows, and gets better while it lasts. Then one quick blink, and he watches you again. |
| Effects | The copy: most of the time. `Turn`: when there is nothing to copy. `Glow`: seldom. |
| Never | Fright, boredom, a tired lid, a long glare. No `Negative`, no `Blood`. |
| Not known | How he blinks. |
| Not possible yet | An effect that repeats what the finger did. A look to the place of a tap. |

**Sources.** [1] [Birthday column on Sasuke, part 1](https://naruto-official.com/en/news/01_1856), the official site, beside chapters 66 and 173. [2] [All Eyes Of Sasuke Uchiha, Ranked](https://www.cbr.com/naruto-sasuke-uchiha-eyes-sharingan-rinnegan-ranked/), CBR.

### Three tomoe (Sasuke when he leaves), `three_tomoe`

| | |
| --- | --- |
| Who | Sasuke at the Valley of the End, where he fights his closest friend in order to leave, "aiming to kill". [1] His anger at his brother has boiled over. [1] It is hot, and not yet the cold anger of his Mangekyo. He is sure of what he wants. |
| Signature | He knows it before you do it. With the third tomoe he follows movements that were too fast for him before. [2] The look jumps to a point and waits there, the lids narrow, and only then the three tomoe turn, fast and in full. The eye is always there already. |
| Turning | By itself: no. With its power: once around, fast and without a stop. At a key: yes. |
| Habits | He looks at you hard and straight, with the lids a little narrow. Few looks aside, fast and exact. Quick, whole blinks. A conclusion from [1] and [2]. |
| A tap | No surprise. The turn begins at once, as if he had waited for you. |
| A finger | Turns the pattern, neither easily nor heavily: this is the measure for all others. |
| Shaking | Weakly: the lids narrow. Hard: he strikes back, harder than the two younger ones and a little ahead of each blow, and glares after it. The glare is short: at the end he cannot deal the last blow. [1] |
| Effects | `Turn`: most of the time, his illusions are strong with this eye. [2] `Afterimage`: the movement that he has seen before it comes, seldom. `Glow`: seldom. |
| Never | Fright, wide lids, dizziness, a look that searches. No `Negative`, no `Blood`. |
| Not known | How he blinks. |
| Not possible yet | A look that is there before the blow: the watch knows a blow only when it comes. |

**Sources.** [1] [Birthday column on Sasuke, part 1](https://naruto-official.com/en/news/01_1856), the official site, beside chapters 146, 147 and 229 to 233. [2] [All Eyes Of Sasuke Uchiha, Ranked](https://www.cbr.com/naruto-sasuke-uchiha-eyes-sharingan-rinnegan-ranked/), CBR.

### Shin, `shin`

| | |
| --- | --- |
| Who | An experiment of Orochimaru who named himself Uchiha. He is obsessed with the name, above all with Itachi, and wants to bring back the Akatsuki. [1] He finds Sasuke not worthy of the name. [1] |
| Signature | He moves from afar what he has marked. [1] [2] The look stays on you, and beside it the pattern makes a hard jerk to one side and back, as if somebody else had pulled at it. |
| Turning | By itself: no. With its power: a jerk, no whole turn. At a key: yes. |
| Habits | Stares, and looks to several places one after the other, always in short stops, as if he checked his marks. Quick blinks, seldom. A conclusion from [1]. |
| A tap | He marks the place: a short look there, back to you, and then the jerk. |
| A finger | Turns the pattern. Nothing special, because nothing is known. |
| Shaking | Weakly: the look goes to his marks. Hard: he fights with hard, short jerks, and glares after it. |
| Effects | The jerk: most of the time. `Glow`: seldom. |
| Never | Calm like that of Itachi, whom he only wants to be. No `Negative`, no `Blood`: he has neither of the two powers. |
| Not known | How he blinks. |
| Not possible yet | A jerk of the pattern: `Turn` always goes once around. A look to the place of a tap. |

**Sources.** [1] Boruto, episodes 21 and 22, as told in the [list of episodes 1 to 52](https://en.wikipedia.org/wiki/Boruto:_Naruto_Next_Generations_episodes_1%E2%80%9352): "obsessed with the Uchiha name, in particular with Sasuke's brother, Itachi". [2] [7 Strongest Mangekyou Sharingan Users (& 7 Weakest)](https://www.cbr.com/naruto-strongest-weakest-mangekyo-sharingan-users/), CBR.

### Naka, Rai and Baru

Three Uchiha from the story that Itachi tells of Izanagi. One source could be opened that says anything about them [1], and it says little. So their habits have the [quiet values](../../characters/README.md#quiet-values), except for the glow of this pack, and nothing is made up beyond that. All three used Izanagi, which turns an illusion into what is real, and undoes what has happened; the eye that casts it is lost. [2] What differs is how each of them used it.

### Naka, `naka`

| | |
| --- | --- |
| Who | A close comrade of Naori who became obsessed with Izanagi and killed people of his own clan with it, until Naori caught him in Izanami. [1] |
| Signature | It did not happen. The pattern begins to turn, the lids shut once, and when they open the pattern stands as if nothing had been. He does it twice in a row: he cannot leave it alone. |
| Turning | By itself: no. With its power: begins, and is undone. At a key: yes. |
| Habits | Few, with the quiet values. |
| A tap | The power, without a stare before it. |
| A finger | Turns the pattern. Nothing special, because nothing is known. |
| Shaking | Weakly and hard: waits until it is over. The quiet value, because nothing is known. |
| Effects | Izanagi: most of the time. `Turn`, seldom. |
| Never | Patience: that is Naori's. No `Negative`, no `Blood`, no `Heartbeat`. |
| Not known | What his Mangekyo can do, how he blinks, and nearly everything else. |
| Not possible yet | A turn that is undone behind a blink. |

**Sources.** [1] [10 Weakest Uchiha in Naruto, Ranked](https://www.cbr.com/naruto-weakest-uchiha-clan-members-ranked-list/), CBR. [2] [The Uchiha Forbidden Jutsu Of Izanami and Izanagi, Explained](https://gamerant.com/naruto-uchiha-forbidden-jutsu-izanami-izanagi/), Game Rant.

### Rai, `rai`

| | |
| --- | --- |
| Who | He awakened his Mangekyo young, and his sword breaks the ground with one stroke. He became obsessed with power, and Baru killed him. [1] |
| Signature | It did not happen, for anybody. He could spread Izanagi over a whole battlefield. [1] The whole eye moves towards you, the lids shut once, and everything is as it was before: the look, the lids, the pattern. |
| Turning | By itself: no. With its power: no. At a key: yes. |
| Habits | Few, with the quiet values. |
| A tap | A short stare, then the power. |
| A finger | Turns the pattern. Nothing special, because nothing is known. |
| Shaking | Weakly: waits. Hard: fights with few, heavy jumps. A conclusion from the stroke of his sword. |
| Effects | Izanagi: most of the time. `Glow`, seldom: his obsession with power. |
| Never | Haste. No `Negative`, no `Blood`, no `Heartbeat`. |
| Not known | What his Mangekyo can do, how he blinks, and nearly everything else. |
| Not possible yet | A whole picture that goes back to what it was behind a blink. |

**Sources.** [1] [10 Weakest Uchiha in Naruto, Ranked](https://www.cbr.com/naruto-weakest-uchiha-clan-members-ranked-list/), CBR. [2] [The Uchiha Forbidden Jutsu Of Izanami and Izanagi, Explained](https://gamerant.com/naruto-uchiha-forbidden-jutsu-izanami-izanagi/), Game Rant.

### Baru, `baru`

| | |
| --- | --- |
| Who | He awakened his Mangekyo young, challenged Rai for the lead of the clan, and killed him with the help of Izanagi. His own people killed him soon after that. [1] |
| Signature | He uses it once, at the right moment. For a long time nothing happens after the tap; then the lids shut once, and the eye stands where it was before you touched it. |
| Turning | By itself: no. With its power: no. At a key: yes. |
| Habits | Few, with the quiet values. |
| A tap | A long pause, then the power. |
| A finger | Turns the pattern. Nothing special, because nothing is known. |
| Shaking | Weakly and hard: waits until it is over. The quiet value, because nothing is known. |
| Effects | Izanagi: most of the time. `Afterimage`, seldom: a choice. |
| Never | The same power twice in a row. No `Negative`, no `Blood`, no `Heartbeat`. |
| Not known | What his Mangekyo can do, how he blinks, and nearly everything else. |
| Not possible yet | An eye that goes back to what it was before a tap. |

**Sources.** [1] [10 Weakest Uchiha in Naruto, Ranked](https://www.cbr.com/naruto-weakest-uchiha-clan-members-ranked-list/), CBR. [2] [The Uchiha Forbidden Jutsu Of Izanami and Izanagi, Explained](https://gamerant.com/naruto-uchiha-forbidden-jutsu-izanami-izanagi/), Game Rant.

### Nanashi, `nanashi`

| | |
| --- | --- |
| Who | A girl of the Era of Warring States, also called Hikari Uchiha. She is only in a game. [1] [2] Others used her as a weapon, she was sealed away for a hundred years, and woke with hatred of the shinobi, but was never truly evil: Boruto wins her over. [1] |
| Signature | Yachihoko: she takes a memory from you and puts an order in its place. [1] The look holds you, the pattern turns slowly once, and when it is done the eye looks at you as if for the first time. |
| Turning | By itself: no. With its power: once around, slowly. At a key: yes. |
| Habits | Guarded. Rests on you from under lids that are a little lowered, and looks away when you have looked for long. Ordinary blinks. With time the lids rise. A conclusion from [1]. |
| A tap | A short, distrustful look, then the power. |
| A finger | Turns the pattern. Nothing special, because nothing is known. |
| Shaking | Weakly: the lids narrow. Hard: she fights, and closes her eyes for a moment after it: her power strains them. [1] |
| Effects | `Turn`, slowly: most of the time. `Negative`: her Tsukuyomi [1], seldom. `Glow`: seldom. |
| Never | Pleasure in a fight, contempt. No `Heartbeat`. No `Blood`, though she has Amaterasu [1]: no source says that she bleeds. |
| Not known | How she blinks. |
| Not possible yet | Lids that rise as the watch is worn. |

**Sources.** [1] [Naruto Officially Unveils New Member Of The Uchiha Clan](https://gamerant.com/naruto-new-member-uchiha-clan/), Game Rant, which calls her "non-canon". [2] [Naruto Introduces Another Uchiha Powerhouse, Hikari](https://comicbook.com/anime/news/naruto-boruto-who-is-nanashi-hikari-uchiha-powers-explained/), ComicBook.com.

### Momoshiki (gold), `momoshiki_gold`

| | |
| --- | --- |
| Who | Momoshiki after he has swallowed Kinshiki. He is stronger, one more Rinnegan stands on his forehead [1], and he fights Naruto and Sasuke at the same time. [2] |
| Signature | He gives back. What the red eye has taken comes out again, many times stronger. [3] The rings are pushed out in one stroke, and the light of the whole eye goes out with them. Nothing is drawn in before it. |
| Turning | By itself: no. With its power: no. At a key: no, by waves. Nobody could see a turn: the rings are the same all around. |
| Habits | As those of the red eye, but he looks down on you now: the lids are a little lower, and the look rests longer. A conclusion from [2]. |
| A tap | The answer comes at once and is greater than the tap. |
| A finger | The rings do not turn: they are the same all around. Nothing happens while the finger is there. When it has gone he uses his power: he gives back. A choice. |
| Shaking | Weakly: takes no notice. Hard: gives each blow back, with a push of the rings for each. |
| Effects | `RingPush`: most of the time. `Glow`: seldom, and stronger than that of the red eye. |
| Never | Fright, tiredness, a look that searches. No `Negative`, no `Blood`. |
| Not known | How he blinks. Which of his eyes the drawing is, the one on the forehead or those in the palms: both are yellow. |
| Not possible yet | A push of the rings without the drawing in before it. |

**Sources.** [1] [List of Naruto characters](https://en.wikipedia.org/wiki/List_of_Naruto_characters), Wikipedia. [2] [The 10 Best Villains From The Naruto Movies, Ranked](https://www.cbr.com/naruto-best-movie-villains-ranked/), CBR. [3] [The Overpowered Blue Rinnegan, Explained](https://gamerant.com/naruto-overpowered-blue-rinnegan-explained/), Game Rant: the yellow Rinnegan "far surpassed even" the red one.

### Urashiki (blue), `urashiki_blue`

| | |
| --- | --- |
| Who | Urashiki when it becomes serious. He went back to the time in which Naruto was a boy, to take his power there. [1] He still plays, but he does not lose. |
| Signature | Time runs back. With the blue eye he manipulates time, "and with it, the future itself". [2] The last movement of the eye plays backwards: the look goes the way back, the lids shut and open the other way round, the pattern turns back. Then the same moment comes once more, and this time it goes otherwise. |
| Turning | By itself: no. With its power: no whole turn. At a key: no, by waves. Nobody could see a turn: the rings are the same all around. |
| Habits | As those of his red eye, but with fewer looks, and he waits: he already knows what you will do. [3] The lids are not bored any more. |
| A tap | He lets it happen, and then he undoes it: the lids and the look go the way back. |
| A finger | The rings do not turn: they are the same all around. His look is at the finger at once and goes with it, and he blinks when it has gone. A choice, made from [3]. |
| Shaking | Weakly: he waits. Hard: he fights, and afterwards the last jump runs back once. |
| Effects | The way back: most of the time. `RingPush`: seldom. `Glow`: seldom. |
| Never | Fright, weariness. No `Negative`, no `Blood`. |
| Not known | How he blinks. |
| Not possible yet | The way back: the life does not remember its last movement. |

**Sources.** [1] [Boruto Made Naruto's Ultimate Villains Much Stronger With One Broken Power](https://screenrant.com/boruto-made-otsutsuki-stronger-karasuki-time-travel-broken-power/), Screen Rant: for the journey he used a tool, the Karasuki. [2] [The Overpowered Blue Rinnegan, Explained](https://gamerant.com/naruto-overpowered-blue-rinnegan-explained/), Game Rant. [3] Boruto, episode 135, as told in the [list of episodes 105 to 156](https://en.wikipedia.org/wiki/Boruto:_Naruto_Next_Generations_episodes_105%E2%80%93156): a "trick that enables him to see into the future".

## Made by

Yunho Ding. MIT licence. The shapes of some eyes come from drawings on Wikimedia Commons under CC BY-SA 3.0: [CREDITS.md](../../CREDITS.md) names them and their authors.
