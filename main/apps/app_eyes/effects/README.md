# The effects of the power

When you tap the eye, and now and then by itself, it looks straight at you and shows its power. What it shows is one **effect**, picked by chance: it never shows the same one first twice in a row if it can show another, and if its character says `FollowOf`, now and then a second one follows when the first is over: one time in four with the character of the watch.

Each effect is one file in this folder, and [`effects.h`](effects.h) lists them. What an effect is made of, and what plays it, belongs to the engine: [`engine/kinds/effect.h`](../engine/kinds/effect.h) and [`engine/play/`](../engine/play). [The guide of the app](../README.md#effects-of-the-power) explains how they work and how to add one.

## On the watch

| Effect | What you see | Which eyes |
| --- | --- | --- |
| `turn` | The pattern turns once around by itself, fast at first and then slower and slower. | All with shapes. In the Rinnegan it comes only together with `ring_push`. |
| `afterimage` | The pattern is seen twice for a moment, and the two flow together again. | All with shapes and a white: not the Rinnegan |
| `ring_push` | The rings draw together slowly, and are pushed out at once. | Those without a white: the Rinnegan |
| `glow` | The iris shines, and a halo of light lies around it. | All |
| `negative` | The whole picture becomes its negative for a moment, from the pupil outward. Only at the end of another effect, one time in six. | All |
| `blood` | Blood wells up at the lower lid and runs down in two streaks. Only at the end of another effect, one time in four. | Those with the tag `bleeds`: Itachi's, and the two of Sasuke with Amaterasu |

All of these were made by Yunho Ding.

## To choose from

These are in this folder, but the watch does not show them until you say so: see [Choose your effects](#choose-your-effects).

### `twinkle`

The iris glows twice. The first glint is faint and short. The second brings the iris a little nearer, spreads its pattern and fades slowly. A touch between them cancels the second.

Any eye can show it. Name `Twinkle` in the list of a pack, as in [`nova`](../packs/nova/README.md). [`twinkle.h`](twinkle.h) gives the light and the movement one track.

### `heartbeat`

<img src="../../../../docs/images/heartbeat.gif" width="260" alt="Three tomoe: the iris thumps twice, a strong beat and a weaker one, pauses, and does it again">

The eye beats like a heart that you hear in the silence. The whole iris thumps towards you, its pattern is driven outward and its pupil widens; a weaker thump comes right behind, then a pause, and the next beat. It beats two or three times, never quite evenly, and a strong eye has a slow heart. In the Rinnegan each thump runs through all the rings.

- **Which eyes:** all
- **To have it:** name `Heartbeat` in the list of a pack, as below
- **Its file:** [`heartbeat.h`](heartbeat.h), with all its numbers
- **Made by:** Yunho Ding, with Claude

### `clench`

<img src="../../../../docs/images/clench.gif" width="260" alt="Itachi's eye: the iris shrinks until it stands small in the white, trembles, and springs open again">

The eye clenches with rage. Its iris shrinks until it stands small in the white, and trembles, harder and harder. Then it gives way: the iris springs open, larger than it was, and quivers until it is calm again. The stronger the eye, the longer it holds out, and it is never quite as long as the last time.

- **Which eyes:** all but the Rinnegan, which have no white around their iris
- **To have it:** name `Clench` in the list of a pack, as below
- **Its file:** [`clench.h`](clench.h), with all its numbers
- **Made by:** Yunho Ding, with Claude

### `cero`

<img src="../../../../docs/images/cero.gif" width="260" alt="A green iris with a slit draws in while light gathers in it, then it is thrown forward in a burst of light, and sinks back; the heavy lid does not move">

Light gathers in the eye while the iris is drawn in, for one second or for more than two: nobody knows how long. Then it is let go. The iris is thrown forward and all of its light with it, and both sink back. The light has the colour of the iris. It is named after the shot of the Hollows in Bleach.

- **Which eyes:** all
- **To have it:** name `Cero` in the list of a pack, as below. The pack [`espada`](../packs/espada/README.md) has it.
- **Its file:** [`cero.h`](cero.h), a description without code
- **Made by:** Yunho Ding, with Claude

### `recede`

<img src="../../../../docs/images/recede.gif" width="260" alt="A yellow iris with a slit draws far back in its dark green ball until it is a small point, stays there, and comes back">

The eye goes out. The iris draws far back, slowly and without a tremble, while the pupil opens in it. It stays a small point in its ball for a moment and comes back as slowly. There is no light in it. It was made for the second release of Ulquiorra in Bleach, before an effect could take light from the iris: he has [`eclipse`](#eclipse) now.

- **Which eyes:** all with a white
- **To have it:** name `Recede` in the list of a pack, as below. No pack has it today.
- **Its file:** [`recede.h`](recede.h), a description without code
- **Made by:** Yunho Ding, with Claude

### `eclipse`

<img src="../../../../docs/images/eclipse.gif" width="233" alt="The dark runs from a slit over a yellow iris until only a thin ring is left at its rim, stays there, and the yellow comes back from the rim">

The light goes out. The dark runs slowly from the pupil over the iris until only a thin ring is left at the rim. It stays for a breath, and then the colour comes back from the rim. The eye does not move. It was made for the second release of Ulquiorra in Bleach, whose Cero is black.

- **Which eyes:** all with a white
- **To have it:** name `Eclipse` in the list of a pack, as below. The pack [`espada`](../packs/espada/README.md) has it.
- **Its file:** [`eclipse.h`](eclipse.h), a description without code
- **Made by:** Yunho Ding, with Claude

### `laugh`

<img src="../../../../docs/images/laugh.gif" width="260" alt="A yellow iris in a narrow black eye shakes in uneven jerks, stops, and is much nearer at once">

The eye laughs at you, and then it is there. The lower lid comes up as cheeks push it, and the iris shakes in four to six jerks that never come evenly. How far the lid comes up is said by the character, with [`SmileMost`](../README.md#how-far-a-face-goes). It breaks off, and for a moment only the grin is left. Then the lids fly open, and the iris is before you and stays. It was made for the Hollow in Ichigo, of Bleach.

- **Which eyes:** all
- **To have it:** name `Laugh` in the list of a pack, as below. The pack [`hollow`](../packs/hollow/README.md) has it.
- **Its file:** [`laugh.h`](laugh.h), a description without code
- **Made by:** Yunho Ding, with Claude

### `pounce`

<img src="../../../../docs/images/pounce.gif" width="260" alt="A blue iris in a heavy black ring draws back a little, shifts to and fro, leaps at you and stays close">

A cat jumps. It grins, as far as the `SmileMost` of its character goes, the lids sink further, and the iris goes back a little and shifts to and fro on the spot, as a cat does before it jumps. Then the lids fly open, and it leaps at you in one go, lands a little less near, stays there, and goes back. `strike` is the snake: it coils slowly and sinks back at once. It was made for Grimmjow, of Bleach.

- **Which eyes:** all
- **To have it:** name `Pounce` in the list of a pack, as below. The pack [`hollow`](../packs/hollow/README.md) has it.
- **Its file:** [`pounce.h`](pounce.h), a description without code
- **Made by:** Yunho Ding, with Claude

### `appraise`

<img src="../../../../docs/images/appraise.gif" width="260" alt="A green iris with a slit under a heavy lid jumps to a point above, to one below on the other side, back to the middle, and draws together a little; the lids do not move">

The eye looks you over. It jumps to a point above you, to one below on the other side, and back at you, and stays on each for as long as on the others. Then the iris draws together a little. The lids do nothing. It is small, and made for the row of `On::Rest` of a character: Ulquiorra, of Bleach, who analyses everything.

- **Which eyes:** all
- **To have it:** name `Appraise` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`espada`](../packs/espada/README.md) has it.
- **Its file:** [`appraise.h`](appraise.h), a description without code
- **Made by:** Yunho Ding, with Claude

### `sorrow`

<img src="../../../../docs/images/sorrow.gif" width="260" alt="The heavy upper lid over a yellow iris sinks slowly and slants to the outer corner, hangs there, and comes back">

The eye is sad for a while. Its upper lid sinks slowly and slants, with the inner corner up, hangs there, and comes back as slowly. The look stays on you. How far it slants is said by the character, with [`WorryMost`](../README.md#how-far-a-face-goes): an eye without it only sinks its lid. It is small, and made for the row of `On::Rest` of a character: Ulquiorra in his second release.

- **Which eyes:** all
- **To have it:** name `Sorrow` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`espada`](../packs/espada/README.md) has it.
- **Its file:** [`sorrow.h`](sorrow.h), a description without code
- **Made by:** Yunho Ding, with Claude

### `snicker`

<img src="../../../../docs/images/snicker.gif" width="260" alt="The yellow iris of a black eye slides aside, the lower lid is pushed up, the iris shakes three times and is back in the middle">

The eye laughs to itself. The look slides into a corner, the lower lid comes up as cheeks push it, and the iris shakes two to four times, never evenly. Then it is back on you at once, and the grin goes last. How far the lid comes up is said by the character, with [`SmileMost`](../README.md#how-far-a-face-goes). `laugh` is its large relative: there the eye comes at you. It is small, and made for the row of `On::Rest` of a character: the Hollow in Ichigo, who laughs with nobody near and when shaking is over.

- **Which eyes:** all
- **To have it:** name `Snicker` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`hollow`](../packs/hollow/README.md) has it.
- **Its file:** [`snicker.h`](snicker.h), a description without code
- **Made by:** Yunho Ding, with Claude

### `smirk`

<img src="../../../../docs/images/smirk.gif" width="260" alt="The upper lid of a blue eye sinks a little, the lower lid is pushed up, and the eye looks at you like that for some seconds">

The eye grins, and is in no hurry. The upper lid sinks a little and slants, the lower one comes up as a cheek pushes it, and so it looks at you for two to three seconds without a blink. How far the lids go is said by the character, with [`SmileMost` and `AngerMost`](../README.md#how-far-a-face-goes). It is small, and made for the row of `On::Rest` of a character: Grimmjow, who grins with lowered lids.

- **Which eyes:** all
- **To have it:** name `Smirk` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`hollow`](../packs/hollow/README.md) has it.
- **Its file:** [`smirk.h`](smirk.h), a description without code
- **Made by:** Yunho Ding, with Claude

### `farsight`

<img src="../../../../docs/images/farsight.gif" width="233" alt="The Byakugan: the iris comes nearer in two short pulls, looks for a moment, and goes back softly">

The eye sees far away, like a telescope. The iris comes nearer in two short pulls, each with a rest behind it, looks at what it has found, and goes back softly. With each pull the pattern draws together a little, as an eye does that focuses. It needs no pattern at all, so a plain eye can show it, too.

- **Which eyes:** all
- **To have it:** name `Farsight` in the list of a pack, as below. The pack [`byakugan`](../packs/byakugan/README.md) has it.
- **Its file:** [`farsight.h`](farsight.h), with all its numbers
- **Made by:** Yunho Ding, with Claude

### `soft_beats`

The look slips down once more, a little aside, and the lid sinks with it. Then it is on you and stays, and the iris swells twice, a second apart, a little and softly; after the second beat it sinks back so slowly that the look can rest in it. It is for an eye that is shy of you and moved by you. `heartbeat` is the hard one: it thumps in pairs.

- **Which eyes:** all
- **To have it:** name `SoftBeats` in the list of a pack. The pack [`byakugan`](../packs/byakugan/README.md) has it for Hinata.
- **Its file:** [`soft_beats.h`](soft_beats.h), a description
- **Made by:** Yunho Ding, with Claude

### `tide`

A pulse that grows, with light. Three slow swells of the iris, each larger and brighter than the one before, and after each the eye falls back a good way. The last one goes out slowly.

- **Which eyes:** all
- **To have it:** name `Tide` in the list of a pack. The pack [`byakugan`](../packs/byakugan/README.md) has it for Toneri.
- **Its file:** [`tide.h`](tide.h), a description with one track for the ball and the light
- **Made by:** Yunho Ding, with Claude

### `omen`

The eye lights up at once and sees something that you do not: its look jumps to a place beside you, the lids narrow, and it stays there for a moment. Then it is on you again, and the light goes out slowly.

- **Which eyes:** all
- **To have it:** name `Omen` in the list of a pack. The pack [`byakugan`](../packs/byakugan/README.md) has it for Boruto.
- **Its file:** [`omen.h`](omen.h), a description with one track for the light, one for the look and one for the lids
- **Made by:** Yunho Ding, with Claude

### `chakra_surge`

<img src="../../../../docs/images/chakra_surge.gif" width="233" alt="A clear blue eye comes nearer in three steps, gets brighter with each, shines for a moment and lets go">

The chakra wells up in three waves, each larger and brighter than the one before. At the top the eye holds still for a moment, and then it lets all of it go. How strong the first waves are, and when they come, is never quite the same. The light only rises until the end, so nothing flickers.

- **Which eyes:** all
- **To have it:** name `ChakraSurge` in the list of a pack, as below
- **Its file:** [`chakra_surge.h`](chakra_surge.h), a description
- **Made by:** Yunho Ding, with Claude

### `gather`

<img src="../../../../docs/images/gather.gif" width="233" alt="A golden eye with a lying bar as its pupil, orange skin around it: the bar slowly draws together, then the lids open wide and the iris comes nearer in one slow wave, and both sink back">

The eye gathers its strength in stillness and lets it go once. For two to three seconds the pattern draws together, slowly and evenly, and nothing else moves. Then the lids open wide, slowly, the iris comes nearer in one wave while its pattern widens again, and all of it sinks back. Nothing jumps, trembles or shines. It was made for the Sage Mode of Naruto, who must not move while he gathers the energy of nature.

- **Which eyes:** all
- **To have it:** name `Gather` in the list of a pack, as below
- **Its file:** [`gather.h`](gather.h), a description
- **Made by:** Yunho Ding, with Claude

### `grin`

<img src="../../../../docs/images/grin.gif" width="233" alt="A clear blue eye: the lower lid is pushed up over half of the pupil for a second, then both lids fly open and the iris is nearer">

The eye grins, and then it means it. The lower lid is pushed up for a second, as cheeks do that. Then both lids fly open at once, the upper one a little angry, the iris comes nearer, and it looks straight at you without a blink. The lids do nearly all of it. How far they smile and how angry they get is said by the character, with [`SmileMost` and `AngerMost`](../README.md#how-far-a-face-goes): an eye without them only opens and comes nearer. It is the signature of Naruto, who is cheerful and never goes back on his word.

- **Which eyes:** all
- **To have it:** name `Grin` in the list of a pack, as below. The pack [`naruto`](../packs/naruto/README.md) has it.
- **Its file:** [`grin.h`](grin.h), a description
- **Made by:** Yunho Ding, with Claude

### `beam`

<img src="../../../../docs/images/beam.gif" width="233" alt="A golden eye with a red pupil: the lower lid is pushed up to the pupil for a second and the iris is light, then the lid sinks and the light goes out">

The eye beams at you. The lower lid comes up at once, as cheeks push it, the upper one stays high, and a light is in the look for as long. Then the smile sinks, and the light goes out after it. It is small, and made for the row of `On::Rest` of a character: Kyojuro Rengoku, who is bright and cheerful, does it when a fight is over. How far the lid comes up is said by the character, with `SmileMost`. An eye without a smile only shines.

- **Which eyes:** all
- **To have it:** name `Beam` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`kimetsu`](../packs/kimetsu/README.md) has it.
- **Its file:** [`beam.h`](beam.h), a description
- **Made by:** Yunho Ding, with Claude

### `outbreak`

<img src="../../../../docs/images/outbreak.gif" width="233" alt="A red eye with an upright slit: the iris shrinks and trembles, breaks open with the lids torn apart, stands still, and sinks back">

Rage that is held back until it breaks out, and is stopped. The iris shrinks and trembles in its size, seven times in a second and harder each time, and the upper lid gets angrier. Then it breaks open at once, larger than it was, with the lids torn wide in a twentieth of a second. How angry the lids get is said by the character, with [`AngerMost`](../README.md#how-far-a-face-goes). At the height everything stops for 0.7 s, and then it lets go. `clench` is its quieter relative: there the pattern trembles in its angle, and the iris quivers at the end. It is the signature of Naruto when the Nine-Tails breaks out in him.

- **Which eyes:** all
- **To have it:** name `Outbreak` in the list of a pack, as below. The pack [`naruto`](../packs/naruto/README.md) has it.
- **Its file:** [`outbreak.h`](outbreak.h), a description
- **Made by:** Yunho Ding, with Claude

### `sense`

<img src="../../../../docs/images/sense.gif" width="233" alt="A yellow eye with a cross as its pupil: it looks up and aside at once, holds the look while the lid sinks a little, looks back at you, opens wider and lights up once">

The eye has noticed what nobody else sees. Its look is up and aside at once and stays there for about a second, while the upper lid sinks a little. Then it is back on you, the lids are wider than at rest, and the iris swells and lights up once, evenly. The dice say to which side it looks. It is the signature of Naruto in Six Paths Sage Mode, who senses the shadows of an invisible world.

- **Which eyes:** all
- **To have it:** name `Sense` in the list of a pack, as below. The pack [`naruto`](../packs/naruto/README.md) has it.
- **Its file:** [`sense.h`](sense.h), a description
- **Made by:** Yunho Ding, with Claude

### `cheer`

<img src="../../../../docs/images/cheer.gif" width="233" alt="A blue eye blinks, shuts in a bow as eyes do that laugh, and opens in a grin with the lower lid pushed up">

The eye is glad to see you. It blinks once, fast, then it laughs: the lids shut and bend up, and stay so for half a second. It opens in a grin, which is gone after another second. It is small, and made for the row of `On::Rest` of a character: Naruto Uzumaki, who wants to be noticed, does it by himself, and when he has been dizzy. How far the grin goes and the shut lids bend is said by the character, with [`SmileMost` and `LaughMost`](../README.md#how-far-a-face-goes). An eye without them only blinks twice.

- **Which eyes:** all
- **To have it:** name `Cheer` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`naruto`](../packs/naruto/README.md) has it.
- **Its file:** [`cheer.h`](cheer.h), a description
- **Made by:** Yunho Ding, with Claude

### `sneer`

<img src="../../../../docs/images/sneer.gif" width="233" alt="A red eye with a slit and an angry upper lid: the lower lid creeps up to the pupil, stays for a second, and lets go">

The lower lid creeps up, stays for a good second, and lets go. The upper one comes a little way to meet it. Under an angry upper lid that is a sneer; an eye with level lids would seem to smile. It is made for the row of `On::Rest`: Naruto with the Nine-Tails does it by himself. How far the lid comes up is said by the character, with [`SmileMost`](../README.md#how-far-a-face-goes): 0.5 for him.

- **Which eyes:** all
- **To have it:** name `Sneer` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`naruto`](../packs/naruto/README.md) has it.
- **Its file:** [`sneer.h`](sneer.h), a description
- **Made by:** Yunho Ding, with Claude

### `deep_breath`

<img src="../../../../docs/images/deep_breath.gif" width="233" alt="A golden eye with a lying bar: the upper lid sinks slowly half way while the bar draws together a little, then the lid rises a little higher than before and comes to rest">

One deep breath. The upper lid sinks half way in two seconds, and the pattern draws together a little. Then the lid rises, a little higher than it was, and all of it comes to rest. Nothing about it is fast, and the eye never shuts. It is made for the row of `On::Rest`: Naruto in Sage Mode, who has to be still, does it by himself, and when hard shaking has broken his stillness. `gather` has other marks: there no lid moves while the pattern draws together.

- **Which eyes:** all
- **To have it:** name `DeepBreath` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`naruto`](../packs/naruto/README.md) has it.
- **Its file:** [`deep_breath.h`](deep_breath.h), a description
- **Made by:** Yunho Ding, with Claude

### `notice`

<img src="../../../../docs/images/notice.gif" width="233" alt="A yellow eye with a cross as its pupil looks up and aside at once, holds the look with lids a little narrower, and looks back at you">

The look jumps up and aside, to a place where there is nothing. It stays for about a second, with lids that are a fifth narrower, and jumps back to you. The dice say to which side. It is made for the row of `On::Rest`: Naruto in Six Paths Sage Mode does it instead of glancing about. It is the beginning of `sense`, his power, without the wider eye and the light after it.

- **Which eyes:** all
- **To have it:** name `Notice` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`naruto`](../packs/naruto/README.md) has it.
- **Its file:** [`notice.h`](notice.h), a description
- **Made by:** Yunho Ding, with Claude

### `strike`

<img src="../../../../docs/images/strike.gif" width="260" alt="Orochimaru's eye: the iris draws back slowly while the lids close in, is large before you at once with wide open lids, and sinks back">

A snake strikes. The eye draws back and its pattern draws together, slowly, as a snake coils, and the lids close in on it. Then it is before you at once, with wide open lids and larger than it ever is, and sinks back slowly. A strong eye takes its time to coil.

- **Which eyes:** all
- **To have it:** name `Strike` in the list of a pack, as below
- **Its file:** [`strike.h`](strike.h), a description with all its numbers
- **Made by:** Yunho Ding, with Claude

### `hawk_strike`

One clean cut. The eye is there with one thrust, stands still for a moment, and draws back. There is no light in it. The measuring before it is a matter of the character: `hawk` narrows its lids and waits.

- **Which eyes:** all
- **To have it:** name `HawkStrike` in the list of a pack. The pack [`grandline`](../packs/grandline/README.md) has it, and its page shows it.
- **Its file:** [`hawk_strike.h`](hawk_strike.h), a description with one track
- **Made by:** Yunho Ding, with Claude

### `loom`

Something comes nearer in the dark. The eye grows, slowly and without a stop, for about three seconds: its rings widen, and its lids give way as far as they do in the style of the eye. Then it goes back to where it was. It has no light, and it begins so slowly that you see late that it moves.

- **Which eyes:** all
- **To have it:** name `Loom` in the list of a pack. The pack [`grandline`](../packs/grandline/README.md) has it for Imu, and its page shows it.
- **Its file:** [`loom.h`](loom.h), a description with one track
- **Made by:** Yunho Ding, with Claude

### `quarry`

<img src="../../../../docs/images/quarry.gif" width="233" alt="A golden eye with two black rings under a heavy lid: the lids narrow, the look jumps to one corner, wanders slowly to the other, and jumps back">

It has seen something that nobody else sees. The lids narrow a little, and the look is there with one jump. It follows slowly what runs there, to the other side, and then is back on you with one jump. Which way it runs, how far, and how long, is different every time. It is a gesture of a hunter, made for Mihawk, who finds one runner in a crowd at war. It has no light, and nothing of the iris moves.

- **Which eyes:** all
- **To have it:** name `Quarry` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`grandline`](../packs/grandline/README.md) has it for Mihawk.
- **Its file:** [`quarry.h`](quarry.h), a description
- **Made by:** Yunho Ding, with Claude

### `from_above`

<img src="../../../../docs/images/from_above.gif" width="233" alt="A yellow and red eye on red skin: the look and the upper lid sink slowly, rest for a while, and rise again">

Somebody kneels down there. The look sinks slowly, and the upper lid with it, rests there for a while, and rises as slowly to you. It is a gesture of a ruler, made for Imu, before whose throne the Five Elders bow down to the floor. It has no light, and nothing of the iris moves. How far down it looks is said by the style, with `LookDown`.

- **Which eyes:** all
- **To have it:** name `FromAbove` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`grandline`](../packs/grandline/README.md) has it for both eyes of Imu.
- **Its file:** [`from_above.h`](from_above.h), a description
- **Made by:** Yunho Ding, with Claude

