#!/usr/bin/env python3
"""Bakes the three icons with the firmware's own tool and shows them in the real launcher, in comparison.png.

    draw_icons.py
    make_comparison.py [--components /path/to/m5-stopwatch/components]

Needs Pillow, a C++20 compiler and components/mooncake-ui, which fetch_repos.py brings.
"""

import argparse
import subprocess
import sys
import tempfile
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[1]
IMAGES = REPO / "main/assets/images"
FONT = REPO / "main/assets/fonts/montserrat/Montserrat-SemiBold.ttf"
BAKER = REPO / "tools/asset_baker/bake_image.py"
STOCK = ("bat_lightning indicator_left indicator_right badge clock fft fluidbox imu lucky_wheel setup stopwatch sweep "
         "talk watch_face").split()

ROWS = [
    ("a", "A", "Glass microphone"),
    ("b", "B", "Rings of voice"),
    ("c", "C", "Speech bubble"),
    ("current", "Now", "The current icon"),
]
VIEWS = [(-140, "Swiping: Sweep and Talk"), (0, "At rest, neighbours hidden"), (140, "Swiping: Talk and Settings")]
SCREEN, ICON, LARGE = 466, 200, 466
GAP, MARGIN, TOP, TITLE = 36, 48, 130, 64
PAPER, INK, FAINT = (0x20, 0x24, 0x29), (0xF0, 0xF2, 0xF5), (0xA0, 0xA8, 0xB2)


def bake(folder):
    """bake_image.py must take every icon, in both byte orders."""
    for source in [IMAGES / f"icon_{name}.pam" for name in STOCK] + [HERE / f"icon_talk_{n}.pam" for n in "abc"]:
        output = folder / f"{source.stem}.h"
        for order in (["--rgb565-swapped"], []):
            subprocess.run([sys.executable, BAKER, source, output, *order], check=True)
        if source.parent == HERE:
            print("bake_image.py accepts", source.name, "->", output.read_text().rsplit("constexpr ", 1)[1].split("{")[0])


def build(folder, library):
    program = folder / "launcher_mockup"
    parts = "types display_list dirty_tracker font text_layout canvas compositor software_rasterizer frame_arena".split()
    common = REPO / "main/apps/common"
    includes = [HERE / "mockup", folder, library / "include", REPO / "main", REPO / "main/assets/fonts",
                REPO / "main/apps/app_launcher/view", common / "arc_top_clock", common / "status_bar"]
    subprocess.run(
        ["c++", "-std=c++20", "-O2", "-fconstexpr-steps=100000000", *(f"-I{path}" for path in includes),
         HERE / "mockup/launcher_mockup.cpp", *(library / f"src/render/{part}.cc" for part in parts), "-o", program],
        check=True)
    return program


def load_pam(path):
    data = path.read_bytes()
    return Image.frombytes("RGB", (ICON, ICON), data[data.index(b"ENDHDR\n") + 7 :])


def round_screen(picture):
    """Cuts the picture to the round glass and draws its rim."""
    mask = Image.new("L", (SCREEN * 4, SCREEN * 4), 0)
    ImageDraw.Draw(mask).ellipse((0, 0, SCREEN * 4 - 1, SCREEN * 4 - 1), fill=255)
    mask = mask.resize((SCREEN, SCREEN), Image.Resampling.LANCZOS)
    return Image.composite(picture, Image.new("RGB", picture.size, PAPER), mask)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--components", type=Path, default=REPO / "components")
    library = parser.parse_args().components / "mooncake-ui"

    large_font, text_font = (ImageFont.truetype(str(FONT), size) for size in (34, 20))
    columns = [MARGIN, MARGIN + LARGE + GAP]
    columns += [columns[1] + ICON + GAP + i * (SCREEN + GAP) for i in range(3)]
    sheet = Image.new("RGB", (columns[-1] + SCREEN + MARGIN, TOP + len(ROWS) * (TITLE + SCREEN + GAP)), PAPER)
    pen = ImageDraw.Draw(sheet)
    pen.text((MARGIN, 26), "Talk launcher icon: three designs and the current one", INK, large_font)
    pen.text((columns[3], 38), "Round screens: real size, 466 px, drawn by the launcher's own code", FAINT, text_font)
    heads = ["Large (enlarged 2.33x)", "Real size, 200 px"] + [text for _, text in VIEWS]
    for x, head in zip(columns, heads):
        pen.text((x, 86), head, FAINT, text_font)

    with tempfile.TemporaryDirectory() as name:
        folder = Path(name)
        bake(folder)
        program = build(folder, library)
        for row, (key, letter, title) in enumerate(ROWS):
            y = TOP + row * (TITLE + SCREEN + GAP)
            pen.text((MARGIN, y + 10), f"{letter}  {title}", INK, large_font)
            y += TITLE
            icon = load_pam(IMAGES / "icon_talk.pam" if key == "current" else HERE / f"icon_talk_{key}.pam")
            sheet.paste(icon.resize((LARGE, LARGE), Image.Resampling.BICUBIC), (columns[0], y))
            sheet.paste(icon, (columns[1], y + (SCREEN - ICON) // 2))
            for x, (offset, _) in zip(columns[2:], VIEWS):
                shot = folder / "shot.ppm"
                subprocess.run([program, key, str(offset), shot], check=True)
                sheet.paste(round_screen(Image.open(shot).convert("RGB")), (x, y))
    sheet.save(HERE / "comparison.png", optimize=True)
    print(HERE / "comparison.png", sheet.size)


if __name__ == "__main__":
    main()
