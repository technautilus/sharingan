# The characters of the eye

A character is how the eye behaves: how often it blinks and how, where it looks when nobody touches it, how it takes a tap, and what it does under a finger and when the watch is shaken. It changes nothing in the eyes themselves, and nothing in what the keys do. One character is built into the firmware, or one for each eye.

| Name | What it is like | Shuts, in a minute | Looks aside, in a minute | Made by |
| --- | --- | --- | --- | --- |
| `uchiha` | **The one that the watch has**, for 5 of its eyes. It rests on you, calm and sure of itself, and now and then does something sudden. | 11 times | 7 times | Yunho Ding |
| `restless` | The example: it blinks often, glances about, and never rests on you for long. | 19 times | 19 times | Yunho Ding |
| `still` | The example of one that says only what it changes: it rests on you and hardly moves. | 10 times | 1 time | Yunho Ding, with Claude |
| [`plain`](#plain) | Nobody's: what an eye has whose pack gives it no character. It rests on you and blinks, now fast and now slow, and has no trait, no mood and no effect. | 12 times | 3 times | Yunho Ding, with Claude |
| [`sleepy`](#sleepy) | Its lids sink again and again, and it has to be woken. | 4 times, slowly, and 10 times half way | 5 times, slowly | Yunho Ding, with Claude |
| [`veteran`](#veteran) | It is on you and does not let go. | 7 times, fast | 3 times | Yunho Ding, with Claude |
| [`curious`](#curious) | It has to look at everything. | 15 times, and 12 times half way | 17 times | Yunho Ding, with Claude |

The numbers are means of eighty minutes in which nobody touches the eye. Chance decides, so no two minutes are the same. `gaze_preview count` counts them: see [Make a character](../README.md#make-a-character).

Four are the habits of characters of Bleach: `ulquiorra`, whom nothing moves, comes with the pack [`espada`](../packs/espada/README.md), and `hollow_ichigo`, who has no rest, with the pack [`hollow`](../packs/hollow/README.md). Two are for single eyes and say only what they change: `ulquiorra_segunda`, whose look stays on you while his lids sink and come back, and `grimmjow`, who lies still and then jumps.

![One plain yellow eye four times, side by side, each with one of the four characters](../../../../docs/images/characters-bleach.gif)

*From the left: `ulquiorra`, `ulquiorra_segunda`, `hollow_ichigo` and `grimmjow`, all in one and the same plain eye. All four are tapped when the clock in the corner says 24 seconds.*

Four are the people of the pack [`byakugan`](../packs/byakugan/README.md): [`hinata`, `neji`, `toneri` and `boruto`](#hinata-neji-toneri-and-boruto). An older one, `hyuga`, was for all eyes of that pack: calm, with a long gaze and a sudden stare, and it hardly ever looks aside. No pack names it now.

`naruto`, who never rests, comes with [the pack of its name](../packs/naruto/README.md). Its other three eyes have characters of their own: `kyuubi`, `sennin` and `rikudo_sennin`. See [The four of Naruto](#the-four-of-naruto).

`orochimaru`, a snake that waits and enjoys it, comes with [the pack of its name](../packs/orochimaru/README.md): he shuts 2 times in a minute, slowly, hardly looks aside, and smiles a little now and then. So does `sakura`, open and worried about others: she shuts 15 times and looks aside 12 times, and now and then she is worried and then relieved.

`gaara`, who does not sleep, comes with [his pack](../packs/gaara/README.md): he never blinks, his lids never sink, and now and then he looks up at the moon.

`hawk`, who sits on you without a blink for a long time, blinks very fast, and now and then follows with his eyes something that you do not see, comes with the pack [`grandline`](../packs/grandline/README.md). So does `imu`, for single eyes: slow, whole blinks, a look that sweeps to the side and back every ten to fifteen seconds, now and then it comes a little nearer, or looks down at somebody who kneels.

Four come with the pack [`kimetsu`](../packs/kimetsu/README.md), one for each of its eyes: `tanjiro`, who rests on you and comes back to you after every glance; `nezuko`, who drifts off, blinks slowly and often only half, is torn awake by a tap, and is rocked to sleep when the watch is shaken weakly; `rengoku`, who looks straight ahead, jumps far aside and back, fights at the lightest shaking and beams when it is over; and `muzan`, who looks past you and comes back to you like a clock, is not moved by shaking, and shuts the eye when it is hard.

`makima`, who rests on you without end, blinks seldom and slowly, and is moved by neither a tap nor shaking, comes with the pack [`chainsaw`](../packs/chainsaw/README.md).

These five say what the power costs an eye in four equal lines: they are no Uchiha, and pay the same whatever kind the table takes their eye for.

<img src="../../../../docs/images/character-kimetsu-chainsaw.gif" width="775" alt="Five eyes side by side. Tapped, the first opens wide, the lids of the second fly up, the third shines, the fourth narrows its lids and the fifth does not move">

*From the left `tanjiro`, `nezuko`, `rengoku`, `muzan` and `makima`, each in its own eye, at the same seconds and at real speed. The bar below is white while the eyes are tapped. The light after the tap is the effect of their packs, not a trait of these characters.*

<img src="../../../../docs/images/character-kimetsu-chainsaw-shaken.gif" width="775" alt="The same five eyes, shaken weakly above and hard below. Above, the first fights with angry lids and the third beams after its fight, the lids of the second sink until it sleeps, and the last two do not move. Below, the first turns into a white eye with a dot for half a second, the second fights and then sleeps, the third fights, the fourth is shut, and the fifth does not move">

*The same five, shaken for as long as the bar is white: above at 0.9 g, as a hand does it that is not in earnest, below at 3 g. [Make a character](../README.md#make-a-character) says which answers there are.*

22 more are for single eyes of the pack `uchiha`: [see below](#for-the-eyes-of-the-pack-uchiha).

Each character is one file of numbers in this folder. What acts them out belongs to the engine: [`engine/model/life.h`](../engine/model/life.h).

## Whose habits

A character of this folder belongs to somebody, or was made as an example. For an eye of a series, do not choose the one that comes near: write one from [the profile](../packs/README.md#the-profile-of-an-eye) of that eye. [What suits whom](../../../../docs/DEVELOPMENT.md#what-suits-whom) says for fifteen kinds of people which lines to begin with.

### Quiet values

A number that a file leaves out is nobody's, and it is the quiet one: [`plain.h`](plain.h) says nothing at all. Such an eye rests on you, blinks and glances aside a little. A finger does not turn its pattern: the eye looks at it. It never loses interest, never stares or glows by itself, has no light in its glare and no effect, and it does not fight when the watch is shaken. So a habit that no source tells of is left out of the file, and the page of the pack lists it as open.

## Choose one

Name it when you build, here `sleepy`. Give that build a folder of its own, so that your usual build stays what it is:

```bash
idf.py -B build/sleepy -DIDF_TARGET=esp32s3 -DEYES_CHARACTER=sleepy build
idf.py -B build/sleepy -p PORT flash
```

The folder keeps the name until it is given another one, and `-DEYES_CHARACTER=` with nothing behind it takes it back. A [pack](../packs/README.md) can name a character too, with a style, the eyes and all else that a watch has.

[Make a character](../README.md#make-a-character) says how to make your own, and how to look at one without a watch. When you add one, give it a line in the table and a part of its own below.

The file of a pack has the numbers of its characters too. After a change in a character that a pack names, run `python3 tools/eyes/write_packs.py`, and commit the `pack.bin` that it writes: a test says when one is out of date.

## For single eyes

A [pack](../packs/README.md#a-character-for-single-eyes) has one character for its eyes, and may give single eyes another one: `#define EYES_CHARACTERS (still, sarada), (veteran, madara)`. Any character of this folder can be named there.

A file that is made for single eyes says only what it changes. [`still.h`](still.h) has five numbers and a list of one effect: the eye hardly ever looks aside, rests on you for longer, and makes smaller tiny jumps, and its power only glows. Its blinks and its fight are those of its pack. A number that such a file leaves out is that of the character of the pack; one that the pack leaves out too is nobody's, as in `plain`. Built alone, as `-DEYES_CHARACTER=still`, it is `plain`, more at rest.

## plain

<img src="../../../../docs/images/character-plain.gif" width="360" alt="Tanjiro's eye twice, tapped again and again. On the left its lid sinks, it glows, loses interest and shows a negative. On the right it rests, blinks and glances aside">

What an eye has that nobody has given a character: it rests on you, blinks now fast and now slowly, and glances aside now and then. It does not stare, tire, lose interest or glow, and a tap only makes it look at you. The file is empty, because these are the engine's own numbers.

The picture shows why. Both are Tanjiro's eye, tapped at the same times. On the left he has the character `uchiha`, as every eye had until it was given one of its own: he is bored, glares and turns the picture into its negative, and none of that is Tanjiro. On the right he has `plain`, which says nothing about him, until his own character is there.

## For the eyes of the pack `uchiha`

22 characters, each for one eye. Each file says only what differs from [`uchiha.h`](uchiha.h), and which effects are its own. In another pack, or built alone as `-DEYES_CHARACTER=itachi`, what a file leaves out is that of the other pack or nobody's, so it is not the same eye there.

18 of them say `Turns = true`: every Sharingan, and `kaguya`, `sasuke_rinnegan` and `urashiki`, whose rings carry tomoe. The rings of `nagato`, `momoshiki`, `momoshiki_gold` and `urashiki_blue` are the same all around, so nobody could see them turn. These four do not turn, and a finger does something else: `nagato` looks at it, late and slowly, and `urashiki_blue` at once. `momoshiki` draws the rings in, and `momoshiki_gold` uses his power when it has gone.

The pack [`uchiha`](../packs/uchiha/README.md) gives them to their eyes, and so does the watch as it comes. Its other 5 eyes have the character `uchiha`: too little is told of `naori`, `naka`, `rai` and `baru`, and nobody knows what the first Mangekyo of `madara` can do. None of the 22 is measured on a watch.

| Name | Eye | What it is like | Shuts, in a minute | Looks aside, in a minute | Its effects |
| --- | --- | --- | --- | --- | --- |
| `itachi` | `itachi` | Rests on you for long. A lid that sinks a little now and then. His lids do not move for his power, and only hard shaking moves him. | 6 times, slowly | Less than once | `Turn`; every second time `Negative` after it, seldom `Blood` |
| `sasuke_boy` | `one_tomoe` | Frightened: blinks fast and looks everywhere. A tap startles him, and so does the weakest shaking. Shaken hard, he gets dizzy. | 28 times, and 5 times half way | 16 times | `Turn`, `Glow` |
| `sasuke_team` | `two_tomoe` | Alert: quick blinks, short looks, always back to you. | 16 times, fast | 7 times | `Turn`, `Glow` |
| `sasuke_leaving` | `three_tomoe` | Angry and sure: a tap narrows his lids, and the power is there at once. | 13 times, fast | 2 times, far | `Turn`, `Afterimage`, `Glow` |
| `sasuke_eternal` | `sasuke_eternal` | Quiet and exact. A steady stare before the power, and few, exact jumps when he fights. | 9 times | 2 times | `Afterimage`, `Turn`; seldom `Blood` after them |
| `shisui` | `shisui` | Open and steady. A look aside is there and back in a tenth of a second or two. A tap is answered with one soft blink, and behind it begins his power, one very slow turn. | 13 times, softly | 3 times, very fast | `Turn`, `Afterimage` |
| `kakashi` | `obito_kakashi` | Distant: slow blinks, many of them only half, and a look that drifts away. Shaking does not reach him: hard blows only draw his pattern in a little, one by one. | 4 times, slowly, and 2 times half way | 4 times, slowly | `Afterimage`, `Turn` |
| `madara` | `madara_eternal` | Takes his time. For his power the lids rise slowly, and the eye comes nearer. After a fight he glows for long, and after weak shaking he only blinks. | 7 times, slowly | 2 times, slowly | `Glow`, `Turn` |
| `nagato` | `nagato` | Weary: hardly any movement, also when he is shaken. When hard shaking is over he pushes it away with one push of the rings. For a while after his power a tap finds none. | 4 times, slowly | Less than once, and for long | `RingPush`, `Glow` |
| `kaguya` | `kaguya` | Not human: looks over you and up, and now and then glides down to you for some seconds. The lids go down and come up slowly, and a tap is answered after about a second. Shaking does not reach her. | 3 times, very slowly | Looks up most of the time | `Glow` |
| `sasuke` | `sasuke` | A cold anger: rests on you only briefly and is back at once. A tap narrows his lids, and he holds you with them. | 17 times, half of them fast | 7 times, briefly | Every second time `Blood`; `Turn` |
| `izuna` | `izuna` | Does not trust you: keeps you in sight, and for his power the lids draw together to a slit for two seconds. | 7 times, fast | Once, briefly | `Turn`; seldom `Afterimage` |
| `indra` | `indra` | Alone: looks past you, up and to the side, and comes to you only for about a second. A tap brings him to you in one straight movement. | 7 times | Comes to you 2 times | `Turn`, slowly; seldom `Glow` |
| `fugaku` | `fugaku` | Stern: slow looks aside, and he does not strike back when he is shaken. What he shows is short. | 10 times | 2 times, slowly | `Afterimage`; very seldom `Glow` |
| `sarada` | `sarada` | What she feels comes first: a tap makes the lids go up and the pattern draw together. In a fight she comes back to you after nearly every second jump. | 16 times, rather fast | 5 times | `Turn`; seldom `Glow` |
| `shin` | `shin` | Obsessed: looks to place after place, always with short stops. | 12 times, fast | 9 times, briefly | `Afterimage`; seldom `Glow` |
| `nanashi` | `nanashi` | Guarded: the lids hang a little, and she looks away when you have looked for long. | 9 times, and once a little | 5 times | `Turn`, slowly; seldom `Negative` after it, or `Glow` |
| `sasuke_rinnegan` | `sasuke_rinnegan` | Changes places: a look aside is there with the next picture, without a way. After a tap nothing happens for half a second, and then he stands somewhere else. Shaken hard, he stands somewhere else at each blow. | 6 times, fast | Once | `RingPush` |
| `momoshiki` | `momoshiki` | Takes: at a tap the rings draw in and stay so, and the light comes after that. Under a finger they draw in too. Hard blows draw them in further and further, and then he glows. | 3 times | Hardly ever | `Glow` |
| `momoshiki_gold` | `momoshiki_gold` | Gives back: a tap is answered at once, a finger when it has gone, and each hard blow with a push of the rings. | 3 times, slowly | Hardly ever | `RingPush`; seldom `Glow` |
| `urashiki` | `urashiki` | Plays: looks everywhere, is bored, looks aside at a tap and is then suddenly close in front of you. Shaking is a game. | 10 times, and 5 times half way | 14 times | `RingPush`, `Glow` |
| `urashiki_blue` | `urashiki_blue` | Waits: he lets a tap happen and answers more than a second later. Under a finger his look is there at once. | 9 times, and twice half way | 2 times | `RingPush`; seldom `Glow` |

![Ten rows of nine pictures, one row for each eye in the order of the table, from the tap to the end of the power](../../../../docs/images/characters-uchiha.png)

*The first ten after a tap, in the order of the table, about six seconds from left to right.*

What the lids and the look do before the power and after it, for all 22:

| | Which |
| --- | --- |
| The power begins later than the tap | `madara` 0.5 to 0.9 s, `kaguya` 0.8 to 1.4 s, `urashiki_blue` 1.0 to 1.5 s, `sasuke_rinnegan` 0.4 to 0.6 s |
| A blink before the power every time | `shisui`, softly |
| A look aside before it every time | `urashiki`, `sasuke_rinnegan` |
| Neither of the two | All others, but for `sasuke_team`, who looks aside in one use of four, and `shin`, who blinks or looks aside so often |
| A blink after it every time | `sasuke`, `kakashi` |
| None that belongs to it | `itachi`, `kaguya`, `momoshiki`, `momoshiki_gold` |
| The upper lid hangs | `kakashi`, about half down, also while he uses his power. `madara` nearly as much: it rises for his power and stays up for three seconds. A little: `nanashi`, `izuna`, `momoshiki_gold`, `sasuke_leaving`, `fugaku`, `sasuke` |
| It stays there at a tap | `kakashi`, `sasuke`, `sasuke_leaving`, `izuna`, `fugaku`, `momoshiki_gold`, also with the power. `nanashi`, until her power begins. That of `izuna` stays there in a fight too |

[The profiles of the pack](../packs/uchiha/README.md) say why each of them is like that, with the sources. What the files cannot say yet:

- **The power of its own.** Kamui is a change between two eyes and not an effect, so `kakashi` has `Afterimage` and `Turn` in its place. Shisui turns once around instead of half a step of his star. Kaguya has no wave through the rings, and Madara no heavy push.
- **The place of a tap.** `sasuke_team` and `shin` are to look to where the finger was. An eye knows only that it was tapped.
- **The powers of the twelve others.** A jerk of the pattern, a scene that plays backwards, lids that stay narrow after the power, and rings that are only pushed out: no effect does it yet. Amenotejikara, the change of places of `sasuke_rinnegan`, is in his looks and not an effect. Sarada has `Turn` in place of `Clench`, which this pack does not build.

## sleepy

<img src="../../../../docs/images/character-sleepy.gif" width="220" alt="The upper lid sinks half over the pupil, hangs there and comes up slowly, while the look drifts aside">

The upper lid sinks over half of the eye, hangs there for a moment and comes up slowly; now and then the eye shuts, as if it had dropped off, and stays shut for a second. The look drifts away and takes its time to come back. Tap it, and it uses its power like every eye, but it may need a long blink first, is slower about it, and is tired afterwards.

## veteran

<img src="../../../../docs/images/character-veteran.gif" width="220" alt="The eye looks straight out and hardly moves, checks a corner in an instant, and narrows its lids to a glare with a faint light">

It looks at you and hardly moves, often for ten seconds at a time, and its blinks are so fast that you may miss them. Now and then it checks a corner, all the way and back at once, or narrows at you, sometimes with a light in the eye. It never tears its lids open, not for its power either; and when you stop shaking the watch, it glares at you for longer than the others, and brighter.

## curious

<img src="../../../../docs/images/character-curious.gif" width="220" alt="The eye glances to one side and the other, near and far, and blinks now fast, now only half way">

It peeks to the left and to the right, near or as far as the corner, for an instant or for longer, and it is not still while it looks at you either. Its blinks are fast, slow, half or double. A tap surprises it: nearly every second time its lids fly up, the widest in the eyes with tomoe.

## The four of Naruto

![The same blue eye four times, with the characters naruto, kyuubi, sennin and rikudo_sennin](../packs/naruto/characters.gif)

The pack [`naruto`](../packs/naruto/README.md) has one person in four states, and each state behaves in its own way. [Their profiles](../packs/naruto/README.md#profiles) say why, with the sources.

| Name | What it is like | Shuts, in a minute | Looks aside, in a minute | Its gesture, in a minute |
| --- | --- | --- | --- | --- |
| `naruto` | He never rests, and is glad of a tap: his lids fly open. Shaken, he gets dizzy, and laughs when it is over. | 25 times, fast | 12 times | `Cheer`, 2 times |
| `kyuubi` | Rage held back. His look never leaves you, his iris trembles all the time, and now and then it draws tight. A finger does not move him. | 8 times, fast | never | `Sneer`, 1 to 2 times |
| `sennin` | Nothing about him is fast. His look glides a little way and back. Weak shaking does not reach him, hard shaking breaks his stillness. A finger does not move him. | 6 times, slowly | 6 to 7 times, a little way, gliding | `DeepBreath`, 1 to 2 times |
| `rikudo_sennin` | Calm and certain. His look jumps far aside, holds the point, and jumps back. No shaking moves him. | 10 times, evenly | 9 times, always as his gesture | `Notice`, 9 times |

The iris of `kyuubi` trembles with the tiny jumps that every look has: `TinyJump` is smaller than that of others, and `TinyFrom` and `TinyTo` bring six or seven of them in a second. He has 0 for `SideFrom` and `SideTo`, so not even the look around after the first blink is seen. `sennin` glides because `JumpLeast` is 0.8 s: every way of his look takes so long, however short it is. That `rikudo_sennin` looks up and aside, and never down, is said by his [style](../styles/rikudo_sennin.h), with 0 for `LookDown`, and by his gesture. The four [gestures](../README.md#gestures) were made for them: [what they look like](../packs/naruto/README.md).

## hinata, neji, toneri and boruto

Four people, each with a character and a style of their own. The [page of their pack](../packs/byakugan/README.md#profiles) says who they are, with the sources. The means of eighty minutes, in a minute:

| | `hinata` | `neji` | `toneri` | `boruto` |
| --- | --- | --- | --- | --- |
| Shuts | 11 times, softly | 8 times, fast and always alike | 8 to 9 times, slowly | 8 times, heavily |
| Looks away | 10 times, always down | never | never | 4 to 5 times, to one side, for two seconds |
| Comes nearer by itself | never | 2 times | 3 to 4 times, with lids that open slowly | only a little, with its gesture |
| Lights up by itself | never | never | 3 to 4 times | 2 times |
| Its gesture | `ShySmile`, once: looks down with worry, then smiles a little | `Verdict`, once: the lids go cold | `Pang`, every second minute: the lids press twice | `Discern`, once or twice: narrows and studies you |
| Is on you without a blink, at most | 5.6 s, when it smiles | 16 s | 11 s | 12 s |
| After a tap | flits aside, slips down, then holds your look for 7 s or more | hardly moves | opens slowly | narrows, and is bright at once |
| Around its power | aside before it, a blink after it | nothing | nothing | a blink after it |
| Its effects | `SoftBeats` | `Farsight` | `Tide`, one time in four `Glow` | `Omen`, one time in three `Glow` |
| Shaken weakly | gets dizzy, then looks at you for four seconds | nothing | nothing | is wide awake |
| Shaken hard | the same | short, exact jumps under cold lids, then a glare | falls to the slit, without a light | the same |
| Under a finger | is pushed a little aside | nothing | is pushed away, and comes back slowly | looks at it exactly |

They are made for the styles of that pack. How far a lid sinks and a look goes is said there.

---

The pictures of `sleepy`, `veteran` and `curious` show the eye with three tomoe, left alone, at real speed. They are not filmed: the preview tool draws them with the code of the watch. The shape of the tomoe is from a drawing under CC BY-SA 3.0, and so are these pictures. The shapes in the picture of the ten characters have the licences that are named for each eye: see [CREDITS.md](../CREDITS.md).
