# Development

This page is for people and AI agents who change the code. It describes what comes before a new eye, how a change is proven, the lessons of earlier changes, and how several people work at the same time. [AGENTS.md](../AGENTS.md) has the rules in short, and [ARCHITECTURE.md](ARCHITECTURE.md) describes the engine.

The terms are in the [glossary](ARCHITECTURE.md#glossary). *The default* is the firmware of a build that names no pack.

## The character of an eye

An eye is a character. How it blinks, looks, answers a tap and shows its power comes from its own story, and not from another eye. A turning pattern belongs to the Sharingan: a Byakugan does not turn. Blood belongs to Amaterasu, and the negative to Tsukuyomi.

This applies to people and to AI agents. An AI agent that is asked for an eye tends to copy the nearest pack. The result has the pattern of one character and the behaviour of another. So the order of work is fixed:

1. **Material.** Look for the series, the scenes and stills, and open them. Whoever has no access asks for it.
2. **Profile.** Write down who it is, its signature, its habits, its answers to a tap, a finger and shaking, whether its pattern turns, and what it never does. Each answer has a source, or says *not known*. In the file of the character the signature is the first name in the row of `On::Tap`, also when another effect comes more often.
3. **Questions.** Show the profile to the person who wants the eye. Stop and ask when the character is not clear, the sources disagree, a trait has no source, or the eye is that person's own invention.
4. **Numbers and code.**

[AGENTS.md](../AGENTS.md#understand-the-character-first) has the full rule: the questions of the profile and what to do when nobody answers.

**The test: the pattern covered.** Could one tell who it is without the pattern? To see it, film one plain eye with two characters and compare:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja
cmake --build build/eyes_preview --target gaze_preview_character_hyuga gaze_preview_character_curious
for character in hyuga curious; do
    build/eyes_preview/gaze_preview_character_$character count three_tomoe      # how often it does what in a minute
    build/eyes_preview/gaze_preview_character_$character film build/$character.rgb three_tomoe 30
    magick -delay 2 -size 233x233 -depth 8 rgb:build/$character.rgb build/$character.gif    # with ImageMagick
done
```

Both films have the same eye, and only the habits differ. Look at the films and not at single pictures: pauses say more than positions. If the film of your character could be that of another one, the character is not finished.

### What suits whom

Fifteen kinds of people, what we suggest for each, and which line says it. It is a place to begin, for people and for AI agents. Three rules stand above it:

1. **Understand the person first.** Open the sources and write [the profile](../main/apps/app_eyes/packs/README.md#the-profile-of-an-eye) before you choose a kind. Most people are of two kinds, and two people of one kind still differ. Where the material says something else, the material is right.
2. **In doubt look for a source, or ask.** What no source says and nobody answers stays out of the file. An eye then has [the quiet value](../main/apps/app_eyes/characters/README.md#quiet-values), and the profile lists the question as open.
3. **Never take over the numbers of somebody else,** and least of all those of the Uchiha. The last column names an eye that does it, so that you can look at it. Its numbers were found for that person.

**How to go on from here.** Take the one or two kinds that are nearest. Go through their lines with the profile beside you, and take those that the profile supports. Where a source says less than the kind does, take a smaller number than the range: a late sleeper is not sleepy all day. Begin with a copy of [`characters/plain.h`](../main/apps/app_eyes/characters/plain.h), which says nothing, and write these lines into it: [Make a character](../main/apps/app_eyes/README.md#make-a-character) has the steps, and [an example](#from-a-source-to-a-number) goes from three sources to a file. Then compare your eye with the profile by [its sheet](../main/apps/app_eyes/packs/README.md#the-sheet-of-an-eye), which a character without a pack has too, and look at the film.

**How to read the tables.** A name in the middle column is a line of the file of a character. Two numbers behind it are a range to begin in. [`engine/kinds/habits.h`](../main/apps/app_eyes/engine/kinds/habits.h) says of every number what it is, its unit, and what an eye has that leaves it out. The last column names files of [`characters/`](../main/apps/app_eyes/characters/README.md). *No eye yet* means that the engine can do it and nobody in the repository has it. *Not possible yet* means that no line can say it: [issue 105](https://github.com/yunho7687/irisling/issues/105) collects these.

**Numbers that hang together.** An eye that looks as if nothing had changed often has one of these:

- The lids open for the power only as far as the first number of each line in `Powers` says, from 0 to 1. Whoever leaves out `Powers` has 0 there, and then `OpenOf` shows nothing.
- `OpenOf` and `StillOf` are parts of the same hundred, and `StillOf` is 100 if it is left out. So `OpenOf` 100 needs `StillOf` 0. What is left of the hundred narrows the lids.
- With `Droop` a tap, the power and a fight take the upper lid all the way up, also with `OpenOf` 0, and it hangs again after `AlertTime`, which is 9 seconds if it is left out. In somebody whom nothing startles that looks like surprise. `LiftAtTap` 0 leaves the lid where it is until the power shows, `LiftAtPower` 0 while it shows, and `LiftInFight` 0 in a fight. A number between 0 and 1 takes it a part of the way.
- `OpenOf` opens the lids from where they are then. So with `LiftAtPower` 0 the lid still goes up when `Powers` and `OpenOf` say so.
- The power comes by itself only out of a stare. So `CastEvery` and `CastOf` do nothing without `StareOf`.
- With `AwayOf` the look goes aside and down. The lids sink with it only if the style says `UpperBored`.
- `QuickOf`, `SlowOf` and `HalfOf` together are 100 at most.
- `GlanceOf`, `AwayOf` (or `AwayMost`, if there is one), `StareOf`, `EmberOf` and `GestureOf` together are 90 at most, and the eye has to look at you, or at its `HomeX` and `HomeY`, for half of its time.
- A gesture needs the row of `On::Rest` and `GestureOf`. An effect that a list names has to be among the `EYES_EFFECTS` of the pack too.
- A smile, a laugh, worry and anger need `SmileMost`, `LaughMost`, `WorryMost` and `AngerMost`: without them the lids stay level.

| If the person is | See |
| --- | --- |
| calm, in control of everything | [Calm](#calm-in-control) |
| proud, and enjoys a fight | [Proud](#proud-enjoys-a-fight) |
| loud, warm, quick to act | [Hot-headed](#hot-headed-warm) |
| kind, and cares for others | [Gentle](#gentle-kind) |
| shy, or easily frightened | [Shy](#shy-easily-frightened) |
| a child, or always sleepy | [Childlike](#childlike-sleepy) |
| curious, mocking, full of play | [Curious](#curious-playful) |
| a hunter, or like an animal | [Hunter](#hunter-animal) |
| empty, without any feeling | [Empty](#empty-without-feeling) |
| cold outside, angry inside | [Cold](#cold-quick-to-anger) |
| mad, out of control | [Mad](#mad-out-of-control) |
| weary, with a burden | [Weary](#weary-burdened) |
| always on guard, and never sleeps | [On guard](#on-guard-does-not-sleep) |
| exact, trained, dutiful | [Exact](#exact-disciplined) |
| not human, or a god | [Not human](#not-human-divine) |

#### Calm, in control

For example Makima and Itachi.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| Rests on you for a long time | `HoldFrom` 4 to 7, `HoldTo` 9 to 14, `LongOf` 20 to 35 | `makima` |
| Few blinks, slow and whole | `SlowOf` 30 to 50, `QuickOf` 0 to 5, `TwiceOf` 1000 | `makima` |
| Hardly looks aside, and is never bored | `GlanceOf` 3 to 10, `AwayOf` 0, `StareOf` 0 | `makima` |
| A tap does not startle: the lids stay | `OpenOf` 0, `StillOf` 100 | `makima` |
| Lets you wait before the power comes | `TapWaitFrom` 0.3 to 0.6, `TapWaitTo` 0.5 to 1 | `gaara` |
| Shaken: not moved, one slow blink afterwards | `On::ShakeLight` `Does::Unmoved`, `On::AfterShakeLight` `Does::SlowBlink` | `makima` |

**Rather not:** wide lids, trembling, `Heartbeat`, a glare.

#### Proud, enjoys a fight

For example Madara and Grimmjow.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| Lids half lowered at rest | `Droop` 0.2 to 0.45, `AlertTime` 1.5 to 3: [A lid that hangs](../main/apps/app_eyes/README.md#a-lid-that-hangs) | `madara` |
| A tap does not startle: the lid goes up only with the power, or not at all | `LiftAtTap` 0, and `LiftAtPower` 0 for "not at all" | `momoshiki_gold` |
| Looks aside slowly, and stays there | `JumpEach` 0.06 to 0.1, `SideLockFrom` 1 to 1.5, `SideLockTo` 2 to 3 | `madara` |
| Light shaking is beneath him, hard shaking is a fight | `On::ShakeLight` `Does::Unmoved`, `On::ShakeHard` `Does::Fight` | `madara`, `grimmjow` |
| Then the lids close slowly to a long glare | `On::AfterShakeHard` `Does::Glare`, `GlarePace` 3 to 5, `GlareFrom` 2 to 4, `GlareTo` 3 to 6 | `madara` |
| The lids rise slowly with pleasure for the power | `OpenOf` 80 to 100, `StillOf` 0 to 20, `SnapPace` 3 to 6 | `madara` |
| One heavy thrust | `On::Tap` with an effect of one push: `Pounce` is the one of a big cat | `grimmjow` |
| Smiles at rest, from above | `SmileMost` with `RestSmile`: together 0.15 is just seen, 0.4 is a clear smile | `naruto`, who is glad and not proud |

**Rather not:** dizziness, an X in the eye, fast blinks, worry.

#### Hot-headed, warm

For example Naruto and Rengoku.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| Fast blinks, often two in a row | `QuickOf` 50 to 80, `TwiceOf` 3 to 6, `LidShut` 0.05 to 0.06 | `naruto` |
| Looks about, and never rests for long | `GlanceOf` 40 to 70, `HoldFrom` 0.6 to 1.2, `HoldTo` 2 to 4 | `naruto` |
| Glad of a tap: the lids fly open | `OpenOf` 100, `StillOf` 0, `OpenLeast` 0.6 to 0.9, `SnapPace` 60 to 120 | `naruto`, `rengoku` |
| A grin, and a laugh with shut lids | `SmileMost` 0.7 to 1, `LaughMost` 1, `On::Tap` with `Grin` | `naruto` |
| Beams at you by himself | `On::Rest` with `Cheer`, `GestureOf` 10 to 20, `GestureEvery` 15 to 40 | `naruto` |
| Shaken: gets dizzy, and is knocked out | `On::ShakeLight` `Does::Dizzy`, `On::ShakeHard` `Does::KnockedOut` | `naruto` |
| Or fights at the lightest shaking, and beams when it is over | `On::ShakeLight` `Does::Fight`, `FightFrom` 0.06 to 0.1, `On::AfterShakeLight` `Does::Gesture` | `rengoku` |

**Rather not:** a long, cold stare, half-shut lids, waiting.

#### Gentle, kind

For example Tanjiro and Sakura.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| Soft, ordinary blinks | `LidOpen` 0.2 to 0.3, `QuickOf` 0 to 20, `HalfOf` 0 | `sakura` |
| Short looks aside, and always back to you | `AwayOf` 0, `SideTo` 0.4 to 0.6, `SideLockTo` 0.5 to 0.8 | `tanjiro` |
| A clear change at a tap: the lids open | `OpenOf` 100, `StillOf` 0, `OpenLeast` 0.7 to 0.9 | `tanjiro`, `sakura` |
| Or they narrow a little, and the eye is focused | `OpenOf` 0, `StillOf` 0, `NarrowWeak` 0.2 to 0.4, `NarrowStrong` 0.2 to 0.4 | No eye yet |
| Worries about somebody, and is relieved | `WorryMost` 0.5 to 1, `SmileMost` 0.3 to 0.6, `On::Rest` with `Concern` | `sakura` |
| Shaken: fights with worried lids, and gets dizzy when it is hard | `On::ShakeLight` `Does::Fight`, `FightSlant` -1 to -0.4, `On::ShakeHard` `Does::Dizzy` | `sakura` |
| Afterwards no menace: a short look without a light | `GlareGlow` 0, `GlareLight` 0, `GlareTo` 1 to 1.8 | `tanjiro` |

**Rather not:** `Negative`, `Blood`, `KillingIntent`, a long glare.

#### Shy, easily frightened

For example Hinata, and Sasuke as a boy.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| Cannot hold your look: it slips away, and comes back | `AwayOf` 60 to 90, `GlanceOf` 0, `HoldFrom` 1 to 2, `HoldTo` 2 to 3 | `hinata` |
| It slips down, and not to the side | `LookWide`, `LookUp` and `LookDown` of the style say how far each way goes | `styles/byakugan.h` |
| Looks to all sides, and never for long | `GlanceOf` 45 to 60, `SideLockFrom` 0.1 to 0.25, `SideLockTo` 0.3 to 0.6 | `sasuke_boy` |
| Is never quite still | `TinyJump` 0.03 to 0.08, `TinyFrom` 0.15 to 0.4 | `hinata`, `sasuke_boy` |
| A tap startles: the lids fly up | `OpenOf` 80 to 100, `StillOf` 0 to 20, `SnapPace` 80 to 120 | `sasuke_boy` |
| A finger pushes the look aside | `On::Finger` `Does::Push`, `FingerFar` 0.4 to 0.7 | `hinata` |
| Dizzy at light shaking | `On::ShakeLight` `Does::Dizzy`, `FightFrom` 0.08 to 0.13 | `hinata` |
| Never uses the power without being asked | `StareOf` 0 | `hinata` |

**Rather not:** a stare, a glare, a fight that is won.

#### Childlike, sleepy

For example Nezuko.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| Lids that sink half way again and again | `HalfOf` 35 to 75, `HalfTo` 0.6 to 0.9, `BriefOf` 15 to 30 | `nezuko`, `sleepy` |
| Slow blinks that open late | `SlowOf` 30 to 50, `LidOpen` 0.35 to 0.6 | `nezuko` |
| Drifts off, and comes back late | `AwayOf` 20 to 45, `AwayHeldFrom` 1.5 to 3, `AwayHeldTo` 3 to 5 | `nezuko` |
| Heavy lids also between the blinks | `Droop` 0.2 to 0.4, `AlertTime` 1.5 to 3 | No eye yet |
| Nods off, and starts up again | `On::Rest` with an effect that lowers `Upper`, `GestureOf` 10 to 20. The one of the picture is only in [the tests](../tests/eye_leaning.h) | No eye yet |
| Torn awake by a tap | `OpenOf` 100, `StillOf` 0, `SnapPace` 80 to 100 | `nezuko` |
| Shaken: rocked to sleep | `On::ShakeLight` `Does::Rocked`, `On::AfterShakeLight` `Does::Sleep` | `nezuko` |

**Rather not:** menace, a hard glare, a long look at you.

#### Curious, playful

For example Nova and Urashiki.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| Has to look at everything, near and far | `GlanceOf` 40 to 70, `SideFrom` 0.2 to 0.4, `SideTo` 1 | `curious`, `urashiki` |
| For an instant, or for longer | `SideLockFrom` 0.1 to 0.25, `SideLockTo` 0.6 to 1.8 | `curious` |
| No two blinks alike | `BlinkVaries` 0.25 to 0.4, `QuickOf` 25 to 40, `HalfOf` 20 to 35 | `curious`, `urashiki` |
| Surprised by a tap, now and then or every time | `OpenOf` 40 to 100, `StillOf` 0 to 20, `SnapPace` 80 to 100 | `curious` |
| Plays with the power by itself, out of a stare | `StareOf` 8 to 20, `CastEvery` 20 to 40, `CastOf` 1 to 2 | `curious` |
| A small joke when nobody asks | `On::Rest` with an effect of its own, `GestureOf` 10 to 20 | `naruto` |
| Gets bored, and more so the longer nobody comes | `AwayOf` 0 to 10, `AwayMost` 25 to 40, `BoredAfter` 60 to 300. `AwayOf` alone is the same at every hour | `urashiki` |

**Rather not:** long rests, slow lids, `KillingIntent`.

#### Hunter, animal

For example Orochimaru and Mihawk.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| Waits for a long time without a blink | `HoldFrom` 6 to 9, `HoldTo` 12 to 18, `LongOf` 20 to 40, `LongTo` 20 to 30 | `orochimaru`, `hawk` |
| Is quite still while it waits | `TinyJump` 0.004 to 0.01, `TinyFrom` 2 to 3 | `orochimaru`, `hawk` |
| Waits once more before it strikes | `CastHoldFrom` 0.7 to 1.2, `CastHoldTo` 1.5 to 2.5 | `orochimaru`, `hawk` |
| Then strikes at once | `On::Tap` with `Strike`, `HawkStrike` or `Pounce` | `orochimaru`, `hawk`, `grimmjow` |
| Follows a finger slowly, as something that moves | `On::Finger` `Does::Look`, `FingerPace` 2 to 4 | `orochimaru`, `hawk` |
| Shaken: keeps its eye on you, and the lids spring open when it is hard | `On::ShakeLight` `Does::Unmoved`, `SpringOpen` 0.6 to 0.9 | `orochimaru` |
| Answers hard shaking with its power, when it is over | `On::AfterShakeHard` `Does::Power` | `hawk` |
| Enjoys it, with narrowed lids | `SmileMost` 0.2 to 0.4, `On::Rest` with `Relish` | `orochimaru` |
| A slit that narrows and opens | `slit=` in the drawing, and an effect with `Pupil`: [The pupil that narrows and opens](../main/apps/app_eyes/README.md#the-pupil) | None yet |

**Rather not:** restless looks, two blinks in a row, `Heartbeat`.

#### Empty, without feeling

For example Ulquiorra.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| The lids take no part in the power | `OpenOf` 0, `StillOf` 100 | `ulquiorra` |
| Slow blinks, all much alike | `SlowOf` 40 to 60, `QuickOf` 0, `BlinkVaries` 0.05 to 0.1 | `ulquiorra` |
| Is quite still while it rests | `TinyJump` 0 to 0.008, `TinyFrom` 2 to 3 | `ulquiorra` |
| Has no face | Leave out `SmileMost`, `LaughMost`, `WorryMost` and `AngerMost` | `ulquiorra` |
| Shaken: not moved, also when it is hard | `On::ShakeLight` `Does::Unmoved`, `On::AfterShakeLight` `Does::SlowBlink` | `ulquiorra` |
| Takes no notice of a finger | `On::Finger` `Does::Nothing` | `ulquiorra_segunda` |
| The light goes out of the iris | An effect with `Dark` or `Dim`: [The light that goes out](../main/apps/app_eyes/README.md#the-lids-and-the-look), such as `Eclipse` | `ulquiorra_segunda` |

**Rather not:** trembling, a grin, a glare, a gesture that shows a feeling.

#### Cold, quick to anger

For example Sasuke when he leaves the village, and Naruto with the Nine-Tails.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| Few looks aside, but far and fast | `GlanceOf` 10 to 20, `SideFrom` 0.7 to 0.9, `SideTo` 1, `JumpEach` 0.02 to 0.03 | `sasuke_leaving` |
| A tap provokes: the lids narrow at once | `OpenOf` 0, `StillOf` 0 to 20, `NarrowWeak` 0.7 to 1, `NarrowLeast` 0.7 to 0.9 | `sasuke_leaving`, `kyuubi` |
| No blink before the answer | `BlinkBefore` 0, `AsideBefore` 0 | `kyuubi` |
| Rage that is held back: the iris trembles | `TinyJump` 0.02 to 0.03, `TinyFrom` 0.08 to 0.12 | `kyuubi` |
| Angry lids at rest, and more so in a fight | `AngerMost` 0.8 to 1, `RestSlant` 0.2 to 0.5, `FightSlant` 1 | `kyuubi` |
| Light shaking is enough for a fight | `On::ShakeLight` `Does::Fight`, `FightFrom` 0.06 to 0.12 | `kyuubi`, `sasuke_leaving` |
| Then a glare at once | `On::AfterShakeLight` `Does::Glare`, `GlarePace` 12 to 18 | `kyuubi`, `sasuke_leaving` |
| Sneers now and then | `SmileMost` 0.4 to 0.6 with angry lids, `On::Rest` with `Sneer` | `kyuubi` |

**Rather not:** soft blinks, dizziness, a smile with level lids.

#### Mad, out of control

For example the Hollow in Ichigo.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| Uneven blinks: fast, half, two at once | `BlinkVaries` 0.3 to 0.5, `QuickOf` 40 to 60, `HalfOf` 10 to 20, `TwiceOf` 4 to 8 | `hollow_ichigo` |
| Sudden, far jumps of the look | `GlanceOf` 50 to 70, `SideFrom` 0.7 to 0.9, `SideTo` 1, `SideLockFrom` 0.05 to 0.15 | `hollow_ichigo` |
| Never rests | `HoldFrom` 0.4 to 0.8, `HoldTo` 1.5 to 2.5, `TinyJump` 0.05 to 0.08 | `hollow_ichigo` |
| Is suddenly there, close and wide open | `StareOf` 20 to 30, `StareEvery` 5 to 10, `StareNear` 0.04 to 0.06, `SnapPace` 80 to 110 | `hollow_ichigo` |
| Shakes with laughter | `On::Tap` with `Laugh` | `hollow_ichigo` |
| Shaken hard: jumps at once, and into the corners | `On::ShakeHard` `Does::Fight`, `FightFrom` 0.08 to 0.13, `FightNear` 0.8 to 1 | `hollow_ichigo` |
| Laughs for as long as it is shaken weakly | `On::ShakeLight` `Does::Gesture`, `On::ShakeHard` `Does::Fight` | `hollow_ichigo` |

**Rather not:** a regular rhythm, rest, soft lids.

#### Weary, burdened

For example Nagato and Kakashi.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| Slow, heavy blinks, far apart | `SlowOf` 45 to 65, `QuickOf` 0, `LidOpen` 0.35 to 0.6 | `nagato`, `kakashi` |
| Some of them only half | `HalfOf` 25 to 40 | `kakashi` |
| A look that drifts away | `AwayOf` 25 to 40 | `kakashi` |
| Or hardly any look, and then for long | `GlanceOf` 5 to 12, `SideLockFrom` 2 to 3, `SideLockTo` 4 to 6 | `nagato` |
| After the power there is none for a while | `CastAgain` 1.5 to 3 | `nagato` |
| The lids sink after the power | `Powers`, with `true` at the end of each line | `nezuko` |
| Heavy lids at rest, and too tired to lift them for the power | `Droop` 0.15 to 0.4, `LiftAtTap` 0, `LiftAtPower` 0 | `kakashi` |
| Lets shaking happen | `On::ShakeLight` `Does::Unmoved`, `On::AfterShakeLight` `Does::SlowBlink` | `nagato`, `kakashi` |

**Rather not:** haste, wide lids, double blinks.

#### On guard, does not sleep

For example Gaara.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| Never blinks. Only if a source says so | `BlinkOf` 0, `BlinkEnds` 0, `BlinkBefore` 0, `BlinkAfterPower` 0, `BlinkDip` 0 | `gaara` |
| Or blinks seldom, and so fast that it is hardly seen | `HoldFrom` 6 to 10, `HoldTo` 12 to 18, `QuickOf` 30 to 100, `LidShut` 0.035 to 0.045 | `hawk` |
| Lids that never sink | `HalfOf` 0, `AwayOf` 0, and no `Droop` | `gaara` |
| Closes in slowly on you | `On::Tap` with `SandCoffin` or `KillingIntent` | `gaara`, `orochimaru` |
| Sits awake at night, and looks up | `On::Rest` with `MoonGaze`, `GestureOf` 20 to 40 | `gaara` |
| Feels a finger, and does not look at it | `On::Finger` `Does::Nothing`, `FingerTight` 0.05 to 0.1 | `gaara` |
| Stays awake for long after shaking | `AlertTime` 20 to 40 | `gaara` |

**Rather not:** half-shut lids, boredom, `Does::Sleep`.

#### Exact, disciplined

For example Neji, and Sasuke with the Eternal Mangekyo.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| One short blink, and each like the last | `BlinkVaries` 0 to 0.03, `TwiceOf` 1000, `QuickOf` 0, `SlowOf` 0, `HalfOf` 0 | `neji` |
| Looks at you and at nothing else | `GlanceOf` 0, `AwayOf` 0 | `neji` |
| Reads you, and comes a little nearer | `StareOf` 30 to 50, `StareEvery` 10 to 20, `StareNear` 0.04 to 0.06 | `neji` |
| Nothing around the power is left to chance | `PaceVaries` 0 to 0.03, `StillOf` 100 | `neji` |
| Shaken: nothing, and short, exact jumps when it is hard | `On::ShakeLight` `Does::Unmoved`, `On::ShakeHard` `Does::Fight` | `neji`, `sasuke_eternal` |
| Blinks like a clock | `BlinkEvery` 3 to 8: [When it blinks](../main/apps/app_eyes/README.md#when-it-blinks) | No eye yet |
| Looks to the place of a tap | `TapLook` 0.6 to 1 | `sasuke_team`, `shin` |

**Rather not:** a blink before the power, half blinks, a gesture that is a joke.

#### Not human, divine

For example Kaguya, Muzan and Momoshiki.

| What is seen | The lines that say it | Who does it |
| --- | --- | --- |
| The lids go down and come up very slowly | `LidShut` 0.5 to 1, `LidOpen` 0.5 to 1 | `kaguya` |
| The look glides, and does not jump | `JumpLeast` 0.3 to 0.8, `JumpEach` 0.3 to 0.6 | `kaguya`, `sennin` |
| Nothing trembles | `TinyJump` 0 | `kaguya`, `muzan` |
| Rests for a time that is not human | `HoldFrom` 10 to 14, `HoldTo` 18 to 26 | `kaguya`, `momoshiki` |
| Looks past you, always in the same way | `AwayOf` 90, `AwayFrom` and `AwayTo` nearly the same | `muzan` |
| Its look rests on another place, and comes to you when it likes | `HomeX` and `HomeY` other than 0: [where the look rests](../main/apps/app_eyes/README.md#the-answer-to-a-tap-and-where-the-look-rests) | No eye yet |
| Comes to you softly at a tap | `TapComes` 0.3 to 0.6 | `orochimaru` |
| Shaken: not moved, and then a long look | `On::ShakeLight` `Does::Unmoved`, `On::AfterShakeLight` `Does::Gaze` | `kaguya`, `muzan` |
| Gives hard blows back: the pattern is pushed out | `BlowTight` -0.15 to -0.08 | `momoshiki_gold` |

**Rather not:** small, nervous movements, fast blinks, a face.

#### For every kind

- **A signature.** The first name in the row of `On::Tap` is what people know this eye by, and it belongs to nobody else in the pack. [Whose trait it is](#whose-trait-it-is) says what the effects of the shelf stand for. If none fits, write [one of its own](../main/apps/app_eyes/README.md#add-an-effect), or say `{On::Tap, Does::Look}`.
- **Something small by itself.** A [gesture](../main/apps/app_eyes/README.md#gestures) says more about a person than another number: `GestureOf`, `GestureEvery` and the row of `On::Rest`.
- **What it never does.** The list [`Never`](../main/apps/app_eyes/README.md#what-it-never-does), so that the sheet can hold the eye to it. Take it from the line *Never* of the profile, and not from the *Rather not* above.
- **A finger.** The pattern turns only with `Turns = true`, which is the trait of the Sharingan. Any other eye has a row for `On::Finger`: it looks at the finger, is pushed by it, or takes no notice.
- **Shaking.** Every character has a row for `On::ShakeLight`. A fight is a trait, and so are the answer to hard shaking (`On::ShakeHard`), what comes when it is over (`On::AfterShakeLight`, `On::AfterShakeHard`), and how far the lids slant meanwhile (`FightSlant`, `ShakenSlant`, `RestSlant`, which do nothing without `AngerMost` or `WorryMost`). `Does::Disturbed`, and `Does::Blink` when it is over, is nobody's trait. An X in the eye suits only somebody whom it does not make ridiculous. [All of it](../main/apps/app_eyes/README.md#what-it-does-when-something-happens).
- **Light.** A glare that glows (`GlareGlow`, `GlareLight`) and a glow by itself (`EmberOf`) are the Uchiha's. Leave them out unless a source shows a light in the eye.
- **What the power costs.** `Powers` has a line for each of the four kinds of eye. For a person who is of no such kind write the same line four times, as `makima` does.

### Whose trait it is

An effect or a change stands for something: a power, a feeling, a kind of eye. Name one in a pack if that is part of the story of your eye.

| What is seen | Part | Whose trait, or what for | Not for |
| --- | --- | --- | --- |
| The pattern turns by itself | `Turn` | Tomoe and Mangekyo of the Sharingan | The Byakugan, a slit, an eye with an above and a below. Only a character with `Turns = true` can show it |
| Blood runs from the lid | `Blood` | Amaterasu: Itachi and Sasuke. Only eyes with the tag `bleeds` can show it | Everybody else |
| The picture becomes its negative | `Negative` | Another world: Tsukuyomi, Itachi | An ending for any eye |
| The rings are pushed out | `RingPush` | The Rinnegan. Only eyes without a white can show it | Eyes with a white |
| The pattern is seen twice | `Afterimage` | Great speed, such as that of Ulquiorra | Calm eyes, eyes without shapes |
| The iris shines | `Glow` | A power that is seen as light in the story | What every eye does |
| Comes nearer in two pulls | `Farsight` | Sees far: the Byakugan | |
| The look slips away and comes back, then two soft beats | `SoftBeats` | Shyness, and then courage: Hinata | Cold and proud characters |
| The light swells three times, each time brighter | `Tide` | The moon and its tide: Toneri | Quick eyes |
| Lights up at once, and the look jumps to a place beside you | `Omen` | Sees what is not here: the Jogan of Boruto | An eye that never leaves you |
| Comes slowly nearer in the dark | `Loom` | Somebody hidden, of whom only the eye is seen: Imu | Warm characters |
| Draws back behind closing lids, then is there with wide ones | `Strike` | A snake: Orochimaru | Kind characters |
| The lids close in slowly until a narrow gap looks at you | `KillingIntent` | Somebody who fixes you, and you cannot move: Orochimaru | Lively eyes |
| Takes aim, then one thrust | `HawkStrike` | A hawk: Mihawk | Kind characters |
| The lids narrow, and the look follows something from one side to the other | `Quarry`, as a gesture | A hunter: Mihawk | Imu, sleepy eyes |
| The look and the upper lid sink slowly, and rise again | `FromAbove`, as a gesture | A ruler before whom others kneel: Imu | Warm and lively eyes |
| Three waves run out inside the iris | `RingWave` | An eye with rings and a white, made for Mihawk | The Rinnegan, which has `RingPush` |
| The iris thumps | `Heartbeat` | Fear, love, life, or a beast that wakes | Cold and empty characters |
| A worried look aside and back, the lids turn firm and angry, one hard thump | `SingleBlow` | A decision and a fist: Sakura | Calm eyes |
| The iris closes in slowly under calm lids, then one hard press of iris and lids | `SandCoffin` | Sand that closes around somebody: Gaara | Eyes without a white |
| A gesture: looks up for some seconds without a move | `MoonGaze` | Somebody who sits awake at night: Gaara | Lively eyes |
| A gesture: a small smile with narrowed lids, slowly | `Relish` | Somebody who enjoys it: Orochimaru | Kind characters |
| A gesture: a worried look aside, then a small smile | `Concern` | Somebody who worries about others: Sakura | Cold characters |
| A gesture: looks down with worried lids, then a small smile | `ShySmile` | Somebody shy who cares for others: Hinata | Proud and cold characters |
| A gesture: the lids go cold at once and stay so | `Verdict` | Somebody who judges: Neji | Kind characters |
| A gesture: the lids press twice, the second time harder | `Pang` | An eye that hurts: Toneri | An eye at peace |
| A gesture: the lids narrow, and the iris draws together slowly | `Discern` | Somebody who looks for what you hide: the grown Boruto | Dreamy eyes |
| The iris shrinks and trembles | `Clench` | Rage held back | Calm eyes |
| Light gathers and is shot | `Cero` | The Hollows of Bleach | Other series |
| Shakes with laughter, then is there | `Laugh` | The Hollow in Ichigo | Cold and gentle characters |
| Crouches under low lids, then leaps | `Pounce` | A big cat: Grimmjow | Kind characters |
| Looks you over in three jumps, then the iris draws together | `Appraise`, as a gesture | Somebody who measures: Ulquiorra | Warm characters |
| The upper lid sinks and slants with the inner corner up | `Sorrow`, as a gesture | Sadness: the second release of Ulquiorra | Proud characters |
| Looks aside, grins and shakes a few times | `Snicker`, as a gesture | Mockery: the Hollow in Ichigo | Cold and gentle characters |
| Grins under a low lid, for long | `Smirk`, as a gesture | Sure of himself: Grimmjow | Kind characters |
| The dark runs over the iris, and a ring is left | `Eclipse` | Despair: the second release of Ulquiorra. Only eyes with a white can show it | An eye whose power is a light |
| The iris draws far back and returns slowly | `Recede` | Nobody has it today. Only eyes with a white can show it | An eye whose power is an attack |
| Light gathers in three waves | `ChakraSurge` | Chakra that wells up: Naruto | |
| The lower lid comes up, then the eye is wide open | `Grin` | Naruto himself | Cold and calm characters |
| The lower lid comes up, with a light in the look | `Beam`, as a gesture | Rengoku | Cold and calm characters |
| The iris shrinks and trembles, breaks open and stands still | `Outbreak` | Rage that breaks out and is stopped: Naruto with the Nine-Tails | Calm eyes |
| The pattern draws together, then the lids open once, slowly | `Gather` | Strength out of stillness: Naruto in Sage Mode | Restless eyes |
| The look is up and aside at once, then back on you | `Sense` | Notices what nobody sees: Naruto in Six Paths Sage Mode | An eye that never leaves you |
| A blink, a laugh with shut lids, a grin | `Cheer`, as a gesture | Naruto himself, who wants to be noticed | Cold and calm characters |
| The lower lid creeps up under an angry upper one | `Sneer`, as a gesture | Naruto with the Nine-Tails | Gentle eyes, and level lids: there it is a smile |
| The lid sinks half way and rises, slowly | `DeepBreath`, as a gesture | Stillness: Naruto in Sage Mode | Restless eyes |
| The look goes up and aside, with narrower lids, and is back | `Notice`, as a gesture | Naruto in Six Paths Sage Mode | An eye that never leaves you |
| Two glints | `Twinkle` | Light, playful, magic: `nova` | |
| A new tomoe, the first Mangekyo, the Eternal one | the changes `Tomoe`, `Awakening`, `Eternal` | The Sharingan | |
| Ripples push the old eye out | the change `Ripples`, and `Waves` for an eye that does not turn | The Rinnegan | |
| The pattern is sucked into the pupil | the change `Kamui` | Obito and Kakashi. It is bound to their eye | Everybody else |
| The pattern spins into rings | the change `Rings` | One Mangekyo to another | An eye that does not turn: it never gets this change, also if its pack names it |
| The blades fold over and snap shut | the change `Snap` | Two Mangekyo of three simple blades, such as Shin and Naori | An eye that does not turn |
| The pupil opens as in the dark, and closes on the next eye | the change `Dilate` | Nobody's alone: an eye with a pupil, and one without | A character whom nothing surprises |
| The pupil flows into another form | the change `NewPupil` | One person whose eye changes: Naruto and his powers | Eyes whose pattern is of many shapes |
| The pattern comes out of the iris, and sinks back | the change `Surface` | One eye at rest and in use: the Byakugan | Two different eyes |
| The new eye grows out of the pupil | the change `Bloom` | An eye that becomes one of another kind: the Tenseigan | |
| The light goes out, and the next eye lights up in the dark | the change `Kindle` | An eye without a white that is light itself: the Jogan | An eye with a white |
| A glare with a light in it after shaking, and a glow by itself | `GlareGlow`, `GlareLight` and `EmberOf` in the character | The Uchiha | Eyes whose power is no light: leave them out |

A slit that narrows, the trait of a snake, a cat and a fox, is possible, and no effect on the shelf does it yet: [The pupil that narrows and opens](../main/apps/app_eyes/README.md#the-pupil). What each effect does exactly is on [the page of the effects](../main/apps/app_eyes/effects/README.md), and what a change does on [that of the changes](../main/apps/app_eyes/changes/README.md). What a part costs in time is in [the guide](../main/apps/app_eyes/README.md#what-a-part-costs).

### From a source to a number

An example: Makima of *Chainsaw Man*. Her [profile](../main/apps/app_eyes/packs/chainsaw/README.md#profiles) is on the page of her pack, and her file is [`characters/makima.h`](../main/apps/app_eyes/characters/makima.h). Her kind is [calm, in control](#calm-in-control).

| What the source says | What it means for the eye | What it became |
| --- | --- | --- |
| "Usually quiet and stoic", and an "extremely stoic and calm demeanor" while she kills. [Slashfilm on episode 9](https://www.slashfilm.com/1129269/chainsaw-man-episode-9-finally-unleashes-makimas-power/) | She rests on you, blinks seldom and slowly, and a tap does not startle her. That she blinks seldom is a conclusion: no source says how she blinks, and her profile lists it as not known. | `HoldFrom` 6, `HoldTo` 12, `SlowOf` 30, `GlanceOf` 3, `OpenOf` 0, `StillOf` 100 |
| Shot on the way to Kyoto, she survives, and "she denies getting shot at all". [List of episodes](https://en.wikipedia.org/wiki/List_of_Chainsaw_Man_episodes), Slashfilm | Shaking does not move her. | `On::ShakeLight` `Does::Unmoved`, `On::AfterShakeLight` `Does::SlowBlink` |
| She has prisoners recite names and makes signs with her hands. Far away her enemies are crushed, and the prisoners fall dead "one by one". The same two pages | Her signature is a grip: the rings draw in around the pupil in steps, and nothing else moves. There is no light in the scene. | An effect of her own with the channel `Tight`, not made yet. `EmberOf` 0 and `GlareLight` 0 |

The heart of the file, without the numbers of pace:

```c++
#pragma once
#include "../engine/kinds/character.h"

namespace eyes::feel {

inline constexpr float HoldFrom   = 6.0f;   // She rests on you for so long,
inline constexpr float HoldTo     = 12.0f;
inline constexpr int LongOf       = 30;     // and often for much longer,
inline constexpr float LongTo     = 16.0f;
inline constexpr int GlanceOf     = 3;      // and hardly ever looks aside.
inline constexpr int SlowOf       = 30;     // Her blinks are whole, many are slow,
inline constexpr int TwiceOf      = 1000;   // and never two in a row.
inline constexpr int OpenOf       = 0;      // A tap does not move her lids.
inline constexpr int StillOf      = 100;
inline constexpr float GlareLight = 0.0f;   // No light, also not when the lids narrow.
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"every"}}},
    {On::ShakeLight,      Does::Unmoved},    // Shaking does not move her,
    {On::AfterShakeLight, Does::SlowBlink},  // and after it she blinks once, slowly.
};
// clang-format on

}  // namespace eyes::feel
```

`count` gives 5.3 blinks and 0.1 glances aside in a minute for the whole file. The grip is still missing, so her tap shows `every` effect: what her pack has, until the effect is made. A character that is finished names its own.

## How a change is proven

Two questions decide which proofs a change needs:

| | Nothing should look different | Something should look different |
| --- | --- | --- |
| **It should cost nothing** (a new field, a tidier file, a new part that waits on its shelf) | Films the same, objects the same, tests | Films of what changed, objects the same for the default, tests |
| **The drawing works differently** | Films the same, tests, faults, a run on the watch | All of it, and the agreement of the maintainer beforehand |

One rule applies to all changes: **what an old pack does not use changes nothing in its pictures.** Its films stay as they were. Its code does not: every watch has all that the engine can do, because the file may ask for it. So a new thing in the drawing says what it costs every watch, in cycles and in bytes of the fast memory: with `tools/watch_count/count.py` and `tools/fast_memory.py`, before and after.

### 1. Compare the pictures

**The sums.** `tests/pictures/<pack>.txt` keeps what every pack shows, as sums: twenty minutes of the life of each eye, each effect that it can show, a finger, a hand that shakes, and the keys. One bit in one pixel makes another sum. The tests `pictures_*` compare, and name the eyes and the effects that show something else. If that is what you wanted, look at them, write the sums anew, and commit them with your change:

```bash
python3 tests/pictures.py              # of all packs; or name one
git diff --stat tests/pictures         # which packs look different now
```

The sums are the same on every computer. For that these programs have a sine, a logarithm and the like of their own, `tests/same_math.cpp`: those of macOS and of Linux differ in the last bit now and then. In a merge conflict take either side and write them anew. If two changes meet, both of which look different, the sums of neither are right: write them after the merge.

**The films.** The sums do not show what is different. A film does.

The engine throws its own dice from a fixed seed. The same code always makes the same film, so two films can be compared byte for byte. Make them before and after the change:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja
films() {
    cmake --build build/eyes_preview --target eyes_preview gaze_preview && mkdir -p $1 &&
    build/eyes_preview/eyes_preview $1/pictures &&                                   # every eye at rest, and the changes
    build/eyes_preview/gaze_preview film   $1/itachi.rgb  itachi 60 &&               # a minute of life
    build/eyes_preview/gaze_preview film   $1/eternal.rgb sasuke_eternal 60 &&       # the heaviest eye
    build/eyes_preview/gaze_preview effect $1/negative.rgb shisui negative &&
    build/eyes_preview/gaze_preview effect $1/blood.rgb itachi blood
}
films build/films-before      # then make your change
films build/films-after
diff -r build/films-before build/films-after && echo "the same"
```

