"""Indra. Drawn for this app: a spiral that grows out of the pupil and runs into the rim, in pieces that share their
ends. See main/apps/app_eyes/CREDITS.md."""

import math

import numpy as np
from shapely.geometry import Polygon

from drawing import RED, Eye

# The outer edge of the line, every 15 degrees against the clock from 15 degrees below the right, where it leaves the
# pupil. Its turns are not evenly far apart: it is made of arcs.
EDGE = [12.2, 13.0, 14.1, 15.2, 16.2, 17.3, 18.4, 19.4, 20.7, 22.2, 24.1, 26.1, 28.3, 30.6, 33.0, 35.5, 37.9, 40.5,
        43.1, 45.5, 47.8, 50.0, 52.3, 54.5, 56.5, 58.0, 59.2, 60.4, 61.5, 62.6, 63.8, 64.9, 66.4, 68.3, 70.5, 72.8,
        75.2, 77.6, 79.8, 82.2, 84.6, 86.9, 89.1, 91.3, 93.6, 96.0, 98.7, 101.0, 103.0, 104.5, 105.7, 106.8, 107.8,
        108.7, 109.6, 110.6, 112.0, 114.2, 116.9, 119.6, 122.1, 124.4, 126.7, 129.0, 131.2, 133.2, 135.3, 137.3,
        139.5, 142.2, 145.2, 147.6, 149.9, 152.0, 154.0, 156.0, 158.0, 160.0, 162.0, 164.0]
WIDTH, STEP, PARTS, FINE = 10, 15, 10, 6


def radius(t):
    """From the right, against the clock, in steps."""
    k = min(int(t), len(EDGE) - 2)
    a, b = EDGE[k], EDGE[k + 1]
    before, after = EDGE[k - 1] if k else 2 * a - b, EDGE[k + 2] if k + 2 < len(EDGE) else 2 * b - a
    t -= k
    return 0.5 * (2 * a + (b - before) * t + (2 * before - 5 * a + 4 * b - after) * t * t
                  + (3 * a - before - 3 * b + after) * t**3)


def at(t, outside):
    r = radius(t)
    if outside:  # There the red between the line and the rim ends.
        r = min(r + 24 * min(max((t - 67.5) / 3.5, 0), 1) ** 2, 160)
    else:
        r -= WIDTH
    a = math.radians(15 - STEP * t)
    return 150 + r * math.cos(a), 150 + r * math.sin(a)


def pieces():
    ts = [k / FINE for k in range((len(EDGE) - 1) * FINE + 1)]
    along = np.concatenate([[0], np.cumsum([math.dist(at(a, False), at(b, False)) for a, b in zip(ts, ts[1:])])])
    cuts = np.interp(np.linspace(0, along[-1], PARTS + 1), along, ts)
    for a, b in zip(cuts, cuts[1:]):
        line = [a + (b - a) * k / 60 for k in range(61)]
        yield Polygon([at(t, True) for t in line] + [at(t, False) for t in reversed(line)]).buffer(0), 1


EYE = Eye(
    name="大筒木因陀罗",
    about="二级 万花筒 · 须佐能乎",
    level="Mangekyo",
    shapes=list(pieces()),
    colours=RED,
    pupil=12.2,
)
