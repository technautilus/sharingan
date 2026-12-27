#!/usr/bin/env python3
"""Makes the animations and the picture of the README anew, with the drawing code of the firmware. One command:

    python3 tools/readme_media/make_media.py

It builds tools/eyes_preview, lets it play the scenes below, and writes the files to docs/images/. Needs numpy, Pillow,
CMake and Ninja, and the components of `python3 fetch_repos.py`.

What an eye does by itself comes from a seed. The scenes do not name one: a scene says what must be seen in it, and the
script looks for the seed that shows it best. So they still fit when the behaviour of the eye has changed.
"""

from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
import subprocess
import tempfile
from threading import BoundedSemaphore

import numpy as np
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[2]
BUILD = ROOT / "build/eyes_preview"
OUT = ROOT / "docs/images"
SCREEN = 466
REFRESH = 0.016822  # Seconds: one picture of the panel, as in the preview.
SEEDS = range(1, 49)
WORKERS = max(2, (os.cpu_count() or 4) * 2 // 3)
previews = BoundedSemaphore(WORKERS)  # All scenes are made at the same time, but not more films than this.

# The eyes in the order of the right key: the name in the firmware, and here. main() compares it with the firmware.
EYES = [
    ("一勾玉", "One tomoe"), ("二勾玉", "Two tomoe"), ("三勾玉", "Three tomoe"), ("宇智波鼬", "Itachi"),
    ("宇智波佐助", "Sasuke"), ("佐助 · 永恒", "Sasuke, Eternal"), ("宇智波佐良娜", "Sarada"),
    ("宇智波富岳", "Fugaku"), ("宇智波止水", "Shisui"), ("带土 · 卡卡西", "Obito, Kakashi"), ("宇智波信", "Shin"),
    ("宇智波治里", "Naori"), ("宇智波南贺", "Naka"), ("宇智波雷", "Rai"), ("宇智波巴鲁", "Baru"),
    ("无名 · 宇智波光", "Nanashi"), ("大筒木因陀罗", "Indra"), ("宇智波泉奈", "Izuna"), ("宇智波斑", "Madara"),
    ("斑 · 永恒", "Madara, Eternal"), ("长门 · 斑", "Nagato, Madara"), ("佐助 · 六勾玉", "Sasuke, Rinnegan"),
    ("大筒木桃式", "Momoshiki"), ("桃式 · 金色", "Momoshiki, gold"), ("大筒木浦式", "Urashiki"),
    ("浦式 · 蓝色", "Urashiki, blue"), ("辉夜 · 十尾 · 斑", "Kaguya"),
]
PREVIEW_NAME = {english: chinese for chinese, english in EYES}
PAPER, INK, CASE = (24, 24, 28), (236, 232, 228), (52, 52, 58)


# ------------------------------------------- Scenes: films of the preview -------------------------------------------


def play(path, eye, seconds, seed, shrink=1, shake=None, key=-1.0, tap="", effect=""):
    """Lets the preview play one eye. Returns the notes it takes for each picture. With an effect it is one use of the
    power that shows this effect alone, and takes the time that it takes."""
    start, end, how_hard = shake or (-1.0, -1.0, 0.0)
    if effect:
        command = [BUILD / "gaze_preview", "effect", path, PREVIEW_NAME[eye], effect, shrink, seed]
    else:
        command = [BUILD / "gaze_preview", "film", path, PREVIEW_NAME[eye], seconds, shrink, seed, start, end, how_hard,
                   key, tap]
    with previews:
        subprocess.run([str(part) for part in command], check=True, stdout=subprocess.DEVNULL)
    return [Note(line) for line in Path(f"{path}.txt").read_text().splitlines()]


class Note:
    """One line of the preview, such as `12 0.202 look 0.1 0.0 upper 0.19 ... power`."""

    def __init__(self, line):
        words = line.split()

        def value(name, offset=1):
            return float(words[words.index(name) + offset])

        self.time = float(words[1])
        self.look = value("look")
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


def best_seed(folder, eye, seconds, score, **scene):
    """The seed whose notes get the highest score."""

    def rate(seed):
        path = Path(folder) / f"seed-{seed}.rgb"
        notes = play(path, eye, seconds, seed, shrink=24, **scene)
        path.unlink()
        return score(notes), -seed

    with ThreadPoolExecutor(WORKERS) as pool:
        points, seed = max(pool.map(rate, SEEDS))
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
    """The round screen in a thin ring."""
    result = Image.new("RGB", (size, size), PAPER)
    result.paste(CASE, mask=case)
    inner = glass.width
    border = (size - inner) // 2
    result.paste(Image.fromarray(picture).resize((inner, inner), Image.Resampling.LANCZOS), (border, border), glass)
    return result


def save_gif(film, name, size=260, colours=64):
    """Every second picture of the panel, at real speed. A GIF counts in hundredths of a second, so the times of its
    pictures differ by one, and the sum is right."""
    case, glass = round_mask(size), round_mask(size - 8)
    with ThreadPoolExecutor(WORKERS) as pool:
        frames = list(pool.map(lambda picture: on_watch(picture, size, case, glass), film[::2]))
    # One palette for all, from pictures across the film: colours that change with every picture would flicker.
    samples = frames[:: max(1, len(frames) // 24)]
    joined = Image.new("RGB", (size, size * len(samples)))
    for index, sample in enumerate(samples):
        joined.paste(sample, (0, index * size))
    palette = joined.quantize(colours, dither=Image.Dither.NONE)
    frames = [frame.quantize(palette=palette, dither=Image.Dither.NONE) for frame in frames]
    ticks = [round(index * 2 * REFRESH * 100) for index in range(len(frames) + 1)]
    durations = [10 * (after - before) for before, after in zip(ticks, ticks[1:])]
    path = OUT / name
    frames[0].save(path, save_all=True, append_images=frames[1:], duration=durations, loop=0, optimize=True)
    print(f"{name}: {len(film) * REFRESH:.1f} s, {path.stat().st_size / 1e6:.2f} MB")


def cut(film, start, end):
    return film[round(start / REFRESH) : round(end / REFRESH)]


# ------------------------------------------------- What is made -------------------------------------------------


def alive(folder):
    """At the top: the pattern wakes up, looks around, and uses its power."""
    scene = {"eye": "Itachi", "seconds": 11.0, "tap": 5.5}

    def score(notes):
        before = [note for note in notes if note.time < scene["tap"]]
        return power_points(notes, scene["tap"]) + glances(before) + (2.6 < first_blink(notes) < 3.5)

    film, notes = pictures(folder, seed=best_seed(folder, score=score, **scene), **scene)
    save_gif(cut(film, first_blink(notes) - 0.8, 11.0), "alive.gif", 300)


def rest(folder):
    """Left alone: the first blink, and what it does afterwards."""
    scene = {"eye": "Three tomoe", "seconds": 13.0}

    def score(notes):
        return (glances(notes) + 0.5 * min(blinks(notes), 4) + (2.6 < first_blink(notes) < 3.5)
                - 5.0 * any(note.power for note in notes))

    film, notes = pictures(folder, seed=best_seed(folder, score=score, **scene), **scene)
    save_gif(cut(film, first_blink(notes) - 0.8, 13.0), "rest.gif")


def rinnegan(folder):
    """The power of an eye with rings: they draw together, and are pushed out."""
    scene = {"eye": "Sasuke, Rinnegan", "seconds": 11.0, "tap": 5.5}

    def score(notes):
        used = [note for note in notes if note.power and note.time > scene["tap"]]
        if not used or used[-1].time > notes[-1].time - 1.0 or max(note.glow for note in used) > 0.0:
            return 0.0
        return 10.0 * (max(note.tight for note in used) + max(note.near for note in used)) - blinks(used)

    seed = best_seed(folder, score=score, **scene)
    film, _ = pictures(folder, seed=seed, **scene)
    save_gif(cut(film, 4.5, 10.0), "rinnegan.gif")


def fight(folder):
    """The watch is shaken, and then no more."""
    scene = {"eye": "Madara, Eternal", "seconds": 11.0, "shake": (5.0, 8.0, 0.7)}

    def score(notes):
        before = [note for note in notes if note.time < scene["shake"][0]]
        return (before[-1].white > 0.99) + glances([note for note in notes if note.time > scene["shake"][0]])

    film, _ = pictures(folder, seed=best_seed(folder, score=score, **scene), **scene)
    save_gif(cut(film, 4.2, 10.4), "fight.gif")


def one_effect(folder, eye, effect, opened, colours=64):
    """One effect of the power alone. Its lids open wide, or stay about as they were."""

    def score(notes):
        used = [note for note in notes if note.power]
        wide = min(note.upper for note in used) < 0.12
        return (wide == opened) - blinks(used) - 0.5 * blinks(notes)

    seed = best_seed(folder, eye, None, score, effect=effect)
    save_gif(pictures(folder, eye, None, seed, effect=effect)[0], f"{effect}.gif", colours=colours)


def glow(folder):
    one_effect(folder, "Madara", "glow", True, colours=128)


def negative(folder):
    one_effect(folder, "Shisui", "negative", False)


def blood(folder):
    one_effect(folder, "Sasuke, Eternal", "blood", False)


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

    films = [change(english) for _, english in EYES[:9]]
    for before, after in zip(films, films[1:]):
        jump = np.abs(before[-1].astype(int) - after[0]).max()
        if jump > 48:  # The light of an eye still settles a little: that is not seen.
            print(f"Look at changes.gif: two of its films do not fit together, by {jump} of 255")
    first_eye = np.repeat(films[0][:1], round(0.9 / REFRESH), axis=0)
    save_gif(np.concatenate([first_eye, *films]), "changes.gif")


def all_eyes(folder):
    """The iris of every eye with its name."""
    subprocess.run([BUILD / "eyes_preview", folder], check=True, stdout=subprocess.DEVNULL)
    files = sorted(Path(folder).glob("eye-*.png"))
    if len(files) != len(EYES):
        raise SystemExit(f"The preview has {len(files)} eyes, and EYES here {len(EYES)}.")
    columns, wide, high, side, iris = 9, 112, 134, 96, 200  # The iris is 196 pixels wide.
    sheet = Image.new("RGB", (columns * wide + 16, len(files) // columns * high + 16), PAPER)
    pen, font, mask = ImageDraw.Draw(sheet), ImageFont.load_default(12), round_mask(side)
    border = (SCREEN - iris) // 2
    for index, (file, (_, name)) in enumerate(zip(files, EYES)):
        x, y = 8 + index % columns * wide + wide // 2, 12 + index // columns * high
        eye = Image.open(file).convert("RGB").crop((border, border, border + iris, border + iris))
        sheet.paste(eye.resize((side, side), Image.Resampling.LANCZOS), (x - side // 2, y), mask)
        pen.text((x, y + side + 14), name, INK, font, anchor="mm")
    path = OUT / "eyes.png"
    sheet.quantize(128, dither=Image.Dither.NONE).save(path, optimize=True)
    print(f"eyes.png: {path.stat().st_size / 1e6:.2f} MB")


def check_order():
    """The table of the firmware holds every eye under the name of its file, and the pack of the watch as it comes
    names those of the watch, in their order."""
    app = ROOT / "main/apps/app_eyes"
    code = (app / "packs/eye_designs.cpp").read_text(encoding="utf-8")
    names = dict(re.findall(r'^\[\[maybe_unused\]\] constexpr EyeDesign (\w+) = \{"([^"]+)", (?:kind_of|NoKind)', code, re.MULTILINE))
    pack = (app / "packs/uchiha/pack.h").read_text(encoding="utf-8").replace("\\\n", " ")
    order = re.search(r"^#define\s+EYES_ORDER\s+(.*)$", pack, re.MULTILINE).group(1)
    if [names.get(file.strip()) for file in order.split(",")] != [chinese for chinese, _ in EYES]:
        raise SystemExit("EYES at the top of this script is not the list of eyes in packs/uchiha/pack.h: add the new eye.")


def main():
    check_order()
    subprocess.run(["cmake", "-S", ROOT / "tools/eyes_preview", "-B", BUILD, "-G", "Ninja"], check=True,
                   stdout=subprocess.DEVNULL)
    subprocess.run(["cmake", "--build", BUILD, "--target", "eyes_preview", "gaze_preview"], check=True,
                   stdout=subprocess.DEVNULL)
    OUT.mkdir(parents=True, exist_ok=True)

    def run(make):
        with tempfile.TemporaryDirectory() as folder:
            make(folder)

    scenes = (all_eyes, changes, alive, rest, rinnegan, fight, glow, negative, blood)
    with ThreadPoolExecutor(len(scenes)) as pool:
        list(pool.map(run, scenes))


if __name__ == "__main__":
    main()