### `ring_wave`

<img src="../../../../docs/images/ring_wave.gif" width="260" alt="Three tomoe on a thin ring: they draw together slowly around the pupil, then are driven outwards three times, each time less, and settle; the rim of the iris stands still">

The rings of the iris draw together slowly around the pupil, like a breath that is taken. Then they are driven out in three pushes, one close behind the other and each weaker than the last, like rings on water, and settle. All of it lies inside the iris: its rim and the white stand still. It is made for an eye with rings and a white. In the Rinnegan, `ring_push` is the stronger one: it brings the whole eye nearer.

- **Which eyes:** all. Shapes move as the rings do.
- **To have it:** name `RingWave` in the list of a pack, as below.
- **Its file:** [`ring_wave.h`](ring_wave.h), with all its numbers
- **Made by:** Yunho Ding, with Claude

### `sand_coffin`

<img src="../../../../docs/images/sand_coffin.gif" width="260" alt="Gaara's eye: the iris closes in slowly, stands, is pressed small at once while both lids come in, and opens again slowly">

Sand closes around you. The edge of the iris draws in from all sides, slowly and in one movement, for about three seconds, and stands, while the lids do not move at all. Then it presses once, hard and short, both lids come in with it, and all of it lets go slowly. The eye never comes nearer and is never larger than it was: that is the difference to `clench`, which trembles and springs open.

