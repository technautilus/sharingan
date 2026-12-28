# The eye of Irisling

The app that turns the round screen into an eye. The launcher calls it Irisling, whichever pack is built. Its icon is an eye of the default pack: one that comes from the pack is planned. [The README of the repository](../../../README.md) shows what it does and how to use it. The [living page](https://yunho7687.github.io/irisling/) shows the eyes of every pack in a browser, drawn by this code. This page is for those who want to read the code, or add something of their own. If you want an overview first: [What you can make your own](../../../docs/MAKE-IT-YOUR-OWN.md) lists every thing with its file, and [How Irisling works](../../../docs/ARCHITECTURE.md) shows with diagrams how a picture is made.

Nothing of the eye is a stored picture or a film. For every refresh of the panel, 59 times a second, the app works out a **pose**: where the eye looks, how its lids stand, what its power shows. Then it draws the eye in that pose. A picture has to be ready within one refresh, 16.8 ms, on both cores of an ESP32-S3.

## The parts

The app has three places, as a game has an engine and its maps:

- **The engine**, `engine/`, draws an eye and makes it live. It names no eye, no look and no character, and it knows nothing of the chip but for its fast memory and its clock.
- **The content** is what a watch shows: the shelves `styles/`, `characters/`, `effects/` and `changes/`, where each part is a file of its own, and `packs/`, which name the parts of a watch. What you add goes here.
- **The front end** is the app on the watch: the files that lie beside these folders. It gives the engine the keys, the finger and the shaking, and gives the panel its pictures.

`choice.h` is the one door between the engine and the content: what the pack of a build names comes in there. [`tests/folders_test.py`](../../../tests/folders_test.py) keeps it so: the engine names no eye and no series, and neither does an effect or a change. They ask for a kind or a tag, which are words of the pack. One number is left from the first eyes: the power has four prices (`Powers`), and an eye beyond the fourth kind pays as the fourth.

| Place | Where | What it holds |
| --- | --- | --- |
| Engine | `engine/model/` | What the eye is and does, without a pixel and without the hardware. |
| | `engine/view/` | The drawing. |
| | `engine/play/` | Plays an effect that is a description and has no code of its own: `track.h` is what a description is made of, `played.h` carries it out, and `moved.h` does so for a motion of the engine. |
| | `engine/kinds/` | What each kind of part is made of, as types: `effect.h`, `change.h`, `character.h` with the table of its numbers in `habits.h`, and `outline.h` for a style with the table in `style.h`. `mirror.h` makes the right eye of a style. |
| | `engine/pack/` | The file of a pack: its eyes as bytes. [`FORMAT.md`](engine/pack/FORMAT.md) describes it, `fields.h` has its tables, `check.h` says whether bytes are a sound pack, `reader.h` makes the eyes of them, and `table.h` keeps them. `writer.h` writes a pack, and `json.h` spells it as text and back: they are for tools on a computer. |
| | `engine/beside.h` | How a pack gives single eyes something of their own: what reads its lines `EYES_STYLES` and `EYES_CHARACTERS`. |
| Content | `effects/` | What shows the power of the eye: one file for each effect. `effects.h` lists them, and picks among them. |
| | `changes/` | How one eye becomes another: one file for each kind of change. `changes.h` lists them. |
| | `styles/` | The shape of the eye: its lids, its white, its shadow. One file for each style, and the pack of the build names those that are built: one for all its eyes, and others for single eyes. |
| | `characters/` | The character of the eye: what it does, how often, and how fast. One file for each character, and the pack of the build names those that are built: one for all its eyes, and others for single eyes. |
| | `packs/` | What a watch has: for each pack one small file of names. A build names its pack, and without one it is `packs/uchiha`, the watch as it comes. Beside them lies `eye_designs.cpp`, the table of all eyes: [`tools/eyes/bake_eyes.py`](../../../tools/eyes/bake_eyes.py) writes it from the drawings in [`tools/eyes/patterns/`](../../../tools/eyes/patterns). |
| Front end | `app_eyes.cpp` | The app itself: it reads the keys, the finger and the motion sensor, and sends each picture to the panel in strips. `partner.h` lets the second core do half of the work. `take_words.h` gives the kinds and tags that the effects and the changes ask for the numbers of a pack that is read from a file, and gives the player the effects of that file. |
| | `pack_file.h` | How a front end takes its pack from the file `packs/<name>/pack.bin`, and what it says of a file that it cannot show. `watch_pack.cpp` does it on the watch, when the app is first opened. The bytes of the file are in the firmware by `pack_bytes.cpp`, which also works out for `tools/fast_memory.py` how large the tables are with this pack (`pack_sizes.h`). |
| | `profile.h`, `soak.h`, `by_itself.h` | Measurements, long tests, and a first start without a hand on the watch. They are only built when asked for. `profile.cmake` and `profile_part.h` take the numbers of a run that measures only some eyes of a pack. `pack_says.cpp` tells the measuring firmware the names in the `pack.h` of the build, which the file of the pack does not have. No other file of a firmware is compiled for one pack. |

In `engine/model/`:

| File | What it is |
| --- | --- |
| `eye_design.h` | An eye: its shapes, colours and rings. The eyes themselves are content: `packs/eye_designs.cpp`. |
| `eye_order.h` | The eyes of the pack, in their order, and the first one. `names.h` reads such a list of names. |
| `life.h` | Somebody behind the eye who decides what it does next, and a body that follows: blinks, glances, the fight, the power. |
| `pose.h` | What the life gives for each picture. It is all that the drawing is told. |
| `feel.h` | The numbers that can be felt and belong to no style, no character and no change: the wheel under the finger, the spring of the spin between two eyes, the first blink, the glow. |
| `turntable.h`, `finger_speed.h`, `circle_finder.h` | The finger: a tap, or a hand on a heavy turntable. And the way back of an eye that stands upright. |
| `eye_input.h`, `shaking.h` | The two keys, and what counts as shaking the watch. |
| `rhythm.h`, `opening.h` | In which refresh a picture is sent, and how the app gets its memory. |
| `room.h` | How near the pictures of a scene came to being late, and how much more work they could bear. The measuring firmware fills it in. |
| `night.h` | Which strips of the panel show nothing but the night already, and are not sent again. |
| `soft.h`, `dice.h` | A number that follows its target softly, and the dice. |

In `engine/view/`:

| File | What it is |
| --- | --- |
| `eye_screen` | The whole screen: it holds the parts below, and makes one picture of them. |
| `eye_figure` | The shapes of an eye, how they turn, and how one eye becomes another. |
| `eye_raster` | Fills the shapes, pixel by pixel. |
| `pupil.h` | The pupil that an effect narrows and opens: where the points of its outline go. |
| `iris` | The colours, which depend only on the distance from the middle. |
| `signs.h` | What stands in the place of the pattern of a dizzy eye: a spiral, an X, or a dot in a white eye. |
| `lids` | The two lids. They are never drawn: they take the light away where they stand. |
| `lid_line` | The line along the lids, for a style that has one: it lies around the opening, and shut it is one line. |
| `skin` | The colour around the eye, beyond the lids and their line, for a style that has one: a round patch that stands still. |
| `paint` | What is painted on that skin and moves with the lids, for a style that has it: a shade around the line, and the fold above the upper lid. |
| `halo` | The halo of an eye that glows, where it lies beyond the lids. |
| `inversion` | A ring of the finished picture as its negative, at half the light. |
| `tears` | Blood that hangs from the lower lid and runs down into the night, in one flat colour and as many streaks as the style says. |
| `eyeball.h` | Puts the flat pattern on a ball that turns with the look. |
| `panel.h` | A colour as the panel gets it, and the pattern of thresholds that hides how few colours it has. |
| `fast_math.h`, `fast_memory.h`, `part_times.h` | Roots without a division, the fast memory of the chip, and a stopwatch for the parts of a picture. |

A picture is made in four steps. `EyeScreen::update()` moves everything on by the time of one refresh and asks the life for its pose. `prepare()` runs once on each core and makes the colours and the outlines. `finish()` ends that. Then `draw()` fills the 30 strips of 16 rows from the top, each strip half on one core and half on the other, and the app sends every strip just behind the line that the panel is reading.

The watch takes the first two steps in smaller pieces, so that no core waits for the other. After `move()` the colours know what they will be, and the other core begins with their tables at once: `tint()` for each of four jobs. Meanwhile this core works out the lids, the ball and the halo in `pose()`, and then takes the jobs that are left. `outline()` runs once on each core after that. The pictures are the same either way, and `eye_screen_test` holds the two against each other.

Above and below the eye the screen is black, in more than half of the strips. The panel keeps what it was sent, so a strip that is black in this picture and was black in the last one is neither drawn nor sent: `EyeScreen::ground()` says which strips are, and `Night` remembers what the panel shows. This matters more than it looks. A black strip is drawn much faster than the bus can carry it, and the app would wait for the bus: about 4 ms in every picture, a quarter of a refresh.

Nothing else draws on the panel while the app runs, but the app does not rely on it: with every second picture one black strip is sent again, each in its turn. Such a strip is black over black and can show no seam, so it is the only one that does not wait for the reading line. A picture therefore ends with the last strip that changes it, early or late in its refresh, and a picture of the shut eye with no strip at all. The rhythm does not go by that end: `Rhythm` gives every picture its refresh, and the next one starts in time for the refresh after it.

A negative makes one grey of the night, and that grey is kept on the panel like the black: a strip has a `Ground`, the tone that all of it is, or none. So the whole screen is sent only twice for a negative, when the night has turned grey and when it is black again. A whole screen takes the bus a third of a refresh longer than the eye alone, which is why the edge of a negative crosses the screen in one picture: see `Zone::burst()` in `engine/model/pose.h`.

Blood that runs down below the eye is kept in the same way. Where a streak of it only runs through a strip, from the top of the strip to its bottom, the strip is the same in every picture: its `Ground` says which streaks run through it (`bled()` in `engine/model/night.h`), and it is drawn and sent once. Only the strips in which the blood hangs from the lid, and those in which a streak ends, are work for a picture: four or five more than the eye alone while the blood runs, and none more while it hangs.

The colours of the iris stand in tables, and `prepare()` writes them in pieces: each piece is a thin ring around the middle, and has one tone of the light. A piece that would come out as it stands in the tables is left alone. An eye at rest changes its light only with its breath, so it writes about a quarter of its pieces in a picture; while the eye changes, or a glow comes or goes, it writes them all. `tests/eye_iris_test.cpp` gives two irises the same life, lets one of them write everything, and compares their tables after every picture.

The lids work the same way. A lid follows the look, and comes nearer to it for ever: its pose is another one in most pictures, by far less than a pixel. So `Lids::set()` asks its arcs where the edges are, in steps of a 64th of a pixel, and makes the lids anew only if one of those answers has changed. While they stand, the halo keeps what it has made from them too.

## Who the eye is

An eye is a character, and its traits are its own. Before you add an eye, a character, a pack, or an effect for one of them, write [its profile](packs/README.md#the-profile-of-an-eye): who it is, what only this eye does, whether its pattern turns, how it answers, what it never does, each with a source. The numbers follow from the profile, and not from the file that you copy.

- [Understand the character first](../../../AGENTS.md#understand-the-character-first): the rule, for people and for AI agents.
- [What suits whom](../../../docs/DEVELOPMENT.md#what-suits-whom): fifteen kinds of people, what is seen, the line that says it, and an eye that does it.
- [Whose trait it is](../../../docs/DEVELOPMENT.md#whose-trait-it-is): the effects, the changes, and who they belong to.

What a file or a pack leaves out is nobody's, and nothing of the Uchiha. One kind of file is different: a style or a character for single eyes takes what it leaves out from the style or the character of its pack. If the eyes of a pack have little in common, give the pack neither, and each eye a whole one of its own.

## What you can add

Each kind of thing has its own place, so that you add a file of your own and do not have to change anybody else's. All of them are content: nothing that you add goes into `engine/`.

| What | Your file | How it gets into the build |
| --- | --- | --- |
| An effect of the power | `effects/<name>.h` | Its `#include` in `effects/effects.h`, and its name in the list `EYES_EFFECTS` of a pack. All effects of that list are built, and the eye picks among them. |
| A change from one eye to another | `changes/<name>.h` | Its `#include` in `changes/changes.h`, and its name in the list `EYES_CHANGES` of a pack. All changes of that list are built, and two eyes get the first in it that is theirs. |
| A shape of the eye | `styles/<name>.h` | Its name in a pack, or `-DEYES_STYLE=<name>` for one build. A pack has one for all its eyes, and may give single eyes another. |
| A character of the eye | `characters/<name>.h` | Its name in a pack, or `-DEYES_CHARACTER=<name>` for one build. A pack has one for all its eyes, and may give single eyes another. |
| A pattern, which is one more eye | [`tools/eyes/patterns/<name>.py`](../../../tools/eyes/patterns) | A tool writes `packs/eye_designs.cpp` from all drawings. A pack names the eyes of its watch in `EYES_ORDER`: those are built, in that order. |
| A pack, which is a watch of its own | [`packs/<name>/pack.h`](packs/README.md) | `-DEYES_PACK=<name>` for the build. |

The first four are code of this app. A pattern is a drawing, which a tool turns into code: see [The patterns of the eyes](#the-patterns-of-the-eyes). A pack is neither: it is a list of names of the other five, and [the page of the packs](packs/README.md) says how to make and build one. The watch as it comes is the pack `uchiha`. What stands in its lists is on every watch, so a new part waits in its folder until a pack names it, as most of them do.

A part that waits is not out of sight. The build on the computer finds every file of these folders by itself, and gives it previews, a cost sheet and a test under its own name. Nobody has to write that name into a list of the tests or the previews: if you add a file, run the same build command again.

## Effects of the power

When the eye uses its power, after a tap or now and then by itself, it first looks straight at you. Then something shows the power: its pattern turns once around, or is seen twice for a moment, or its rings are pushed out, or the eye glows. Now and then something closes the power when that is over: the whole picture is its negative for a moment, or the eye bleeds. Each of these is an **effect**: one file in `effects/` with its own numbers, which knows nothing of the other effects.

The work is shared like this:

- `engine/model/life.h` does the acting: the look, the lids, how long the stare lasts, how tired the eye is afterwards.
- `effects/effects.h` lists all effects and decides which of them one use of the power shows.
- An effect says how it changes the pose, picture by picture, and when it is over.

[`effects/README.md`](effects/README.md) shows every effect of the folder, says which of them the watch has and which wait there to be chosen, and how to choose.

An effect answers these questions (`engine/kinds/effect.h`). Most effects are a description, for which the player answers them: see [An effect as a description](#an-effect-as-a-description). An effect that needs code of its own is a class, and answers them itself:

| Function | What it says or does |
| --- | --- |
| `name()` | Its name, for the films and the tests. |
| `fits(eye)` | Whether this eye can show it. Rings alone cannot be seen to turn, for example. |
| `closes()` | One time in so many it closes a use of the power instead of showing it: it comes last, when everything else is over. Most effects do not, and leave this out. |
| `plan(cue, dice)` | It is going to be used. It throws the dice for how it will be this time, and returns how long it takes, in seconds from its beginning: `held`, for so long the lids keep the pose of the power, and `over`, then nothing of it is left. At `held` it must still be seen: what comes after that only runs out. `cue.pace` says how fast this eye does things: a strong eye is slow. |
| `begin()` | It starts. |
| `update(seconds)` | Once for each picture, until it is over. |
| `stop()` | A key, a finger or a fight cuts the power short. What is still seen must end by itself, soon and softly. |
| `over()` | Nothing of it is in the picture any more. |
| `left()` | Seconds until then. |
| `show(pose)` | What it changes in the pose of this picture. |

An effect draws nothing. It changes numbers of the pose, and `engine/view/` draws the pose. These are the numbers an effect may change today:

| In the pose | What it means |
| --- | --- |
| `turn` | The pattern turns by itself by this angle, in radians, in this picture. More than 0.028 is a movement that is blurred, and the shapes are drawn twice for it, as for `split`. |
| `split` | The pattern is seen twice, this many radians apart, up to 1. |
| `near`, `tight` | The ball comes nearer by this part, and its pattern draws together around the pupil by this part. Below zero the ball goes back, and the pattern widens. `near` is drawn from -0.5 to 0.5 and `tight` from -0.2 to 0.2, whatever the pose says: further out the pattern would not be where it should be, by a pixel at 0.33. The life sets both for the stare already (`StareNear`, `StareTight`): an effect adds to that, and takes away what it added. |
| `glow` | The eye glows, 0 to 1: its iris is lighter and whiter, and its halo lies around it. |
| `pupil` | The pupil gets narrower, down to -1, or opens to a circle, at 1. 0 is as it was drawn. Only an eye whose drawing says which shape is its pupil shows it: see [The pupil that narrows and opens](#the-pupil). |
| `ink1` to `ink4` | An ink of the eye is lit, 0 to 1: its shapes go over into their other colour. See [Shapes that light up](#the-inks-in-a-track). |
| `negative` | A ring around the middle of the screen in which the picture is its negative, from one distance to another: 0 is the middle and 1 the rim. |
| `blood` | Blood hangs from the lower lid and runs down to the rim of the screen. Two parts of its way, 0 to 1: how far its head has come, and how far its end, which follows when it runs off. |
| `look`, `upper`, `lower`, `glare`, `smile`, `slant` | Where the eye looks, how its lids stand and which face they make. The life sets these. An effect does not write them: it says how far it takes them from there (`Lean` in `engine/model/pose.h`), and the life puts both together. See [The lids and the look](#the-lids-and-the-look). |

The glow is not only for the power. The life uses the same number by itself: in the glare after a fight, and now and then when the eye is calm (`GlareGlow` and `Ember…` in the character of the eye). Without any glow, `GlareLight` of the character makes the iris lighter whenever the lids narrow: 0.30 in `uchiha`, and nothing in `plain`.

What a glow looks like is taken from the halo in the middle of the launcher's Settings icon: a bright core, and one soft light around it that falls off with the distance and has no edge anywhere. The core is the iris. The halo is the light of the iris in its colour: it is strongest at the rim of the iris, falls off as the square of what is left of its way, and has ended `HaloReach` radii further out, 0.85 unless the style says otherwise. On the white of the eye it lies as light of that colour, and rings that go on from the iris are lighter in it. Where a lid stands in its way, it goes on into the night beyond the lid, much darker, so that the lid stays a clean line, and fades out within `HaloBeyond` pixels. How strong it is and how far it goes is a matter of the style: [The light and the blood](#make-a-style). How fast a glow of its own comes and goes is one of the character: `GlowIn` and `GlowOut`.

If your effect needs something new in the picture, such as a new light or something drawn over the eye, the pose gets a new number and `engine/view/` learns to draw it. That is a change to the foundation: please open an issue first.

### An effect as a description

Most effects are one value that comes and goes: how much the eye glows, how far apart its two images are, how much the iris swells. Such an effect needs no code of its own. It is a **description**, a constant made of numbers, and the player in `engine/play/played.h` carries it out. [`effects/glow.h`](effects/glow.h) is the first one, and this is all of it:

```cpp
inline constexpr play::Effect glow = {
    .name   = "glow",
    .tracks = {{
        .keys = {
            {.to = {.of = {0.80f, 1.00f}}, .pace = 16.0f},
            {.at = {.times = 1.0f, .varies = {1.0f, 1.9f}},
             .to = {.of = {0.0f, 0.0f}}, .pace = 0.5f, .pace_per = play::Per::Pace},
        },
        .outs     = {{play::Channel::Glow, play::Mix::Most, 1.0f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 20.0f,
        .gone     = 0.02f,
        .after    = {.held = 2.0f, .over = 3.9f, .left = 5.9f, .left_gone = 5.9f, .per = play::Per::Key},
    }},
};

using Glow = play::PlayedAs<effects::glow>;
```

| Part | What it says |
| --- | --- |
| `fits` | Which eyes can show it: with `shapes` only those that have shapes in their pattern, with `.white = 1` only those with a white and with `.white = 0` only those without one, and with `.tags = "glows"` only those that carry this tag. Two tags are `"glows, sings"`: then an eye needs both. They are words of the pack: see [The words of a pack](packs/README.md#the-words-of-a-pack). A pack that names the effect lists its words in `EYES_TAGS`, and the test of the pack fails for one that it does not list. Without `fits`, every eye does. A description that turns the pattern by more than 0.1 radians is besides only for eyes that [may be turned](#an-eye-that-stands-upright): the engine finds that out by itself. In the same way a description that moves nothing but `Pupil` is only for eyes [with a pupil that can move](#the-pupil), and one that moves nothing but an ink only for eyes [that have it](#the-inks-in-a-track). |
| A **track** | A value that rests at zero and follows its keys. An effect has one to four tracks, and they are as many effects at once. If one `follows`, it is one movement with the track before it: its time begins with the last key of that one, and the two are over together. |
| A **key** | From its moment `at` on, the value goes `to` a target at a `pace`, through the spring that the lids use. `varies` and `of` are what the dice pick from, each time anew. A time or a pace is in seconds, or with `Per::Pace` in paces of the eye: a strong eye is slow. With `held` and `back` the value goes back to rest after so many seconds, at that pace. `like` gives a key the target of an earlier one, times a number. With `other_way` the dice send it to the other side of rest, one time in so many. A target may lie below zero: below zero `Tight` drives the pattern outwards. |
| A number of the **character** | The power begins with the stare, in which the ball is nearer already and its pattern drawn together, and each character of the eye has its own numbers for that. A description names them: `.less = play::Character::StareNear` on an out that adds to `Near`, or `StareTight` on one that adds to `Tight`, takes off what the stare has done, so with it the number comes to `times`. The dice then give a part of the way from where the stare is to there. `play::Character::SettlePace` as `back` or `cut_pace` is the pace at which the eye settles. A target can name the stare too (`.to = {.times = …, .less = …}`), as in the push of the rings: then the dice give the whole of the way, with the stare in it. That is only for a track with one out, which adds the value itself. In a new description the out names the stare. |
| `curve` | A value on a spring comes as near to its target as one likes. With `Curve::Settle` it is there exactly after `SettleEnd` times 1 / its pace, and nothing cuts it short: so the turn lies as it lay. Its track says so: `.after = {…, .left = play::SettleEnd, .per = play::Per::Key}`. Such a key is the only one of its track, and no other track follows it. |
| Room | A track has up to 8 keys and 4 outs, and an effect up to 4 tracks. While it plays, it takes the memory of the tracks that it has. With `beats`, the keys of all beats together are at most 8. More does not compile. |
| `beats`, `every` | The keys so many times, one beat after the other, and the time from one beat to the next. |
| An **out** | A number of the pose gets so many times the value: added to what is there (`Mix::Add`), the larger of the two (`Mix::Most`), or only what the value has moved since the last picture (`Mix::Step`). The numbers are `Split`, `Glow`, `Near`, `Tight` and `Turn`, for the lids and the look `Upper`, `Lower`, `LookX` and `LookY`, for the faces of the lids `Smile` and `Slant`, for the light of the iris `Dim` and `Dark`, for the pupil `Pupil`, and for the shapes that have a colour `Ink1` to `Ink4`. Steps are for `Turn` alone, and it takes nothing else. |
| `cut`, `cut_pace` | Cut short, the value goes to rest at once at this pace (`Cut::Rest`), or no further key is taken and what is under way ends as it would by itself (`Cut::Finish`). |
| `gone` | At rest again, the track is over when less than this is left of its value. |
| `after` | Counted from the last key: when the lids let go (`held`), when another effect may follow (`over`), and when nothing of it is seen any more (`left`). In seconds, `left` is also what a cut is given: a track that goes back more slowly at its `cut_pace` than by itself is still seen for a moment when it says that nothing is left. |
| Limits | An effect takes `Split` from 0 to 1 radian, `Glow` from 0 to 1, `Near` from -0.5 to 0.3, `Tight` from -0.2 to 0.2, `Turn` by 12.6 radians to each side, the lids, the look, `Slant` and `Pupil` from -1 to 1, `Smile`, `Dark` and `Ink1` to `Ink4` from 0 to 1, and `Dim` from 0 to 0.9, all its tracks together and with what it names of the stare. `limits()` in `track.h` has these numbers. A description that goes further does not compile. The pose may still come to more: a stare that the description does not name lies under it, and another effect may be seen at the same time. What is drawn is then held, `Near` from -0.5 to 0.5 and the others at their limits (`held()` in `engine/model/pose.h`). So an effect that takes `Tight` to 0.2 and does not name the stare stops before its value does: name it with `.less`. And a pattern with more than about 1,600 edges is drawn once and not twice, as twice would take too long (`MostTwice` in `engine/view/eye_raster.cpp`): `Split` shows nothing in such an eye, and no test says so yet ([issue 157](https://github.com/yunho7687/irisling/issues/157)) |

<a name="the-lids-and-the-look"></a>

**The lids and the look.** What tells two eyes apart is less how the iris swells than what the lids and the look do meanwhile. Six numbers move them. They count in the style of the eye, so one description fits a wide eye and a narrow one:

<img src="../../../docs/images/lids-in-a-track.gif" width="360" alt="On the left an eye nods off: its upper lid sinks in two steps, its look sinks with it, and it starts up with wide lids. On the right a slit eye looks aside while its lids narrow from both sides, and looks back at you">

*Two effects of the tests, from [`tests/eye_leaning.h`](../../../tests/eye_leaning.h). Neither glows or moves the ball.*

| Number | 0 | 1 | -1 |
| --- | --- | --- | --- |
| `Upper`, the upper lid | Where it stands | Shut | As wide open as this eye can be |
| `Lower`, the lower lid | Where it stands | Shut: it has a much shorter way | As wide open as this eye can be |
| `LookX`, the look to the side | Where the eye looks | As far to the right as it looks | As far to the left |
| `LookY`, the look up and down | Where the eye looks | As far down as it looks | As far up |
| `Smile`, the lower lid in a smile | No smile | As far as this character smiles | There is none |
| `Slant`, the upper lid turned | Neither | As angry as this character gets | As worried as it gets |

```cpp
// The upper lid sinks in two steps, hangs, and starts up.
{.keys = {{.to = {.times = 0.35f}, .pace = 5.0f},
          {.at = {.times = 0.9f}, .to = {.times = 0.75f}, .pace = 5.0f},
          {.at = {.times = 2.2f}, .to = {.times = -0.9f}, .pace = 30.0f, .held = 0.25f, .back = 6.0f}},
 .outs = {{play::Channel::Upper}},
 .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 1.2f, .left = 1.8f}},
```

- A lid stands where the character has put it for the power. If your effect does all of it, let the character do nothing: `StillOf = 100` and `StillMost = 0` leave the lids at rest.
- The lids go up and down with the look by themselves, as always. `LookY` needs no `Upper` for that.
- A blink and a lowered lid do not add up. The one that shuts the lid further counts.
- **A face is a part of what the character allows.** Who says nothing has no face, so the same effect makes one eye smile and leaves the next one as it is: [How far a face goes](#how-far-a-face-goes). An effect that has only a face is no power for an eye without one: leave it off the list of that character.
- `Smile` with `Upper` at 1 is a laugh with shut eyes. Only the line along the lids shows it.
- The look comes to you before the power begins, so an effect that begins with a look aside takes it there itself.
- They cost the watch what a blink and a glance cost.

**The light that goes out.** `Glow` adds light. Two other numbers take it away, from the iris alone:

<img src="../../../docs/images/eclipse.gif" width="233" alt="The dark runs from a slit over a yellow iris until only a thin ring is left at its rim, stays there, and the yellow comes back from the rim">

*`Dark` in [`effects/eclipse.h`](effects/eclipse.h).*

| Number | What it does | 0 | At its most |
| --- | --- | --- | --- |
| `Dim` | The whole iris gives less light, evenly | All of its light | 0.9: a tenth of it is left |
| `Dark` | The dark runs from the pupil outwards, with a soft edge | None | 1: the iris is dark up to its rim. 0.78 leaves a thin ring |

```cpp
// The dark runs out, stays for a second, and goes back.
{.keys = {{.to = {.times = 1.0f}, .pace = 3.0f, .held = 1.8f, .back = 3.0f}},
 .outs = {{play::Channel::Dark}},
 .cut_pace = 16.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 1.6f, .left = 2.4f}},
```

- The white, the lids and the skin keep their light.
- An eye without a white has rings up to the corners of the screen, and no rim at which the dark could stop. There `Dark` does what `Dim` does.
- That holds for two rings or more. With one ring or none an eye without a white ends at the rim of its iris, and `Dark` is a black hole that grows from the middle, as in any other eye. If the light is to go out evenly, take `Dim`.
- An effect that also glows lights up what is left, and not the dark.
- While they change, all colours of the iris are written anew for each picture, as with a glow. Not measured on a watch.

<a name="the-pupil"></a>
**The pupil that narrows and opens.** The slit of a snake or a cat, or the lying bar of a goat:

<img src="../../../docs/images/pupil.gif" width="480" alt="Two eyes, a red one with an upright slit and a golden one with a lying bar: both pupils draw together to a thin line, come back, open to a circle, and come back">

*Two eyes of [`tests/packs/pupils`](../../../tests/packs/pupils). The effects are in [`tests/eye_pupils.h`](../../../tests/eye_pupils.h).*

| `Pupil` | What is seen |
| --- | --- |
| Below 0 | It gets narrower by this part and keeps its length: at -0.8 a fifth of its width is left, at -1 nothing |
| 0 | It is as it was drawn |
| Above 0 | It opens. At 1 it is a circle, as wide as the pupil is long |

```cpp
// It draws together to a hair, stays so for a second, and lets go.
{.keys = {{.to = {.times = -0.8f}, .pace = 9.0f, .held = 1.2f, .back = 5.0f}},
 .outs = {{play::Channel::Pupil}},
 .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 1.2f, .left = 1.8f}},
```

- The drawing says which of its shapes is the pupil, with [`slit=`](#the-pupil-of-a-drawing). No other shape moves.
- It gets narrow across its shorter side: an upright slit from left and right, a lying bar from above and below. The engine sees that from the shape.
- Its middle stays where it is, and it turns with its eye.
- An effect that moves nothing but the pupil is not shown by an eye without such a shape. One that also does something else is shown there without the pupil.
- A key may come while it is narrow: it goes back while one eye turns into the other.
- A round pupil that is a number, `pupil=24`, does not move.
- An eye at rest has its pupil as it was drawn. No number of a character or a style holds it narrow.
- A pack without such an effect pays nothing for it. With one, the outline of the pupil is made anew for each picture in which it moves, and not more is done for a row or a pixel. Not measured on a watch.

<a name="the-inks-in-a-track"></a>
**Shapes that light up.** The facets of an insect, or the lamp of a machine:

<img src="../../../docs/images/inks-light-up.gif" width="466" alt="Two eyes. On the left six red facets turn yellow one after the other, clockwise, stay so and go back. On the right a yellow lamp with a pale bar across it turns white and back">

*Two eyes of [`tests/packs/inks`](../../../tests/packs/inks). The effect is `kindle` in [`tests/eye_inks.h`](../../../tests/eye_inks.h).*

`Ink1` to `Ink4` are the [inks](#shapes-in-a-colour) of the eye, in the order of its drawing. At 0 an ink is as it was drawn. At 1 it has the colour and the strength that its drawing gives it for that, and between the two it is on the way:

```cpp
// The first ink lights up, stays so for a second, and goes out.
{.keys = {{.to = {.times = 1.0f}, .pace = 5.0f, .held = 1.8f, .back = 4.0f}},
 .outs = {{play::Channel::Ink1}},
 .cut_pace = 16.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 1.6f, .left = 2.6f}},
```

| In the ink of the drawing | What it does | Left out |
| --- | --- | --- |
| `lit` | The colour when it is lit | White |
| `lit_strength` | How much it covers then. 0: it goes away | 1 |
| `wave` | 0: all of its shapes light up together. Above 0, up to 1, the repeats of a shape light up one after the other, clockwise from the first, and go out the other way round | 0 |

- **In a dark iris:** `Dim` and `Dark` take the light from an ink as it was drawn, and not from what is lit. So an eye can go dark and its facets light up.
- A lit ink does not light up what lies around it.
- An effect that moves nothing but inks is not shown by an eye that has none of them. One that also does something else is shown there without them.
- **What it costs:** as much as the ink at rest. With a `wave` the shapes are laid one repeat after the other while they are on the way, and no edge is counted twice. Not measured on a watch.

**`Near` or `Tight`.** Both make a pattern look larger, and in an eye with a white they are not the same. `Near` brings the whole ball nearer: the rim of the iris goes with it, over the white. `Tight` moves only what lies inside the rim, most near the pupil and not at all at the rim, so the iris stays as large as it is and the white stands still. The drawing is right between -0.2 and 0.2, together with what the stare does. So a push of the rings in an eye with a white is a `Tight` below zero, as in [`effects/ring_wave.h`](effects/ring_wave.h), and a swelling iris is a `Near`, as in [`effects/heartbeat.h`](effects/heartbeat.h), which has a little of both. In an eye that is rings from corner to corner, `Near` moves all of them: [`effects/ring_push.h`](effects/ring_push.h).

Here the glow comes up to between 0.80 and 1.00 at once. After 1.0 to 1.9 seconds it goes out at half the pace of the eye, and its times after that are counted in that pace. [`engine/play/track.h`](engine/play/track.h) has a comment for each field. A description that the player cannot carry out, or that would never end, does not compile: `broken()` in that file lists what it must keep, each rule in words.

The last line makes the class that the roster needs. [`effects/ring_push.h`](effects/ring_push.h) is one with two tracks, and [`effects/turn.h`](effects/turn.h) one that settles. [`tests/effects/played_test.cpp`](../../../tests/effects/played_test.cpp) plays the afterimage, the heartbeat and the push of the rings beside classes that are written by hand and do the same with the same numbers, and every picture is the same, bit for bit.

The words of a description have numbers in [`engine/play/track.h`](engine/play/track.h): the channels, the curves, the motions and the others. A pack file says them by these numbers, so they never change. If you add a word to the engine, it goes to the end of its list with the next number, and into [`tests/effects/vocabulary_test.cpp`](../../../tests/effects/vocabulary_test.cpp). `Vocabulary` in the same file goes up by one then, and `words_of()` says which words need the new number. The head of a pack file has the lowest number that its effects need: by that an engine that does not have the word yet refuses the file, and every other file still opens.

Two effects are not a value that comes and goes: the negative and the blood. Their time belongs to how they are drawn and to the refresh of the panel, so their way is a **motion** of the engine, in `engine/play/moved.h`. Such a description has no tracks. It names the motion and gives its numbers, as [`effects/negative.h`](effects/negative.h) does:

```cpp
inline constexpr play::Effect negative = {
    .name      = "negative",
    .closes_of = 6,
    .moves     = {.motion = play::Motion::Burst, .out = 0.10f, .held = {0.22f, 0.40f}, .back = 0.05f},
};
```

| Part | What it says |
| --- | --- |
| `motion` | `Burst`: the ring of the negative bursts out from the middle to the rim, and the picture comes back the same way. `Flow`: blood runs down from the lower lid, hangs, and runs off; its `back` must be shorter than its `out`. |
| `out`, `held`, `back` | Seconds until it is there, seconds that it stays, from which the dice pick, and seconds until it has left, also when it is cut short. |
| `closes_of` | One time in so many it closes a use of the power: what `closes()` returns. A description with tracks can say it too. |
| `joins` | The name of another effect that it goes with. In an eye that can show both it begins together with that one, and never comes by itself: so the turn goes with the push of the rings. In any other eye it is an effect like all others. |

The two times of a burst are a few refreshes of the panel, less a little: six and three. So its edge comes to the rim right before a picture, and only that one picture sends the whole screen. Another time of it plays as well, but may cost a second such picture, and nothing refuses it.

What a description cannot say yet: one throw of the dice for a length that several tracks share. An effect that needs more than that is a class with code of its own. None of the effects here is one any more, so write yours as a description if tracks can say it.

### Add an effect

An effect for one eye shows its signature. Say in its comment what it stands for in the story, and look at [whose trait it is](../../../docs/DEVELOPMENT.md#whose-trait-it-is) first: it may be there already.

1. Copy `effects/glow.h` to `effects/<name>.h` if yours is a description, and give the description, its `name` and the class in the last line your names. If it needs code of its own, take a class from `tests/effects/by_hand.h`, where three effects are written by hand, rename it and let `name()` return your name. The previews and the tests call an effect by its name, so no two effects may share it. Its numbers stay in this file, with a comment each.
2. In `effects/effects.h`, add `#include "<name>.h"`. This is the one place that knows all effects, and a pack that names your class in its list `EYES_EFFECTS` has it in its watch. The previews and the tests with all effects find your file without that line and without a pack. The class must have the name of its file: `RingPush` in `ring_push.h`. The file of such a pack has the numbers of your effect too: after a change in them run `python3 tools/eyes/write_packs.py`, and commit the `pack.bin` that it writes. [FORMAT.md](engine/pack/FORMAT.md#effects-8) says what a file cannot have: an effect that lasts longer than 30 seconds, for example.
3. Copy `tests/effects/turn_test.cpp` to `tests/effects/<name>_test.cpp`, and name your file and your class in it. The build finds it by itself. `check()` from `tests/effects/effect_check.h` tests what every effect must keep; what comes after it in that file is special to the turn, so replace it with what is special about yours. `tests/effects/glow_test.cpp` shows how a test reads the numbers of a description.
4. Look at it, alone, on any eye that can show it:

   ```bash
   cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
   build/eyes_preview/gaze_preview_all_effects effect build/out.rgb itachi <name>
   magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif    # with ImageMagick
   python3 tools/eyes_preview/sheet.py build/out.png --every 0.05 build/out.rgb   # single pictures side by side
   ```

   An eye is named by its file in `tools/eyes/patterns/`, here `itachi.py`. A last number behind the effect is the seed of the dice, `... <name> 2 7` for example: with another one the effect comes out another way. `build/out.rgb.txt` holds one line for each picture with the pose. What the previews write goes to `build/` here and below: git does not see that folder.
5. Run the tests: see [Tests and previews](#tests-and-previews). `ctest --test-dir build/eyes_preview -R 'effect_<name>|effect_effects' --output-on-failure` runs the two that are about yours in a second. No other test has to change for a new effect, but for two kinds: if yours glows, add its name to the list `glowing` in `tests/effects/effects_test.cpp`, and if it joins another one (`joins`), say so in the loop below that list. Yours is tested by its own file, by `tests/effects/effects_test.cpp`, which goes over the list and over what is picked from it, and by the tests of the screen and of the character, which let the eye use all that the list holds. `tests/eye_life_test.cpp` is the one test that counts what the eye does with its power, effect by effect. It is written for the six effects that the watch came with and is built with just those, whatever the list holds by now: a seventh would change what the dice pick, and with that every count in it.

What every effect must keep:

- It is the same again from the same dice. Throw them only in `plan()`.
- It ends by itself, and soon after `stop()`. It leaves the pose as it found it: a pattern that has turned lies exactly as it lay.
- It tells the truth about its time in `plan()` and `left()`: the lids and the look wait for it.
- It does not call another effect, and it does not read the clock or the hardware.
- It costs no more time than a picture has. `update()` and `show()` run once for a picture, so anything reasonable is fine there. What costs is what the pose asks of the drawing: a pattern that is seen twice is drawn twice, and a picture that is turned over is gone through once more. [What a part costs](#what-a-part-costs) counts it.

### Which effect is shown

`Effects::pick()` in `effects/effects.h` decides: one effect that the eye can show, and not the one of the last time, unless it has no other. If the character says `FollowOf`, one time in so many a second one follows when the first is over: with 4, as the character of the watch has it, one time in four. A character that does not say it shows one at a time. They never run on top of each other, but for an effect that `joins` another one. In an eye without a white a turn alone would hardly be seen, so what can turn in it turns while the rings are pushed out, and never by itself.

An effect that `closes()` the power is picked apart from the others. It comes at the very end, when all the others are over, and never first or alone. Each of them that the eye can show throws the dice, in the order of the roster, and says itself how often it comes; the first that throws its number closes the power, and the ones after it are not asked. Today there are two. The negative comes one time in six. The blood comes one time in four of the rest, and only in the eyes with the tag `bleeds`: those that have Amaterasu, the black flames that cost an eye its blood, Itachi's and the two of Sasuke.

Neither of them follows an effect that glows, which is each that takes the number `glow` of the pose above rest: a tenth of that light is still there when the next effect begins, so the two would be seen at once, and a picture with the halo is the heaviest there is. A negative never flickers: a place of the screen turns over once and back once, and two negatives are never less than a second apart. And the blood takes its time, four seconds or so: it wells up along the lid, runs down in two streaks, hangs, and runs off. The lids hold their stare until it begins to run off.

## From one eye to another

A key takes the eye to the next one, and what is seen then is a **change**: the pattern spins, and on its way the old shapes become the new ones. There are five kinds. Between the eyes with tomoe it is a calm turn; from three tomoe to a Mangekyo the tomoe are flung into the pattern; from one Mangekyo to another the old pattern dissolves into rings and the new one comes out of them; a Mangekyo keeps its own pattern while the brother's joins it, and is the Eternal one; and the Rinnegan push the old eye out with ripples. Each kind is one file in `changes/`.

Four more lie there that are not on the watch as it comes: [`changes/README.md`](changes/README.md) shows them, and says how to select them.

A change is four things (`changes/tomoe.h` is the smallest one, and says so):

| Member | What it says |
| --- | --- |
| `How` | The numbers of the change, a `Change` (`engine/kinds/change.h`): how far the eye spins, how much the shapes draw together and the iris lights up, in which piece of the way the outlines become the new ones, whether the pattern is smeared into rings, whether a second pattern comes in from the rim, and what the colours do. |
| `Words` | The words of the pack that it asks for: `{.kind = "wild"}` for eyes of this kind, `{.tags = "glows"}` for those with this tag, or `{}` for none. The kind is one of `EYES_KINDS`, and the tags are of `EYES_TAGS`: the test of a pack that names the change fails for a word that it does not list. |
| `between(from, to, asked)` | Whether it is the change between these two eyes, and which way it runs then. `asked` has the numbers of `Words` in the pack that is shown: ask `is_kind(from, asked.kind)` or `has_tags(from, asked.tags)`. A change without words leaves out the name of the third one. A change is made for the way from the lesser eye to the greater one, and runs backward for the way back: so going back is what was seen, in a mirror. |
| `can(from, to)` | Only for a change that needs something of the shapes of both eyes, as `Snap` needs three blades: whether they have it. An [eye that names the change for itself](#its-own-change-into-the-next-eye) is not asked for its kind or its tags, but for this. |
| `Asks` | What it needs on the screen when a key comes in the middle of another change: nothing, an eye that has its form, or the own pattern of a person. Without that the last change of the list is taken in its place. |

`changes/changes.h` lists the changes, and the first in the list that says it is the change between two eyes is theirs. So a change for a few eyes stands before one for many, and the last one, the rings, is that between any two. Whichever change is the last gets all pairs that nobody else takes. If the character of one of the two eyes does not say `Turns = true`, a change with a `smear` or a `swing` is passed over, and any other runs with `turn` and `bounce` at 0. So look at a new change without its turn too.

A change draws nothing, like an effect: `engine/view/eye_figure` and `engine/view/iris` do what its numbers say. What a `Change` cannot say, they cannot do, and a new thing for them to do is a change to the foundation.

### Add a change

1. Copy `changes/tomoe.h` to `changes/<name>.h`, rename the class, change the numbers, and say in `Words` and `between()` which eyes it is for.
2. In `changes/changes.h`, add `#include "<name>.h"`. A pack that names your class in its list `EYES_CHANGES` has it in its watch: before the first one that would take its eyes, or alone, which makes yours the change between any two eyes. The class must have the name of its file. The previews and the tests find your file without that line and without a pack. The file of such a pack has the numbers of your change too: after a change in them run `python3 tools/eyes/write_packs.py`, and commit the `pack.bin` that it writes. [FORMAT.md](engine/pack/FORMAT.md#changes-9) describes them.
3. Look at it, picture by picture, there and back, and with a second key in the middle. The tools with your name behind theirs ask your change first, so it gets every two eyes that it is for:

   ```bash
   cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
   build/eyes_preview/gaze_preview_change_<name> change build/out.rgb itachi sasuke itachi   # there, and back after a moment
   build/eyes_preview/gaze_preview_change_<name> change build/keys.rgb itachi sasuke@0.3 shisui@0.5
   python3 tools/eyes_preview/sheet.py build/out.png --to 1.5 --every 0.04 build/out.rgb build/keys.rgb
   ```

   Any eyes can stand there, neighbours or not, each with the second at which its key comes.
4. Run `ctest --test-dir build/eyes_preview -R '_<name>|all_changes' --output-on-failure`. `eye_changes_test_<name>` tests in a second what a change must keep, and says which of its numbers is wrong. The others compare thousands of pictures of all eyes with all changes, and take some minutes. If yours has something special, test that in `tests/changes/<name>_test.cpp`: the build finds it by itself.
5. Give it an entry in [`changes/README.md`](changes/README.md), with a small GIF in `docs/images/changes/`.

Five things that the numbers do not say at once:

- The way back is the way there in a mirror. So let its pieces lie evenly around the middle of the way, or see that it looks right both ways.
- `pull` draws the shapes together only while the eye spins fast, and never before `morph` has begun. Shapes that are to wait in the pupil need the piece `rings` or `guests` for that.
- `swell` opens the pupil from the radius `pupil` on, in pixels: that of the eyes that the change is for. It darkens the iris. The red middle that some eyes have over their shapes, Itachi's for example, is no part of it, and is seen a few pictures longer.
- With `turn = 0` the eye does not turn. `pull` and `flare` then do nothing, as both follow the speed of the spin. With `in_place` each shape grows out of nothing where it stands, and sinks back there. `changes/surface.h` has both. With `sink` only the shapes of the lesser eye do so, in that piece of the way, and those of the greater one come out of the pupil in `morph`: `changes/bloom.h`.
- `dark` takes the light from the iris in the piece `darkened`. In the full dark one eye can become another without being seen: `changes/kindle.h`. The white and the lids are gone after the first three pictures of any change.

What every change must keep:

- Its numbers are ones that the drawing can use. [`engine/kinds/change_limits.h`](engine/kinds/change_limits.h) has all limits, and the build stops at a change that is beyond one: a turn of up to twice around, a pace from 1 to 25, and light up to twice as much. Every piece of the way lies within the way, and nothing changes after its end.
- Its shapes do only one of these things: go with the ripples, come in as `guests`, stay `in_place`, or `sink`.
- The eye is at rest after 4 seconds at the latest. The changes of this folder take 0.3 to 2.0. A slow pace with a large bounce takes much longer: the test says so.
- Two eyes have the same change there and back, forward one way and backward the other.
- It ends, with the right eye, also when a key comes in the middle of it.
- At least two eyes get it.
- It costs no more time than a picture has. The measuring firmware presses a key through all the eyes and back, and prints a `PRESS` line for each change: no picture of it may be late. A picture is late by its own pace, and `slow=` says how many had 30 pictures a second.

## The patterns of the eyes

A **pattern** is one eye: shapes on an iris, black or in a colour, the colours of the iris from the middle to the rim, thin rings, and a pupil. In the app it is an `EyeDesign` (`engine/model/eye_design.h`), and all of them stand in one table, `packs/eye_designs.cpp`.

Nobody writes that table. Each eye is a drawing, one file in [`tools/eyes/patterns/`](../../../tools/eyes/patterns), and [`tools/eyes/bake_eyes.py`](../../../tools/eyes/bake_eyes.py) makes the table from them: a shape is drawn once, as the path of an SVG file or in a few lines of Python, and the tool makes an outline of 64 points of it and says how often the watch repeats it around the middle. So a pattern is not code of this app, and that is on purpose. A symmetric eye is exactly symmetric, because only one part of it is stored. The watch needs no code that reads drawings, and spends no time on it. And two eyes that share a shape, a person's Mangekyo and the Eternal one, share its points, which is how the app knows that they belong together.

The table holds every eye that is drawn, and a pack names those of its watch in their order: `EYES_ORDER` in its `pack.h`. Only they are built into its firmware. In [`packs/uchiha/pack.h`](packs/uchiha/pack.h), the watch as it comes, eyes that belong together are neighbours. A file of `patterns/` that it does not name is not on that watch: `example.py`, the smallest eye, is one.

[The README of `patterns/`](../../../tools/eyes/patterns/README.md) shows every eye there is, says who made it, and which pack has it.

The table is committed, and not made when the firmware is built. So a build needs neither Python nor the two libraries of the tool, and every build has the same outlines, whatever its builder has installed. The price is that the table must be made again when a drawing has changed, or the order of the watch as it comes: `python tools/eyes/bake_eyes.py --check` says whether it is what the drawings give.

The same tool then writes `pack.bin` for every pack whose eyes have changed: the pack in one file, as [FORMAT.md](engine/pack/FORMAT.md) describes it. Beside it lies `pack.sources`, which says what the file was made from. Both are committed, and a build stops if the file is older than its sources. Nobody edits it. If a merge finds a conflict in it, take neither side: run the tool again.

The app takes a new eye as it comes, by what it is and not by its number:

- Its `kind` is a word that the pack lists in `EYES_KINDS`, from the least kind to the greatest. The engine reads it as a number: the place in that list. It says what the power costs the eye (`Powers`, in the character), and which of two eyes is the lesser one, where a change begins (`changes/`).
- Its `tags` are words of `EYES_TAGS`. An effect or a change can be for the eyes that carry one.
- An eye with `white=False` has no white: its rings go on to the corners, if it has two or more.
- An eye that begins with all the shapes of another one is that person's Eternal Mangekyo (`contains()` in `engine/kinds/change.h`).
- Every effect says in `fits` which eyes can show it, and names none of them: the blood is for those with the tag `bleeds` (`effects/blood.h`).

### Add an eye

Write [the profile](packs/README.md#the-profile-of-an-eye) of the eye first. Its pattern is only a part of it.

Then read [Drawing an eye that people know](ART.md): it says which eye to choose, how it is measured from a still, and what makes an eye look deformed. The steps below are how the files are written.

The editor of the [living page](https://yunho7687.github.io/irisling/) writes these files, too: choose an eye, press *Copy and edit*, change its colours, its shapes, its pupil and its lids, and take the drawing, the `pack.h` and the file of its style from *For a pull request*. That `pack.h` has the style of the pack in which you made the eye, the character that you chose there with its effects, and with a style of your own that one too, which says only what you changed. Replace the character, the effects and what is left of that style with what the profile says. Put them into your copy and go on with step 2. [Its README](../../../tools/eyes_web/README.md#make-an-eye) says what it can change. It has only the shapes that are drawn already, so a new one is a drawing, as here.

1. Copy `tools/eyes/patterns/example.py` to `tools/eyes/patterns/<name>.py`, and draw your eye there. The name of the file is in small letters and digits, with `_` between words: the previews and the tests call the eye by it. The `name=` in the file is its other name, any text that no other eye has. This is all of the example:

   ```python
   """The smallest eye: one blade, three times around a pupil. The pack `example` has it in its watch."""

   from drawing import RED, Eye, path

   BLADE = path("M 150,22 L 176,104 L 124,104 z")  # As the `d` of a path in an SVG file that is 300 wide.

   EYE = Eye(
       name="example",
       kind="mangekyo",
       shapes=[(BLADE, 3)],
       colours=RED,
       pupil=26,
   )
   ```

   This is that drawing on its sheet:

   ![The example on its sheet: a square of 300 units, the iris a circle that touches its sides, one black blade above a pupil, and the blade twice more where the watch repeats it](../../../tools/eyes/patterns/example.svg)

   The sheet is 300 units wide and high, the middle of the eye is at (150, 150), and y runs downwards, as in an SVG file. The iris is the circle of 150 units around the middle: it touches the four sides of the sheet. What a shape has beyond that rim is not drawn, so a shape that ends at the rim may go a little over it, to 152 units from the middle. A fast turn draws nothing beyond that, so a shape that goes further can be wrong in a change to one neighbour and right in that to another. The tool says which eyes go further, and refuses what reaches 173. For a sense of size: on the watch the iris takes 42 % of the screen, so a unit is two thirds of a pixel there, and a line needs two or three units to be seen. The pupil of the eyes with tomoe has a radius of 25 units, their tomoe lie between 70 and 132 units from the middle, and the shapes of many Mangekyo reach the rim.

   A shape is given once, with the number of times the watch repeats it around the middle. `path()` reads the `d` of a path as a drawing program writes it, with all its commands: `M L H V C S Q T A Z` and their small letters. It takes one closed outline. If your shape has several, a hole for example, give each of them to `path()` by itself, and join them with `a.union(b)` or cut one out of the other with `a.difference(b)`. The numbers are taken as they stand: scale your drawing to a sheet of 300 before you copy a path, and mind that a `transform` in the file is not applied. What `path()` cannot read it names, with the place.

   `colours` are three colours of the iris: in the middle, half way out and at the rim. If your eye needs more of them, or needs them at other distances, give a list of (distance, colour) from the middle, 0, to the rim, 1: `colours=[(0, (255, 240, 200)), (0.6, (40, 120, 220)), (1, (10, 20, 60))]`. The colour goes evenly from one to the next. Two that lie 0.02 apart make a clean edge, so a ring in any colour is four of them. It costs the watch nothing per picture, however many there are.

   What a drawing cannot say, the watch cannot draw today. Red on black is mostly a hole in the black; a shape in [a colour of its own](#shapes-in-a-colour) is an ink. The pattern turns as one piece. A thin ring is a whole circle, so one with gaps is made of shapes. The pupil is round, and another one is a shape, as in `muzan.py`, with `pupil` left out.

   <a name="the-pupil-of-a-drawing"></a>
   If effects are to narrow and open that shape, name it once more: `slit=SLIT`. It must be one of the `shapes` and stand once, or be the hole that `a.difference(SLIT)` cuts into one of them. What that looks like is under [The pupil that narrows and opens](#the-pupil). Without the line the pupil stays as it is.

   If the pattern does not turn, or must not lie aslant, as a slit, say so: see [An eye that stands upright](#an-eye-that-stands-upright).

   `name` may be in any language. `about`, a line for the picture of all eyes in the README, may be left out.

   [`tools/eyes/drawing.py`](../../../tools/eyes/drawing.py) says what else an `Eye` can have, and holds what the 27 eyes are drawn with besides `path()`: `sides()` for a shape between smooth lines through points, `disc()`, `sector()`, the tomoe. All of them give shapes of [shapely](https://shapely.readthedocs.io), which can be joined and cut out of each other. The Eternal Mangekyo of a person begins with the shapes of that person's Mangekyo: `shapes=OWN.shapes + [...]`, as in `sasuke_eternal.py`.

   An eye has room for 36 shapes, and each turn of a shape counts: `(BLADE, 3)` is three. With more, the file of a pack that names the eye cannot be written: *the field sizes.shapes … is out of its range*.
2. The tool needs Python 3.12 or newer, with numpy and shapely. This makes an environment for it in `build/`, once:

   ```bash
   python3 -m venv build/eyes_tool
   build/eyes_tool/bin/pip install -r tools/eyes/requirements.txt
   ```

   [`requirements.txt`](../../../tools/eyes/requirements.txt) names the versions that give the table in the repository. Other versions may round a point the other way.
3. See your drawing on its sheet, as above. This needs no build:

   ```bash
   build/eyes_tool/bin/python tools/eyes/sketch.py <name> build/<name>.svg      # open it in a browser
   ```

4. Run the tool: `build/eyes_tool/bin/python tools/eyes/bake_eyes.py`. It says what it cannot make of a drawing, and else writes `packs/eye_designs.cpp`, with your eye in it, and `pack.bin` of the packs that have changed. Commit what it writes with your file.
5. Name it in a pack: add the name of your file to `EYES_ORDER` in the `pack.h` of a pack of your own, or of the pack that it belongs to. [The packs](packs/README.md) says how to make one. Any place in the line will do: only an Eternal Mangekyo must stand behind the Mangekyo of the same person to get its change, and the last eye is the neighbour of the first. An eye in `packs/uchiha/pack.h` is on every watch, beside the eyes it belongs to, and the table is made again for it: please open an issue before that. Then run the tool of step 4 once more, for the `pack.bin` of the pack.
6. If a shape comes from somebody's drawing, name the drawing, its author and its licence in [CREDITS.md](CREDITS.md), with the name of your file under "Drawn in", and run the tool of step 4 again: the `pack.bin` of a pack says it too.
7. Look at it as the watch draws it: at rest, in the changes to and from its neighbours, and alive. A build on the computer that names your pack has its eyes in every tool:

   ```bash
   python3 fetch_repos.py mooncake-ui    # once: eyes_preview needs it, everything else does not
   cmake -S tools/eyes_preview -B build/preview_<pack> -G Ninja -DEYES_PACK=<pack> && cmake --build build/preview_<pack>
   build/preview_<pack>/eyes_preview build/out <name>              # build/out/eye-02.png, kind-01-02.png, kind-02-03.png and their ways back, for the second eye of the pack
   build/preview_<pack>/gaze_preview film build/out.rgb <name> 20  # 20 seconds of its life, at half size
   build/preview_<pack>/gaze_preview finger build/turn.rgb <name>  # a finger turns it, and lets go
   build/preview_<pack>/gaze_preview finger build/back.rgb <name> 2 80  # the same slowly, by 80 degrees
   magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif    # with ImageMagick
   ```

   The numbers in the names of the pictures are places in `EYES_ORDER`. With a name behind the folder `eyes_preview` draws that eye alone, with the changes to and from its neighbours; without one it draws all. `gaze_preview effect build/out.rgb <name> turn` in that folder shows one effect of its power alone: see [Add an effect](#add-an-effect).
8. Run the tests: see [Tests and previews](#tests-and-previews). Nothing else has to change for a new eye. Two tests go over the eyes of your pack, and `ctest --test-dir build/eyes_preview -R _<pack> --output-on-failure` runs them in the usual build, with a third one that is about its effects. In `eye_pack_test_<pack>` each eye lives, is shaken, uses its power, and is reached by the keys. `eye_change_test_<pack>` compares the pictures of every fast change with the exact outlines, and says what to do if one is wrong; with the names of eyes behind it, it looks only at the changes to and from these. In the watch as it comes, the other tests take the number of the eyes from the table, go over all of them and over every two neighbours, and so test a new eye with the two beside it; the tests that need a certain eye name it. If `eye_cost_test` fails there, your eye asks the drawing for more than any other eye has: see [What a part costs](#what-a-part-costs).

What an eye puts into the table is named after its file and stands in lines of its own, and the order of a watch stands in its pack. So two people who add an eye change different lines, and git merges both. If it does not, do not solve the conflict in the table by hand: take either side, run the tool again and commit what it writes. The table is made from the drawings and from the order of the watch as it comes alone.

### Shapes in a colour

![Three eyes: a square lamp in yellow with a pale bar across it, six red facets with holes between black dots, and dots in four colours that lie on each other. Each is seen at rest, half shut and looking aside](../../../docs/images/inks.png)

A shape can have a colour instead of black. The colour is an **ink** of the eye, and an eye can have four:

```python
from drawing import Eye, Ink, disc

EYE = Eye(
    name="Facets",
    colours=((150, 150, 150), (150, 150, 150), (150, 150, 150)),
    shapes=[(disc(150, 70, 20), 6)],                          # Black, as ever.
    inks=[Ink((230, 20, 20), [(disc(190, 81, 24), 6)]),       # A colour, and its shapes.
          Ink((255, 255, 255), [(disc(110, 90, 14), 1)], 0.8)],  # With a strength: a fifth of what lies below shines through.
)
```

- **What covers what:** the inks lie above the black shapes and above the `core`, and a later ink lies above an earlier one. The lids, their shadow and the blood cover all of them, and a negative turns them too.
- **A hole** in a shape takes only from shapes of the same ink. What lies below is seen in it.
- **The light:** an ink does not breathe and does not glow with the iris. When an effect takes the light of the iris, that of the inks goes too. An effect can also [light them up](#the-inks-in-a-track).
- **From one eye to the next** the inks of the old eye fade out while those of the new one fade in, and turn with the pattern. A shape with an ink does not turn into another one, as black shapes do.
- **Only on the iris:** what a shape has beyond the rim is not drawn, whatever its colour.
- **In a fast turn** an eye with inks is drawn by its outlines, also before its white is there. An eye without inks is a blur then. After the fastest flicks the shapes of an eye with inks are seen as two pictures over each other, a little apart.
- **What it costs:** as much as a black shape with the same outline. All shapes of an eye together have room for 36, each counted as often as it is repeated.

### Lights

![Above, an eye with black and red dots and a white highlight of two shapes: at rest, with its pattern turned by the finger, and looking aside. Below, it turns into another eye with the same highlight](../../../docs/images/lights.png)

A **light** is a shape that does not turn with the pattern, such as a highlight. It belongs to an ink, beside or instead of the shapes that turn:

```python
    inks=[Ink((230, 20, 20), [(disc(150, 215, 16), 3)]),                                   # Turns.
          Ink((255, 255, 255), strength=0.9, lights=[(disc(110, 100, 20), 1), (disc(190, 200, 8), 1)])],  # Does not.
```

- **What moves it:** the look, as it moves the iris. The finger, the power and a change turn the pattern below it, and it has no blur then.
- **What it covers:** the same as any shape of its ink. As the last ink it lies above the whole pattern.
- **From one eye to the next:** if both eyes have an ink with the same colour, the same strength and the same lights, and no shapes that turn, it stays as it is. Else it fades like any ink. So give a highlight an ink of its own.
- It counts among the 36 shapes.

For an eye that is put together from what is there, [`plain_shapes.py`](../../../tools/eyes/patterns/plain_shapes.py) has a square, a dot, a bar and a highlight. The editor of the living page has them on its shelf, but draws every shape black still, and turns each of them.

### An eye that stands upright

Whether a pattern turns at all is a trait, and [the character](#the-finger-and-who-turns) says it. Of those that turn, a pattern with arms may stay as the finger leaves it. A slit may not: aslant it looks broken. One line of a drawing says how it stands, and it may be left out.

| Line | Values | Without it | What it says |
| --- | --- | --- | --- |
| `upright` | 0 to 12 | 0 | In how many positions, evenly around, the pattern stands as it should. One of them is that of the drawing. With 0 it is free, and stays where the finger leaves it. |

A slit that is the same above and below, as in `kyuubi.py`:

```python
EYE = Eye(
    name="...",
    kind="mangekyo",
    shapes=[(SLIT, 1)],
    colours=[...],
    upright=2,
)
```

| The pattern | For example | Its lines |
| --- | --- | --- |
| A lying bar | `sennin.py` | `upright=2` |
| A slit that is wider at one end | `ulquiorra.py` | `upright=1` |
| A dark upper part | `tanjiro.py` | `upright=1` |

If its character lets it turn, such an eye is as heavy under the finger as any other. After a flick it runs as far as it would, and when it has become slow it does not stop, but swings on or back to the upright position nearest to where it was going, runs a little past it, once, and stands. A finger can stop it on its way. The lids stay away until it stands, so it never blinks aslant. A key needs no line: every change ends upright.

Until the end of 2026 a drawing had a second line, `turns=False`, for a pattern that its power must not turn. It is gone: an effect that turns the pattern further than a tremble is only for an eye whose character says `Turns = true`, and without a word no eye turns. The drawing tool refuses the line and says so. A pack file that still has it opens, and what its character says counts.

How fast it swings back is a matter of its [character](characters/README.md): `UprightPace`, from 1 to 20 and 6 without a word. At 6 a quarter turn takes about a second until the eye sees it stand, at 12 a little more than half of that. All else of the way back is the same for all eyes: the numbers are in `engine/model/feel.h`, `UprightCatch` and those below it.

## The shape of the eye

A **style** is what the eye looks like around its pattern: the outline between its two corners, where the lids stand when it is calm, alert, bored or glaring, the shadow under the upper lid, the colour of the white, the size of the iris, how far the look goes, and the ball behind the iris. All of it is numbers in one file. `styles/uchiha.h` is the style of the watch: a long, low, slanted eye, measured from a picture of Itachi's. `styles/round.h` is an example of another one. [The styles](styles/README.md) shows all that there are, with a picture of each.

A pack has one style, and may give single eyes another: [A style for single eyes](packs/README.md#a-style-for-single-eyes). In the code a style is one value, `eyes::Style` ([`engine/kinds/style.h`](engine/kinds/style.h)): plain numbers, each with a line in the table `StyleFields` that says its number, its name, its type, its unit, the least and the greatest that it may be, and what it is. Lengths are parts of the radius of the iris or of the screen, never pixels. The lids, the ball, the iris and the life each wear one style (the line `EYES_WEARS_A_STYLE` in their class, [`styles/styles.h`](styles/styles.h)) and read its numbers as `_style->upper_rest`. No part reads a number from a file of `styles/`.

The outline is made of arcs (`engine/kinds/outline.h`). Each lid has one arc for wide open, one for the way it rests and one for the glare; shut, both lie on the same arc. An arc is given by the point that pulls it, and how hard. Lengths are in radii of the iris, from the middle of the screen, and down is positive.

An arc leaves each corner towards its point and never reaches it. Its middle lies at (one corner + 2 × pull × point + other corner) / (2 + 2 × pull), in x and in y: with a pull of 1 that is half way from the line between the corners to the point, with 3 it is three quarters. So for a lid that passes a given height, choose the pull, and work out the point from that.

### Make a style

The lids are measured from a still like the pattern: [Drawing an eye that people know](ART.md#the-lids) says what to measure.

1. Copy `styles/plain.h` to `styles/<name>.h` and change the numbers. `styles/uchiha.h` explains each of them. A style for single eyes of a pack may say only what it changes: copy `styles/dark.h`.
2. Build with it: `-DEYES_STYLE=<name>`, for the watch and for the computer. A pack can name it too, in its line `EYES_STYLE`: see [The packs](packs/README.md).
3. Look at it:

   ```bash
   cmake -S tools/eyes_preview -B build/preview_<name> -G Ninja -DEYES_STYLE=<name> && cmake --build build/preview_<name>
   build/preview_<name>/gaze_preview poses build/poses.rgb three_tomoe  # the poses of the lids, the look and the light, one picture each
   python3 tools/eyes_preview/sheet.py build/poses.png build/poses.rgb  # all of them on one sheet, and what each is
   build/preview_<name>/gaze_preview film build/out.rgb three_tomoe 20  # 20 seconds of its life, at half size
   magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif
   ```

   The usual build, without any choice, has every style side by side: `build/eyes_preview/gaze_preview_style_<name>` is yours, and `gaze_preview_style_round` another one. Film the poses with both, name both films behind `sheet.py`, and they stand one below the other.
4. Run `build/eyes_preview/eye_style_test_<name>` in the usual build. It tests what a style must keep, and says what yours does not.
5. Build the firmware: `idf.py -B build/<name> -DIDF_TARGET=esp32s3 -DEYES_STYLE=<name> build`. It has your style. A larger iris or a wider eye asks for more in every picture: [What a part costs](#what-a-part-costs) says how much more.

A style must keep these things, because the drawing relies on them, or because the eye is no eye without them:

- Both corners lie on the round screen.
- Wide open, the lids and the shadow stand clear of the iris that rests in the middle. A pattern that turns fast is drawn without the lids then.
- The white, the line along the lids, the skin and the shade are each one colour of the panel: red and blue in steps of 8, green in steps of 4. The shade, and the line in a style with a fold, have no more of red, green or blue than the skin.
- The iris stays on the screen, however far the look goes: `IrisSize` × (1 + `LookWide` + `TinyJump` of the character) is less than 1. A tall iris, below, also at its furthest looks up and down.
- The upper lid is never below the lower one, and a lid that closes goes one way only. Two arcs of a lid with very different pulls swing back on their way from one to the other: give the arc for shut the pull of the arc for rest.
- Shut, no light is left. Open, the eye is seen: also its pupil, at rest, alert, bored and in the glare.
- The lids have their faces, also in an eye that never shows one, as any character may be put on. A whole smile lifts the lower lid by a third of the opening and bends it up. The upper lid goes down towards the inner corner in anger, and towards the outer one in worry. What the style leaves out is made from its lids at rest. For a round opening, whose arcs have a pull of about 0.1, the made lid leans to the wrong side: give `angry_upper` and `worried_upper` yourself.
- Blood has a way down where the lids leave room for it.

**An opening without corners.** `Round` says how round the opening ends: 0, which is what a style has without a word, is two corners, 1 is none, and a number between is between:

```cpp
inline constexpr float Round = 1.0f;
```

![Four eyes, one in each row: with corners, with Round at 0.5, with Round at 1, and a circle with Round at 1. In the columns each of them rests, is half shut, nearly shut, shut, angry, and smiles](../../../docs/images/round-opening.png)

- Near its two ends each lid stands further from the middle between the two, by as much as makes a half of a circle of an arc. So the ends are round however far the eye is open, in a blink and in every face, and a shut eye is the line that it always was.
- The arcs stay as they are in `Shape`, and their two outer points are the ends now. For a circle, both ends lie as far from the middle as the lids do at rest: with a radius of 2, a pull of 1 and the ends at `{-2.00f, 0.00f, 2.00f, 0.00f`, the points of rest are `{0.00f, -4.00f, 1.00f}, {0.00f, 4.00f, 1.00f}`.
- The line along the lids goes round an end, as wide there as the wider of the two lines, and each lid goes over to its own width on a fifth of its way. There is no point to run out to: with `Round`, `TipIn`, `TipOut` and `TipOutDrop` are 0, or the build says so.
- The shade on the skin goes round the ends too. Beside such an eye its widths count straight across the lid.
- What it costs is not measured on a watch. A style with corners pays nothing. The lids of a round one are asked at every column near their ends, and the line is made from each column of the eye: all that only in pictures in which the lids move.

There is another way to a ball: a lid may meet its corner as steeply as you like, with a pull below 0.2 and the point far out. Its edge is soft for half a pixel across it, which is several rows of a column where the lid is steep; the drawing knows them. And wide open, the lids may stand beyond the rim of the round screen, so that the screen itself is the ball: the light ends at the rim. `tests/eye_steep.h` is such an eye.

**A line along the lids.** The lids are black before the black night, so an eye is only as sharply drawn as its white. A style can give the lids a line of one colour. Copy this into your style and change the numbers; what you leave out is 0, but for `LowerLineShut`, which is 1, and with all widths at 0 there is no line:

```cpp
inline constexpr Rgb LidLine        = {200, 88, 104};  // One colour of the panel: red and blue in steps of 8, green in steps of 4.
inline constexpr float UpperLineIn  = 0.00f;  // How wide it is along the upper lid, in radii of the iris: at the inner corner,
inline constexpr float UpperLine    = 0.08f;  // half way between the corners,
inline constexpr float UpperLineOut = 0.11f;  // and at the outer corner. Between them the width goes in one curve.
inline constexpr float LowerLineIn  = 0.00f;  // The same for the lower lid.
inline constexpr float LowerLine    = 0.02f;
inline constexpr float LowerLineOut = 0.03f;
inline constexpr float TipIn        = 0.00f;  // It runs out to a point so far beyond the inner corner,
inline constexpr float TipOut       = 0.20f;  // and so far beyond the outer one. 0: as far as it is wide there.
inline constexpr float TipOutDrop   = 0.00f;  // The outer point lies so much lower: higher, with a number below zero.
inline constexpr float LowerLineShut = 1.00f;  // So much of the width of the lower line is left in a shut eye: 1 is all of it.
```

- The line lies outside the opening. It takes nothing from the eye, and it moves with the lids. A width of 0 at one place beside a wider one thins out to nothing there.
- Shut, the two lines are one, as wide as both together, from point to point. So an eye with a line is still seen when it blinks. With wide lines that is a slab where a drawing has one stroke: `LowerLineShut` lets the lower one give way. It keeps its full width until the upper lid is half way from its rest to shut, so a bored or a half shut eye has all of it, and from there it falls to this part of it. In the glare both lines stay whole.

  ![A blink of one eye, twice: above, both lines keep their width and are a slab when the eye is shut; below, one stroke is left](../../../docs/images/lower-line-shut.png)

- A point goes on in the direction half way between its two lids: straight outwards from an open eye, and along the lid from a shut one.
- The line ends at the rim of the round screen. For a point that is to be seen whole, leave room between the corner and the rim: `IrisSize` × (the corner's distance from the middle + `TipOut`) below 1.
- It is lit with the white: it comes with the first blink, goes out after a key, and `WholeEye = false` has none. A glow begins at its outer edge, and blood hangs from it.
- A black line is no line in the night, which is black already. Around an eye with a skin, below, it is the line of a drawing.
- "In" is always the corner at the left of the screen, also in an outline that `mirrored()` has turned into a right eye: exchange the numbers of the two corners there by hand.
- What it costs is the strips of the screen that it opens, and hardly its pixels. The picture is sent in strips of 16 rows, those that are all night are not sent, and one more costs about 0.4 ms. 16 rows are 16 / (233 × `IrisSize`) radii: 0.16 with the iris of the watch. A line that stays inside the strips which the eye uses anyway costs almost nothing; one that is a little too wide costs a strip above and one below. The sheet says it: "strips sent in ten pictures" in [What a part costs](#what-a-part-costs), with the line and without it. A build with a line takes a little over 3 KB more of the fast memory: 1.5 KB in the table `lids`, and the rest for its code. Have a pack with a line measured on a watch before you say that it is in time.

**A skin around the eye.** Beyond the lids there is the night. A style can put a colour there: a round patch about the middle of the screen, which has its full tone at first and then fades into the night. Copy this into your style:

```cpp
inline constexpr Rgb Skin       = {232, 188, 160};  // One colour of the panel, as LidLine. It need not be the colour of a skin.
inline constexpr float SkinFull = 8.00f;  // So far from the middle of the screen it has its full tone, in radii of the iris,
inline constexpr float SkinEnd  = 8.00f;  // and from here on there is the night. 0: no skin. With 8 it goes to the rim.
```

- The patch stands still, and the lids move over it. So its size does not follow the opening. Shut, the eye is all skin, with the line of the lids if there is one.
- With `SkinFull` and `SkinEnd` at 1 / `IrisSize` or more, as here, it fills the round screen in one tone.
- **Never make it smaller than the eye.** A patch that ends before the corners looks like a hole in the dark, with the eye half in it. For a skin that fades into the night before the rim, let `SkinFull` reach beyond the farthest point of the eye with its line: mostly a corner, which lies √(x² + y²) from the middle, and `TipIn` or `TipOut` further with a line that runs out to a point. If that leaves no room for the fade, let the skin go to the rim.
- It comes with the white in 8 steps, and after a key it is gone at once, two pictures before the white is.
- The halo of a glow is light on it, blood runs over it, and in a negative it is turned like the rest.
- What it costs: its pixels are light, which the night is not, so it needs more current the larger it is. When it comes, every strip that it touches is sent with each step: never in two pictures that follow each other, but a patch is cheaper there than the whole screen. While it stands, a strip with nothing but skin is not sent again. The sheet of [What a part costs](#what-a-part-costs) counts its pixels and its steps. **One tone to the rim is the cheap one**, though it is the larger: it is laid two pixels at a time. Where a patch fades, each pixel is looked up by its distance from the middle, and there is no way around it. A build with a skin takes about another 6 KB of the fast memory: 3 KB as a piece of its own, `skin`, and the rest for its code. Have a pack with a skin measured on a watch before you say that it is in time: the measuring firmware tells its time as `skin=`.

**A shade and a fold on the skin.** Around an eye with a skin a style can paint two things more. The *shade* is a wider band outside the line, in a colour of its own: make-up, dark rims, the orange of a sage. The *fold* is the thin line that a face has above the upper lid. Both move with the lids.

![Four eyes open and shut: with a fold close above the lid, with a fold high above it, with a dark violet shade around both lids and a fold, and with an orange patch around the outer half](../../../docs/images/shade-and-fold.png)

```cpp
inline constexpr Rgb LidShade        = {128, 88, 104};  // One colour of the panel, no lighter than Skin.
inline constexpr float UpperShadeIn  = 0.16f;  // So far above the line of the upper lid it reaches, in radii of the iris: at the inner corner,
inline constexpr float UpperShade    = 0.26f;  // half way between the corners,
inline constexpr float UpperShadeOut = 0.20f;  // and at the outer corner.
inline constexpr float LowerShadeIn  = 0.20f;  // The same below the line of the lower lid.
inline constexpr float LowerShade    = 0.36f;
inline constexpr float LowerShadeOut = 0.26f;
inline constexpr float ShadeIn       = 0.44f;  // It goes on so far beyond the inner corner, and is round there: 0 ends it at the corner.
inline constexpr float ShadeOut      = 0.44f;  // The same beyond the outer one.

inline constexpr float Fold     = 0.03f;  // How wide the fold is. It has the colour LidLine. 0: no fold.
inline constexpr float FoldAway = 0.56f;  // It lies so far above the line of the upper lid,
inline constexpr float FoldIn   = 0.20f;  // ends so far before the inner corner,
inline constexpr float FoldOut  = 0.10f;  // and so far before the outer one. It thins out at both ends.
```

- What you leave out is 0, and there is none of it. Without a skin neither is drawn.
- The widths and the distance count straight up and down, not across the lid, unless the opening ends round (`Round`, above). So the shade is a little thinner beside a steep lid: give the corners more there.
- A patch at one side only: leave the widths at the other corner at 0. `styles/sennin.h` does so.
- The fold keeps its distance from the line of the upper lid. So it comes down with the lid, and lies over the shut eye. The still says where it is: from the upper edge of the line up to the fold, divided by the radius of the iris. A fold of 0.03 is 2 to 4 pixels wide.
- They are paint, not light. A glow is seen on them, blood runs over them, and they come and go with the skin. So they cannot be lighter than the skin.
- In a style for a right eye, exchange the numbers of the two corners by hand, as for the line.
- What it costs: time in every picture, most of it at the edges, and little for the area. Measured on 28 December 2026, both cores together: skin, line, fold and the wide shade of Muzan took 7.0 to 9.1 ms of a picture, and without the shade 3.1 to 3.7. Skin, line and the orange of `sennin` took 6.5 ms. **A wide shade beside a fold is too much for 59 pictures a second:** calm pictures of Muzan came late at that pace, and where that happens the engine goes on at 30 by itself: [the pace](../../../docs/ARCHITECTURE.md#the-pace). The shade of `sennin` was in time.
- A strip with nothing but skin and paint is sent again only when the lids move. The sheet counts the pixels: "pixels painted on the skin". Paint takes no fast memory: its tables, 4.5 KB, and its code lie in the other memories.

**The faces of the lids.** An eye can smile, worry and be angry with its lids. Every style has these faces without a line of its own: the engine makes them from the lids at rest.

![Six eyes with a line and a skin or without: a third of a smile, a whole smile, a laugh with shut eyes, worry, anger](../../../docs/images/faces.gif)

A pose has two numbers for them (`engine/model/pose.h`):

| Number | What it does |
| --- | --- |
| `smile`, 0 to 1 | A cheek pushes the lower lid up in a bow. At a third the bow is low and leaves most of the iris free. The whole smile covers the lower half of the iris and a part of the pupil. |
| `slant`, -1 to 1 | The upper lid turns. Below 0 the eye is worried: the inner corner rises, and the outer one sinks. Half a worry is already two thirds of the way. Above 0 the eye is angry: the lid comes down towards the inner corner and leaves the pupil free. |
| `smile` with shut lids | Shut, the lids meet in an arc that bends up: the eye laughs. Only the line along the lids shows it. **A style without a line shows nothing then:** the eye is black, as in a blink. |

- **Look at them** on the sheet of the poses, step 3 above: the last five are a smile, a third of one, the laugh, worry and anger.
- **An effect moves them**, with `Smile` and `Slant` in a track: see [The lids and the look](#the-lids-and-the-look). The life of the eye leaves both numbers at 0 by itself.
- **How far an eye goes** belongs to its character: `SmileMost`, `LaughMost`, `WorryMost` and `AngerMost`, see [How far a face goes](#how-far-a-face-goes). Some examples: Tanjiro and Nezuko smile by a third at most, or laugh with shut eyes, because the red and the pink of their irises lie at the bottom. Tanjiro worries wholly, and Nezuko by a half. Sakura worries and is angry wholly, and smiles by a half. Naruto smiles wholly and laughs, and is angry or worried by a half. Kyuubi is angry wholly, never laughs and never worries. The Uchiha have none of these faces.
- In a low, narrow eye there is little room for a bow. There the lower lid comes nearer to the upper one, and both corners sink a little: the eye is a narrow crescent in a whole smile. A style that gives the corners of its smile itself keeps them.

If a face does not fit your eye, give it an arc of its own. The arcs and the corners of the faces stand in `Shape` behind the arc for shut, in this order. What you leave out, or write as `{}`, the engine makes:

```cpp
inline constexpr Outline Shape = {-2.28f, 0.45f, 2.27f, -0.47f,
                                  {0.03f, -3.03f, 1.05f}, {1.90f, 3.00f, 0.80f},
                                  {-1.576f, -0.615f, 0.70f}, {1.03f, 1.09f, 2.00f},
                                  {-0.40f, -0.33f, 0.70f}, {1.03f, 0.82f, 2.00f},
                                  {1.03f, 0.91f, 2.00f},
                                  {},                      // The lower lid in a whole smile.
                                  {0.00f, -1.60f, 0.60f},  // Both lids in a laugh: this one is its own.
                                  {},                      // The upper lid of a worried eye.
                                  {},                      // And that of an angry one.
                                  {},                      // So much further down the inner and the outer corner lie in a smile,
                                  {}};                     // and when the eye is worried.
```

The editor of the living page does not show the faces yet. They follow the lids that you drag there.

Give an arc of a face a pull that is not much more than twice that of the same lid at rest, or the lid swings back on its way.

**A tall iris.** The iris of many drawn eyes is an upright oval that both lids touch. A style says how many times as high as wide its iris is: 1 is round, and 1.4 is the most. [`tests/eye_tall.h`](../../../tests/eye_tall.h) is a file with this one line:

```cpp
inline constexpr float IrisTall = 1.25f;  // The iris of the whole eye is so many times as high as wide.
```

- It is the ball that is stretched from above, about the middle of the iris, and all that is drawn on it with it: the pattern with its pupil, the light on it, and the black line around it. From side to side nothing changes: the iris is as wide as `IrisSize` says.
- So what lies across gets thicker, and what stands upright does not. A ring of the pattern and the black line `RimLine` are 1.25 times as wide above and below as at the sides. Look at a still before you give such an eye fine rings.
- The lids stand where the style puts them. The engine does not move them for a tall iris, which reaches 1.25 radii up and down from its middle: lids that leave a round iris free cut this one. That is the look of such an eye, and the numbers of the lids are yours to set for it.
- The look up and down counts in half heights of the iris, as the look aside counts in half widths. An eye that looks 0.3 down moves its iris 1.25 times as far as a round one: `LookUp`, `LookDown`, `FightUp` and `FightDown` reach that much further.
- The iris must stay on the round screen, and a tall one leaves it sooner. `eye_style_test_<name>` tries the furthest looks aside, up and down with the nearest stare, and says which number to make smaller.
- The pattern alone is round: before the first blink, while it turns from one eye to the next, and with `WholeEye = false`. An eye draws to its height behind the lids of its first blink, with the first quarter of its white (`SizeIn` in `engine/model/feel.h`), as an eye with [a size of its own](packs/README.md#a-smaller-eye) draws to its size. So the open eye is not seen to stretch. A key takes the white away within three pictures, and the height goes with it by even steps.
- A pack can say it in the style of all its eyes, or in a [style for single eyes](packs/README.md#a-tall-iris).
- What it costs. A build with one style that is not tall is byte for byte what it was; a pack with styles for single eyes holds 4 bytes more for each style. With a tall iris, the drawing is asked for more where the iris is. For the eye of the tests at 1.25, and at 1.4 in brackets: up to 7 % (12 %) more edges of the outlines in the strips, 11 % (18 %) more pixels that the outlines run through, 24 % (32 %) more pixels looked up in the colour tables where the lids leave the iris free, a halo of up to 18 % (21 %) more pixels, and a red middle that is larger by the height. No more pixels are lit, since the lids hold what is lit. The ball of a tall iris is drawn as a ball is that a lid presses flat, only the other way: no way of drawing is new, and the pattern alone, which has a short way of its own, stays round.
- An afterimage draws every outline twice, and a tall eye near you has more edges in its outlines. If they have no room, it is drawn as any eye with too many edges is: [What the drawing leaves out](#what-the-drawing-leaves-out).

**The light and the blood.** How the light of the iris breathes, how strong a glow is, how far its halo reaches, and what runs down from an eye that bleeds are numbers of the style too. The numbers here are what an eye has that says nothing:

![One eye eight times. Above, with the whole glow: the halo as it is without a word, a short one, a wide one, and none. Below, bleeding: two streaks as without a word, one, three, and four in blue](../../../docs/images/light-and-blood.png)

```cpp
inline constexpr float BreathTime     = 5.20f;   // Seconds in which the light of the iris swells and fades once: 0.5 to 60.
inline constexpr float BreathDeep     = 0.16f;   // It loses this part of its light then. 0: an even light, which does not breathe.
inline constexpr float BreathLag      = 0.30f;   // The rim is this part of a breath behind the middle. Below zero it is ahead of it.

inline constexpr float GlowLight      = 0.30f;   // An iris that glows is lighter by this part,
inline constexpr float GlowHeat       = 0.30f;   // and its colour goes this part of the way to white.
inline constexpr float HaloLight      = 0.85f;   // The white has this part of the light of the glow at the rim of the iris,
inline constexpr float HaloTint       = 0.25f;   // and goes this part of the way to its colour besides.
inline constexpr float HaloReach      = 0.85f;   // The halo ends so far from the rim, in radii of the iris: 0.05 to 2.
inline constexpr float HaloNight      = 0.42f;   // Beyond a lid it has this part of its light. 0: none in the night.

inline constexpr Rgb BloodColour      = {126, 10, 14};
inline constexpr int BloodStreaks     = 2;       // 1 to 4.
inline constexpr float BloodLeft      = -1.12f;  // The middle of the streak furthest to the left, in radii of the iris from
inline constexpr float BloodLeftWide  = 0.26f;   // the middle of the screen, and how wide it is.
inline constexpr float BloodRight     = 1.42f;   // The same for the one furthest to the right. It breaks loose first.
inline constexpr float BloodRightWide = 0.34f;
```

- On a pale iris without a pupil the breath shows as a lighter spot in the middle that comes and goes, much like a pupil: there `BreathDeep = 0.0f` helps.
- For an eye without a halo, `HaloLight`, `HaloTint` and `HaloNight` are 0. Its iris still glows.
- The halo must end before the corner of the screen. `IrisSize` of the style of the pack × (1 + `HaloReach`) is 1.406 at most: up to 2 radii with an iris of 0.46, and 0.85 with the largest one, 0.76. The build says so if it does not.
- With three or four streaks those between stand evenly between the left one and the right one, and are as wide as it goes from one to the other. A single streak stands at `BloodRight`. Between two of them there are 0.3 radii or more, or the build refuses them: each leaves the lid in a bow.
- Which eyes bleed is not said here. That is a matter of the effect [`blood`](effects/README.md) and of the character.
- In a style for a right eye, exchange the left and the right numbers by hand, and turn their signs.
- How fast an eye that glows by itself does so is a number of its [character](#make-a-character): `GlowIn`, 5 without a word, and `GlowOut`, 2.2. Twice the number is twice as fast.
- What it costs: a halo that reaches further has more pixels to light, on the white and in the night, and more blood is more columns. This is not measured on a watch. The cost sheet counts both: "pixels of the halo in the night" and "pixels of blood".

**A new number for all styles** is one line in the list `EYES_STYLE_NUMBERS` of [`engine/kinds/style.h`](engine/kinds/style.h): its number in the table, which no other field has had, its type, its name in the value and in a file, its default, its unit and its range. The default is what gives the picture of today, so that no style of the folder has to say it. The value, the table, the reading of the files and the test of the ranges follow from that line. The part that draws it reads `_style-><name>`, and puts the style on where its neighbours do.

`WholeEye = false` is for an eye that has nothing beside its iris, and asks for less in every picture. Such an eye has no line along its lids, no skin around it, and no halo when it glows, and it does not bleed.

The other tests with pictures measure the style of the watch. With another style some of their numbers do not hold.

Every style of the folder is built and tested in every build on the computer, also the example `round`: so none of them breaks without a word when something else changes.

## The character of the eye

A **character** is what the eye does, how often, and how fast: how long it rests on you before it blinks, what its blinks are like, how often it glances aside, loses interest or stares, how fast its lids and its look move, what its power costs each kind of eye and how often it uses it by itself, how it fights and glares, and when it glows. All of it is numbers in one file. `characters/uchiha.h` is the character of the watch: an eye that rests on you, calm and sure of itself, and now and then does something sudden. `characters/restless.h` is an example of another one: it blinks often, glances about, and never rests on you for long. [`characters/README.md`](characters/README.md) shows all characters that there are, with a picture of each, and says how to choose one.

The character decides, and `engine/model/life.h` acts it out: the life throws the dice that the character names, and the body follows with the paces that it names. So a character has no code. What it cannot change is what belongs to the watch: before its first blink the eye is only a round pattern, and nobody can guess the moment (`FirstFrom` and `FirstTo` in `engine/model/feel.h`), unless it [never blinks](#when-it-blinks); a key or a finger ends whatever it does at once; and where the lids stand is a matter of the style.

A pack has one character, and may give single eyes another: [A character for single eyes](packs/README.md#a-character-for-single-eyes). In the code a character is one value, `eyes::Habits` ([`engine/kinds/habits.h`](engine/kinds/habits.h)): plain numbers, each with a line in the table `HabitFields` that says its number, its name, its type, its unit, the least and the greatest that it may be, and what it is. The life has one (the line `EYES_HAS_A_CHARACTER` in its class, [`characters/characters.h`](characters/characters.h)) and reads its numbers as `_habits->hold_from`; an effect gets it with its cue. No part reads a number from a file of `characters/`.

### Make a character

1. Copy `characters/plain.h` to `characters/<name>.h` and add what makes this eye somebody: a number for each trait, and its effects. What you do not say is nobody's: the eye rests on you, blinks, and has no trait. Every line that you can write is in the list of [`engine/kinds/habits.h`](engine/kinds/habits.h), with what it is, its unit and its range, and `characters/makima.h` shows how such a file looks. In the first lines of the file write your own name. Do not copy `characters/uchiha.h`: it explains the numbers at length, but its stares, its glare and its tiredness are those of an Uchiha. A character for single eyes of a pack takes what it leaves out from the character of the pack: see `characters/still.h`. Go through them with [the profile](packs/README.md#the-profile-of-an-eye) beside you: [What suits whom](../../../docs/DEVELOPMENT.md#what-suits-whom) says where to begin, [an example](../../../docs/DEVELOPMENT.md#from-a-source-to-a-number) goes from three sources to the numbers, and for what no source says there are [the quiet values](characters/README.md#quiet-values).
2. Build with it: `-DEYES_CHARACTER=<name>`, for the watch and for the computer. A pack can name it too, in its line `EYES_CHARACTER`: see [The packs](packs/README.md).
3. Say which effects of the pack are its own: [The effects of a character](#the-effects-of-a-character). Without a list it has none, and a tap only makes the eye look at you.
4. Look at it for a while. Pauses say more than movement:

   ```bash
   cmake -S tools/eyes_preview -B build/preview_<name> -G Ninja -DEYES_CHARACTER=<name>
   cmake --build build/preview_<name> --target gaze_preview eye_sheet   # only these two: without --target it is everything
   build/preview_<name>/gaze_preview film build/out.rgb three_tomoe 60  # a minute of its life, at half size
   magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif
   build/preview_<name>/gaze_preview count three_tomoe                  # how often it does what in a minute, as a mean of 80
   build/preview_<name>/eye_sheet three_tomoe                           # its sheet: all that it does, and what nobody has chosen
   ```

   A minute is mostly chance. `count` plays eighty of them in a moment, without drawing, and says how often the eye shuts, sinks half way, looks aside, stares, glows and uses its power, and how much of the time it is shut. [The page of the characters](characters/README.md) has these numbers for the others. [The sheet](packs/README.md#the-sheet-of-an-eye) is there to be laid beside the profile. The first lines of `tools/eyes_preview/gaze_preview.cpp` say how to film a tap, a finger and shaking.

   This build has the eyes of the watch as it comes. To see your character in an eye of a pack, name the pack too: with `-DEYES_PACK=chainsaw` before `-DEYES_CHARACTER=<name>` it is the eye `makima`, which is rings and has no pattern of anybody's power.
5. Run `build/eyes_preview/eye_character_test_<name>` in the usual build. It tests what a character must keep.
6. Build the firmware: `idf.py -B build/<name> -DIDF_TARGET=esp32s3 -DEYES_CHARACTER=<name> build`. It has your character. [What a part costs](#what-a-part-costs) says whether it asks the drawing for more than the one of the watch.

Most numbers of a character cost the watch nothing. These ask for more in a picture, so leave them near those of `uchiha`, or read the cost sheet: `Powers`, whose first number opens the lids and whose pace says how long an effect stays; `StareNear`, which makes the ball larger; and `GlareGlow` and `Ember…`, as a glow is the heaviest thing that is laid over an eye.

A character must keep this, and the test says which of it yours does not:

- Every number is in its range, which `engine/kinds/habits.h` has beside it. Shares of a hundred that belong together add up to a hundred or less, and a fight ends at less shaking than it begins with.
- Its numbers go together, as `engine/kinds/habit_limits.h` says. The reader of a pack asks the same, and refuses a file whose character does not keep it.
- It rests: `HoldFrom` and `HoldTo` are 0.1 or more.
- It blinks: twenty times in ten minutes at the least, unless `BlinkOf` and `BlinkEvery` are both 0. And a blink is seen shut: `LidHeld` times the smallest of `QuickFrom`, `SlowFrom` and 1 - `BlinkVaries` is a picture of the panel or more, 0.0168 seconds.
- It looks at you, or where `HomeX` and `HomeY` say: it comes back there within a minute. How much of its time it stays is its own affair.
- A tap makes every kind of eye use its power, if its character has an effect, and a key ends that at once.
- Shaken, it answers as it says. One that fights then finds you, glares, and a blink ends it. Any other looks at you again soon after the end.
- Every pose that it takes is one that the drawing can draw.

#### What it does when something happens

A character says in one table what it does at each event: the table `Events`. A row is an event, one answer, and for some answers a list of effects.

```cpp
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest,            Does::Gesture, {{"Snicker"}}},            // Now and then he snickers by himself.
    {On::Tap,             Does::Power,   {{"Laugh", 3}, {"Glow"}}},  // A tap: mostly a laugh, sometimes a glow.
    {On::ShakeLight,      Does::Gesture},                           // Shaken weakly he snickers all the time,
    {On::ShakeHard,       Does::Fight},                             // shaken hard he fights,
    {On::AfterShakeLight, Does::Blink},                             // and then he blinks.
};
// clang-format on
```

An event without a row is answered as by the character of the pack, and if that has no row for it either, as by nobody. The events, the answers that each may have, and what nobody does:

| Event | When | Answers | Nobody |
| --- | --- | --- | --- |
| `On::Rest` | Nobody touches it | `Gesture`, `Nothing` | `Nothing` |
| `On::Tap` | A tap | `Power`, `Look` | `Look` |
| `On::Finger` | A finger is held on an eye that [does not turn](#the-finger-and-who-turns) | `Look`, `Push`, `Nothing` | `Look` |
| `On::AfterFinger` | That finger has gone | `Blink`, `Power`, `Nothing` | `Nothing` |
| `On::ShakeLight` | It is shaken | `Disturbed`, `Fight`, `Unmoved`, `Rocked`, `Shut`, `Dizzy`, `Gesture` | `Disturbed` |
| `On::AfterShakeLight` | That is over | `Blink`, `SlowBlink`, `Glare`, `Gaze`, `Sleep`, `Gesture`, `Power` | `Blink` |
| `On::ShakeHard` | It is shaken hard: from `HardFrom` on | Those of `ShakeLight`, and `KnockedOut`, `AsLight` | `AsLight` |
| `On::AfterShakeHard` | Hard shaking is over | Those of `AfterShakeLight`, and `AsLight` | `AsLight` |

Only `Power` and `Gesture` take a list: [The effects of a character](#the-effects-of-a-character), [Gestures](#gestures). The compiler refuses an answer that its event cannot have, an event that stands there twice, and a list beside another answer. How often, how long and how hard stay numbers of their own: `GestureOf`, `CastEvery`, `HardFrom`, `AfterFrom`. The two lines with `clang-format` keep the table in columns. All of it is in [`engine/kinds/events.h`](engine/kinds/events.h).

Four things cannot be said yet, and the compiler says so too:

- One character has one list of effects and one list of gestures. A gesture without a list has that of the first row that has one.
- `Power` when shaking is over shows the first effect of `On::Tap`, alone, and the row names just that one.
- `Power` when the finger has gone takes no list: it shows the effects of the tap.
- An eye that has effects shows them at a tap: `Look` is only for an eye without any.

A file of your own from before this table is rewritten by `python3 tools/eyes/to_events.py <file>`. It changes how the lines are written, and nothing of the eye.

The file of a pack has the same table: [field 154 of a character](engine/pack/FORMAT.md#characters-7). It is a file of version 2. One of version 1, from before that, is still read and shows the same eye. A firmware from before version 2 refuses the new file and says so.

**What it does when the watch is shaken.** What is common to all answers is in `Life::answers()`.

| Answer while it is shaken | |
| --- | --- |
| `Does::Disturbed` | The look slips a little and the lids sink a little |
| `Does::Fight` | The lids are wide open and the look jumps from point to point |
| `Does::Unmoved` | It looks at you and nothing moves |
| `Does::Rocked` | The lids sink, nod by nod |
| `Does::Shut` | The lids shut until it is over |
| `Does::Dizzy` | The look swims in a circle, and a sign turns in the place of the pattern |
| `Does::Gesture` | It looks at you and makes its [gestures](#gestures), one after another: a laugh, for example |
| `Does::KnockedOut` | For a moment another sign stands in the eye, and then it goes on as in weak shaking. Only for `On::ShakeHard` |
| `Does::AsLight` | The same as for weak shaking. Only for `On::ShakeHard` |

| Answer when it is over | |
| --- | --- |
| `Does::Blink` | One blink |
| `Does::SlowBlink` | One slow blink |
| `Does::Glare` | Narrowed lids that glow, and more awake for a while |
| `Does::Gaze` | A long look, a slow blink, and it looks away |
| `Does::Sleep` | The lids sink shut for some seconds |
| `Does::Gesture` | One of the [gestures](#gestures) of this character, a grin for example |
| `Does::Power` | It uses its power, and shows its signature |
| `Does::AsLight` | The same as after weak shaking. Only for `On::AfterShakeHard`. So an eye can stay calm after weak shaking and glare after hard shaking |

![Five eyes that are shaken for the same three and a half seconds: one fights and glares, one is a little disturbed, one is not moved, one is rocked to sleep, one shuts until it is over](../../../docs/images/shaking.gif)

The yellow line at the top shows how long the watch is shaken: hard, and weakly for the eye that is rocked.

```cpp
// clang-format off
inline constexpr Event Events[] = {
    {On::ShakeLight,      Does::Unmoved},  // Weak shaking does not move it.
    {On::ShakeHard,       Does::Shut},     // At hard shaking it shuts the eye until that is over,
    {On::AfterShakeLight, Does::Gaze},     // and then looks at you
};
// clang-format on
inline constexpr float AfterFrom = 4.0f;  // for four seconds
inline constexpr float AfterTo   = 6.0f;  // to six.
```

**An eye that makes gestures while it is shaken** has `Does::Gesture` for `On::ShakeLight`, for `On::ShakeHard` or for both, and one [list of gestures](#gestures). It looks at you and makes one, waits until nothing of it is left and a moment longer, and makes the next. When the shaking is over it ends the one that it is making, and then does what the row of `On::AfterShakeLight` or `On::AfterShakeHard` says. If hard shaking has another answer, that comes at once. If it has the same one, a gesture that is on is broken off when the shaking gets hard, and the next one begins: so hard shaking is seen at once, also in the middle of a long gesture. Weak shaking lets a gesture end.

![The Hollow in Ichigo twice: shaken weakly on the left he laughs again and again, into one corner and into the other, and shaken hard on the right he fights and laughs once when it is over](../../../docs/images/gesture-while-shaken.gif)

The Hollow of the pack [`hollow`](packs/hollow/README.md) says it. *Left, shaken weakly; right, shaken hard.*

```cpp
// clang-format off
inline constexpr Event Events[] = {
    {On::ShakeLight,      Does::Gesture, {{"Snicker"}}},  // He likes it, and laughs.
    {On::ShakeHard,       Does::Fight},
    {On::AfterShakeLight, Does::Blink},
    {On::AfterShakeHard,  Does::Gesture},                 // Then he laughs once, when it is over.
};
// clang-format on
```

**An eye that answers with its power** has `Does::Power` for `On::AfterShakeLight`, for `On::AfterShakeHard` or for both. A moment after the shaking it uses its power as after a tap, with the stare before it, and that counts for `CastEvery`. It always shows its signature, the first name in the row of `On::Tap`, alone, also if a tap mostly shows another. The row names that effect too. If anything comes in that moment, a tap, a key, a finger or more shaking, that goes first. It blinks if it has no signature (`every`, or no effect at all; the row has no list then), if its drawing cannot show that effect, or if its last power is less than `CastAgain` ago.

![Mihawk, shaken weakly and then hard: after the weak shaking he blinks slowly, after the hard one his lids narrow and the iris thrusts forward once](../../../docs/images/power-after-shaking.gif)

Mihawk of the pack [`grandline`](packs/grandline/README.md) says it for hard shaking.

```cpp
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"HawkStrike"}}},
    {On::ShakeLight,      Does::Unmoved},                  // Nothing moves him.
    {On::AfterShakeLight, Does::SlowBlink},                // After weak shaking one slow blink,
    {On::AfterShakeHard,  Does::Power, {{"HawkStrike"}}},  // after hard shaking his one cut.
};
// clang-format on
```

**A fight in a round eye** needs more than in a long one. The look goes as far as `LookWide`, `FightUp` and `FightDown` of the style say, and in an eye that is hardly longer than its iris that is little: it jumps as often as that of the watch, and nobody sees it. Four numbers make it larger. All of them are off by default.

| Number | What it does |
| --- | --- |
| `FightReach` | The look goes so many times as far as in the calm eye, up to the edge of the screen. 2 to 2.5 suits an eye with a `LookWide` of 0.36 |
| `FightLids` | The lids come together by this part with each jump and fly open again. 0.2 is a flinch, 0.5 half a blink |
| `FightBall` | The ball comes nearer by this part with each jump |
| `FightHome` | Of a hundred jumps from a point aside so many go back to the middle: the eye holds on to you and is thrown off again and again |

![An Uchiha, Rengoku and Tanjiro, shaken as hard, the last two before and after](../../../docs/images/fight-round.gif)

Rengoku has 2.4, 0.22, 0.08 and 0 here, Tanjiro 2.3, 0.40, 0.05 and 50. How much of the eye changes in a second was counted in these films, in areas of the eye: 6.9 in the Uchiha; in Rengoku 6.9 before and 11.0 with the numbers; in Tanjiro 5.7 and 8.4.

The same numbers make different people. What tells them apart most is how long a look takes, `JumpLeast`, and how soon the next one comes, `LockFrom`:

![An Uchiha, Neji, Sakura and Naruto in Sage Mode while the watch is shaken: Neji goes to each point in one exact jump and his lids hardly move, the lids of Sakura fly open at each quick look, and the sage rolls his look slowly aside under heavy lids](../../../docs/images/four-fights.gif)

| | `FightReach` | `FightLids` | `FightBall` | A look takes | The iris goes this part of the opening |
| --- | --- | --- | --- | --- | --- |
| Neji: short and exact | 1.8 | 0.08 | 0.02 | 0.02 s and more | 33 %, before 18 % |
| Sakura: quick and alarmed | 1.5 | 0.25 | 0.03 | 0.03 s and more | 27 % and more, before 18 % |
| The sage: heavy | 1.7 | 0.20 | 0.06 | 0.8 s and more | 43 %, before 25 % |

The parts are from the sheet of the eye, which calls a fight hardly seen below 27 %: `eye_sheet_pack_<name>`. Sakura fights only while the shaking is weak, and is dizzy after that: so hers is that of weak shaking, and in the film she is shaken at 1.5 g and the others at 3 g.

**An eye that does not fight** can still show that the shaking has become hard. All four numbers are off by default.

| Number | What it does |
| --- | --- |
| `SpringOpen` | The lids spring open once, this part of the way from their rest to wide open. They do so for every answer but `Fight`, `Shut` and `Dizzy` |
| `SpringHeld` | They stay open for so many seconds, and come back. 0.35 |
| `BlowTight` | Only `Unmoved`: with each blow the pattern draws in by this part and is let go again, while the look stays on you. 0.08 to 0.12 is seen well. Below 0 the blow pushes the pattern out. 0.2 is the most, in either direction |
| `BlowGathers` | This part of it stays, blow after blow, until the shaking is over. At 0.25 the pattern is drawn in as far as it goes after some two seconds |

![Three eyes that are shaken hard: the lids of the first spring open once, the rings of the second are drawn in further with each blow, the pattern of the third is drawn in and let go with each blow](../../../docs/images/spring-and-blows.gif)

The first eye has 0.9 and 0.45 for the lids, and a glare after hard shaking; the second has 0.09 and 0.25 for the blows, the third 0.12 and 0. They are an example, and not the characters that these eyes have. A blow is as long as a stop in a fight, `LockFrom` to `LockTo`, and never shorter than 0.26 seconds: the engine sets this beat. The single strokes of the hand cannot be told apart when the shaking is as hard as can be.

**The lids can slant** while the watch is shaken: down to the inner corner in anger, up in worry. All three numbers are 0 by default, and the lids stay level.

| Number | What it does |
| --- | --- |
| `FightSlant` | How far they slant in a fight. 1 is as angry as `AngerMost` of this character says, -1 as worried as `WorryMost` says. It comes with the first jump and stays through the glare, until the eye has answered |
| `ShakenSlant` | The same for an eye that is `Dizzy` or `Disturbed` |
| `RestSlant` | The same when nothing happens, for an eye that is always a little angry or worried |

![Three eyes that are shaken for the same time: the lids of the first are a little angry at rest and wholly in the fight, those of the second are worried while it is dizzy, and the third fights with angry lids and then grins](../../../docs/images/slant-and-grin.gif)

The first eye has `AngerMost` 0.8, `FightSlant` 1 and `RestSlant` 0.5, the second `WorryMost` 0.6 and `ShakenSlant` -0.5, the third `AngerMost` 1, `FightSlant` 0.7 and a gesture when the shaking is over. They are an example, and not the characters that these eyes have. Without `AngerMost` or `WorryMost` nothing is seen, and the tests refuse such a character. An effect that moves the face goes on from where the lids stand, and has them wholly where it says 1. A key, a tap or a finger ends the slant of the shaking. The lids are level under a finger, and `RestSlant` comes back behind the first blink after it.

**The lids can smile at rest.** `RestSmile` is the part of `SmileMost` that is there when nothing happens, 0 by default.

![The same eye three times: level lids, a lower lid that has just come up to the ring of the iris, and one that cuts a piece of it off](../../../docs/images/character-rest-smile.png)

*Naruto with `SmileMost` 1 and `RestSmile` 0, 0.15 and 0.4. The one in the middle is his own.*

- It is there from the first blink on, also while the eye looks aside and blinks. In a blink it goes over to `LaughMost`, as any smile does.
- It goes while the eye shows its power, so an effect has the lids for itself, and its pictures cost what they cost without a smile. It comes back behind that.
- Shaking that makes the eye fight, dizzy or disturbed takes it away until the eye has answered. An eye that is `Unmoved` or `Shut` keeps it.
- A gesture that smiles goes on from there. One that lets the lids worry or be angry takes it away, as far as it goes.
- By count a calm eye takes as long with it as without it. Not measured on a watch.
- Without `SmileMost` nothing is seen, and the tests refuse such a character.
- A character for single eyes takes over what it leaves out from the character of its pack. So say `RestSmile = 0.0f` in those of the other eyes, if they are not to smile.

**A dizzy eye** shows a sign in the place of its pattern. The sign comes and goes behind a blink. It is drawn in the colour that the iris has in its middle and in that of its rim, so it needs no drawing of its own.

| Line | What it says |
| --- | --- |
| `Daze` | What turns in the eye while it is `Dizzy`: `Sign::Spiral`, which is the default, or `Sign::None` for a look that swims and nothing else |
| `KnockOut` | What stands in the eye while it is `KnockedOut`: `Sign::Cross`, an X, which is the default, or `Sign::Pinpoint`, where the whole eye is white with a small dot |
| `KnockHeld` | It stands there for so many seconds. 0.9 |
| `SpinPace` | The spiral turns so many times in a second at most. 1.7 |

![Naruto's eye shaken weakly and hard, Nova and Tanjiro shaken hard](../../../docs/images/dizzy.gif)

Shaken weakly, Naruto's look swims. Shaken hard, a spiral turns in his eye and in Nova, both are knocked out for a moment with an X, and the spiral slows down when the shaking is over. Tanjiro fights, and is gone for half a second. The lines for the first:

```cpp
// clang-format off
inline constexpr Event Events[] = {
    {On::ShakeLight,      Does::Dizzy},
    {On::ShakeHard,       Does::KnockedOut},
    {On::AfterShakeLight, Does::Blink},
};
// clang-format on
inline constexpr float HardFrom = 0.72f;  // The spiral stands in the eye from 0.38 on: it needs its time before the X.
```

An eye is knocked out only after what it did before has been seen for 0.7 seconds, and not again within three seconds. While a sign is there a key, a tap and a finger work as ever: a key turns the sign into the next eye, a finger has the pattern back in less than half a second, and a tap waits for a blink that has begun, less than half a second. Not every eye suits a sign: an X makes a proud character ridiculous. The page of the pack says why an eye has one. In an eye whose rings go on to the corners the spiral and the X stand among the rings, and the dot in an eye of one colour.

A character that says nothing is `Disturbed` and blinks once: a fight is a trait, and only who has it says so. The tests refuse a file that says how its eye fights and has no row for `On::ShakeLight`, and a pack whose character does not name it. `FightFrom` and `FightUntil` say for every answer from when to when the eye takes the watch for shaken. Hard is not a single strong stroke: the eye counts how much of the shaking has got to it, which rises within a second and falls in three, and `HardFrom` is a mark on that. Once the shaking has been hard, the eye stays with that answer until it is over, however uneven the hand is. A key, a tap or a finger ends every answer at once. Only an eye whose pattern [does not turn](#the-finger-and-who-turns) finishes its answer first, and then looks at the finger. The marks and times that all characters share stand together in [`engine/model/feel.h`](engine/model/feel.h), below *What counts as shaking*.

#### The finger, and who turns

<img src="../../../docs/images/finger-answers.gif" width="699" alt="A finger comes down at the left of three eyes, slides below the middle to the right and goes: the pattern of the first turns with it and only the pattern is left, the second looks at the finger, and the iris of the third is pushed along and springs back">

*The same finger on three eyes. The first has `Turns = true`. The second leaves everything out. The third is pushed: `{On::Finger, Does::Push}`.*

`Turns = true` lets the pattern turn: a finger turns it like a heavy record, and its power and a change may turn it too: a change only if both of its eyes turn. Of all characters of the folder only those that were made for the Sharingan say so, and `curious`: the maker of [`nova`](packs/nova/README.md) lets that eye turn. Who leaves the line out does not turn: an effect that turns the pattern further than a tremble is not for that eye, also when it is on its list.

An eye that does not turn stays alive under the finger. It feels it at once, and its pattern draws together a little. What it does then is the row of `On::Finger`:

| Answer to a finger | |
| --- | --- |
| `Does::Look` | It looks at the finger and goes with it. So does an eye that says nothing. |
| `Does::Push` | The finger pushes the iris along, wherever it is put down. |
| `Does::Nothing` | The eye goes on with what it does. |

```cpp
// clang-format off
inline constexpr Event Events[] = {
    {On::Finger,      Does::Push},
    {On::AfterFinger, Does::Blink},  // It blinks when the finger has gone. Or it uses its power then: Does::Power.
};
// clang-format on
inline constexpr float FingerPace  = 40.0f;   // How fast it goes with the finger: at 40 it is there at once, at 2 slowly.
inline constexpr float FingerBack  = 20.0f;   // How fast it comes back.
inline constexpr float FingerFar   = 1.0f;    // How far it goes at most, of the way that the eye looks.
inline constexpr float FingerTight = 0.015f;  // How much the pattern draws together under the finger.
```

A tap is a tap for every eye. A finger that stays or slides ends the power, unless the eye does not mind it (`Nothing`). An eye that answers to shaking ends that first. Keep `FingerTight` above 0 with `Nothing`: it is all that shows that the watch has felt the finger.

#### The answer to a tap, and where the look rests

<img src="../../../docs/images/character-tap.gif" width="466" alt="The same eye twice, tapped once at the same time. The left one glows at once. The right one looks past you, lets you wait, brings its look to you slowly, and glows then">

*The same eye twice, tapped once at the same time. The left one has the character of the watch. The right one looks past you, lets you wait, and comes when it likes.*

An eye that says nothing answers a tap at once: its look jumps to you, and its power comes. These numbers change that:

```cpp
inline constexpr float TapWaitFrom = 0.6f;   // After a tap it does nothing yet, for so long or longer,
inline constexpr float TapWaitTo   = 0.6f;   // and so long at most.
inline constexpr float TapComes    = 0.6f;   // Its look comes to you in this time, softly. 0: it jumps.
inline constexpr float TapLook     = 0.0f;   // Above 0 it looks to the place of the tap first, so far of the way.
inline constexpr int BlinkBefore     = 0;    // Of four uses of its power so many begin with a blink,
inline constexpr int AsideBefore     = 0;    // and so many with a look aside.
inline constexpr int BlinkAfterPower = 3;    // Of three uses so many end in a blink.
inline constexpr float HomeX = 0.6f;         // Where its look rests: so far to the right, or below 0 to the left,
inline constexpr float HomeY = -0.4f;        // and so far down, or below 0 up. 0 and 0 is on you.
```

- `TapWaitFrom` and `TapWaitTo` delay the look and the power, and never the sign that the watch has felt the finger. An eye with such a time draws its pattern together a little as soon as the finger is down, by `FingerTight`, also if its pattern turns. `FingerTight` has to be 0.01 or more for it: the tests ask for that.
- A tap is what `TapWaitFrom` and `TapWaitTo` are for. When the eye uses its power by itself, it does not wait. The other numbers are for both.
- `TapLook` above 0: the look jumps to the place of the tap, stays there for a moment, or for as long as the eye lets you wait, and then comes to you with the power. 1 is as far as the eye looks at most, and a finger that is more than half way to the rim takes it there. There is no blink and no look aside before the power then. A tap in the middle is on you, and changes nothing.

  <img src="../../../docs/images/character-tap-place.gif" width="466" alt="The same eye twice, tapped at the same two places, above on the right and below on the left. The left one looks at you. The right one looks to the place of the tap first, and then at you">

  *The eye `two_tomoe` twice, tapped at the same two places: the grey spot is the finger. On the left without `TapLook`, on the right with 0.8.*
- An eye with a home does not glance about. A glance of such an eye is that it comes to you, holds you for `SideLockFrom` to `SideLockTo`, and leaves you again; `GlanceOf` says how often. It comes to you for its power, a stare, a glow and at the end of a fight too.
- `BlinkAfterPower` 0 lets no use of the power end in a blink, also not for a kind of eye that is tired by it.

#### How far a face goes

<img src="../../../docs/images/faces-in-a-track.gif" width="466" alt="The same effect in two eyes: the left one smiles wholly, laughs with shut lids, worries and gets angry; the right one smiles by a third, laughs as much, worries a little and never gets angry">

*One effect of the tests, from [`tests/eye_faces.h`](../../../tests/eye_faces.h), in two characters. The left one goes all of the way with each face. The right one has the numbers below. It is a trial, and not how these two characters behave.*

An effect can let the lids smile, worry or be angry. How far this eye goes with each of them is a trait, so the character says it:

```cpp
inline constexpr float SmileMost = 0.35f;  // It smiles by a third at most,
inline constexpr float LaughMost = 1.0f;   // and laughs with shut eyes.
inline constexpr float WorryMost = 0.5f;   // It worries by a half,
inline constexpr float AngerMost = 0.0f;   // and never gets angry.
```

Each is 0 to 1, and 0 for a character that leaves it out: its lids have no face, whatever an effect asks for. The same marks hold when the lids slant [while the watch is shaken](#make-a-character), by `FightSlant`, `ShakenSlant` and `RestSlant`, and when they smile at rest, by `RestSmile`. An effect that takes `Smile` to 1 brings this eye to 0.35. As its lids shut, the smile goes over to `LaughMost`: with 1 the shut lids bend up, with 0 they lie as in a blink. That holds for a blink in a smile, too. [The faces of the lids](#make-a-style) shows them, and has examples for some characters.

#### The effects of a character

<img src="../../../docs/images/character-effects.gif" width="360" alt="Two eyes of the pack example, side by side: the left one glows, then turns its pattern and glows; the right one glows both times">

*Two eyes of the pack `example`, tapped again and again. The left one has the character `restless`, which shows whatever the pack has: a glow, or a turn and a glow. The right one has `still`, whose list has one name: it glows and does nothing else.*

What an eye shows of its power belongs to whom the eye belongs to. `EYES_EFFECTS` of a pack says which effects are built. The row of `On::Tap` in the file of a character says which of them are its own, and how often each comes:

```cpp
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap, Does::Power, {{"HawkStrike", 6}, {"Clench"}, {.effect = "Negative", .closes_of = 10}}},
};
// clang-format on
```

- The names are those of `EYES_EFFECTS`. An eye shows nothing that is not on the list of its character, also not after another effect, together with one, or at the end.
- The second number is the share: here `HawkStrike` begins a use of the power six times as often as `Clench`. Without a number it is 1.
- The first name is the signature: what people know this eye by. The place says it, and not the share, because a signature may be the rare one. No two eyes of a pack should have the same one. [The sheet of the eye](packs/README.md#the-sheet-of-an-eye) prints it, and names the eyes that share one. `{{"every"}}` has no signature.
- An effect comes twice running only if its share is larger than that of another one on the list. So with equal shares an eye never shows the same twice running, unless it has only one.
- An effect that closes the power, `Negative` or `Blood`, comes one time in so many as its own file says. `closes_of` says another number for this character: 1 is every time. Such an effect does not come after one that glows. Alone on a list, it is all that the eye shows.
- `{On::Tap, Does::Look}` is no effect: a tap only makes the eye look at you. All the rest of the answer stays: the wait (`TapWaitFrom`), a blink before or after it, and the lid that hangs goes up. `{{"every"}}` is every effect of the pack that the eye can show, each as often as the others: that is how the eyes of a pack come to look alike. A character without a row for the tap has that of the character of its pack, and if there is none either, no effect. A row has room for twelve.
- What an eye cannot show stays away as before: a turn of a pattern without shapes, or an effect that asks for a tag which the eye does not carry.

An effect that a list names and the pack does not build is left out, so that a character of the folder can be tried on in any watch. For a pack that is a mistake, and `eye_pack_test_<name>` names it. The list lies in [`engine/kinds/listed.h`](engine/kinds/listed.h). It costs a picture nothing: it is read once for a use of the power.

#### When it blinks

<img src="../../../docs/images/character-blinks.gif" width="466" alt="Two eyes side by side: the left one blinks every four seconds, the right one never">

*The left eye blinks like a clock, every four seconds. The right one never blinks.*

An eye that says nothing blinks when it has rested on you, and after a stare, a glow or a glare. How long it rests is thrown by the dice, so its blinks are never regular. How fast a single blink is, is said by `QuickOf`, `SlowOf`, `HalfOf` and the numbers beside them. These four say when one comes:

```cpp
inline constexpr int BlinkOf       = 100;   // Of a hundred rests so many end in a blink,
inline constexpr int BlinkEnds     = 100;   // and of a hundred stares, glows and glares.
inline constexpr float BlinkEvery  = 0.0f;  // Above 0 it blinks like a clock instead: once in so many seconds,
inline constexpr float BlinkSpread = 0.0f;  // each so much sooner or later at most.
```

- **Seldom.** Lower `BlinkOf`, or let the rests take longer with `HoldFrom` and `HoldTo`.
- **Like a clock.** The beat goes on, whatever the eye does. A blink that would come into its power or a fight is left out, and the next one is on the beat again.
- **Never.** `BlinkOf`, `BlinkEnds`, `BlinkBefore` and `BlinkAfterPower` 0, and `BlinkDip` 0 for the small blink at the start of a far jump. This is only for a character whose source says so, such as Gaara, who does not sleep. Any other eye that never blinks looks like a picture. No blink opens such an eye: it is there as soon as it comes, with its lids and its white, and not a pattern for some seconds. While a finger turns its pattern slowly it stays whole, and it is only a pattern in a fast spin and in a change. An answer that is a blink, after shaking or after a finger, stays too.
- When something ends without a blink, the lids go back to their rest by themselves.

#### An eye that gets bored

`AwayOf` says how often an eye loses interest: of a hundred times that it decides what comes next, its look goes aside and down so often, and its lids sink if its style says `UpperBored`. With two more numbers that grows while nobody comes:

```cpp
inline constexpr int AwayOf       = 10;      // At first it loses interest so often,
inline constexpr int AwayMost     = 32;      // and so often
inline constexpr float BoredAfter = 120.0f;  // when nobody has come for so many seconds.
```

- It grows evenly up to there, and stays. `AwayMost` 0 is the default: the eye is never more bored than `AwayOf` says.
- A tap, a key, a finger and shaking from `FightFrom` on begin it anew.
- `GlanceOf`, `AwayMost`, `StareOf`, `EmberOf` and `GestureOf` together are 90 at most. More boredom leaves less rest on you and fewer blinks, and nothing else gets rarer.
- `urashiki` has these numbers.

#### A lid that hangs

<img src="../../../docs/images/character-droop.gif" width="466" alt="The same eye twice. The upper lid of the right one hangs over the pupil. At a tap both light up and the right lid goes up. Some seconds later it sinks again">

*The same eye twice, tapped once at the same time. The right one has `Droop` 0.45.*

`Droop` lets the upper lid of an eye hang at rest: 0 is where the style has it, 1 would be shut, and 0.6 is the most. It is the trait of one who is proud, tired or bored, and not the shape of the eye, so two characters with one style may differ in it.

- At a tap, with its power and in a fight the lid goes up, also if the power shows no effect. After the power and after a glare it stays up for `AlertTime` seconds, where `UpperAlert` of the style says, and then sinks again, in about two seconds.
- How far it goes up are three numbers of the character, from 0 to 1. 1 is all the way, and what an eye has that leaves them out. 0 leaves the lid where it hangs:

| Number | When |
| --- | --- |
| `LiftAtTap` | From a tap until the first effect of the power begins |
| `LiftAtPower` | While effects show the power, and for `AlertTime` after it. A power that comes by itself has this number from its beginning |
| `LiftInFight` | In a fight, and in the glare after it |

```cpp
// kakashi: half asleep, whatever happens.
inline constexpr float Droop       = 0.4f;
inline constexpr float LiftAtTap   = 0.0f;
inline constexpr float LiftAtPower = 0.0f;
```

- They say how much of `Droop` goes away. What the power itself does to the lids comes on top: `OpenOf` opens them from there, and the lids narrow from there.
- A lid that is up already does not sink at a tap.
- A lid that swims because the eye is dizzy, and one that springs open (`SpringOpen`), do that as before.
- A stare opens the eye as before. When it loses interest, the lid never goes up for that.
- With 0.45 the lid of an ordinary eye reaches over its pupil. Look at yours: it depends on `UpperRest` of the style.

#### Gestures

<img src="../../../docs/images/character-gestures.gif" width="466" alt="Two eyes side by side, and nobody touches them: the lid of the left one sinks in two steps, and the eye starts up wide open; the lid of the right one sinks a little and comes back slowly">

*Two eyes of the tests, and nobody touches them. The left one nods off and starts up. The lid of the right one sinks and comes back slowly.*

A gesture is something small that an eye does by itself, without a tap: a nod, a twitch, a look at the floor. It is an effect like any other, a file in `effects/`, and it can move the lids and the look (`Upper`, `Lower`, `LookX`, `LookY` in [`engine/play/track.h`](engine/play/track.h)). The row of `On::Rest` in the file of a character says which ones are its own:

```cpp
inline constexpr int GestureOf      = 10;     // Of a hundred things that it does next, so many are a gesture.
inline constexpr float GestureEvery = 60.0f;  // And not sooner than so many seconds after the last one.

// clang-format off
inline constexpr Event Events[] = {
    {On::Rest, Does::Gesture, {{"NodOff", 3}, {"Twitch"}}},
};
// clang-format on
```

- All three belong together. Without the row, or with `GestureOf` 0, an eye makes no gesture by itself: so does an eye that says nothing. With `Does::Gesture` for `On::AfterShakeLight` or `On::AfterShakeHard` it makes one of its list when shaking is over, and with the same for `On::ShakeLight` or `On::ShakeHard` one after another for as long as it is shaken. It lets the last one end. If it is to show them only there, the list stands in the first of those rows and `GestureOf` stays 0. There is one list for all of these: an eye cannot have one gesture at rest and another one for shaking. `GlanceOf`, `AwayOf`, `StareOf`, `EmberOf` and `GestureOf` are 90 together at most.
- The names are those of `EYES_EFFECTS`: the pack has to build a gesture too. The number is its share, as for the effects of a tap. `{{"every"}}` and `closes_of` are not for this list.
- The same effect may stand in both lists. An eye whose tap shows `{{"every"}}` shows a gesture of the pack with its power too.
- A gesture is no use of the power. The eye does not stare before it and is not tired after it, and it may use its power right after it. Its lids and its look stay where they are, but for what the gesture does with them.
- A tap, a key, a finger or shaking ends it, unless the answer to the shaking is a gesture itself. The tap is answered at once: if the power begins with an effect, that one waits until the gesture has gone.
- A gesture that turns the pattern is not for an eye whose character does not say `Turns = true`.

#### Its own change into the next eye

How two eyes turn into each other is said by the pack, in the list `EYES_CHANGES`. A character may name another change for its eye:

```cpp
inline constexpr Named Changes[] = {{"Kindle"}};
```

- The names are those of `EYES_CHANGES`, so the change is built. With more than one the first that the two eyes can have is taken.
- Of two eyes the lesser one is asked first and then the other: the one of the lesser kind, or that stands first in the list of the eyes. So the way back is what was seen, in a mirror. If neither names one that they can have, the list of the pack decides as before.
- A change that an eye names is taken whether it is meant for such eyes or not. `Kindle` is for an eye without a white, and an eye with a white can name it. Only what a change cannot be drawn without is still asked for: three blades for `Snap`, one shape in each eye for `NewPupil`, the shapes of the one in the other for `Eternal`.
- If one of the two eyes does not turn, a change that lives by its turn is passed over also if it is named, and any other runs without it: [Changes for an eye that does not turn](changes/README.md#changes-for-an-eye-that-does-not-turn).
- `{{"none"}}` is no change of its own, for an eye that would else have that of the character of its pack.

A name that the pack does not build is left out, and `eye_pack_test_<name>` and the sheet of the eye say which. The list costs a picture nothing: it is read once for a key.

#### What it never does

What an eye never does says as much about it as its signature. The list `Never` in the file of its character holds that:

```cpp
inline constexpr std::string_view Never[] = {"stares", "tires", "Negative"};
```

| The word | It holds if |
| --- | --- |
| The name of an effect | its power never shows it |
| The name of a change | it does not turn into the next eye or the one before it in this way, nor they into it |
| `light` | it glows neither by itself, nor after a fight, nor with an effect |
| `stares` | it never stares by itself. The look before its power does not count |
| `looks away` | it does not lose interest |
| `tires` | its lids do not sink after its power |
| `power by itself` | it uses its power only when it is tapped |
| `turns` | no finger turns its pattern, and neither its power nor a change does: its character says `Turns = false` |

The watch does not read the list. [The sheet of the eye](packs/README.md#the-sheet-of-an-eye) compares it with the numbers and lets the eye live for ten minutes. If the eye does one of these things it says `refused`, and which line to write. A sentence for which there is no word, such as that somebody never looks down, belongs into the profile, and nothing checks it.

**A new number for all characters** is one line in the list `EYES_HABITS` of [`engine/kinds/habits.h`](engine/kinds/habits.h): its number in the table, which no other field has had, its type, its name in the value and in a file, its default, its unit and its range. The default means "as before", and is never a trait: an eye that says nothing has it. The value, the table, the reading of the files and the test of the ranges follow from that line. Write it in `characters/uchiha.h` too, where people look for it: a test finds it when it is not there.

The other tests of the life measure the character of the watch. With another character some of their numbers do not hold.

Every character of the folder is built and tested in every build on the computer, also the example `restless`, and has a preview of its own there: `gaze_preview_character_<name>`.

## What is whose

If you work on one effect, these files are yours:

- `effects/<name>.h`
- `tests/effects/<name>_test.cpp`
- your line in `effects/effects.h`

That line is only an `#include`. The list below it, and the rules of the dice, belong to everybody.

If you add a change, `changes/<name>.h`, `tests/changes/<name>_test.cpp` and your line in `changes/changes.h` are yours.

If you make a style, `styles/<name>.h` is yours, and if you make a character, `characters/<name>.h`. If you make a pack, its folder `packs/<name>/` is yours. The lines of `packs/uchiha/pack.h` say what the watch is for everybody: a pull request that adds a part or a pack should leave them as they are.

These are the foundation. Many things depend on them, and the look of the eye is tuned in them, so please open an issue before you change them:

- `engine/model/life.h`, `engine/model/feel.h`, `engine/model/pose.h`: the acting, and what belongs to no style and no character.
- `styles/uchiha.h` and `engine/kinds/outline.h`: the look of the watch as it is.
- `characters/uchiha.h`, `engine/kinds/character.h` and `engine/kinds/habits.h`: the way the watch behaves as it is, and what a character is made of.
- `engine/view/`: the drawing, which is tuned for speed.
- `engine/kinds/effect.h` and the rules in `Effects::pick()`.
- `engine/play/`: what a description of an effect is made of, and the player that carries every one of them out.
- `engine/kinds/change.h`, the five changes of the watch, and their order in the list.
- `packs/uchiha/pack.h` and `choice.h`: what every watch has, and how a build names its pack.

## Tests and previews

All tests run on the computer. [CONTRIBUTING.md](../../../CONTRIBUTING.md) has the command that builds and runs them all. Those of this app are `tests/eye_*_test.cpp`, `tests/turntable_test.cpp`, `tests/effects/` and `tests/changes/`. `eye_cost_test` is of another kind: see [What a part costs](#what-a-part-costs).

[`tools/eyes_preview`](../../../tools/eyes_preview/CMakeLists.txt) draws with the code of the watch. `eyes_preview` writes every eye and every kind of change between two neighbours as PNG files, or those of the eyes that you name. `gaze_preview` (see the top of [`gaze_preview.cpp`](../../../tools/eyes_preview/gaze_preview.cpp)) films the living eye:

| | What it shows |
| --- | --- |
| `film` | Some seconds of its life, with taps, a key or shaking. |
| `effect` | One use of the power, with one effect. |
| `change` | The way from one eye to others, at the seconds that you say. |
| `finger` | A finger that goes round, faster and faster, and lets go. Or slowly, by so many degrees. |
| `slide` | A finger that comes down at the left, slides to the right and goes. |
| `poses` | The lids and the looks, one by one. |
| `count` | No picture: how often it does what in a minute. |

`python3 tools/eyes_preview/sheet.py out.png <films>` puts pictures of one or more films on one sheet, and needs nothing but Python. All of them take an eye by the name of its file in `tools/eyes/patterns/`: `itachi`, `sasuke_eternal`. The name that the file gives the eye works as well.

[`tools/eyes_web`](../../../tools/eyes_web/README.md) is the living eye in a browser, from the same code: tap it, drag it, press the arrow keys, shake it.

The tools and tests without a name behind theirs are the watch as it comes. For every part that waits, and every pack, there are more of them, with its name:

| | Preview | Tests | Cost sheet |
| --- | --- | --- | --- |
| An effect | `gaze_preview_all_effects effect` | `effect_<name>_test`, if it has a file in `tests/effects/` | `eye_cost_all_effects` |
| A change | `gaze_preview_change_<name>` | `eye_changes_test_<name>` | `eye_cost_change_<name>` |
| A style | `gaze_preview_style_<name>` | `eye_style_test_<name>` | `eye_cost_style_<name>` |
| The styles of single eyes | `gaze_preview_pack_<name>` | `eye_styles_test_<name>`, and `eye_styles_same` and `eye_styles_alike_*`, which compare what two builds draw | `eye_cost_pack_<name>` |
| A character | `gaze_preview_character_<name>` | `eye_character_test_<name>` | `eye_cost_character_<name>` |
| A pack | `gaze_preview_pack_<name>` | `eye_pack_test_<name>`, `eye_bytes_test_<name>`, `eye_change_test_<name>`, `effect_effects_test_<name>` | `eye_cost_pack_<name>` |

The tool that makes the table of the eyes has its own two checks, which need its environment (see [Add an eye](#add-an-eye)): `tools/eyes/bake_eyes.py --check` says whether the table is what the drawings give, and `tools/eyes/drawing_test.py` tests what `path()` reads.

`python3 tools/check.py folders` compiles nothing and takes a second. It looks whether the engine still knows nothing of the content ([The parts](#the-parts)), and whether every link of these pages leads somewhere.

`python3 tests/eye_faults.py` puts one fault after the other into a copy of the code and looks whether a test finds it. It takes a long time; give it the names of single faults to try only those.

## What a part costs

A refresh of the panel is 16.8 ms, and the heaviest pictures of the watch as it comes cost about that much. Most of the fast memory is taken too. So a part that asks for more can be too much, and only a watch can say for certain. What can be known without one is what the drawing is asked for: so many pixels, so many edges, so many strips. `eye_cost_test` counts that, and sets it beside the largest counts of the default, which a watch has measured with no picture late:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
build/eyes_preview/eye_cost_test                  # the watch as it comes: the pack uchiha
build/eyes_preview/eye_cost_pack_kimetsu          # a pack
build/eyes_preview/eye_cost_style_cold            # a style that waits in the folder, with the character of the watch
build/eyes_preview/eye_cost_character_veteran     # a character that waits, with the style of the watch
build/eyes_preview/eye_cost_all_effects scenes    # all effects, those that wait too, and a sheet for each scene
build/eyes_preview/eye_cost_all_changes scenes    # the same for the changes
```

A part of your own has its sheet by itself, under its name: `eye_cost_pack_<name>`, `eye_cost_style_<name>`, `eye_cost_character_<name>`, `eye_cost_change_<name>`. For an effect it is `eye_cost_all_effects`. A run takes about half a minute. Every eye of the build lives for 90 seconds, uses its power for a minute, shows every effect alone that it can show, fights, and changes to both of its neighbours.

**How to read it.** The table has the largest number of each count, that of the default, and the scene it comes from. Then comes a sentence for everything that goes beyond the default:

> style cold, at rest, with blood (sasuke_eternal, effect blood): 11,379 pixels of blood, 10 % more than a picture of the default that is alike (10,301).

- *Than the heaviest measured picture of the default* is the serious one: no watch has ever drawn so much in time.
- *Than a picture of the default that is alike* means that the default has heavier pictures, but not in this state. The states are at rest, alive (the lids or the look are somewhere else) and in a change, each with what is laid over the eye: a glow, outlines drawn twice, a negative, blood. An eye rests for most of its time, so more at rest is more current, and less room for what comes on top.
- Two things laid over the eye in one picture which the default never has together get a sentence of their own.
- The bytes are what the tables ask of the fast memory. A larger iris has larger tables. Whether each finds a piece that is large enough, only the line in the log of the watch says: see [On the watch](#on-the-watch).
- *Pixels are lit that no count of this sheet knows* means that something new is drawn. Give it a count in [`tests/eye_cost.h`](../../../tests/eye_cost.h). It is found only outside the opening of the lids: what is new inside it you have to count unasked.

For a character by itself, only the first of these matters, and what it says of eyes at rest and alive. A sentence about a change between two eyes of `uchiha` tells you nothing: your eye has other neighbours.

A count beyond the default is no verdict. It says what to look at on the watch, and belongs into your pull request. Less than 10 % more is not told: another choice throws its dice in another order, and other things happen to meet in one picture.

<a id="what-the-drawing-leaves-out"></a>**What the drawing leaves out.** The outlines have room for a fixed number of edges, by the size of the iris: `links_at()` in [`engine/view/eye_raster.h`](engine/view/eye_raster.h). Only an eye with many long outlines comes near it.

- An effect that shows the pattern twice (`split`) needs about twice as many. If they have no room, both images are drawn with every second point of the outlines. Of the eyes in this repository this happens only to two eyes of the tests, which have 36 shapes. Their shapes keep their look, but hairs of one or two pixels break up.
- If even that has no room, the pattern is seen once, whole and in its place. If one image has too many edges, it is drawn with every second point, and not at all if that is still too many.
- The sheet says so: "outlines left out for want of room" is 0 for every eye of this repository. The living page shows the same count, and code can ask `EyeScreen::lacking()`. Make the outlines fewer or shorter then.
- The blur of a turn is made of two images too. An eye with more than 1,600 edges has one there. That is not counted, as it can hardly be seen.

**When it fails.** Only the default can fail, because everybody gets it: when a part has gone into the lists of the pack `uchiha`, or when the drawing itself asks for more. Make it ask for less, or have it measured on a watch. When a watch has shown that no picture is late, `build/eyes_preview/eye_cost_test write` puts the new numbers into [`tests/cost_measured.txt`](../../../tests/cost_measured.txt); the free memory at its end is written by hand, from the log. Never write them only to make the test pass.

**What it cannot tell:**

- Time. It counts how often something is done, not how long it takes. A call of a function for every two pixels and a division of two floating-point numbers in a loop both cost the watch real time, and here nothing shows them: not one count changes. The same is true of every line that is written less well than before. [On the watch](#on-the-watch) tells both stories.
- How the counts add up. Each is the largest of its own, and they come from different pictures. A picture can be too heavy with no count beyond the default.
- What is not a count: making the lids and the halo anew, which one core does alone while the other waits, and how evenly the two cores share the rest.
- What else needs the fast memory: code that lies in it, fixed variables, stacks, and how it is cut into pieces.
- What nobody played: a finger that turns the pattern, keys pressed fast one after the other, and the rare meeting that the dice of these scenes did not bring.
- Numbers that are read from memory. The watch reads those of its styles and characters as variables in the lids, the ball, the iris and the life. A preview for one style has them written into its code: the counts are the same, and the code is not. By the count of the cycles a picture takes 0.1 to 0.2 ms longer when they are read.

**When nothing should change.** A change of the code that is not to touch the drawing can be shown without a watch: build the firmware before and after it, in the same folder, and compare the objects.

```bash
idf.py build && cp -R build/esp-idf/main build/objects-before    # before
idf.py build                                                     # after
python3 tools/compare_objects.py build/objects-before build/esp-idf/main
```

It names every object that differs, with its sections and by how many bytes. An object that is the same takes the same work for the same picture. Give it a part of a path as a third word, such as `app_eyes/engine/view/`, to see only those.

A function or a constant that only got another name is told as "renamed only", and does not count: nothing of it gets to the watch. A file that has moved to another folder is told as "moved", and compared with what it was, if no other file of its name has moved too. For the last word, keep `build/<project>.bin` of both builds and give the tool the two images: it says whether anything differs but the hash in the head and what follows from it at the end.

## On the watch

`idf.py -DSTOPWATCH_EYES_PROFILE=ON build` makes a firmware in which the app presses its own keys and prints how long every picture took. `-DSTOPWATCH_EYES_SOAK=1` to `6` builds one of the long tests in `soak.h`. Both print over the serial port. Neither starts as the normal firmware does, which has its launcher and looks into the partition for a pack: [the first start of a firmware](../../../docs/DEVELOPMENT.md#the-first-start-of-a-firmware) is made with `-DSTOPWATCH_EYES_OPENS=ON`. A run may take 300 seconds. A pack that needs more is measured in two runs, with `-DSTOPWATCH_EYES_PROFILE_FROM` and `-DSTOPWATCH_EYES_PROFILE_TO`: see [A pack that is too large for one run](packs/README.md#a-pack-that-is-too-large-for-one-run).

At the end the measuring firmware plays the scenes of the power. An eye is asked for each effect of the build that it can show, one at a time, and is then shaken into a fight. A watch with at most four eyes is measured in each of them. The watch as it comes has too many, and is measured in the three that its pack names in `EYES_MEASURED`: 佐助 · 永恒, the heaviest to draw, 长门 · 斑, one without a white, and 大筒木因陀罗, one that fights as soon as the watch is shaken. A pack with more than four eyes in several styles is measured in one eye of each style: see [Measured, or not](packs/README.md#measured-or-not). A `SCENES` line names the eyes, and their styles where there are several. Of the first eye the fight and each effect that glows are played three times, because no two uses of these are the same. The first picture of a scene counts as well: it is the one in which the eye is asked, and in which its lids may come for the first time.

For each scene the `POWER` line says how many pictures were late or torn and how much work they were, the `PARTS` lines say where the time of a picture went and how many of its strips were sent, and the `ROOM` line says how near the scene came to a late picture. The three `MOST` lines are the pictures of the scene that cost the most, and `NEAR` is the one that came nearest to being late, each with its parts.

**How hard a hand shakes.** While somebody shakes the watch, this firmware writes a `SHAKEN` line for each second, and one when it is over: the least, the mean and the largest strength, 0 to 1, and in `got` how much of the shaking has got to the eye. `FightFrom` is a mark on the strength, `HardFrom` one on `got`. The run shakes the eye by itself and writes no such line. So wait for the `ALL` line at the end of the run, and shake then: the eye stays open. A picture may be late for a line that is written, so shaking during the run spoils its numbers.

**When a picture is late.** A picture is late when its first strip is not ready in time for its refresh: 0.6 ms before that refresh ends, or sooner by what the strips of the picture before it fell behind the line that the panel is reading. It is then shown one refresh later. `late` counts those pictures, and `gap` is the time from the refresh of one picture to that of the next: 16.8 ms, or 33.6 ms where the panel showed a picture twice. `spare` is how much later the first strip of a picture could have been ready.

**What a picture costs.** A picture may cost more than a refresh and not be late. Its work begins so early that its first strip is ready when its refresh begins, so after a picture that took too long the next one only begins later by what was over, and its first strip has that much less to spare. It takes a row of such pictures to use up a refresh, and the `ROOM` line names the worst row of the scene: how many pictures, and how much they were over together. `cost` is what a picture takes of its refresh, `total - line + bus + between`: `total` runs from the beginning of its work to its last strip, `line` is what it waited for the reading line in that time, `bus` is the part of that wait in which the bus still sent the strip before, and `between` is what lay between two pictures: the keys, the finger, and the main loop of the firmware, whose part of it is `loop`. That loop sleeps until its next tick before every turn, which is up to a millisecond. A picture that is due sooner than that asks it to go on at once (`Hal::skipLoopRest()`), and it does so up to 30 times in a row. So when pictures end earlier than before, fewer of them are due, and `loop`, `between` and `cost` go up by the sleep, while `slot`, the wait for the refresh, goes down by it. That is no new work: `cost` then shows less of a gain than there is, and `bears` below is the number to go by. The end of a picture alone, `total`, says nothing about its room: a light picture ends late in its refresh because it waits for the line.

**The room.** `bears` in the `ROOM` line is how much more work every picture of the scene could take without a late one, in steps of 0.25 ms up to 4 ms. It is calculated from the pictures of the scene, in `engine/model/room.h`, and it is careful: it holds wherever in a picture the work is added. This is the room of the watch: what is added to the watch as it comes must leave 0.5 ms of it in every scene. `lag` says how many refreshes after the reading line of its own refresh had passed them the first and the last strip of a picture were written: both between 0 and 1 in a picture that is whole.

The SDK builds for this chip with `-fno-builtin-memcpy` and `-fno-builtin-memset`. There a `std::memcpy` or a `std::memset` is a call of a function, however few bytes it moves, and the compiler does not see through it. Where the drawing copies two pixels at a time it therefore uses the compiler's own `__builtin_memcpy`: as a call, the white of the eye alone took more time than the whole iris.

The chip has no instruction that divides two floating-point numbers either: a division is a call into the compiler's library, and takes many times as long as a multiplication. A loop that fills a table therefore divides before it begins, not for each step. `Onward` in `engine/view/iris.cpp` is such a place: the rings of the last eyes go on beyond the rim, and with two divisions for each step of that table the one picture in which the lids of such an eye came for the first time took longer than a refresh.

The tables of the picture must lie in the fast memory of the chip: in the other one, PSRAM, a picture takes too long. The fast memory is small and has no large gaps, so every big table is a part of its own, and each asks for it by itself: `make_fast()` in `engine/view/fast_memory.h`. Do not make any of them with a plain `new`: on the watch, whatever asks for 16 KB or more without saying where gets the other memory first, and nothing says so.

A larger iris needs larger tables. The watch learns their size from the file when the app opens: `make_fast_beginning()` then takes only as much as this size needs, and the figure goes to the slow memory if the tables would take too much. By count the tables of such a watch take 143,648 bytes at most, whatever the size, and those of the default 134,428. On 28 December 2026 a watch ran the default and `byakugan`, whose iris is larger, at 4b04d215: 13,547 and 25,079 bytes of the fast memory were left, as counted, and no picture was torn or late.

The watch has little of the fast memory left for the app, so what does not need it must not take it: with the app open, 13.5 KB of it are free in the measuring firmware of the default, and the largest piece is 8.5 KB. The line along the lids and the skin have their part in it in every watch: 2 KB of the table `lids`, 3 KB as a piece of its own, `skin`, and 6.4 KB for the code of both. The build counts all of it and warns if less than 8 KB stay free: [Too little fast memory](../../../docs/PERFORMANCE.md#too-little-fast-memory) says what to do then. [`tests/packs/drawn`](../../../tests/packs/drawn/pack.h) is a pack with both, for a run on the watch: a line as wide as a maker draws it, in a skin of one tone to the rim, and beside it the same eye without the line. `make_slow()` asks for the other memory. The screen itself, which holds the tables, lies there: the watch measured less than 0.1 ms of a picture for that, and it left 15 KB free. So do the blood, which is seldom there, and the rings that are kept while one eye becomes another. In a build whose tables would take too much, the figure lies there as well. Put there what the inner loops do not read, and measure on the watch what you are not sure of.

The chip has a third memory: 8 KB that belong to its clock (RTC). The SDK counts them as internal, and hands them out without a word when the fast memory has no piece that is large enough. They are several times slower. The stack of the task on the other core once lay there, and that core took one and a half times as long for all that it did: in a measuring run of 200 seconds, 42 pictures came late. So that task is made before the picture, while the fast memory is at its emptiest; `make_fast()` gives such a piece back, and takes the other memory; and nothing in the memory of the clock counts as fast.

When the app opens, it writes one line into the log: how much of the fast memory is left, the largest piece of it, and the names of the parts that did not get into it, where `stack` is that of the task. `parts outside: none` is what it must say. Read that line before and after you add anything that stays in memory: a new table of a few KB can be the one for which there is no room.

## Credits

[CREDITS.md](CREDITS.md) names the drawings that the shapes of the eyes come from, and their licence.