`eyes_preview` needs one component: `python3 fetch_repos.py mooncake-ui`, once. Beside each film is a text file with the pose of each picture. If a film differs, compare these first: a pose that differs is a fault of the model, and the same poses with other pixels are one of the drawing.

Some of this is in the tests already. `eye_styles_same` and its neighbours compare what two builds draw, for example one whose numbers are constants and one that reads the same numbers from memory.

### 2. Compare the machine code

A film shows what is drawn, not what it costs. A new pack, or a new file on a shelf that the default does not name, leaves the objects of the default as they are. So does a change that only tidies. A new thing in the drawing does not, and says what it costs. Compare the objects that the compiler for the watch makes. This needs ESP-IDF, but no watch:

```bash
idf.py -DIDF_TARGET=esp32s3 build && cp -R build/esp-idf/main build/objects-before     # before
idf.py build                                                                           # after, in the same folder
python3 tools/compare_objects.py build/objects-before build/esp-idf/main app_eyes      # app_eyes: only the objects of the eye
```

An object that is the same does the same work in the same time. This is the strongest proof that is possible without a watch: see [the empty base class](#lessons). The tool ignores names and line numbers.

### 3. Test with deliberate faults

`python3 tools/check.py tests` runs all tests. GitHub runs them in four shares side by side, `tests 1/4` to `tests 4/4`; `tools/test_shares.py` deals them out by itself, and the job *Tests* fails if a test is in none. A test for something new must fail when it is broken. `tests/eye_faults.py` checks this: it puts one deliberate fault after the other into a copy of the code and looks whether a test finds it. Add faults for a new part of the engine. The whole list takes a long time. With names behind the command, only these faults are tried:

```bash
python3 tests/eye_faults.py "the lids cut the resting iris"
```

### 4. The cost sheet

`build/eyes_preview/eye_cost_test` counts what the default asks of the drawing, and fails if that is more than a watch has ever drawn in time. For a pack or a part, `eye_cost_pack_<name>` and the similar programs only report. Put their output into the pull request. [What a part costs](../main/apps/app_eyes/README.md#what-a-part-costs) says how to read them.

**The work of the processor, without a watch.** The cost sheet counts edges and pixels, and not what the compiler of the watch makes of the code. `tools/watch_count/count.py` takes the objects of a measuring firmware and runs one eye with one power on a machine that knows the instructions of the chip. It says how many cycles each part of a picture takes, and writes beside each instruction how often it is done. You need ESP-IDF and a C++ compiler, and nothing is installed:

```bash
python3 tools/watch_count/count.py build/measure sasuke_eternal Glow     # the folder of the build, an eye, and a power or "fight"
```

For `fight` take an eye that fights at once when the watch is shaken, such as `indra`. One whose character is not moved by that only shows its pattern.

Use it to compare two builds, and to find the instructions that cost. It leaves out the waiting for the slow memory: where it was compared, for the edges and the pixels of the outlines, a watch took up to a fifth more. So its number is a count and not a measurement, and the run on the watch still has the last word. An instruction that it does not know yet stops it, with the place: add it in `machine.cpp`.

### 5. A run on the watch

The counts of the cost sheet are not times. A change that makes the drawing work differently is measured once on a watch, by a maintainer, before it goes into `main`:

- Build it with `-DSTOPWATCH_EYES_PROFILE=ON`. A run takes up to 300 seconds and prints over the serial port.
- A pack of the tests builds in the same way: `-DEYES_PACK=../../../../tests/packs/two_skins`. The build writes the file of such a pack by itself.
- The eyes have the styles, the characters, the effects and the changes of the file of their pack. The engine is the same for every pack. The watch makes the tables of the drawing in the size of the iris that the file says: read its line `fast memory left`, too. If it is no measuring firmware, it shows the pack that lies in the partition `packs`, before the one that it was built with: [Two places on the watch](../main/apps/app_eyes/engine/pack/FORMAT.md#two-places-on-the-watch). The measuring firmware was run with the default pack and with `byakugan`, last on 28 December 2026 at 4b04d215, with the styles, characters, effects and changes of their files: no picture was torn or late. Nobody looked at the screen in these runs. The pack in the partition has not been tried on a watch yet.
- **The pace is not a matter of the run.** The engine finds 59 or 30 pictures a second for each scene by itself ([the pace](ARCHITECTURE.md#the-pace)), so no pack needs a run to set something. The run is for changes of the engine and for the default.
- **Required result of the default:** no picture late, none torn, none at 30 (`slow=0`), `parts outside: none`, and in the `ROOM` line of each scene `bears` of 0.5 ms or more. Another pack must have none torn, and may have one or two late where the pace goes down.
- Keep the log of the run before, and compare scene by scene. The [dice](#lessons) change the numbers from run to run.

If you have no watch, say so in the pull request. Packs that have not been measured say "not measured" on their page.

## The first start of a firmware

A firmware is not given to anybody before its normal image has opened the eyes on a watch once. The measuring firmware does not replace that: it has no launcher, does not look for a pack in the partition, and is often built with another pack. A build with one more option needs no hand:

```bash
idf.py -B build/opens -DIDF_TARGET=esp32s3 -DSTOPWATCH_EYES_OPENS=ON build    # and -DEYES_PACK=<name>, as in the firmware that is given out
```

Its launcher opens the eyes three seconds after the start. Each eye is shown for three seconds and tapped once, and then the app closes, opens a second time for one eye, and closes again. After that the watch is as any other one. The rest of the firmware is the same: only the launcher and `app_eyes.cpp` know of the option (`by_itself.h`).

The log must have, and a restart in between is a fault:

- the line `… eyes from a pack of … bytes`, or `… eyes from place … of the partition for packs`;
- after each eye the line `stack left: … of the main task, … of the other core`. Less than 1,000 bytes of either is too little for the next change;
- `opened by itself: done` at the end.

Flashing it is for a person to allow: [Never without a person](../AGENTS.md#never-without-a-person).

## When something goes wrong

What tools say, what it most likely is, and what to do. The messages are those of the tools in December 2026. A picture that comes late is another matter: [What a part costs](../main/apps/app_eyes/README.md#what-a-part-costs).

### A pack or an eye

| What you see | What it most likely is | What to do |
| --- | --- | --- |
| `README.zh-CN.md does not list, or not as the pack says now: …` and `There is no docs/images/eyes/<pack>.png` | The pack is new, or its eyes or their names have changed. The list in the READMEs was not made again. This also comes when a name was taken out of one language only. | `python3 tools/readme_media/make_media.py list`, which needs numpy and Pillow. Commit the READMEs and the picture |
| `packs/<name>/README.md: it must begin with '# <name>: ' and what the pack is called` | The pack has no page, or its page is a copy that still has the heading of the other pack | Write the page: [Make a pack](../main/apps/app_eyes/packs/README.md#make-a-pack) |
| The check *Page* fails with `zh, the shelf: "…" is left in "…"` | A word of the living page is missing or still English in Chinese (`zh`) or Japanese (`ja`) | Translate it in `tools/eyes_web/page/words/`. The name of a pack or of an eye is not this case: without a translation the page shows the English one. |
| `eye_designs.cpp is not what the drawings give: run the tool without --check, and commit what it writes` | A drawing has changed and the table was not baked again, or somebody edited the table by hand | `build/eyes_tool/bin/python tools/eyes/bake_eyes.py` |
| `packs/<name>/pack.h names an eye that has no file in patterns/: …` | A name in `EYES_ORDER` is misspelt, or the drawing is not in the commit | Compare it with the files of `tools/eyes/patterns/`, without `.py` |
| `Not kept: EYES_EFFECTS has only one effect that the eye … can show first. It needs two` | The other effects are not for this eye, or they only close the power, such as `Negative` | Look at *Which eyes* on [the page of the effects](../main/apps/app_eyes/effects/README.md) |
| `engine/…: it names the eye …: only a pack does that` | Something for one eye was written into the engine | Move it into the pack or a part. If the engine lacks something: [How the two meet](../CONTRIBUTING.md#how-the-two-meet) |

### A build or a check on the computer

| What you see | What it most likely is | What to do |
| --- | --- | --- |
| Another pack than expected, and `Irisling: the pack kimetsu. This build folder keeps that choice until another one is given.` | The build folder was given a pack earlier. It keeps it, also when the command does not name one. | A folder for each pack (`-B build/<pack>`), or `-DEYES_PACK=uchiha` to go back |
| `EYES_PACK=…: there is no …/pack.h. The packs are: …` | The name is misspelt, or the folder of the pack has no `pack.h` | Take a name from the list in the message |
| `… does not show what tests/pictures/….txt says` | Eyes of this pack look or behave in another way than before. The lines after it name them. | If you meant it: look at them, `python3 tests/pictures.py <pack>`, and commit the file. If not, your change has a fault |
| `Run this, and build again: python3 tools/eyes/write_packs.py …` | Something that the file of the pack is made from has changed: its `pack.h`, a style, a character, an effect, a change, a drawing. The lines before it name what. | Run the command, and commit `pack.bin` and `pack.sources` with your change |
| `The page needs Emscripten (emcc)`, or at the end `Not checked: page` | Emscripten is not installed or not active. Only this part needs it. | Leave this check to GitHub, and say so in the pull request. Or install it: [the page of the living page](../tools/eyes_web/README.md) |
| `The firmware needs a shell where ESP-IDF v5.5.5 is active` | The shell does not know ESP-IDF | Activate it, or leave the check to GitHub |
| `ModuleNotFoundError: No module named 'numpy'` | A drawing tool was started with the Python of the system | The environment of the drawing tools: [Add an eye](../main/apps/app_eyes/README.md#add-an-eye), step 2 |
| `ninja: error: unknown target 'eyes_preview'` | The component that writes PNG files is missing. CMake said so in a line: `Without eyes_preview, which writes PNG files`. | `python3 fetch_repos.py mooncake-ui`, then run CMake again |
| `(Not Run)` behind the names of tests, and `tests failed` | These tests were not built. `ctest` counts them as failed. | Name them behind `--target`, or build everything |
| `error: the frame size of … bytes is larger than 2560 bytes` | A function of the eyes keeps too much on the stack. The main task has 10,240 bytes in all, and the task on the other core 5,120. | Make the large value where it stays, or a member of something that lies in the memory. Do not raise the limit in `main/CMakeLists.txt`. |
| M5GFX does not build, or the component manager does not find a component | A space in the path, or `IDF_COMPONENT_LOCAL_STORAGE_URL` is set | [If the build fails](FLASH.md#build) |

### Git and GitHub

| What you see | What it most likely is | What to do |
| --- | --- | --- |
| `CONFLICT (content): Merge conflict in main/apps/app_eyes/packs/eye_designs.cpp` | Two branches each added or changed an eye. A tool writes this file. | Solve a conflict in a drawing by hand first. Of `eye_designs.cpp` take either side, run `tools/eyes/bake_eyes.py`, which writes the whole file anew, and `git add` it. |
| The Check of a pull request does not start, and GitHub says that a maintainer has to approve it | It is the first pull request of its author. GitHub waits then. Nothing is wrong with the change. | Wait. The maintainer starts it. |

### The watch

An AI agent stops here and asks: flashing, opening the port and resetting need [a clear yes](../AGENTS.md#never-without-a-person) each time.

| What you see | What it most likely is | What to do |
| --- | --- | --- |
| No serial port | The cable only charges, an older firmware uses the port for Talk or Monitor, or the firmware on the watch gives no port | [Find the serial port](FLASH.md#find-the-serial-port): leave these apps, or start the download mode with the power button |
| The port is listed, but `esptool.py` says `No serial data received` | The connection hangs on the side of the computer. Seen on macOS on 26 December 2026: the watch was in order. | Connect the device anew. Do not take the watch for broken, and do not erase it. |
| The watch restarts when a log is opened, or its screen stays dark and the log is empty | Opening the port sets two lines that can reset the chip or start the download mode. Seen on macOS with `pyserial` on 26 and 27 December 2026. | Open the port only when nobody uses the watch, and expect a restart |
| `***ERROR*** A stack overflow in task main has been detected`, and the watch restarts | A function took more of the stack than was left. The backtrace does not name it: the system only sees it when it changes to another task. | Build with the same options, and look for the largest `entry a1, …` in `xtensa-esp32s3-elf-objdump -d -C` of `irisling.elf` |

## Lessons

If pictures are late or torn, begin with [When a picture takes too long](PERFORMANCE.md): it is ordered by what you see.

`git show <id>` shows the commit with the details of each.

**Two throws of the dice in one expression** (`672fddd`, `a6080bf`). The side and the distance of a glance were two throws in one list of arguments. C++ does not say which comes first: Clang threw the side first, GCC on Linux the distance, and the eye behaved differently there. *One throw for each statement.*

**A pace that people had to set.** A pack said which of its scenes had 30 pictures a second, a style said it for one eye, a file for its effects, and a spin found it out by itself. That was four ways to one question, and each new eye needed a run on the watch to answer it. The answer was in the pictures all the time: a row of them that takes too long. *What the engine can see for itself is no setting.*

**An empty base class** (`6aeb9c2`, `fb82055`). The parts that wear a style inherited from a class that was empty in a build with one style. This was expected to cost nothing. But the compiler of the watch then chose other registers and other places on the stack in three functions. The pictures were the same, the measured code was not. *Now one line puts the members into the class itself, and the objects are byte for byte the old ones. Compare the objects instead of assuming.*

**A number that only some builds have** (`a7fcbb6`, `6ca8d14`). The height of a tall iris is a number of the pose, and a build without such an iris must not hold it. A member that holds nothing was not the way: it changed the code of the watch as it comes, as the empty base class had. A line of the preprocessor was not the way either: a build with one style can be tall, and the preprocessor cannot ask the style. *The number stands beside `press`, in a pair that is read and written as the float that it replaces (`engine/model/sized.h`). A build without a tall iris has the plain float, and its objects are the old ones. A test asks every reader and writer of `press` for the number that it was.*

**A number that passes a test and is seen** (`6ca8d14`). The height of an iris first came with its white, by the same part. Every test passed. The film showed the open eye stretching its iris for a sixth of a second after the first blink. *Look at the film at the pace of the watch before a hand-in. Now the height comes behind the lids of the first blink, as the size of an eye does.*

**A call for every two pixels** (`c86ce68`). The white of the eye was filled with `std::memcpy`, two pixels at a time. On a computer that is one instruction. The SDK of the chip builds with `-fno-builtin-memcpy`, so there it was a call each time: about 30 cycles for a pixel, more than a pixel of the whole iris. No count and no test on a computer could show it. The skin had the same calls again later (`c10ccdc`). *Use `__builtin_memcpy` in the drawing. The check of the firmware looks for such calls now (`63d5223`).*

**A division in a table** (`f22ecc3`). The chip divides floats in software. A table with two divisions for each of 800 steps made one picture take 18 ms: the one in which the lids of an eye with rings appear for the first time. *Divide before the loop. Also count the first picture of a scene: the measurement had left it out.*

**More numbers than registers.** The drawing of the outlines was one large function, and its loops had more numbers in work than the chip has registers: many instructions in them only fetched a number from the stack or put it back. The first version that did less work was hardly faster than the old one. *A function of its own for each loop that goes over every edge or every pixel, and one more for what is rare. Look at what the compiler of the watch makes of it, and not at the C++.*

**Memory that is called internal** (`e6164ea`). The stack of the task on the other core got a piece of the slow memory of the clock, because no piece of the fast one was left. Nothing failed. That core took up to 1.7 times as long, and 42 to 49 pictures of a run came late. *Read the line `fast memory left` in the log after each change that keeps something in memory.*

**A second life on the stack** (issue 190). An eye that begins anew made a whole new life as a local value and copied it over the old one. A life holds the players of all effects: 1.6 KB with the six effects of the default, 4 KB when a file could bring its own, and 10,368 bytes with a pack of 31 effects. The main task has 10,240. No test on a computer has so small a stack. The measuring firmware ran clean, as it was only started with small packs, and the first normal firmware with the large pack restarted each time the eyes were opened. *No value on the stack that grows with a pack. The build has a limit for each function now, tried with the largest pack that the engine takes. And a firmware is started once before it is given out.*

**Sending black strips** (`986a9a7`). Pictures were late, and the reason was first sought in the drawing. It was the bus: a black strip is drawn in 60 µs and needs up to 370 µs to be sent, and there are 17 of them. *Measure where the time goes before you make something faster.*

**A scene that changes with the dice.** Each run of the measuring firmware throws other dice, so the same scene of the same code costs more in one run and less in the next, for example when the eye begins to glow by itself in the middle of it. *One scene in one run is not a result. Its `MOST` lines show what was on the screen.*

**Keeping the other core awake** (`a6082be`, taken back in `a120fe5`). The other core was kept awake between the strips, to save the time of waking it. The run showed that it was awake without work for 0.85 ms of a picture, and that the heavy pictures cost as much as before. *Write down the goal before the run. Then the result decides whether the change stays.*

## Working in parallel

People and agents work on this repository at the same time. These rules keep their work apart.

**One task, one branch, one worktree.** `git worktree add ../irisling-<task> -b <task>` makes a separate folder with its own `build/`. Do not work in the folder of somebody else. The list of `git stash` is shared by all worktrees, so make a commit instead of a stash.

**One person joins the branches.** One person brings the branches into `main`, one after the other, and runs the checks after each. The others do not push to `main`. They hand over the head of their branch, what is proven, and what is not.

**One person uses the watch.** Usually there is one watch, and somebody wears it. One person flashes and measures. The others hand over a build and a question.

**Announce changes in shared places early.** Several branches change these: `effects/effects.h`, `changes/changes.h`, the lists in `engine/kinds/style.h` and `engine/kinds/habits.h`, `tests/eye_faults.py`, `tests/cost_measured.txt`, and the guide. New lines at the end merge by themselves in most cases, but two branches may take the same number for a field: whoever joins second takes the next one.

**The table of the eyes** is never merged by hand. Take either side of `packs/eye_designs.cpp` and of every `pack.bin` and `pack.sources`, run `tools/eyes/bake_eyes.py` and `tools/eyes/write_packs.py`, and commit what they write: the table, and the two files of each pack. Then write the sums of the pictures: `python3 tests/pictures.py`.

**A large move** is done by a script and not by hand, so that branches can cross it. When the folders of the app got their present form (`cd4cee9`), `tools/move_folders.py` moved the files and changed all paths, and nothing else was in that commit. Every open branch then crossed in four steps:

```bash
git merge MOVE^                                       # main as it was just before the move
python3 tools/move_folders.py && git commit -am "..."  # the same move, in this branch
git merge -s ours MOVE                                # the move of main: it is done here already
git merge main                                        # and what came after it
```

Conflicts in the first and the last step come from the branch and not from the move. [`tools/move_folders.py`](../tools/move_folders.py) has the details. It will be removed when the last branch has crossed.

**A busy computer.** The checks use all cores. `CHECK_JOBS=3 python3 tools/check.py` and `IDF_PY_BUILD_JOBS=3 idf.py build` leave some for others. A test that runs out of time under load is not a fault of the code: run it alone.

## Documentation

Change the pages in the same commit as the code. People and agents rely on them. Name files and functions, not line numbers. Say what is measured and when. `python3 tools/check.py folders` finds a link that leads nowhere, and a path in [AGENTS.md](../AGENTS.md) that does not exist.

There is no `llms.txt`. It is meant for websites, and `AGENTS.md` serves the same purpose: it ends with a list of all pages. A second list would have to be kept up to date, too.