- **Which eyes:** all with a white: not the Rinnegan. It was made for a small iris in a large white
- **To have it:** name `SandCoffin` in the list of a pack, as below
- **Its file:** [`sand_coffin.h`](sand_coffin.h), a description with all its numbers
- **Made by:** Yunho Ding, with Claude

### `single_blow`

<img src="../../../../docs/images/single_blow.gif" width="260" alt="Sakura's eye: it looks aside with wide, worried lids and back, the lids narrow and turn angry, the pupil draws together, and the iris thumps once">

Worried, a decision, one blow. The lids go wide and slant in worry, and the look goes aside, to the left or to the right, and comes back. Both lids close to a firm, angry line, and the pattern draws together and stands for half a second, as a fist that closes. Then the iris thumps once, more than twice as hard as in a `heartbeat`, and is back at once. No second thump follows. How far the lids worry and get angry is said by the character, with [`WorryMost` and `AngerMost`](../README.md#how-far-a-face-goes): an eye without them only opens and narrows.

- **Which eyes:** all
- **To have it:** name `SingleBlow` in the list of a pack, as below
- **Its file:** [`single_blow.h`](single_blow.h), a description with all its numbers
- **Made by:** Yunho Ding, with Claude

### `killing_intent`

<img src="../../../../docs/images/killing_intent.gif" width="260" alt="Orochimaru's eye: the lids close in on the slit slowly, until a narrow gap is left, stand, and let go">

It fixes you. The look stays on you, and the eye does not come nearer. The upper lid sinks, the lower one rises, and the pattern draws together, all so slowly that you see it only after a moment. After three seconds a narrow gap looks at you. It stands, and lets go. A strong eye takes its time.

- **Which eyes:** all with shapes
- **To have it:** name `KillingIntent` in the list of a pack, as below
- **Its file:** [`killing_intent.h`](killing_intent.h), a description with all its numbers
- **Made by:** Yunho Ding, with Claude

### `moon_gaze`

<img src="../../../../docs/images/moon_gaze.gif" width="233" alt="Gaara's eye: the small pale iris looks up and a little to the side at once, stays there for some seconds without a move, and is back at once">

It looks up at the moon. The look is up there at once, a little to the side and always to the same one, and stays for four or five seconds in which nothing moves. Then it is back at once. It is small, and made for the row of `On::Rest` of a character: Gaara, who does not sleep, sits awake at night and looks at the moon.

- **Which eyes:** all
- **To have it:** name `MoonGaze` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`gaara`](../packs/gaara/README.md) has it.
- **Its file:** [`moon_gaze.h`](moon_gaze.h), a description
- **Made by:** Yunho Ding, with Claude

