"""Muzan Kibutsuji, of Demon Slayer: Kimetsu no Yaiba. Drawn after stills of the anime: an iris that glows from salmon
to a deep red rim, an upright slit for a pupil, and fine strokes that come in from the rim."""

import math

from drawing import Eye, path, turned

SLIT = path("M 150,82 Q 180,150 150,218 Q 120,150 150,82 z")


def stroke(degrees, long):
    """A fine stroke from the rim towards the middle, so many units long; 0 degrees is up, clockwise."""
    return turned(path(f"M 148.4,9 L 151.6,9 L 150.4,{9 + long} L 149.6,{9 + long} z"), degrees)


# Uneven, as a hand draws them, and not where the slit is. The watch repeats each on the other side.
STROKES = [(stroke(degrees, long), 2) for degrees, long in
           ((24, 24), (47, 15), (69, 30), (97, 19), (118, 33), (141, 14), (162, 23))]

EYE = Eye(
    name="鬼舞辻无惨",
    about="鬼灭之刃 · 鬼舞辻无惨",
    level="Mangekyo",
    shapes=[(SLIT, 1), *STROKES],
    colours=[(0, (255, 156, 130)), (0.38, (246, 112, 94)), (0.72, (230, 62, 62)), (0.89, (192, 30, 46)),
             (0.955, (124, 12, 28)), (1, (64, 4, 16))],
    upright=2,
)
