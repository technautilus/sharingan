# When a picture takes too long

For anybody, person or AI agent, whose eye stutters, tears or costs too much. Find what you see in the first table, and go to the section behind it. The words are in the [glossary](ARCHITECTURE.md#glossary).

**The rule.** A calm scene runs at 59 pictures a second: each may cost 16.8 ms. A heavy scene (the power, a glow, a fight) may run at an even 30 as a whole. No picture is ever torn, and no scene mixes the two paces. A design is not dropped because it is slow: it is made cheaper, or its heavy scenes run at 30.

## What you see, and what to do first

| What you see | What it most likely is | Do this first | Stop when |
| --- | --- | --- | --- |
| [Late pictures](#late-pictures): `late=` is not 0, or the eye stutters | The style: a skin, a line along the lids, a large iris. Then the glow on top of it | Read the `PARTS` line of that scene, and take the largest part first | `late=0`, and `bears` is 0.5 ms or more |
| [A tear](#a-tear): `TORN` in the log, or an edge across the picture | A row of pictures that each cost more than a refresh | The same as for late pictures | No `TORN` in a whole run |
| [`eye_cost_test` fails](#the-cost-test-fails) | The default asks for more: a part got into the pack `uchiha`, or the engine draws more | Look at `git diff` for a change that you did not mean for the default | The test passes with `tests/cost_measured.txt` untouched, or a watch has measured the new default |
| [`parts outside:` names a part](#too-little-fast-memory), or a build warns that little stays free | A new table, or a larger one | `python3 tools/fast_memory.py <folder of the build>`, and take back what you added last | `parts outside: none`, and 8 KB are free |
| [One scene bears a step less](#one-step-less-and-no-reason) (0.25 ms), and its code did not change | The dice, or the place of the code in the flash | Compare the number of pictures `with the power or a glow` in both logs | It is one step. Do not look further |
| [You have no watch](#without-a-watch) | | Run the cost sheet of your pack | You have written "not measured on a watch" in the pull request |

## Late pictures

**1. Find the scene.** You need the log of a [measuring run](../main/apps/app_eyes/README.md#on-the-watch). Only the person who has the watch flashes it. Without a log, go to [Without a watch](#without-a-watch).

```bash
grep -aE "^(POWER|PARTS|ROOM)" run.log
```

`POWER` names the scene and says `late=`. `ROOM` says `bears=`: so much more work every picture could take before one is late. `bears=none` means that some were late.

**2. See how much is too much.** Take the first number of `cost=` in the `ROOM` line. That is the heaviest picture.

| Heaviest `cost` | What it means |
| --- | --- |
| up to 17 ms | In time, mostly with 1 ms or more to spare. Done |
| 17 to 19 ms | In time or not, by how many come in a row. One cheaper part is mostly enough |
| 19 to 22 ms | Many late pictures. Change the design (step 4), or run the scene at 30 |
| more than 22 ms | Faster code alone will hardly do. Change the design and run the scene at 30 |

**3. Find the part.** Read the `PARTS` lines of the scene that say `with the power or a glow` (the skin has a line of its own), and hold them against this table. The numbers are ms for one picture.

| In `PARTS` | What it is | Default, 佐助 · 永恒 | With skin and line, 灶门炭治郎 |
| --- | --- | --- | --- |
| `edges` + `lay` | The outlines of the black shapes | 5.8 | 1.8 |
| `fill` | The colours of the iris and the white | 2.8 | 4.3 |
| `lids` | The lids, their shadow and the line along them | 2.9 | 4.2 |
| `halo` | The light around a glowing iris | 1.2 | 3.0 |
| `skin` | The skin around the eye | none | 3.5 |
| `iris` | The tables of the colours. Made anew while the light changes | 2.6 | 3.0 |
| `pose` | Setting up the lids, the ball and the halo | 1.6 | 2.1 |

Both are a glow, measured on 27 December 2026: the default at bc53ab5, and the measuring pack `drawn` at dc54985, which is not on `main`. In the default nothing was late, and it could bear 2.25 ms. In `drawn` 2 of 533 pictures were late.

All parts from `figure` on are sums of both cores. **1 ms less in one of them makes the picture about 0.5 ms shorter.**

**4. Change the design.** Take the part that is furthest above the default. `SkinEnd`, `IrisSize` and the widths of the line are in the style of your pack, `styles/<name>.h`. The outlines are in `tools/eyes/patterns/<name>.py`.

| The part | What to change in your pack | What it brings |
| --- | --- | --- |
| `skin` | Try the style without it: `SkinEnd = 0`. Then try a smaller iris | All of `skin`, and the dearer halo over it |
| `lids` | No line along the lids: all widths 0 | About 1.3 ms of `lids`, more for a wide line |
| `fill`, `skin`, `lids` together | A smaller `IrisSize`: everything is measured in it | Scene `turn`, whole size / 0.75 / 0.6: 15.0 / 12.2 / 10.7 ms of work. Three different eyes, so only a rough guide |
| `edges` + `lay` | Fewer outlines, and outlines with fewer edges. Fine hairs cost the most | `tenseigan` has 6 outlines where it had 12, and looks the same |
| Twice the outlines in one scene | Leave `Afterimage` out of `EYES_EFFECTS`: it draws the pattern twice | One heavy scene less |
| `halo` | A shorter glow: `EmberOf = 0` in the character stops the glow by itself, `GlareGlow = 0` the one after a fight | Fewer heavy scenes. A glow that stays costs the same |

What [the profile of the eye](DEVELOPMENT.md#the-character-of-an-eye) asks for stays. If that is what is dear, go to step 5.

Change one thing, and look at [the cost sheet](#without-a-watch) before you ask for a run.

**5. Let the heavy scenes run at 30.** An even 30 looks better than 59 with gaps. A pack asks for it with one line in its `pack.h`: `#define EYES_AT_30 Heavy`. [Heavy scenes at 30](../main/apps/app_eyes/packs/README.md#heavy-scenes-at-30) says which scenes that are. Measured on 27 and 28 December 2026 with `kimetsu`: none of its heavy scenes was late. If one eye is late when it is calm too, its style says `Even30 = true`, and it has 30 in all that it does: [An eye at an even 30](../main/apps/app_eyes/packs/README.md#an-eye-at-an-even-30). Without either line the engine does it by itself in only one place: a spin into another eye that is too heavy (`Rhythm`, `engine/model/rhythm.h`). The log counts the pictures at this pace as `slow=`.

**6. Only then the code.** See [What is still open](#what-is-still-open). Read [the traps](#traps) first.

**A good result:** `late=0 torn=0` in every scene, and `bears` of 0.5 ms or more. That is the rule for the default, and a good aim for a pack.

## A tear

The panel reads its memory from top to bottom while the watch writes the next picture behind it. A picture tears if writing falls a whole refresh behind.

This is a heavier form of being late. It takes a row of pictures that each cost more than a refresh. It has been seen once in the runs of 27 December 2026: the pack `three_sizes`, an eye at full size with a skin, a picture of 21.4 ms right after a late one.

1. Find it: `grep -a TORN run.log`. `lag=0.78..1.01` says how many refreshes after the reading line the first and the last strip came. A picture is whole while both are between 0 and 1.
2. If `cost=` is above 17 ms, go through [Late pictures](#late-pictures).
3. If it is below 17 ms and the pictures before it were in time too, something is wrong in the engine. Open an issue with the line and the three before it.

Do not raise `LastChance` in `rhythm.h` to hide it: that takes room from every scene of every pack.

## The cost test fails

`eye_cost_test` counts what the default asks of the drawing. It fails if that is more than a watch has drawn in time.

1. Did you mean to change the default? If not, look for your part in the lists of `packs/uchiha/`, or for a new number in the engine whose own value is not "as before".
2. If you changed the drawing on purpose, make it ask for less. The message names the count, the eye and the scene.
3. If it has to be more, say so in the pull request, and ask for a run. Only after a run without a late picture are the new numbers written, with `build/eyes_preview/eye_cost_test write`.

Never write `tests/cost_measured.txt` to make the test pass. For a pack or a style nothing fails: `eye_cost_pack_<name>` only reports.

## Too little fast memory

The tables that the drawing reads must lie in the fast memory of the chip. What finds no room goes to a slower one. Everything still works, but late, and only one line in the log of the watch says so:

```text
fast memory left: 13547, largest piece 8704, parts outside: none
```

**You need no watch to see it.** Every build of the firmware counts what it takes, and says so in one line if less than 8 KB stay free:

```text
WARNING: with this pack only 7,355 bytes of the fast memory stay free, and it should be 8,192: …
```

It is a warning and stops nothing. This shows what takes the room, here for a pack beside the default:

```bash
python3 tools/fast_memory.py build/kimetsu build        # the folders of two builds: a pack, and the default
```

**What to do, in this order:**

1. **Compare like with like.** The measuring firmware keeps a log of 17 KB in the fast memory, and so leaves about 10 KB less than the normal one. The numbers below are from the measuring firmware.
2. **Look at the size of the iris.** It is the only thing in a pack that counts here. The watch plays a file, and a file may ask for anything: so every watch has the tables and the code of the skin and of the line along the lids, whether its pack has them or not.

   | What | Bytes of the fast memory |
   | --- | --- |
   | A larger iris: `outlines`, `places` and `shades`. `byakugan` with 0.58 against the default with 0.42 | 8,960 |
   | The skin and the line along the lids: their tables (5,124) and their code (6,410) | 11,534, in every watch |
   | One more eye, style, effect, change or character | None, or a few bytes |

3. **Make the iris a little smaller.** The size that counts is the `IrisSize` of the style of the pack: a smaller one for a single eye gives nothing back. The bytes go in steps: the chip rounds each table up to one of sixteen sizes between two powers of two. `outlines` of 47,328 bytes takes 49,156. So a slightly smaller iris can give back 2 KB, or nothing.
4. **Look at the log of the watch, if you have one.** `parts outside:` must say `none`. If it names a part, that part is the cause of your late pictures. The count does not know the largest piece: a table can find no place although enough is left in all.

**What every pack of the repository leaves** in the measuring firmware, counted on 28 December 2026 with the file of each pack. A watch has run the default and `byakugan` in this way, and said the same to the byte:

| Pack | Left, by count |
| --- | --- |
| `nova`, `kimetsu`, with the figure in the slow memory | 28,167 and 28,159 |
| `byakugan`, with the figure in the slow memory | 25,079 |
| `gaara` | 21,507 |
| `hollow` | 18,243 |
| `grandline` | 16,131 |
| The default | 13,547 |
| `example`, `naruto` | 12,931 and 12,915 |
| `chainsaw`, `espada`, `orochimaru` | 12,283 |

The normal firmware of the default leaves 24,779 bytes. With `-DSTOPWATCH_EYES_COMPILED=ON` it leaves 39,279.

**In the engine,** in this order:

1. `make_fast()` is for what a loop reads for every pixel or edge. Everything else takes `make_slow()`, and never a plain `new` for a large table: [Fast memory](ARCHITECTURE.md#fast-memory) says why.
2. Code with `FAST_CODE` takes the same memory as a table, byte for byte. Code that only some packs need stays in the flash first. It gets `FAST_CODE` when a watch has shown that it is needed.
3. A new table in the fast memory gets a line in `EyeScreen::TableSizes` and one at the end of `app_eyes.cpp`. Without them the count does not know it, and `eye_tables_test` fails.
4. The figure (20 KB) goes first. It is read once for each outline of a picture and never for a pixel, so a build whose tables would take more than `EyeScreen::MostTaken` keeps it in the slow memory by itself. Of the packs `byakugan`, `kimetsu` and `nova` do. On a watch its pictures took 0.12 to 0.14 ms more to prepare than before it did, with all else that had changed in between.
5. **The stack of the other core** is 5 KB of the same memory. The way down to `EyeFigure::polar()` takes the most of it: a fast turn, with the 2 KB in which `EyeRaster::turnOutlines()` keeps the points of one outline. A large local array in a function of the drawing takes from it without a word. The line `STACK of the other core` of a measuring run says what was left: it must not fall below 1 KB.
6. If the figure is not enough: `_soft` and `_lifted` in `Iris` (4 KB) are read only while colours are made anew, and are the next to try.

## One step less, and no reason

`bears` goes in steps of 0.25 ms, so a scene can lose one for a few hundredths of a millisecond.

1. Compare `with the power or a glow: frames=` of the scene in both logs. If the numbers differ, the eye did other things in the two runs, and the scene cannot be compared. Take one where they are the same.
2. If they are the same, look at `PARTS`. A change of up to 0.03 ms is nothing.
3. If only `prep=` is 0.03 to 0.07 ms higher, it is probably the place of the code in the flash. It goes again with some later change.
4. If only `loop=` and `between=` are higher, it is no work at all: the main loop slept longer because the pictures ended earlier.

Look further only if it is two steps or more, or if one part has moved by 0.1 ms or more.

## Without a watch

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja
cmake --build build/eyes_preview --target eye_cost_pack_<name>
build/eyes_preview/eye_cost_pack_<name> scenes          # also eye_cost_style_<name> and others: the guide has the list
```

The sheet sets your pack beside the default. Look for the sentence *than the heaviest measured picture of the default*: no watch has drawn so much in time. [What a part costs](../main/apps/app_eyes/README.md#what-a-part-costs) explains the rest.

| The count | It foretells |
| --- | --- |
| edges of the outlines, pixels that the outlines run through | `edges`, `lay` |
| pixels filled with colour | `fill` |
| pixels dimmed by the lids, of the line | `lids` |
| pixels of the skin, pixels painted on it | `skin` |
| pixels of the halo | `halo` |
| bytes of the fast memory | `fast memory left`. For the number itself build the firmware: `tools/fast_memory.py` |

**What you can know:** which scene and which part to worry about, and whether a change made it less. **What you cannot know:** milliseconds, and whether a picture is late. A division or a call in a loop costs the watch a lot, and no count shows it.

**If you change the code of the drawing,** `tools/watch_count/count.py` counts the cycles of each part in a measuring firmware, on your computer: [The cost sheet](DEVELOPMENT.md#4-the-cost-sheet) says how. It is a count too. For the outlines a watch took up to a fifth more.

**What to write in the pull request:** "Not measured on a watch", the sentences of the sheet, and a request for a run with the commit and the pack. That is a complete answer. Do not guess times.

## For a maker: what is dear and what is cheap

| Dear | Cheap |
| --- | --- |
| A skin, above all one that fades into the night | A style without skin and line |
| A glow over a skin | A white in another colour, a dark ball |
| A line along the lids: it costs in every picture | Another outline of the eye of the same size |
| Many fine outlines, and effects that draw them twice | A few large shapes |
| A large iris: more pixels and larger tables | A character. It is numbers for the life and draws nothing, but it says how often the eye glows |

Try your eye first without skin and line. Add one at a time, and look at the sheet each time.

## Traps

Each of these has already cost us time.

| Trap | What it cost | How to see it early |
| --- | --- | --- |
| **Another run throws other dice.** Two scenes with the same name are not the same pictures | Two runs of the pack `example` for one question: 5 of 13 scenes could not be compared | Compare only scenes with the same number of pictures with the power |
| **A few hundredths in `prep=`** | Two people looked for the cause of 0.04 to 0.07 ms, and a firmware was built only to explain it. No added work was found | Below 0.1 ms, stop |
| **`cost=` rises although the work fell.** The main loop sleeps longer | A round of questions about 0.1 ms | Read `loop=`. Go by `bears` |
| **A constant becomes a value read through a pointer** | Up to 0.1 ms. No picture changes | Read it once before the loop. Compare the objects of the default |
| **What the compiler worked out is worked out while the watch runs,** in a build that is given its pack (`EYES_FROM_SIZE`) | One picture of 22 ms, the first in which an eye without a white opens: 4,376 divisions, one for each step of a table | Count the first picture of a power with `tools/watch_count/count.py`, in a build with the file and in one without |
| **A library call for each pair of pixels** (`c86ce68`) | About 30 cycles for a pixel of plain white. The skin had the same fault again (`c10ccdc`) | `__builtin_memcpy`. `python3 tools/check.py firmware` looks for such calls around the eye |
| **A division in a loop** (`f22ecc3`) | One picture of 18 ms, which the measurement did not even count at first | Divide before the loop |
| **A table or a stack in the wrong memory** (`e6164ea`) | 42 to 49 late pictures in a run, and one core up to 1.7 times as slow | The line `fast memory left` after each change |
| **Making the drawing faster when it was the bus** (`986a9a7`) | Work on the drawing and on the memory first, while 4 to 5 ms of every picture went into sending black strips | Read `PARTS` before you change code |
| **The code before the design** | All the work on the outlines brought 0.5 to 0.75 ms of room. A style without a skin saves more, with one number | Go through step 4 first |

[The lessons](DEVELOPMENT.md#lessons) tell some of them in full.

## Where the time goes

A picture is prepared (`prep`), and then drawn in up to 30 strips (`draw`). Both cores work on both. A black strip that was black before is neither drawn nor sent.

| In the log | What it says |
| --- | --- |
| `bears` | The room of a scene. **The number to go by** |
| `cost` | What a picture takes of its refresh, without waiting for the reading line. It includes `between` |
| `spare` | How much later the first strip could have been ready |
| `between` | From one picture to the next: keys, finger, and `loop` |
| `loop` | The part of `between` that is the main loop of the firmware, with its sleep of up to 1 ms |
| `partner` | How long one core waited for the other. 1.1 ms in a glow of the default |
| `MOST`, `NEAR` | The three heaviest pictures, and the one nearest to being late, with all parts in µs |

[On the watch](../main/apps/app_eyes/README.md#on-the-watch) has the exact meaning of each.

## What was done, and what it brought

The times are from a watch and are sums of both cores, unless the line says otherwise. The last three lines were measured on 27 December 2026.

| What | What it brought |
| --- | --- |
| Both cores draw each strip, and a fast spin comes from a table (`90e94f9`) | A picture took up to 75 ms before. Now a spin is in time |
| The iris is filled in blocks of four pixels (`803c8ca`, `ca78d04`) | About 8 operations for a pixel instead of 20 (counted) |
| Black strips are not sent again (`986a9a7`) | 4 to 5 ms in every picture |
| Tables, inner loops and the stack in the fast memory (`850f59d`, `b8ce94a`, `e6164ea`) | No more late pictures from memory: 42 to 49 in a run before the last of them |
| The other core makes the colours while this one works out the pose (`e2ca4ef`) | Its time was not noted |
| **The outlines** (pull request 11) | Default, 佐助 · 永恒 in a glow: `edges` 2.60 to 1.96, `lay` 3.21 to 2.35, `bears` 2.25 to 3.00 |
| **The skin near an edge, and the line along the lids** (not on `main` yet) | `drawn`, 灶门炭治郎 in a glow: `skin` 4.62 to 3.46, `lids` 5.38 to 4.15, late pictures 10 to 2 |
| **The loop of the shadow under the lid** (not on `main` yet) | Default, 佐助 · 永恒 in a glow: `lids` 2.90 to 2.38, `bears` 2.25 to 2.50 |
| **The shade on the skin** (not on `main` yet) | It asked in every column of every strip where its edges are, also inside the eye, and worked out each pixel. Now it fills its area and asks only at the edges, and a strip of skin and paint is kept while the lids stand. A calm picture of 无惨: 13.5 to 4.1 ms (counted). On a watch, on 28 December 2026, the skin of 无惨 took 14.7 to 17.5 ms with the old way, 7.0 to 9.1 with the new one, and 3.1 to 3.7 without a shade. 386 of his pictures were late with the old way and 58 with the new one, so he has 30 pictures a second in all that he does: `Even30` in his style. The shade of 仙人 was in time at 59 |

## What is still open

Ask in an issue before you begin one of these: somebody may be at it.

| What | What it might bring | What speaks against it |
| --- | --- | --- |
| **The even 30** for heavy scenes | Ends lateness and tears in scenes up to about 30 ms a picture. Pictures up to 23.7 ms have been measured at this pace, heavier ones only simulated | Movement in those scenes is less smooth. `EYES_AT_30`, see [Heavy scenes at 30](../main/apps/app_eyes/packs/README.md#heavy-scenes-at-30) |
| **The light on a skin** | It asks for the edge of the eye through a small function that lies in the flash, about 800 times a picture. Counted, both cores, for 灶门祢豆子 in a glow: 3.6 to 2.3 ms | A repair is written, and no watch has measured it |
| **Each core sorts the outlines of its own half** (branch `outlines/sort`, `d5ab7c2`) | Counted: 0.13 to 0.17 ms in a fight, 0.33 ms in the heaviest afterimage, nothing in a glow at rest | Finished and parked: too little for a run of its own |
| **Keep the edges of an eye that rests** | Part of `edges`, which is about 2 ms in 佐助 · 永恒 | Needs fast memory, and brings nothing while the eye moves |
| **Share a strip more finely between the cores** | One core waits 1.7 to 2.3 ms in the heaviest pictures with a skin, 0.5 to 1.1 ms without | More handing over between the cores, which costs time too |
| **No colour under pixels that become black** | Part of `fill`. Not counted | The colour would have to know the shapes before they are drawn |
| **A halo that reaches less far** | About 0.5 ms in a glow | It changes the pictures of the default, so the maintainer has to want it |
| **The code before the strips against the instruction cache** | See below: 0.03 to 0.07 ms | Nothing is proven, and none of it has been tried |

**The instruction cache.** The code that prepares a picture (the life, the pose, the setting up of lids, halo and outlines) is about 27 KB. It runs from the flash through a cache of 32 KB, which both cores share. With what the other core runs at that time, it needs about 1,300 places of 1,024, counted from the link map. So some code is probably fetched again in every picture, and the addresses that the linker chose decide which. Between two builds `prep=` rose by 0.04 to 0.07 ms without added work, while three images that ran twice agreed within 0.01 ms. The cause is a conclusion by elimination: nobody has counted cache misses. Less code there, a few functions in the fast memory, or a fixed order in the linker script could help. The fast memory has no room for all of it, and an order that is good for one build may be bad for the next.

## Tried and given up

| What | Why |
| --- | --- |
| The other core stays awake between two strips (`a6082be`, taken back in `a120fe5`) | The heavy pictures cost the same, and it was awake without work for 0.85 ms of each |
| The tables of the colours in two halves (until `e004cf4`) | One core waited for the other. Now there are four jobs |
| A shorter loop for the outlines as one large function | It had more numbers in work than the chip has registers, and was hardly faster. One small function for each loop was |

More is in [Tried and dropped](ARCHITECTURE.md#tried-and-dropped).
