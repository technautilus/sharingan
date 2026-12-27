"""Tanjiro Kamado, of Demon Slayer: Kimetsu no Yaiba. Drawn after stills of the anime: the upper part of the iris is
nearly black, with a jagged lower edge; below it lies a bright crimson crescent; and the pupil is white."""

import math

from drawing import Eye, disc
from shapely import affinity
from shapely.geometry import Polygon

CAP = 139  # The radius of the dark part: a ring of the iris stays free around it, and holds it against the lid.


def cap(low, side, teeth, deep, seed, sharp=0.30):
    """The dark upper part of an iris of this series: all above a bow that hangs from both sides, `side` degrees below
    the level of the middle, down to `low` units below the middle. Along the bow stand teeth that point down, narrow
    and of uneven length, as the series draws them: `sharp` is half the width of a tooth, as a part of its room."""
    # The bow is a piece of a circle through the two points at the sides and the lowest point.
    x, y = CAP * math.cos(math.radians(side)), CAP * math.sin(math.radians(side))
    centre = (x * x + y * y - low * low) / (2 * (y - low))  # Above the middle: a negative number.
    radius = low - centre
    start = math.atan2(y - centre, x)
    points = []
    for tooth in range(teeth):
        # Long or short by a rule that looks like chance and is the same every time.
        long = deep * (0.45 + 0.55 * math.sin(seed + 2.4 * tooth) ** 2)
        for part, reach in ((0.5 - sharp, 0.0), (0.5, long), (0.5 + sharp, 0.0)):
            angle = start + (math.pi - 2 * start) * (tooth + part) / teeth
            points.append((150 + (radius + reach) * math.cos(angle), 150 + centre + (radius + reach) * math.sin(angle)))
    over = [(150 + 200 * math.cos(math.radians(a)), 150 + 200 * math.sin(math.radians(a)))
            for a in range(180 - side, 360 + side + 1, 10)]
    return Polygon(points + over).buffer(0).intersection(disc(150, 150, CAP))


def oval(x, y, wide, high):
    return affinity.scale(disc(x, y, 1), wide, high)


PUPIL = oval(150, 145, 20, 29)
DARK = cap(low=50, side=4, teeth=11, deep=20, seed=0.6).difference(PUPIL)

EYE = Eye(
    name="灶门炭治郎",
    about="鬼灭之刃 · 灶门炭治郎",
    level="Mangekyo",
    shapes=[(DARK, 1)],
    colours=[(0, (255, 255, 255)), (0.20, (255, 255, 255)), (0.23, (150, 14, 58)), (0.45, (200, 24, 80)),
             (0.75, (230, 46, 102)), (0.915, (244, 86, 132)), (0.935, (128, 16, 50)), (1, (104, 10, 38))],
    upright=1,
)