### `relish`

<img src="../../../../docs/images/relish.gif" width="233" alt="Orochimaru's eye: the upper lid sinks a little and the lower one comes up in a small smile, slowly; they stay so for some seconds and let go">

It pleases him. The upper lid sinks a little and the lower one comes up in a small smile, both slowly. They stay so for two to four seconds and let go as slowly, while the look rests on you. It is small, and made for the row of `On::Rest` of a character: Orochimaru, who smiles with narrowed eyes. How far the lower lid comes up is said by the character, with `SmileMost`.

- **Which eyes:** all
- **To have it:** name `Relish` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`orochimaru`](../packs/orochimaru/README.md) has it.
- **Its file:** [`relish.h`](relish.h), a description
- **Made by:** Yunho Ding, with Claude

### `concern`

<img src="../../../../docs/images/concern.gif" width="233" alt="Sakura's eye: it looks aside with wide lids that slant in worry, comes back, and the lower lid comes up in a small smile">

Somebody is on her mind. The look goes aside with wide, worried lids, to the left or to the right, and stays there for a second. Then it is back, the worry goes, and she smiles a little: all is well. It is small, and made for the row of `On::Rest` of a character: Sakura, who worries about others. It begins as her `single_blow` does and ends in relief. How far the lids worry and smile is said by the character, with `WorryMost` and `SmileMost`.

