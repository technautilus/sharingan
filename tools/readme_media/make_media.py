#!/usr/bin/env python3
"""Makes the pictures of the README and of the page of the default pack anew, with the drawing code of the firmware:

    python3 tools/readme_media/make_media.py                     all of them
    python3 tools/readme_media/make_media.py kimetsu chainsaw    only these: packs of GALLERY, or scenes such as `alive`
    python3 tools/readme_media/make_media.py list                the list of all eyes in the READMEs, with its pictures

Run the last one after every change of the eyes of a pack: eye_list.py says where the list comes from.

It builds tools/eyes_preview, lets it play the scenes below, and writes the files to docs/images/, those of the gallery
to docs/images/gallery/<pack>.gif, and those of the list to docs/images/eyes/<pack>.png. Needs numpy, Pillow, CMake and
Ninja, and the components of `python3 fetch_repos.py`. With CHECK_JOBS=3 in the environment it has no more than 3 jobs at
a time.

What an eye does by itself comes from a seed. The scenes do not name one: a scene says what must be seen in it, and the
script looks for the seed that shows it best. So they still fit when the behaviour of the eye has changed.
"""

from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
from threading import BoundedSemaphore

import numpy as np
from PIL import Image, ImageDraw, ImageFont, PngImagePlugin

import eye_list

