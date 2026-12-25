#!/usr/bin/env python3
"""Draws the launcher icon of Monitor and writes it as a PAM file. Needs Pillow. The brushes are those of Talk's icon."""

import math
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.dont_write_bytecode = True
sys.path.insert(0, str(HERE.parent / "talk_icon"))
from draw_icons import (SCALE, WHITE, black, blur, disc, draw_on, edge, empty, fade_out, glass, lay, mix, opacity, ramp,
                        save_pam, shine, symbol, to_panel_colours)

# The colours of the screen, from main/apps/app_monitor/view/monitor_ui.cpp.
CPU = (0x33, 0x8C, 0xED)
GPU = (0xE7, 0x66, 0x24)


def ring(radius, width, part):
    """An arc with round ends, open at the bottom."""
    mask = empty()
    pen, box = draw_on(mask)
    outer = radius + width / 2
    pen.arc(box(100 - outer, 100 - outer, 100 + outer, 100 + outer), 135, 135 + 270 * part, fill=255,
            width=round(width * SCALE))
    for angle in (135, 135 + 270 * part):
        x, y = (100 + radius * turn(math.radians(angle)) for turn in (math.cos, math.sin))
        disc(x, y, width / 2, mask)
    return mask


def design():
    picture = black()
    for radius, colour, part in ((76, CPU, 0.72), (52, GPU, 0.50)):
        light = ramp([(0, mix(colour, WHITE, 0.25)), (1, colour)], (40, 40), (150, 160))
        track, filled = ring(radius, 18, 1), ring(radius, 18, part)
        picture = glass(picture, track, frost=(0.26, 0.16), shadow=0.25)
        picture = shine(picture, light, opacity(blur(filled, 8), 0.75))
        picture = lay(picture, light, filled)
        picture = edge(picture, filled, 0.8, 0.4)
    # A short pulse in the middle.
    pulse = empty()
    pen, _ = draw_on(pulse)
    points = [(72, 102), (87, 102), (95, 82), (106, 121), (114, 102), (128, 102)]
    pen.line([(x * SCALE, y * SCALE) for x, y in points], fill=255, width=7 * SCALE, joint="curve")
    for x, y in points:
        disc(x, y, 3.5, pulse)
    return symbol(picture, pulse)


if __name__ == "__main__":
    path = HERE.parents[1] / "main/assets/images/icon_monitor.pam"
    save_pam(to_panel_colours(fade_out(design()).reduce(SCALE)), path)
    print(path)