- **Which eyes:** all
- **To have it:** name `Concern` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`orochimaru`](../packs/orochimaru/README.md) has it.
- **Its file:** [`concern.h`](concern.h), a description
- **Made by:** Yunho Ding, with Claude

### `shy_smile`

<img src="../../../../docs/images/shy_smile.gif" width="233" alt="Hinata's eye: it looks down under worried lids, comes up again, and the lower lid rises in a small smile">

The look sinks to the floor with worried lids and stays there for a second and a half. Then it comes up again, softly, the worry goes, and the lower lid rises in a small smile. It is small, and made for the row of `On::Rest` of a character: Hinata, who is shy and afraid to be a burden. How far the lids worry and smile is said by the character, with `WorryMost` and `SmileMost`.

- **Which eyes:** all
- **To have it:** name `ShySmile` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`byakugan`](../packs/byakugan/README.md) has it.
- **Its file:** [`shy_smile.h`](shy_smile.h), a description
- **Made by:** Yunho Ding, with Claude

### `verdict`

<img src="../../../../docs/images/verdict.gif" width="233" alt="Neji's eye: the lids narrow at once into a cold line, stay so for two seconds and let go">

It has read you, and judges. Both lids narrow at once, the upper one slants, and they stay so without a move for two seconds. It is the same each time. It is small, and made for the row of `On::Rest` of a character: Neji, who tells others their fate. How far the upper lid slants is said by the character, with `AngerMost`.