ROOT = Path(__file__).resolve().parents[2]
BUILD = ROOT / "build/eyes_preview"
OUT = ROOT / "docs/images"
SCREEN = 466
REFRESH = 0.016822  # Seconds: one picture of the panel, as in the preview.
SEEDS = range(1, 49)
FEW_SEEDS = range(1, 17)  # For the gallery, which has many eyes.
JOBS = int(os.environ.get("CHECK_JOBS") or 0)
WORKERS = JOBS or max(2, (os.cpu_count() or 4) * 2 // 3)
previews = BoundedSemaphore(WORKERS)  # All scenes are made at the same time, but not more films than this.

PAPER, INK, CASE = (24, 24, 28), (236, 232, 228), (52, 52, 58)

# The gallery of the README: one eye of each pack, by the name of its file.
GALLERY = {"uchiha": "obito_kakashi", "kimetsu": "tanjiro", "chainsaw": "makima", "espada": "ulquiorra",
           "hollow": "hollow_ichigo", "byakugan": "byakugan_active", "naruto": "naruto", "orochimaru": "orochimaru",
           "grandline": "mihawk"}
SHAPES = ("uchiha", "round", "kimetsu", "ulquiorra_segunda")  # One pattern between the lids of these styles.


# ------------------------------------------- Scenes: films of the preview -------------------------------------------


def play(path, eye, seconds, seed, shrink=1, shake=None, key=-1.0, tap="", effect="", tool="gaze_preview"):
    """Lets the preview play one eye. Returns the notes it takes for each picture. With an effect it is one use of the
    power that shows this effect alone, and takes the time that it takes."""
    start, end, how_hard = shake or (-1.0, -1.0, 0.0)
    if effect:
        command = [BUILD / tool, "effect", path, eye, effect, shrink, seed]
    else:
        command = [BUILD / tool, "film", path, eye, seconds, shrink, seed, start, end, how_hard, key, tap]
    run_preview(command)
    return [Note(line) for line in Path(f"{path}.txt").read_text().splitlines()]


def run_preview(command):
    with previews:
        subprocess.run([str(part) for part in command], check=True, stdout=subprocess.DEVNULL)


class Note:
    """One line of the preview, such as `12 0.202 look 0.1 0.0 upper 0.19 ... power`."""

    def __init__(self, line):
        words = line.split()

        def value(name, offset=1):
            return float(words[words.index(name) + offset])

        self.time = float(words[1])
        self.look = value("look")
        self.pose = [value("look"), value("look", 2), value("upper"), value("lower"), value("near"), value("tight"),
                     value("glow"), value("split"), value("blood"), value("blood", 2)]
        self.upper = value("upper")
        self.white = value("white")
        self.speed = abs(value("speed"))
        self.split = value("split")
        self.near = value("near")
        self.tight = value("tight")
        self.glow = value("glow")
        self.power = "power" in words


def pictures(folder, eye, seconds, seed, **scene):
    """The film in full size, and the notes to it."""
    path = Path(folder) / "film.rgb"
    notes = play(path, eye, seconds, seed, **scene)
    return np.fromfile(path, np.uint8).reshape(-1, SCREEN, SCREEN, 3), notes


def best_seed(folder, eye, seconds, score, seeds=SEEDS, **scene):
    """The seed whose notes get the highest score."""

    def rate(seed):
        path = Path(folder) / f"seed-{seed}.rgb"
        notes = play(path, eye, seconds, seed, shrink=24, **scene)
        path.unlink()
        return score(notes), -seed

    with ThreadPoolExecutor(WORKERS) as pool:
        points, seed = max(pool.map(rate, seeds))
    print(f"{eye}: seed {-seed}, {points:.2f} points")
    return -seed


def first_blink(notes):
    """When the white of the eye lights up."""
    return next((note.time for note in notes if note.white > 0.0), 99.0)


def glances(notes):
    """How far it has looked to the one side and to the other, 0..1 each."""
    return min(1.0, max(note.look for note in notes) / 0.6) + min(1.0, -min(note.look for note in notes) / 0.6)


def blinks(notes):
    shut = [note.upper > 0.8 for note in notes]
    return sum(now and not before for before, now in zip(shut, shut[1:]))


def power_points(notes, tap):
    """The lids fly wide open, the pattern is seen twice and turns, and all of it is over before the end."""
    used = [note for note in notes if note.power and note.time > tap]
    if not used or used[-1].time > notes[-1].time - 1.0:
        return 0.0
    opened = 1.0 - min(note.upper for note in used) / 0.2
    return 2.0 * opened + (max(note.speed for note in used) > 3.0) + (max(note.split for note in used) > 0.2)


# ---------------------------------------------------- Drawing ----------------------------------------------------


def round_mask(size):
    mask = Image.new("L", (size * 4, size * 4))
    ImageDraw.Draw(mask).ellipse([0, 0, size * 4 - 1, size * 4 - 1], fill=255)
    return mask.resize((size, size), Image.Resampling.LANCZOS)


def on_watch(picture, size, case, glass):
    """The round screen in a thin ring. The corners become transparent in save_gif()."""
    result = Image.new("RGB", (size, size), PAPER)
    result.paste(CASE, mask=case)
    inner = glass.width
    border = (size - inner) // 2
    result.paste(Image.fromarray(picture).resize((inner, inner), Image.Resampling.LANCZOS), (border, border), glass)
    return result


def save_gif(film, name, size=260, colours=64, every=2):
    """Every second picture of the panel, at real speed. A GIF counts in hundredths of a second, so the times of its
    pictures differ by one, and the sum is right."""
    case, glass = round_mask(size), round_mask(size - 8)
    with ThreadPoolExecutor(WORKERS) as pool:
        frames = list(pool.map(lambda picture: on_watch(picture, size, case, glass), film[::every]))
    # One palette for all, from pictures across the film: colours that change with every picture would flicker.
    samples = frames[:: max(1, len(frames) // 24)]
    joined = Image.new("RGB", (size, size * len(samples)))
    for index, sample in enumerate(samples):
        joined.paste(sample, (0, index * size))
    palette = joined.quantize(colours - 1, dither=Image.Dither.NONE)
    corners = case.point(lambda light: 255 * (light < 128))
    frames = [frame.quantize(palette=palette, dither=Image.Dither.NONE) for frame in frames]
    for frame in frames:
        frame.paste(colours - 1, mask=corners)  # One number more than the palette has colours: nothing is there.
    ticks = [round(index * every * REFRESH * 100) for index in range(len(frames) + 1)]
    durations = [10 * (after - before) for before, after in zip(ticks, ticks[1:])]
    path = OUT / name
    path.parent.mkdir(parents=True, exist_ok=True)
    frames[0].save(path, save_all=True, append_images=frames[1:], duration=durations, loop=0, optimize=True,
                   transparency=colours - 1, disposal=1)
    print(f"{name}: {len(film) * REFRESH:.1f} s, {path.stat().st_size / 1e6:.2f} MB")


def cut(film, start, end):
    return film[round(start / REFRESH) : round(end / REFRESH)]


def loop_of(notes, tap, least=4.0, most=6.5):
    """A piece of the film around the tap that ends as it begins, and how good it is: it has all of the power, a blink
    and a look aside if it can, and the eye stands at its end as at its start. Returns (points, first, last)."""
    used = [index for index, note in enumerate(notes) if note.power and note.time > tap]
    if not used or used[-1] > len(notes) - 30:
        return 0.0, 0, 0
    best = 0.0, 0, 0
    for first in range(max(0, used[-1] - round(most / REFRESH)), used[0] - 6, 2):
        if notes[first].white < 1.0:
            continue
        for last in range(max(used[-1] + 6, first + round(least / REFRESH)),
                          min(len(notes), first + round(most / REFRESH)), 2):
            apart = max(abs(one - other) for one, other in zip(notes[first].pose, notes[last].pose))
            if apart > 0.03 or notes[last].glow > 0.02:
                continue
            piece = notes[first:last]
            points = (4.0 + min(blinks(piece), 2) + max(0.0, min(1.0, max(abs(note.look) for note in piece) / 0.5))
                      - 20.0 * apart - 0.2 * (last - first) * REFRESH)
            best = max(best, (points, first, last))
    return best


# ------------------------------------------------- What is made -------------------------------------------------


def alive(folder):
    """At the top: the pattern wakes up, looks around, and uses its power."""
    scene = {"eye": "itachi", "seconds": 11.0, "tap": 5.5}

    def score(notes):
        before = [note for note in notes if note.time < scene["tap"]]
        return power_points(notes, scene["tap"]) + glances(before) + (2.6 < first_blink(notes) < 3.5)

    film, notes = pictures(folder, seed=best_seed(folder, score=score, **scene), **scene)
    save_gif(cut(film, first_blink(notes) - 0.8, 11.0), "alive.gif", 300)


def rest(folder):
    """Left alone: the first blink, and what it does afterwards."""
    scene = {"eye": "three_tomoe", "seconds": 13.0}

    def score(notes):
        return (glances(notes) + 0.5 * min(blinks(notes), 4) + (2.6 < first_blink(notes) < 3.5)
                - 5.0 * any(note.power for note in notes))

    film, notes = pictures(folder, seed=best_seed(folder, score=score, **scene), **scene)
    save_gif(cut(film, first_blink(notes) - 0.8, 13.0), "rest.gif")


def rinnegan(folder):
    """The power of an eye with rings: they draw together, and are pushed out."""
    scene = {"eye": "sasuke_rinnegan", "seconds": 11.0, "tap": 5.5}

    def score(notes):
        used = [note for note in notes if note.power and note.time > scene["tap"]]
        if not used or used[-1].time > notes[-1].time - 1.0 or max(note.glow for note in used) > 0.0:
            return 0.0
        return 10.0 * (max(note.tight for note in used) + max(note.near for note in used)) - blinks(used)

    seed = best_seed(folder, score=score, **scene)
    film, _ = pictures(folder, seed=seed, **scene)
    save_gif(cut(film, 4.5, 10.0), "rinnegan.gif", 240, every=3)


def fight(folder):
    """The watch is shaken, and then no more."""
    scene = {"eye": "madara_eternal", "seconds": 11.0, "shake": (5.0, 8.0, 0.7)}

    def score(notes):
        before = [note for note in notes if note.time < scene["shake"][0]]
        return (before[-1].white > 0.99) + glances([note for note in notes if note.time > scene["shake"][0]])

    film, _ = pictures(folder, seed=best_seed(folder, score=score, **scene), **scene)
    save_gif(cut(film, 4.2, 10.4), "fight.gif", 240, every=3)


def one_effect(folder, eye, effect, opened, colours=64):
    """One effect of the power alone. Its lids open wide, or stay about as they were."""

    def score(notes):
        used = [note for note in notes if note.power]
        wide = min(note.upper for note in used) < 0.12
        return (wide == opened) - blinks(used) - 0.5 * blinks(notes)

    seed = best_seed(folder, eye, None, score, effect=effect)
    save_gif(pictures(folder, eye, None, seed, effect=effect)[0], f"{effect}.gif", colours=colours)


def glow(folder):
    one_effect(folder, "madara", "glow", True, colours=128)


def negative(folder):
    one_effect(folder, "shisui", "negative", False)


def blood(folder):
    one_effect(folder, "sasuke_eternal", "blood", False)


def changes(folder):
    """The right key, nine times: the first ten eyes. The preview presses it once in a film, so each change is a film of
    its own: at its start the eye rests as it does at the end of the one before. A film opens with the light coming up,
    which is over after 1.9 seconds. A change takes up to 1.3 seconds, and then the new eye is left to be seen."""
    start, press, end = 1.9, 1.95, 4.1

    def change(eye):
        for seed in SEEDS:
            film, notes = pictures(folder, eye, end + 0.1, seed, key=press)
            if first_blink(notes) > end:
                return cut(film, start, end)
        raise SystemExit(f"{eye}: with every seed the next eye blinks before {end} s")

    films = [change(eye) for eye in eye_list.order("uchiha")[:9]]
    for before, after in zip(films, films[1:]):
        jump = np.abs(before[-1].astype(int) - after[0]).max()
        if jump > 48:  # The light of an eye still settles a little: that is not seen.
            print(f"Look at changes.gif: two of its films do not fit together, by {jump} of 255")
    first_eye = np.repeat(films[0][:1], round(0.9 / REFRESH), axis=0)
    save_gif(np.concatenate([first_eye, *films]), "changes.gif")


def all_eyes(folder):
    """The iris of every eye with its name."""
    subprocess.run([BUILD / "eyes_preview", folder], check=True, stdout=subprocess.DEVNULL)
    files, eyes = sorted(Path(folder).glob("eye-*.png")), eye_list.read_pack("uchiha").eyes
    if len(files) != len(eyes):
        raise SystemExit(f"The preview has {len(files)} eyes, and the pack uchiha {len(eyes)}.")
    columns, wide, high, side, iris = 9, 112, 134, 96, 200  # The iris is 196 pixels wide.
    sheet = Image.new("RGB", (columns * wide + 16, len(files) // columns * high + 16), PAPER)
    pen, font, mask = ImageDraw.Draw(sheet), ImageFont.load_default(12), round_mask(side)
    border = (SCREEN - iris) // 2
    for index, (file, eye) in enumerate(zip(files, eyes)):
        x, y = 8 + index % columns * wide + wide // 2, 12 + index // columns * high
        middle = Image.open(file).convert("RGB").crop((border, border, border + iris, border + iris))
        sheet.paste(middle.resize((side, side), Image.Resampling.LANCZOS), (x - side // 2, y), mask)
        pen.text((x, y + side + 14), eye.names[0], INK, font, anchor="mm")
    path = OUT / "eyes.png"
    sheet.quantize(128, dither=Image.Dither.NONE).save(path, optimize=True)
    print(f"eyes.png: {path.stat().st_size / 1e6:.2f} MB")


def gallery(folder, pack):
    """One eye of a pack: it lives, a tap makes it use its power, and it goes on where it began."""
    scene = {"eye": GALLERY[pack], "seconds": 15.0, "tap": 8.0, "tool": preview_of(pack)}
    seed = best_seed(folder, score=lambda notes: loop_of(notes, scene["tap"])[0], seeds=FEW_SEEDS, **scene)
    film, notes = pictures(folder, seed=seed, **scene)
    points, first, last = loop_of(notes, scene["tap"])
    if not points:
        raise SystemExit(f"{pack}: with no seed the eye {GALLERY[pack]} ends as it began")
    # It begins with an open eye that looks at you: some browsers show only the first picture.
    middle = min(range(first, last), key=lambda i: (max(map(abs, notes[i].pose[:2] + notes[i].pose[4:])) > 0.05,
                                                    notes[i].upper > 0.6, i))
    save_gif(np.concatenate([film[middle:last], film[first:middle]]), f"gallery/{pack}.gif", 200, 48, every=3)


def key(folder):
    """The right key: one eye becomes another, three times, and the last one is the first again."""
    path = Path(folder) / "film.rgb"
    run_preview([BUILD / "gaze_preview", "change", path, "three_tomoe", "itachi@1.0", "sasuke_eternal@3.0",
                 "three_tomoe@5.0"])
    half = SCREEN // 2
    save_gif(np.fromfile(path, np.uint8).reshape(-1, half, half, 3), "key.gif", 200, 48, every=3)


def finger(folder):
    """A finger turns the eye, faster and faster, and lets go."""
    path = Path(folder) / "film.rgb"
    run_preview([BUILD / "gaze_preview", "finger", path, "madara_eternal", 1])
    save_gif(np.fromfile(path, np.uint8).reshape(-1, SCREEN, SCREEN, 3), "finger.gif", 200, 48, every=3)


def shapes(folder):
    """One pattern between the lids of several styles, side by side."""
    side, gap = 200, 12
    sheet = Image.new("RGBA", (len(SHAPES) * (side + gap) - gap, side), (0, 0, 0, 0))
    for index, style in enumerate(SHAPES):
        path = Path(folder) / f"{style}.rgb"
        run_preview([BUILD / f"gaze_preview_style_{style}" if style != "uchiha" else BUILD / "gaze_preview", "poses", path,
                     "itachi"])
        rest = np.fromfile(path, np.uint8, SCREEN * SCREEN * 3).reshape(SCREEN, SCREEN, 3)
        sheet.paste(on_watch(rest, side, round_mask(side), round_mask(side - 6)), (index * (side + gap), 0),
                    round_mask(side))
    path = OUT / "shapes.png"
    sheet.quantize(128, dither=Image.Dither.NONE).save(path, optimize=True)
    print(f"shapes.png: {path.stat().st_size / 1e6:.2f} MB")


def list_picture(folder, pack):
    """The eyes of a pack at rest, side by side. Those of a large pack before their first blink, without their lids."""
    side, iris, first_second = eye_list.SMALL_SIDE if pack.is_large else eye_list.SIDE, 200, 1.9
    tool, path = BUILD / preview_of(pack.name), Path(folder) / f"{pack.name}.rgb"
    sheet = Image.new("RGBA", pack.size, (0, 0, 0, 0))
    for index, eye in enumerate(pack.eyes):
        if pack.is_large:
            run_preview([tool, "film", path, eye.file, first_second, 1, 1])
            picture = np.fromfile(path, np.uint8).reshape(-1, SCREEN, SCREEN, 3)[-1]
            border = (SCREEN - iris) // 2
            tile = Image.fromarray(picture[border:-border, border:-border])
            tile = tile.resize((side, side), Image.Resampling.LANCZOS)
        else:
            run_preview([tool, "poses", path, eye.file])
            picture = np.fromfile(path, np.uint8, SCREEN * SCREEN * 3).reshape(SCREEN, SCREEN, 3)
            tile = on_watch(picture, side, round_mask(side), round_mask(side - 4))
        row, column = divmod(index, eye_list.IN_A_ROW)
        sheet.paste(tile, (column * (side + eye_list.GAP), row * (side + eye_list.GAP)), round_mask(side))
    says = PngImagePlugin.PngInfo()
    says.add_text("eyes", eye_list.label(pack))
    path = eye_list.ROOT / pack.picture
    path.parent.mkdir(parents=True, exist_ok=True)
    sheet.quantize(128, dither=Image.Dither.NONE).save(path, optimize=True, pnginfo=says)
    return path.stat().st_size


def list_of_eyes(folder):
    """The list of all eyes in the READMEs, with a picture for each pack."""
    packs = eye_list.read_packs()
    with ThreadPoolExecutor(WORKERS) as pool:
        sizes = list(pool.map(lambda pack: list_picture(folder, pack), packs))
    known = {eye_list.ROOT / pack.picture for pack in packs}
    for old in set((eye_list.ROOT / eye_list.PICTURES).glob("*.png")) - known:
        old.unlink()  # Its pack is gone, or has another name.
    eye_list.write(packs)
    print(f"{eye_list.PICTURES}: {sum(sizes) / 1e6:.2f} MB")


def preview_of(pack):
    return "gaze_preview" if pack == eye_list.WATCH else f"gaze_preview_pack_{pack}"


def main():
    scenes = {make.__name__.removeprefix("all_"): make
              for make in (all_eyes, shapes, key, finger, changes, alive, rest, rinnegan, fight, glow, negative, blood)}
    scenes |= {pack: lambda folder, pack=pack: gallery(folder, pack) for pack in GALLERY}
    scenes["list"] = list_of_eyes
    names = sys.argv[1:] or list(scenes)
    if unknown := [name for name in names if name not in scenes]:
        raise SystemExit(f"There is no {', '.join(unknown)}. There are: {', '.join(scenes)}")
    packs = {pack.name for pack in eye_list.read_packs()}
    if not sys.argv[1:] and packs - GALLERY.keys():
        print(f"The gallery has no eye of {', '.join(sorted(packs - GALLERY.keys()))}: see GALLERY in this script.")

    tools = {"gaze_preview", *(preview_of(pack) for pack in (packs if "list" in names else packs & set(names)))}
    if "eyes" in names:
        tools.add("eyes_preview")
    if "shapes" in names:
        tools |= {f"gaze_preview_style_{style}" for style in SHAPES if style != "uchiha"}
    subprocess.run(["cmake", "-S", ROOT / "tools/eyes_preview", "-B", BUILD, "-G", "Ninja"], check=True,
                   stdout=subprocess.DEVNULL)
    subprocess.run(["cmake", "--build", BUILD, *(["-j", str(JOBS)] if JOBS else []), "--target", *tools], check=True,
                   stdout=subprocess.DEVNULL)
    OUT.mkdir(parents=True, exist_ok=True)

    def run(name):
        with tempfile.TemporaryDirectory() as folder:
            scenes[name](folder)

    with ThreadPoolExecutor(min(len(names), JOBS or len(names))) as pool:
        list(pool.map(run, names))


if __name__ == "__main__":
    main()
