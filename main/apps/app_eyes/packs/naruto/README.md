# naruto: the four eyes of Naruto Uzumaki

![A clear blue eye blinks and looks around; after a tap its lower lid is pushed up in a grin, then both lids fly open, and at a key its round pupil becomes an upright slit in a red iris, which then opens with angry lids](preview.gif)

The hero of the story that the eyes of the watch come from has no Sharingan, but he has four eyes all the same. The right key goes from one to the next, as he got them. In the preview the eye is tapped, and then the key is pressed.

![The four eyes, one in a row: at rest, shut, half covered by the lid, under a finger, at which only the first and the last look, and in the middle of their signature, where the blue one grins](eyes.png)

| | What you see |
| --- | --- |
| [`naruto`](../../../../../tools/eyes/patterns/naruto.py) | **His own.** Clear blue in two flat tones, a round pupil, and one tall light at its left. A heavy black bow lies over it, whose outer end sinks to a point. |
| [`kyuubi`](../../../../../tools/eyes/patterns/kyuubi.py) | **The Nine-Tails breaks out in him.** Red, with the upright slit of a fox. His skin is red with the light of its chakra. Black rims run all around the eye, heavy above and below, and pointed at both corners. It is the one that its power tires. |
| [`sennin`](../../../../../tools/eyes/patterns/sennin.py) | **Sage Mode.** Golden, with the short lying bar of a toad's eye, round at its ends. The paint of the toads lies around its outer half, orange to the rim of the screen, his lids are narrower, so that the upper one hides the top fifth of the iris, and his outline is the heaviest of the four. |
| [`rikudo_sennin`](../../../../../tools/eyes/patterns/rikudo_sennin.py) | **Six Paths Sage Mode.** Bright yellow. The slit of the fox lies across the bar of the toad, and they make a cross whose arms thin to their ends. His lids stand open, clear of the iris. His face has no paint, and is light beside his bright cloak. The outline of the eye is a greyish brown, not black: broad above, and thin below. |

Each eye is Naruto in another state, and each behaves so:

| | Left alone | Tapped | Shaken |
| --- | --- | --- | --- |
| `naruto` | Never rests: he blinks fast, looks about and right back at you, and stares with his eyes wide open. Now and then he laughs at you with shut lids, and grins. | He grins: the lower lid is pushed up for a second, over half of the pupil. Then he means it: the lids fly open, a little angry, and he is nearer and does not blink. Now and then the chakra wells up in three waves instead. | Gets dizzy: his look swims, and then a black spiral turns in the iris. Hard: he is knocked out for a moment, with an X. When it is over the spiral slows down, he blinks it away, laughs, and is himself again. |
| `kyuubi` | His look never leaves you, and his lids are angry by a half. His iris trembles, and now and then it draws tight for a moment. He seldom blinks, and fast. Now and then the lower lid creeps up: he sneers. | The lids narrow and get angry, the iris shrinks and trembles, harder and harder. Then it breaks open, the lids are torn apart, and at the height everything stops. Now and then it thumps like a heart instead. Afterwards he is tired. | A little is enough. He fights with wholly angry lids, and then glares at you for a long time. |
| `sennin` | Nothing is fast. His look glides a little way and glides back, and he blinks slowly. Now and then he takes a deep breath: the lid sinks half way, and rises. | He gathers: for more than two seconds nothing moves but the bar, which draws together evenly. Then the lids open once, wide and slowly, the iris comes nearer in one wave, and all of it sinks back. | Weakly: nothing. Hard: he loses his stillness, but nothing gets fast: with worried lids that sink he rolls his look far aside, and there the lids fly open. Then he takes a deep breath, and is still again. |
| `rikudo_sennin` | Open lids and even blinks. His look jumps far aside and up, the lids narrow a little while it holds the place, and it jumps back. | He has sensed something: the look is up and aside at once, stays there for a second while the lid sinks a little, and is back on you. Then the lids are wider than at rest, and the chakra wells up once, evenly. | Nothing, weakly or hard. When it is over he blinks. After hard shaking he looks aside once instead, to something that he has sensed. |

![The same blue eye four times, side by side, with the four characters: the first looks about, the second trembles, shrinks and breaks open, the third glides and gathers, the fourth looks far aside and up and is back](characters.gif)