- **Which eyes:** all
- **To have it:** name `Verdict` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`byakugan`](../packs/byakugan/README.md) has it.
- **Its file:** [`verdict.h`](verdict.h), a description
- **Made by:** Yunho Ding, with Claude

### `pang`

<img src="../../../../docs/images/pang.gif" width="233" alt="Toneri's eye: the lids press a little, and then once more and harder, nearly shut, and rise slowly">

The eye hurts. The lids press and let go, then they press once more and harder, nearly shut, and rise slowly. The iris draws together a little with each. It is small, and made for the row of `On::Rest` of a character: Toneri, whose eyes pulse and hurt while they change.

- **Which eyes:** all
- **To have it:** name `Pang` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`byakugan`](../packs/byakugan/README.md) has it.
- **Its file:** [`pang.h`](pang.h), a description
- **Made by:** Yunho Ding, with Claude

### `discern`

<img src="../../../../docs/images/discern.gif" width="233" alt="Boruto's eye: the lower lid comes up, the iris draws together slowly, and then both let go">

It has noticed something about you. The lids narrow, the lower one most, and the iris draws together slowly for as long as it looks. Then all of it lets go at once. The look does not leave you, and there is no light and no anger in it. It is small, and made for the row of `On::Rest` of a character: the grown Boruto, whose eye uncovers hidden details.

