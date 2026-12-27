#!/usr/bin/env python3
"""Puts all eyes with their names on one picture:

    python tools/eyes/overview.py <pictures of eyes_preview> <NotoSansSC.ttf> <out.png> [pack]

The eyes are those of the watch as it comes, or of the pack that is named. The pictures must come from a build with the
same pack, without the name of an eye behind the folder. The font is a variable one, and has the letters of the names.
Needs Pillow beside what requirements.txt names. The README has such a picture; an eye that is added does not need one.
"""

from pathlib import Path
import sys

from PIL import Image, ImageDraw, ImageFont

from bake_eyes import eyes

if len(sys.argv) not in (4, 5):
    sys.exit(__doc__.strip())
pictures, font_file, out = Path(sys.argv[1]), sys.argv[2], sys.argv[3]
EYES = eyes(*sys.argv[4:5])
SIDE, WIDE, HIGH, COLUMNS = 250, 330, 340, 7


def font(size, weight):
    result = ImageFont.truetype(font_file, size)
    result.set_variation_by_axes([weight])
    return result


rows = -(-len(EYES) // COLUMNS)
sheet = Image.new("RGB", (WIDE * COLUMNS, HIGH * rows + 20), (24, 24, 28))
pen = ImageDraw.Draw(sheet)
for index, eye in enumerate(EYES):
    x, y = index % COLUMNS * WIDE + WIDE // 2, index // COLUMNS * HIGH + 20
    picture = Image.open(pictures / f"eye-{index + 1:02d}.png").convert("RGB")
    mask = Image.new("L", (SIDE * 4, SIDE * 4))
    ImageDraw.Draw(mask).ellipse([0, 0, SIDE * 4 - 1, SIDE * 4 - 1], fill=255)
    sheet.paste(picture.resize((SIDE, SIDE), Image.Resampling.LANCZOS), (x - SIDE // 2, y), mask.resize((SIDE, SIDE)))
    pen.text((x, y + SIDE + 24), f"{index + 1}  {eye.name}", font=font(23, 700), fill=(255, 246, 238), anchor="mm")
    pen.text((x, y + SIDE + 54), eye.about, font=font(16, 400), fill=(200, 184, 178), anchor="mm")
sheet.save(out)
