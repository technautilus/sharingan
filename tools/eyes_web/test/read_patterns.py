"""What the drawing tool makes of some pattern files, as JSON: for written_files.mjs, which has put them there.

    python read_patterns.py <a copy of tools/eyes> <file> ...
"""

import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(sys.argv[1]).resolve()))

import bake_eyes  # noqa: E402
from drawing import MIDDLE_AT, stops  # noqa: E402

RIM = 150  # Units of a drawing.


def read(file):
    eye = bake_eyes.load(file)
    line = stops(eye.colours) or list(zip((0, MIDDLE_AT, 1), eye.colours))
    return {
        "outlines": [[float(radius), float(angle), repeat, int(hole), int(pupil), *points.flatten().tolist()]
                     for shape, times in eye.shapes
                     for points, radius, angle, repeat, hole, pupil in bake_eyes.contours_of(shape, times, eye.slit)],
        "colours": [[at, *colour] for at, colour in line],
        "rings": [[radius / RIM, width / RIM, strength] for radius, width, strength in eye.rings],
        "words": [eye.kind, eye.white, *eye.tags],
        "stands": int(eye.upright),
        "round": [value * bake_eyes.SCALE for value in (eye.pupil, *eye.core)],
    }


print(json.dumps({file: read(file) for file in sys.argv[2:]}))
