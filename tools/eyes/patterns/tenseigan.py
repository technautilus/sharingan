"""The Tenseigan of Toneri: a white lotus in a blue iris. Drawn for this app after the anime."""

import math

from drawing import Eye, disc, turned
from shapely.geometry import Polygon
from shapely.ops import unary_union


def at(radius, degrees):
    a = math.radians(degrees)
    return 150 + radius * math.sin(a), 150 - radius * math.cos(a)


def leaf(inner, widest, half, tip, steps=40):
    """A petal on its way up, given in units from the middle."""
    right = []
    for t in (k / steps for k in range(steps + 1)):
        right.append((2 * t * (1 - t) * half + t * t * half,
                      (1 - t) ** 2 * inner + 2 * t * (1 - t) * (inner + (widest - inner) * 0.45) + t * t * widest))
    for t in (k / steps for k in range(1, steps + 1)):
        right.append(((1 - t) ** 2 * half + 2 * t * (1 - t) * half * 0.9,
                      (1 - t) ** 2 * widest + 2 * t * (1 - t) * (widest + (tip - widest) * 0.4) + t * t * tip))
    return Polygon([(150 + x, 150 - y) for x, y in right] + [(150 - x, 150 - y) for x, y in right[::-1]]).buffer(0)


FRONT, BACK = leaf(26, 62, 23, 113), leaf(26, 66, 25, 116)
LINE = 1.2  # Half of the width of a line.


def line(petal, without):
    """The line around a petal, open at the pupil, and without what lies behind another petal."""
    drawn = petal.buffer(LINE, join_style="mitre", mitre_limit=3).difference(petal.buffer(-LINE, join_style="mitre"))
    drawn = drawn.difference(without)
    return max(getattr(drawn, "geoms", [drawn]), key=lambda piece: piece.area)


# Six petals lie in front, and between them are seen the tips of six others.
IN_FRONT = line(FRONT, disc(150, 150, 39))
BEHIND = line(BACK, unary_union([turned(FRONT, 30), turned(FRONT, -30)]))
# What streams from the flower into the blue, between two tips. Three streaks are one outline: they hang on a thread
# that is far too thin to be seen, as the hairs of the Byakugan do, and the watch has a third of the work.
THREAD = 0.02


def three(radius, tip):
    """One side of the three: a point for each of them, and the thread between."""
    return [at(r, 30 * k + turn) for k in range(3) for r, turn in ((radius, -0.9), (tip, 0), (radius, 0.9))]


STREAKS = turned(Polygon(three(110 + THREAD, 136) + three(110 - THREAD, 96)[::-1]), 15)

EYE = Eye(
    name="转生眼",
    about="大筒木舍人 · 月之眼",
    level="Eternal",
    shapes=[(IN_FRONT, 6), (turned(BEHIND, 30), 6), (STREAKS, 4)],
    colours=[(0, (48, 122, 150)), (0.195, (60, 140, 166)), (0.215, (255, 255, 252)), (0.38, (255, 252, 230)),
             (0.52, (252, 248, 206)), (0.61, (224, 250, 216)), (0.72, (150, 208, 238)), (0.86, (84, 154, 204)),
             (1, (34, 86, 130))],
)