*The same eye with the four characters, so that nothing but the behaviour and the opening of the lids tells them apart: Naruto, the Kyuubi, Sage Mode, Six Paths Sage Mode. All four are tapped at the same moment.*

![Four eyes, and nobody touches them: the blue one blinks, laughs with shut lids and grins; the lower lid of the red one creeps up and lets go; the upper lid of the golden one sinks half way and rises; the yellow one looks up and aside, and is back](gestures.gif)

*What each of them does by itself, now and then: [`Cheer`](../../effects/README.md#cheer), [`Sneer`](../../effects/README.md#sneer), [`DeepBreath`](../../effects/README.md#deep_breath) and [`Notice`](../../effects/README.md#notice). No two of them are alike, and none is a use of the power.*

![The four eyes shaken weakly above and hard below: a spiral, and below also an X, in the blue eye, which laughs when it is over; the red one darts about with angry lids and glares; the golden one is still above and rolls its look far aside below, with lids a little worried, and then takes a deep breath; the yellow one stays still, and after hard shaking looks up and aside once](shaken.gif)

*The four eyes shaken for as long as the bar is white: above at 1.5 g, below at 3 g.*

The pattern never turns, also not under a finger, because a slit has to stand and a bar has to lie: the eye looks at the finger.

**A key** does not spin the eye. The pupil flows from its old form into the new one where it stands, and the new colour runs out from the middle.

![The pupil goes from round to a slit, to a bar, to a cross and back to round, and the iris from blue to red, gold, yellow and blue](../../../../../docs/images/changes/new_pupil.gif)

## Profiles

Who each eye is, and how it should behave. What the engine can do today, [the characters](#what-it-names) do. The last line of each profile says what is missing, and [What the lids and the look should do](#what-the-lids-and-the-look-should-do) puts it into numbers. The sources were opened on 27 December 2026. Each statement names the chapter or the episode that it comes from, as the source behind it gives it. [1] and [4] to [11], the Narutopedia, are only the pointers to these: the texts of these pages were opened, the chapters and episodes were not. Where a line is a conclusion or a choice of the maker, it says so.

How far the lids may smile, frown or look worried is a judgement of taste, made on the drawings and not taken from a source. It is that of the art director, and so are the tells at rest and the course of the signatures of the last three eyes.

### Naruto, `naruto`

| | |
| --- | --- |
| Who | Naruto Uzumaki himself, without a borrowed power: "boisterous, exuberant, and unorthodox" (chapter 648, page 5 [1]), "carefree, optimistic, and boisterous" [2]. He wants to be noticed (chapter 4, page 6 [1]), and he never goes back on his word (chapter 103, page 3 [1]). |
| Signature | The grin, then the firm look. The eye smiles with all of its lower lid for a second; then the lids fly open, angry by 0.4 at most, and it looks straight at you and does not blink. It stands for the two things he is known by: he is cheerful, and he does not give up. The order is that of [the issue](https://github.com/yunho7687/irisling/issues/9); that the lower lid comes up is a choice, because the watch shows only the eye: on the poster he grins with his whole mouth, and his eyes stay wide open. [12] |
| Turning | By itself: no. With its power: no. At a key: no, the pupil changes where it stands. |
| Habits | Never still. Fast blinks, the lids wide open, many glances aside, and at once back to you, because he wants to be seen. No look is held for long but the firm one. A conclusion from "hyperactive" [2] and from the pranks he plays to be noticed (chapter 4, page 6 [1]). Two or three times in a minute at most he does something to be noticed: he blinks, laughs with shut lids, and grins (`Cheer`). That his eyes shut at times, which makes him look like a fox, and that he grins when he thinks of a prank, is said by TV Tropes. [16] That the two come together, and how often, is a choice. His lids may smile up to the shut, laughing bow, and look angry or worried by a half. |
| A tap | He is pleased: the eye flies open, then comes the grin. |
| A finger | Does not turn him, for his light has to stay where it is. He looks at the finger. A choice of the maker. |
| Shaking | Weakly: he is dizzy. His look swims, and when it goes on a spiral turns in his eye. Hard: he is knocked out for a moment, with an X, and it can happen again. Then he blinks it away, laughs, and is there again. That he gets dizzy, the spiral, the X and the laugh after it are a choice: no scene that shows them in his eyes was found. That he is soon himself again is a conclusion: he never goes back on his word (chapter 103, page 3 [1]), and has "extreme longevity, stamina, and vitality" (chapter 579, page 12 [1]). |
| Effects | `Grin`: his signature, three times in four. `ChakraSurge`: the great strength of his own body (chapter 579, page 12 [1]). |
| Never | A cold or a bored look, a slow and heavy blink, a slit, red, a light in the glare. |
| Not known | How he blinks. Whether his eyes close in the grin itself: on the poster [12] and in the picture of the official site [3] they are open. So they stay open in the answer to a tap, and shut only in the laugh that he does by himself. A scene in which he is dizzy. |
| Skin and line | The skin has a light and warm tone, as in the still [12]. The line is nearly black: a heavy bow above, and a line a third as wide below. |
| Not possible yet | A smile at rest, by 0.15: an effect can let the lids smile, and the rest cannot. |

**Sources.** [1] [Naruto Uzumaki](https://naruto.fandom.com/wiki/Naruto_Uzumaki), as a pointer to the chapters 4, 103, 579 and 648. [2] [Naruto Uzumaki on Wikipedia](https://en.wikipedia.org/wiki/Naruto_Uzumaki), with what critics wrote. [3] [The official site](https://naruto-official.com/en). [12] The poster of the anime, among the pictures of [an article at CBR](https://www.cbr.com/naruto-jinchuriki-forms-appearance/). [16] TV Tropes on [Naruto Uzumaki](https://tvtropes.org/pmwiki/pmwiki.php/Characters/NarutoNarutoUzumaki) and on the [Cheshire Cat grin](https://tvtropes.org/pmwiki/pmwiki.php/Main/CheshireCatGrin). Only what a search showed of these two pages was read: the site did not let them be opened.

### Naruto with the Kyuubi, `kyuubi`

| | |
| --- | --- |
| Who | Naruto as a boy, when anger lets out the chakra of the Nine-Tails, before the two are friends: red eyes, slit pupils [4], as in the fight against Haku (episode 17, after chapters 28 to 30 [5]). It is still he, but he loses hold of himself, and more with every tail. [4] For the slit and for that the page names no chapter. |
| Signature | The rage breaks out, and he stops it. The iris shrinks and trembles for as long as he holds it back, and his lids get angrier until they are wholly angry; then it breaks open, wide and near; and at its height it stops dead for 0.6 s or longer, the lids torn open and still angry, and he looks at you. So it goes in two fights: he halts the blow when Haku's mask falls (episode 17 [5]), and he only scratches the forehead protector of Sasuke (episode 134, after chapters 232 to 234 [6]). |
| Turning | By itself: no. With its power: no. At a key: no. A slit stands. |
| Habits | A hunter's: his look never leaves you, not once. The iris trembles, and now and then it draws tight by itself for a moment, without coming nearer. He seldom blinks, and then fast. The lids are tense, never relaxed: angry by a half at rest, and wholly in a fight. Now and then the lower lid creeps up by a half and lets go, a sneer (`Sneer`): a choice of the art director. The look is a conclusion from "enraged", and from the plan of the animator to make him move like a beast. [2] |
| A tap | Provokes him. The iris shrinks at once and trembles; now and then it breaks out. |
| A finger | He does not let himself be turned. The slit stays upright and trembles under the finger, and his look stays on you. A choice of the maker. |
| Shaking | Weakly: the anger grows, the iris trembles. Hard: it breaks out, and he fights longer than all the others. Afterwards he is spent: heavy lids, slow blinks. After the fight with Sasuke his left hand no longer moves, and he lies unconscious (episode 134 [6]). |
| Effects | `Outbreak`: his signature, five times in six. `Heartbeat`: the beast that wakes. The chakra that breaks out can be seen around him (episode 17 [5]), and not in the eye, so he does not have `ChakraSurge`. Nothing follows an effect: he is spent. |
| Never | A laughing eye: his lower lid rises by a half at most, and that is a sneer. A worried look, a bored look, a calm slow blink before he is spent, the light of a Sharingan in the glare. His chakra is a cloak around him; no source says that the eye itself is a light, so no `Glow`. |
| Not known | How he blinks. Whether the slit narrows in a scene: no source that was opened says so. |
| Skin and line | He is a boy and has no fur. In the still of the fox cloak with one tail the red chakra lies over his face, and his skin is red with it: measured 192 to 206, 121 to 133, 95 to 116, and here 208, 124, 96. [13] In the fight against Sasuke, before the cloak is there, it is still the skin of his face. [13] The first was chosen, because so the eye is known at a glance. The rims go all around the eye in both, and are here the heaviest below of the four. The dark red of the four-tailed form does not fit this eye: there his eyes are white, without a slit. [13] |
| Not possible yet | A slit that narrows. At the break the lids are torn only half as wide as those of the others: the engine has one place for that and for the moment at rest in which his iris draws tight, and there they are to stay. |

**Sources.** [2] as above. [4] [Jinchūriki Forms](https://naruto.fandom.com/wiki/Jinch%C5%ABriki_Forms). [5] [*Naruto*, episode 17](https://naruto.fandom.com/wiki/White_Past:_Hidden_Ambition), against Haku. [6] [*Naruto*, episode 134](https://naruto.fandom.com/wiki/The_End_of_Tears), against Sasuke. [13] Stills in [the article of CBR](https://www.cbr.com/naruto-jinchuriki-forms-appearance/): the cloak with one tail, the fight against Sasuke before it, and the form with four tails.

### Sage Mode, `sennin`

| | |
| --- | --- |
| Who | Naruto as the pupil of the toads. To gather the energy of nature he "must remain absolutely still in order to be one with nature" (chapter 409, page 12 [7]). The restless boy has learned to sit. |
| Signature | The gathering. It begins at once: the look comes to the middle, and nothing else moves but the bar, which draws together slowly and evenly for two to three seconds. Then the eye opens once, wide and slowly, lets it go, and is calm again. It stands for the day that he sits on a board on top of a spire, without a movement, even through the rain, until Sage Mode is there (episode 156, after chapters 417 to 420 [8]). |
| Turning | By itself: no. With its power: no. At a key: no. A bar lies. |
| Habits | No jump at all. When his look moves, it glides a little way, slowly, and glides back. Slow, whole blinks. He is never a still picture for longer than about six seconds, because a watch on which nothing moves looks stopped; the stillness in which nothing moves belongs to the signature. Once or twice in a minute he takes a deep breath: the upper lid sinks half way, slowly, and rises (`DeepBreath`). The lids do not shut, as no source says that they do. A conclusion from the stillness: "The first challenge is 'Don't move'", and to take in the energy of nature takes a long time (episode 155 [17]). His lids are level: no smile, and no anger, also not in a fight. |
| A tap | Does not startle him. The eye stays as it is, and gathers; then comes the one opening. |
| A finger | Nothing gives way: the bar stays where it lies, for as long as the finger does. A conclusion from the stillness. |
| Shaking | Weakly: unmoved, as in the rain. Hard: he loses it. A bird lands on his shoulder, his concentration is gone and he falls (episode 156 [8]): the eye flies open, blinks fast, looks about, worried by a half, for a moment the boy again. It is the only worry in this pack. Then he gathers himself with a deep breath, and is still. Today he does not look about fast: each look takes most of a second, because his look has one speed for all that it does. The lids sink for it and fly open when it has arrived. |
| Effects | `Gather`: the bar draws together, and the one opening lets it go. It was made for this eye, because no other fits: `Heartbeat` is not for calm eyes, `ChakraSurge` comes in three waves, and no source speaks of a light in the eye. |
| Never | Restless looks, small jumps, quick or double blinks, trembling, rage, a glow, a stare that threatens. |
| Not known | How he blinks, and whether his eyes are open or shut while he gathers. |
| Skin and line | The orange is the paint around his eyes, "orange pigmentation around his yellow eyes" (chapter 418, page 6 [14]). In the still it is a patch around the outer half of the eye, and at the inner corner there is ordinary skin. [15] So it is here: it begins above the middle of the iris, is 0.56 radii of the iris high at the outer corner, and goes on to the rim of the screen, which cuts off the last part of it. In the still it ends 1.65 radii beyond the corner. The outline is the heaviest above, and grows below towards the outer corner, as in the still. [15] |

**Sources.** [7] [Sage Mode](https://naruto.fandom.com/wiki/Sage_Mode), as a pointer to chapter 409. [8] [*Naruto: Shippuden*, episode 156](https://naruto.fandom.com/wiki/Surpassing_the_Master), after chapters 417 to 420. [14] [Naruto Uzumaki](https://naruto.fandom.com/wiki/Naruto_Uzumaki), as a pointer to chapter 418. [15] [A still at CBR](https://static0.cbrimages.com/wordpress/wp-content/uploads/2020/09/Naruto-sage-mode-Cropped.jpg). [17] [The official page of episode 155](https://naruto-official.com/en/anime/naruto2/list/01_599), "The First Challenge".

### Six Paths Sage Mode, `rikudo_sennin`

| | |
| --- | --- |
| Who | Naruto after the Sage of Six Paths has entrusted him with his power: a mode for "those who have an iron faith and the will to never give up" (*Jin no Sho*, page 310 [9]). He is certain now, and does not stand alone: Sasuke appears beside him (episode 424, after chapters 673 and 674 [10]). That he is calm is a conclusion. |
| Signature | He notices what nobody sees. The look goes once, up and aside, to a place where there is nothing. It stays there for about a second while the lids narrow a little; then it is back on you, and the lids are a little wider than at rest. It stands for the shadows of Madara in an invisible world, which he can sense (chapter 674, pages 6 and 7 [9] [11]) and dodges (episode 424 [10]). |
| Turning | By itself: no. With its power: no. At a key: no. A cross stands. |
| Habits | Calm, but awake. The open lid is what tells him at rest. Whole, even blinks, neither fast nor heavy. When his look leaves you, it is always the signature: a jump to a far point, a hold, a jump back; never a glide, never to and fro. That is his gesture, `Notice`: his power without the light. The lids are firm, but not angry, also not with his power: no source that was opened shows anger when he senses something. A conclusion. |
| A tap | He has sensed it before it comes: no start. The eye is at once a little wider, and the power wells up evenly. |
| A finger | The cross stays upright, without an effort. He looks at the finger and back at you. A choice of the maker. |
| Shaking | Weakly: unmoved. Hard: unmoved too, with one short look aside to where he senses something. When the unseen blow of Madara comes, he deflects it (episode 424 [10]). Here he looks aside when the shaking is over. |
| Effects | `Sense`: his signature, and the only one. At its end the chakra of the Sage of Six Paths wells up in him (*Jin no Sho*, page 310 [9]), once and evenly, and not in the three waves of the first eye. |
| Never | Rage, a worried look, a laughing eye, trembling, a heartbeat, a start, a restless look, a tired eye, the long motionless gathering of the sage. The light is that of his cloak and not of the eye, so no `Glow`. |
| Not known | How he blinks. Which way he looks when he senses a shadow. |
| Skin and line | No paint: "there is no pigmentation around his eyes" (chapter 672, page 17 [9]). His skin is light beside his cloak, and the outline is a greyish brown, broad above and thin below. Both are measured from the still named below. |
| Not possible yet | The look aside while he is still being shaken: it comes when that is over. |

**He is not the sage of the third eye:** that one has to be still to gather his power and loses it when he is disturbed. This one has it, moves with it, and nothing disturbs him. In later stories the iris is orange; here it is yellow, as directly after he got the power. [9]

**Sources.** [9] [Six Paths Sage Mode](https://naruto.fandom.com/wiki/Six_Paths_Sage_Mode), as a pointer to page 310 of the data book *Jin no Sho*, to chapter 672, page 17, where the cross is, and to chapter 674, pages 6 and 7. [10] [*Naruto: Shippuden*, episode 424](https://naruto.fandom.com/wiki/To_Rise_Up), after chapters 673 and 674. [11] [Limbo: Border Jail](https://naruto.fandom.com/wiki/Limbo:_Border_Jail): Sasuke sees the shadows, Naruto senses them. The still that the eye is drawn after is the one of this mode at [CBR](https://www.cbr.com/naruto-nine-tails-chakra-mode-ranked/).

### What the lids and the look should do

Each signature has a part in the lids or in the look that none of the others has. What an effect can say today, the effects do: [`Grin`](../../effects/README.md#grin), [`Outbreak`](../../effects/README.md#outbreak), [`Gather`](../../effects/README.md#gather) and [`Sense`](../../effects/README.md#sense). What the eyes do by themselves, [`Cheer`](../../effects/README.md#cheer), [`Sneer`](../../effects/README.md#sneer), [`DeepBreath`](../../effects/README.md#deep_breath) and [`Notice`](../../effects/README.md#notice) do. What is left belongs to the character, or to the life of the eye, which slants the lids only at rest and while the watch is shaken. Smile is from 0 to 1, and beyond it the shut, laughing bow. Slant is from worried, -1, to angry, 1.

| | At rest | What the signature still lacks | Shaken |
| --- | --- | --- | --- |
| `naruto` | Smile 0.15, slant 0: the smile is not there. The laughing bow is, now and then, by itself. | Nothing. The laughing bow one time in five was a wish of the art director. It is a gesture now, because in the stills of his grin the eyes are open. | Dizzy, then a fast double blink, and the grin: all of it is there. The second blink is the laugh. |
| `kyuubi` | Slant 0.5, which is there. The iris draws tight for a moment, and the lids do not move. Now and then the smile is 0.5, as a sneer: this is there. | The slant is there: it goes to 1 while the iris shrinks, and 0.6 of it stays through the stop, because all of it would hide that the lid is torn open. Lids that are torn all the way open. | Slant 1, and it stays for the whole glare: this is there. |
| `sennin` | Level, smile 0. | Nothing: no blink before it or after it, which is there. | Weakly: nothing. Hard: the lids fly open and the slant is -0.5, which is there. Looks to two or three places, slowly and far. Two fast blinks are not there. Then he is level and still. Slant 0 in every fight. |
| `rikudo_sennin` | The upper lid high. Slant 0, smile 0. The lids narrow by a fifth when he looks aside, which is there. | Nothing. | Weakly: nothing. Hard: the look aside of the signature, once, which is there. |

## What is missing

The engine cannot draw these yet, so the four eyes are without them:

- **The marks on his cheeks**, the three lines at either side, which grow broader when the Nine-Tails breaks out in him. The screen shows only what lies close around the eye, and they lie further down.
- **The light.** In the anime a white light lies over the iris and the end of the pupil. Here a light can only lie inside a black pupil, so only the blue eye has one.
- **A lid with a corner.** The lids of the anime are nearly straight strokes that meet at an angle. Here a lid is one bow.

## What it names

| | |
| --- | --- |
| The shape of the eye | [`styles/naruto.h`](../../styles/naruto.h): measured from pictures of the anime. Large, open and nearly level, with an outer corner close to the iris, and an iris that touches both lids. The iris takes 44 % of the screen, against 42 % in the watch as it comes. The line along the lids is nearly black, and the skin that of his face. |
| What single eyes change | [`kyuubi`](../../styles/kyuubi.h): broad black rims, a skin red with the chakra, and lids that open only half as wide as those of the others. [`sennin`](../../styles/sennin.h): the lids, the line, and the orange around the outer half of the eye, on the skin of the pack. [`rikudo_sennin`](../../styles/rikudo_sennin.h): an upper lid that stands clear of the iris, a look aside that goes above the level, the line, the skin, and a lighter white, because that skin is nearly white itself. |
| Its characters | One for each eye: [`naruto`](../../characters/naruto.h), [`kyuubi`](../../characters/kyuubi.h), [`sennin`](../../characters/sennin.h) and [`rikudo_sennin`](../../characters/rikudo_sennin.h). [The page of the characters](../../characters/README.md#the-four-of-naruto) has their numbers. |
| What the power shows | Each eye has its own. `naruto`: `Grin`, and one time in four or so `ChakraSurge`. `kyuubi`: `Outbreak`, and one time in six or so `Heartbeat`. `sennin`: `Gather`. `rikudo_sennin`: `Sense`. [They](../../effects/README.md#grin) came with this pack, all but `Heartbeat`. |
| What each does by itself | `naruto`: `Cheer`. `kyuubi`: `Sneer`. `sennin`: `DeepBreath`. `rikudo_sennin`: `Notice`. [They](../../effects/README.md#cheer) came with this pack too. |
| How one eye turns into another | [`NewPupil`](../../changes/README.md#newpupil), for every two eyes. It came with this pack. |
| Its pace | `EYES_AT_30 Heavy`: the power, a fight and a light have 30 pictures a second, because the skin lights the whole screen. The calm eye has 59. |
| The eyes | `naruto, kyuubi, sennin, rikudo_sennin`. The watch begins with the first. |

## Build it

```bash
idf.py -B build/naruto -DIDF_TARGET=esp32s3 -DEYES_PACK=naruto build
idf.py -B build/naruto -p PORT flash
```

Without a watch, and as the preview above was made:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview --target gaze_preview_pack_naruto
build/eyes_preview/gaze_preview_pack_naruto film build/out.rgb naruto 14 2 1 -1 -1 0.6 7.6 4.2    # a tap after 4.2 s, a key after 7.6 s
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif                          # with ImageMagick
```

`preview.gif` is that film from 2.6 s to 13.4 s, with every second picture and 96 colours.

## Measured on the watch

**Measured** on 28 December 2026, at commit 1d02d90f, in one run of the measuring firmware on a C152. Not measured on a C152-V11. All of it ran at 59 pictures a second. No picture was late or torn in its 14 scenes. The heaviest took 17.91 ms, in Naruto's `ChakraSurge`. There, and in `Sense` of Six Paths Sage Mode, no room was left at all: with one step more of work, 0.25 ms, a picture would have been late. In `Gather` of the sage with his orange paint every picture could have borne 0.75 ms more, and in all other scenes 2 ms or more. 15,667 bytes of the fast memory were left, the largest piece 11,776 bytes, and no table lay outside it.

A pack should have half a millisecond at least. So its heavy scenes have 30 pictures a second since then (`EYES_AT_30`), and all else 59. In that way it is **not measured** yet.

Its cost sheet, `build/eyes_preview/eye_cost_pack_naruto`, says what is heavy:

| The largest in one picture | This pack | The watch as it comes |
| --- | --- | --- |
| Pixels filled with colour | 57,127 | 92,290 |
| Lit pixels | 170,580 | 89,071 |
| Rows with light in them | 466 | 299 |
| Strips sent in ten pictures | 246 | 205 |
| Pixels dimmed by the lids | 9,689 | 9,819 |
| Pixels of the line along the lids | 27,118 | 0 |
| Pixels of the skin | 161,569 | 0 |
| Pixels of the paint on it, with the sage | 23,959 | 0 |
| Pixels of the halo in the night | 12,670 | 13,664 |
| Outlines drawn | 6 | 30 |
| Fast memory for the tables | 137,040 bytes | 131,372 bytes |

The skin is what costs: the whole screen is lit in every calm picture. It has one tone to the rim, because one that fades asks for much more time. The heaviest scene in strips is `Grin` in the eye of Naruto himself, the largest halo is that of `ChakraSurge` in the same eye, and the longest line is that of the sage in `Gather`. The line is as wide as in the stills. [Measured, or not](../README.md#measured-or-not) says how one is asked.

**If the line is too slow on the watch,** make it narrower, and you need not ask: two thirds of these widths keep the look. Below half of them it is lost. If only one eye can keep its full width, let it be the sage.

| In radii of the iris | Now | Two thirds |
| --- | --- | --- |
| [`styles/naruto.h`](../../styles/naruto.h): `UpperLine`, `LowerLine` | 0.35, 0.12 | 0.24, 0.08 |
| [`styles/sennin.h`](../../styles/sennin.h): `UpperLine`, `LowerLineOut` | 0.40, 0.30 | 0.28, 0.20 |

The widths at the corners go down in the same proportion.

## In the list of the README

| Eye | Naruto | 火影忍者 | NARUTO -ナルト- |
| --- | --- | --- | --- |
| The pack | Naruto | 鸣人 | ナルト |
| `naruto` | Naruto | 鸣人 | うずまきナルト |
| `kyuubi` | Naruto (Nine-Tails) | 鸣人（九尾） | うずまきナルト（九尾） |
| `sennin` | Naruto (Sage Mode) | 鸣人（仙人模式） | うずまきナルト（仙人モード） |
| `rikudo_sennin` | Naruto (Six Paths Sage Mode) | 鸣人（六道仙人模式） | うずまきナルト（六道仙人モード） |

## On the living page

The [living page](https://yunho7687.github.io/irisling/) says under an eye who it is, with these sentences. They say only what the eye does today, and [the page of the example](../example/README.md#on-the-living-page) says what the lines are.

| Eye | | English | Chinese | Japanese |
| --- | --- | --- | --- | --- |
| `naruto` | Signature | It blinks fast, looks about, and now and then laughs with shut lids. Its power is mostly a grin: the lower lid comes up, and then the eye is wide open. | 它快速眨眼，四处张望，时不时闭着眼笑。它的力量多半是咧嘴一笑：下眼睑抬起，然后眼睛大睁。 | 素早くまばたきし、あちこちを見て、ときどき目を閉じて笑います。力はたいてい笑顔です。下まぶたが上がり、それから目を見開きます。 |
| | Never | Blinks slowly. | 慢慢眨眼。 | ゆっくりまばたきすること。 |
| | Shaken | It gets dizzy: its look swims, and a spiral turns in the iris. Hard shaking shows an X for a moment. When it is over, it laughs. | 它会头晕：视线打转，虹膜里出现旋转的螺旋。用力摇晃时，有一瞬会出现一个叉。停下后，它会笑。 | 目を回します。視線が泳ぎ、虹彩の中で渦が回ります。強く揺さぶると、一瞬バツ印が出ます。収まると、笑います。 |
| `kyuubi` | Signature | Its look stays on you, and its lids slant a little, angrily. Its power is mostly rage: the iris shrinks and trembles, and then breaks open wide. | 它的视线停在你身上，眼睑微微斜着，带着怒气。它的力量多半是怒火：虹膜缩小、颤抖，然后猛然张开。 | 視線はあなたから離れず、まぶたは怒ったように少しつり上がっています。力はたいてい怒りです。虹彩が縮んで震え、一気に大きく開きます。 |
| | Never | Shines, by itself or with its power. | 发光，无论是自己发光，还是发动力量时。 | 光ること。ひとりでに光ることも、力を使って光ることもありません。 |
| | Shaken | Light shaking is enough: its lids turn angry, and its look jumps from point to point. Then it looks at you with narrow lids. | 轻轻一摇就够了：它竖起怒眼，视线从一点跳到另一点。停下后，它眯着眼睛看你。 | 軽く揺さぶるだけで怒りの目つきになり、視線が点から点へ跳びます。収まると、目を細めてあなたを見ます。 |
| `sennin` | Signature | Its look glides aside and back. With its power the pattern draws together for more than two seconds, and then the eye opens wide once. | 视线滑向一侧，再滑回来。发动力量时，花纹收拢两秒多，然后眼睛大大睁开一次。 | 視線が横へ滑り、また滑って戻ります。力を使うと、模様が二秒以上かけて縮まり、それから目が一度大きく開きます。 |
| | Never | Uses its power without a tap. | 没有被点到就发动力量。 | タップされていないのに力を使うこと。 |
| | Shaken | Light shaking does not move it. When it is hard, its look rolls slowly far aside, with worried lids. Then its upper lid sinks and rises slowly, like a deep breath. | 轻轻摇晃时它不动。用力摇晃时，视线慢慢转向一侧深处，眼神担忧。停下后，上眼睑慢慢落下再抬起，像一次深呼吸。 | 軽く揺さぶっても動きません。強く揺さぶると、心配そうな目つきで視線がゆっくり大きく横へ動きます。収まると、上まぶたが深呼吸のようにゆっくり下がり、また上がります。 |
| `rikudo_sennin` | Signature | Its look jumps up and far aside, holds there and jumps back. With its power it looks for about a second at a place where you see nothing. | 视线远远跳向斜上方，停住，再跳回来。发动力量时，它看向一个你什么也看不到的地方，约一秒。 | 視線が斜め上へ遠く跳び、止まり、跳んで戻ります。力を使うと、あなたには何も見えない場所を一秒ほど見ます。 |
| | Never | Stares at you of its own accord. | 主动盯着你看。 | 自分からあなたをじっと見据えること。 |
| | Shaken | Nothing moves it, however hard you shake. When it is over, it blinks, or looks up and aside once. | 无论摇得多用力，它都不动。停下后，它眨一次眼，或者向斜上方看一眼。 | どれだけ強く揺さぶっても動きません。収まると、まばたきするか、一度斜め上を見ます。 |

## Made by

Yunho Ding, with Claude. MIT licence. The drawings are own work after the look of the anime; Naruto Uzumaki is a character by Masashi Kishimoto.