- **Which eyes:** all
- **To have it:** name `Discern` in the list of a pack, as below, and in the row of `On::Rest` of a character. The pack [`byakugan`](../packs/byakugan/README.md) has it.
- **Its file:** [`discern.h`](discern.h), a description
- **Made by:** Yunho Ding, with Claude

## Whose effect

An effect stands for something in a story. Name one in a pack if it means something for its eyes, and not because another pack has it. The profile of an eye says for each effect [what it stands for](../packs/README.md#the-profile-of-an-eye).

- `turn` belongs to the Sharingan. The Byakugan does not turn, and neither does a slit.
- `ring_push` belongs to the Rinnegan, `blood` to Amaterasu, and `negative` to Tsukuyomi.
- `sand_coffin` is the sand of Gaara, `single_blow` the fist of Sakura, and `killing_intent` and `strike` are Orochimaru's. So are their gestures: `moon_gaze`, `concern` and `relish`.
- `shy_smile` is the gesture of Hinata, `verdict` that of Neji, `pang` that of Toneri and `discern` that of Boruto.
- `glow` is for a power that is seen as light in the story.

[Whose trait it is](../../../../docs/DEVELOPMENT.md#whose-trait-it-is) has all of them.

`EYES_EFFECTS` says what a pack builds, for all its eyes. An effect that asks for a tag in its `fits`, as `blood` does, is shown only by the eyes that carry the tag. Which of them an eye has is on [the list of its character](../README.md#the-effects-of-a-character).

## Choose your effects

The effects of a watch are one line of its [pack](../packs/README.md). This is the watch as it comes, in [`packs/uchiha/pack.h`](../packs/uchiha/pack.h):

```cpp
#define EYES_EFFECTS Turn, Afterimage, RingPush, Glow, Negative, Blood
```

For other effects, make a pack of your own. Copy `packs/uchiha/pack.h` to `packs/mine/pack.h` for the same eyes, and change this line. Write the class of an effect at the end to have it too, or leave one out that you do not like:

```cpp
#define EYES_EFFECTS Turn, Afterimage, RingPush, Glow, Negative, Blood, Heartbeat, Clench
```

Then build with your pack, in a folder of its own: `idf.py -B build/mine -DIDF_TARGET=esp32s3 -DEYES_PACK=mine build`. Leave at least two that every eye can show by themselves, or an eye shows the same one every time. Every eye can show `glow`, and each effect [to choose from](#to-choose-from) that is for all eyes. The Rinnegan has `ring_push` besides, and the other eyes, when their pattern has a shape, `turn`, `afterimage` and `clench`.

That is what the eyes of the pack can have. Which of them are those of one eye, and how often each comes, is said by its character: [The effects of a character](../README.md#the-effects-of-a-character). An eye without such a list has none of them; the list `every` stands for all.

The more effects there are, the less often each of them comes. So often one use of the power begins with each:

| | As the watch comes | With `Heartbeat, Clench` |
| --- | --- | --- |
| The eyes with tomoe and the Mangekyo | `turn`, `afterimage` and `glow`: 1 in 3 each | those three, `heartbeat` and `clench`: 1 in 5 each |
| The Rinnegan | `ring_push` and `glow`, in turns | `ring_push`, `glow` and `heartbeat`: 1 in 3 each |

To see one alone on the computer, also one that no pack names yet:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
build/eyes_preview/gaze_preview_all_effects effect build/out.rgb itachi clench
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif    # with ImageMagick
```
