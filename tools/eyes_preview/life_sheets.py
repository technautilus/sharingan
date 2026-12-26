# SPDX-FileCopyrightText: 2026 Yunho Ding
#
# SPDX-License-Identifier: MIT
"""Sheets and moving pictures of what life_preview has written.

    python -I tools/eyes_preview/life_sheets.py <folder of life_preview> <folder for the pictures>
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

SIZE = 466


def film(path, size=SIZE):
    data = np.fromfile(path, dtype=np.uint8)
    return data.reshape(-1, size, size, 3)


def sheet(pictures, columns, labels=None, scale=1.0, gap=6):
    size = int(pictures[0].shape[0] * scale)
    rows = (len(pictures) + columns - 1) // columns
    out = Image.new("RGB", (columns * (size + gap) + gap, rows * (size + gap + 14) + gap), (24, 24, 28))
    pen = ImageDraw.Draw(out)
    for i, picture in enumerate(pictures):
        tile = Image.fromarray(picture).resize((size, size), Image.LANCZOS)
        x, y = gap + (i % columns) * (size + gap), gap + (i // columns) * (size + gap + 14)
        out.paste(tile, (x, y + 14))
        if labels:
            pen.text((x + 2, y), labels[i], fill=(200, 200, 200))
    return out


def main():
    raw, out = Path(sys.argv[1]), Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)
    if (raw / "poses.rgb").exists():
        poses = film(raw / "poses.rgb")
        names = [f"{kind}: {pose}" for kind in ("calm", "sharp", "cold")
                 for pose in ("wide open, at rest", "looking into the outer corner", "the stare", "last slit of light")]
        sheet(poses, 4, names, 0.75).save(out / "sharpness.png")
    for name in ("small", "full"):
        for kind, columns in (("blink", 8), ("glance", 8)):
            path = raw / f"{kind}-{name}.rgb"
            if path.exists():
                pictures = film(path)
                sheet(pictures, columns, [f"picture {i}" for i in range(len(pictures))], 0.5).save(out / f"{kind}-{name}.png")
    if (raw / "corners.rgb").exists():
        names = [f"{kind}: {look}" for kind in ("corners on the screen, 55 %", "measured corners, 55 %", "measured corners, 50 %",
                                                    "corners on the screen, 50 %")
                 for look in ("outward", "outward and up", "inward", "inward and down", "up", "down")]
        sheet(film(raw / "corners.rgb"), 6, names, 0.5).save(out / "corners.png")
    if (raw / "points.rgb").exists():
        sheet(film(raw / "points.rgb"), 3, None, 0.75).save(out / "points.png")
    if (raw / "sizes.rgb").exists():
        sizes = film(raw / "sizes.rgb")
        names = [f"{eye}, {size} %{look}" for eye in ("Itachi", "Sasuke, eternal") for size in (50, 55, 62)
                 for look in ("", ", outer corner")]
        sheet(sizes, 6, names, 0.5).save(out / "sizes.png")
    for path in sorted(raw.glob("scene-*.rgb")):
        frames = [Image.fromarray(f) for f in film(path, SIZE // 2)]
        # A fiftieth of a second for each picture: the true speed.
        frames[0].save(out / (path.stem + ".gif"), save_all=True, append_images=frames[1:], duration=20, loop=0, optimize=False)


if __name__ == "__main__":
    main()
