# byakugan: the Byakugan and its family

![The pale eye of the Hyuga looks aside; then its pupil and a wreath of short hairs grow out of it, and it looks at something far away](preview.gif)

The pale eyes of Naruto and Boruto: the eye of the Hyuga, and the two that are told of with it. It is a calm eye. It rests on you for a long time and hardly ever looks aside, because it sees nearly all around itself anyway. Then it opens wide, without a warning, and stares.

The right key leads from one eye to the next.

| Eye | Whose | What you see |
| --- | --- | --- |
| [`byakugan`](../../../../../tools/eyes/patterns/byakugan.py) | Hinata, Neji and all of the Hyuga | **At rest.** Pale lilac, and no black pupil: only a soft disc that is a little darker. |
| [`byakugan_active`](../../../../../tools/eyes/patterns/byakugan_active.py) | The same | **Activated.** The pupil shows as an upright oval in a thin line, open at both sides, with a wreath of short hairs around it. |
| [`tenseigan`](../../../../../tools/eyes/patterns/tenseigan.py) | Toneri | A pale lotus of twelve petals around a teal pupil, in a blue iris. |
| [`jogan`](../../../../../tools/eyes/patterns/jogan.py) | Boruto, his right eye | A small iris, a ring of bright light around a pale blue pupil, in an eye that is dark where others are white. |

Each eye lies in the skin of its owner, which fills the round screen, and a dark line runs along its lids: a bold bow above and a thin line below, heavier around the Jōgan. The face of Toneri is in the dark gold light of the film: the skin around the Tenseigan is dark gold, and the ball of the eye is a lighter gold, not white.

![Each of the four eyes at rest, half covered by its lid, looking up and aside, turning fast, looking far away, and shining](eyes.png)

From the left: at rest, half covered, up and aside, in a fast turn, and in two casts, the far sight and the glow.

**When you tap**, the eye looks straight at you and does one of these, never the same one first twice in a row:

- **It sees far away** ([`Farsight`](../../effects/farsight.h), made for this pack). The iris comes nearer in two short pulls, like a telescope, looks at what it has found, and goes back softly.
- The iris beats two or three times, with the chakra that runs into it. Or it shines.
- Now and then the whole picture is its negative for a moment at the end: so the world looks through a Byakugan.

![The four eyes side by side: the first looks far away, the second beats, and the Tenseigan and the Jogan shine](casts.gif)

**From one eye to the next:** when the Byakugan is activated, the outline of its pupil and the wreath grow out of the pale eye in one calm turn, and going back they sink into it again. The flower of the Tenseigan comes out of spinning rings, and the Jōgan is pushed out from the pupil in ripples.

**What is missing**, because the engine cannot draw it yet:

- **The veins of the activated Byakugan.** They swell in the skin beside the eye, and a fan looks for them first. The skin has a colour now, but only one: the watch cannot draw a mark on it.
- **The colour of the lines of the Tenseigan.** In the anime the petals are drawn in white light on blue, with soft rays between them. Here every shape is black, so the petals have black lines, and the rays are left out: in black they would be ticks.

## What it names

