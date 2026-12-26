#!/usr/bin/env python3
"""Draws the pictures of the README with the watch's own code. Needs numpy and Pillow, and the preview built before:

    cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
    python tools/readme_pictures/draw_pictures.py

It writes eyes.png (all eyes), power.png (a strip of one use of the power) and alive.gif to docs/images/.
"""

from pathlib import Path
import subprocess
import tempfile

import numpy as np
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[2]
BUILD = ROOT / "build/eyes_preview"
OUT = ROOT / "docs/images"
SCREEN = 466
REFRESH = 0.016822  # Seconds: one picture of the panel, as in the preview.
SEED = 97  # What the eye does comes from this. With this one it uses its power with the lids wide open.

# The order of EYES in tools/eyes/bake_eyes.py, which names them in Chinese.
NAMES = [
    "One tomoe", "Two tomoe", "Three tomoe", "Itachi", "Sasuke", "Sasuke, Eternal", "Sarada", "Fugaku", "Shisui",
    "Obito, Kakashi", "Shin", "Naori", "Naka", "Rai", "Baru", "Nanashi", "Indra", "Izuna",
    "Madara", "Madara, Eternal", "Nagato, Madara", "Sasuke, Rinnegan", "Momoshiki", "Momoshiki, gold", "Urashiki",
    "Urashiki, blue", "Kaguya",
]
PAPER, INK = (24, 24, 28), (236, 232, 228)


def round_mask(size):
    mask = Image.new("L", (size * 4, size * 4))
    ImageDraw.Draw(mask).ellipse([0, 0, size * 4 - 1, size * 4 - 1], fill=255)
    return mask.resize((size, size), Image.Resampling.LANCZOS)


def all_eyes(folder):
    """The iris of every eye with its name."""
    subprocess.run([BUILD / "eyes_preview", folder], check=True, stdout=subprocess.DEVNULL)
    files = sorted(Path(folder).glob("eye-*.png"))
    if len(files) != len(NAMES):
        raise SystemExit(f"{len(files)} eyes, but {len(NAMES)} names")
    columns, wide, high, side, cut = 9, 112, 134, 96, 200  # The iris is 196 pixels wide.
    sheet = Image.new("RGB", (columns * wide + 16, len(files) // columns * high + 16), PAPER)
    pen, font = ImageDraw.Draw(sheet), ImageFont.load_default(12)
    border = (SCREEN - cut) // 2
    for index, (file, name) in enumerate(zip(files, NAMES)):
        x, y = 8 + index % columns * wide + wide // 2, 12 + index // columns * high
        eye = Image.open(file).convert("RGB").crop((border, border, border + cut, border + cut))
        sheet.paste(eye.resize((side, side), Image.Resampling.LANCZOS), (x - side // 2, y), round_mask(side))
        pen.text((x, y + side + 14), name, INK, font, anchor="mm")
    return sheet


def film(folder, name, seconds, seed, tap, shrink=1):
    """The pictures of the panel, with one tap on the glass at `tap` seconds."""
    path = Path(folder) / "film.rgb"
    subprocess.run([BUILD / "gaze_preview", "film", path, name, str(seconds), str(shrink), str(seed), "-1", "-1", "0.6",
                    "-1", str(tap)], check=True, stdout=subprocess.DEVNULL)
    size = SCREEN // shrink
    return np.fromfile(path, np.uint8).reshape(-1, size, size, 3)


def on_watch(picture, size, back):
    """The round screen in a thin ring."""
    result = Image.new("RGB", (size, size), back)
    result.paste((52, 52, 58), mask=round_mask(size))
    inner = size - 8
    result.paste(Image.fromarray(picture).resize((inner, inner), Image.Resampling.LANCZOS), (4, 4), round_mask(inner))
    return result


def power_strip(pictures, times):
    size, gap = 158, 10
    sheet = Image.new("RGB", (len(times) * (size + gap) + gap, size + 2 * gap), PAPER)
    for index, time in enumerate(times):
        sheet.paste(on_watch(pictures[round(time / REFRESH)], size, PAPER), (gap + index * (size + gap), gap))
    return sheet


def alive(pictures, start, end, path):
    """Every third picture of the panel: a GIF counts in hundredths of a second."""
    size = 260
    frames = [on_watch(picture, size, PAPER) for picture in pictures[round(start / REFRESH):round(end / REFRESH):3]]
    # One palette for all, taken from pictures across the film.
    samples = frames[::max(1, len(frames) // 12)]
    joined = Image.new("RGB", (size, size * len(samples)))
    for index, sample in enumerate(samples):
        joined.paste(sample, (0, index * size))
    palette = joined.quantize(48, dither=Image.Dither.NONE)
    frames = [frame.quantize(palette=palette, dither=Image.Dither.NONE) for frame in frames]
    frames[0].save(path, save_all=True, append_images=frames[1:], duration=50, loop=0, optimize=True)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory() as folder:
        all_eyes(folder).quantize(128, dither=Image.Dither.NONE).save(OUT / "eyes.png", optimize=True)
        pictures = film(folder, "宇智波鼬", 11, seed=SEED, tap=5.0)
        strip = power_strip(pictures, (4.90, 5.60, 6.10, 6.44, 7.40, 9.20))
        strip.quantize(96, dither=Image.Dither.NONE).save(OUT / "power.png", optimize=True)
        alive(pictures, 1.6, 10.8, OUT / "alive.gif")
    for file in sorted(OUT.iterdir()):
        print(file.relative_to(ROOT), file.stat().st_size, "bytes")


if __name__ == "__main__":
    main()