| Line of [`pack.h`](pack.h) | | |
| --- | --- | --- |
| `EYES_STYLE` | `byakugan` | [`styles/byakugan.h`](../../styles/byakugan.h): a wide almond. The iris takes 58 % of the screen, against 42 % in the watch as it comes, and both lids cut it, as in the anime. |
| `EYES_STYLES` | `byakugan_active`, `tenseigan`, `jogan`, each for the eye of its name | [What the others change](../README.md#a-style-for-single-eyes): the line along the lids and the colour of the skin, and `tenseigan` the colour of the ball. The shape of the eye is the same for all four. |
| `EYES_CHARACTER` | `hyuga` | [`characters/hyuga.h`](../../characters/hyuga.h): left alone it shuts 10 times in a minute, looks aside twice and stares once. |
| `EYES_EFFECTS` | `Farsight, Heartbeat, Glow, Negative` | What the power shows: see above. All four fit an eye without a pattern. |
| `EYES_CHANGES` | `Ripples, Tomoe, Rings` | `Ripples` to and from the Jōgan, `Tomoe` between the two Byakugan, `Rings` to and from the Tenseigan otherwise. |
| `EYES_ORDER` | `byakugan, byakugan_active, tenseigan, jogan` | The eyes, in the order of the right key. The watch begins with the first. |

**How the Jōgan gets its dark ball.** Not from the `White` of its style, as a [style for a single eye](../README.md#a-style-for-single-eyes) could give it. All styles of a pack have one size of the iris, and that of the Jōgan is little more than half as large as the others. So its drawing holds a part of the ball too, and between that part, which is lit as an iris is, and a white of the same colour the rim of the large iris would be seen, most of all when the eye glows. An eye of the level Rinnegan with two `rings` or more has no white: its colour half way out goes on to the corners. The whole Jōgan is drawn within that half, what lies around it is a warm grey, and its two rings have no strength. With a size of the iris for single eyes, which the engine does not have, the style could do it.

## Build it

```bash
idf.py -B build/byakugan -DIDF_TARGET=esp32s3 -DEYES_PACK=byakugan build
idf.py -B build/byakugan -p PORT flash
```

Without a watch, and as the preview above was made:

```bash
cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
build/eyes_preview/gaze_preview_pack_byakugan film build/out.rgb byakugan 11 2 4 -1 -1 0.6 4.6 7.0    # a key after 4.6 s, a tap after 7 s
magick -delay 2 -size 233x233 -depth 8 rgb:build/out.rgb build/out.gif                                # with ImageMagick
```

`preview.gif` is that film from 3 to 10.6 s, with every third picture and 96 colours, so that the file stays small.

## Measured on the watch

**Not measured** as it is now: with a line along the lids, a skin around the eye and a style for each eye. A line and a skin cost time in every picture. In the first pack that a watch has measured with them, pictures were late in every scene, and this pack has less time to give.

What a watch has measured is this pack without them. In two runs of the measuring firmware on 27 December 2026, at commit bc53ab5, no picture was late or torn in all 24 scenes. This much more work every picture could have borne; a pack should have half a millisecond at least:

| | Far sight, heartbeat | Glow | Negative | Fight |
| --- | --- | --- | --- | --- |
| `byakugan` | 4 ms or more | 2 ms | not noted | 2.5 ms |
| `byakugan_active` | 4 ms or more | **0.75 ms** | 4 ms or more | 1.5 ms |
| `tenseigan` | 4 ms or more | 1 ms | 1.5 ms | 1.25 ms |
| `jogan` | 4 ms or more | 2.75 ms | 3.5 ms | 2.75 ms |

The glow of the activated Byakugan has the heaviest picture: 17.05 ms. The first run, at commit 8c976d9, left it and the Tenseigan only 0.25 ms in a glow. So their patterns were made lighter: the flower is 6 outlines now and not 12, and looks the same. The activated Byakugan is 6 outlines and not 11, and its wreath has 50 hairs, where it had 63.

The cost sheet, `build/eyes_preview/eye_cost_pack_byakugan`, says what the pack asks for now:

| The largest in one picture | This pack | The watch as it comes | |
| --- | --- | --- | --- |
| Pixels from the table of the fast spin, when the Byakugan is activated | 57,384 | 30,100 | 91 % more |
| Pixels of the skin around the eye | 163,589 | none | new |
| Pixels of the line along the lids | 15,351 | none | new |
| Pixels of the halo, when the Tenseigan glows | 21,229 | 14,032 | 51 % more |
| Pixels dimmed by the lids | 12,002 | 9,837 | 22 % more |
| Lit pixels, as the skin fills the screen | 170,580 | 89,831 | 90 % more |
| Strips sent in ten pictures, in the power of the activated Byakugan | 245 | 205 | 20 % more |
| Pixels filled with colour | 98,890 | 90,755 | 9 % more |
| Outlines, when the Byakugan is activated | 12 | 30 | 60 % less |
| Edges of the outlines in the strips, when the Tenseigan comes out of the rings | 1,220 | 2,612 | 53 % less |
| Bytes of the fast memory, for all tables | 141,924 | 131,328 | 10,596 more |

Without the line and the skin most of what is more comes from the large iris: that pack left 19,983 bytes of the fast memory, and no table lay outside it. [Measured, or not](../README.md#measured-or-not) says what a run on the watch is.

## Made by

Yunho Ding, with Claude. The code and the drawings are under the MIT licence. They were drawn for this app after stills from the anime: see [CREDITS.md](../../CREDITS.md). The designs of the eyes and the names belong to Naruto and Boruto by Masashi Kishimoto. This is a fan project, and it is not affiliated with their rights holders.
