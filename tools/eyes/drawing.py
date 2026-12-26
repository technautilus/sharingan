"""What the eyes in patterns/ are drawn with.

A drawing is 300 units wide, as those on Wikimedia Commons, with the middle of the eye at (150, 150) and y running
downwards. One part of a symmetric eye is enough: the watch repeats it around the middle, so the symmetry is exact.
"""

from dataclasses import dataclass, field
import math
import re

import numpy as np
from shapely import affinity
from shapely.geometry import Point, Polygon
from shapely.ops import unary_union

MIDDLE = (150, 150)
LEVELS = ("Tomoe", "Mangekyo", "Eternal", "Rinnegan")  # As `Level` in main/apps/app_eyes/model/eye_design.h.


@dataclass(frozen=True)
class Eye:
    """One eye. All lengths are in the units of the drawing."""

    name: str  # As the films and the tests call it: the watch shows no names.
    level: str  # One of LEVELS: what its power costs it, and which change leads to it and away from it.
    colours: tuple  # Of the iris: in the middle, half way out and at the rim, each (red, green, blue) up to 255.
    shapes: list = field(default_factory=list)  # The black shapes: (shape, how often it is repeated around the middle).
    rings: list = field(default_factory=list)  # Thin dark circles: (radius, width, strength from 0 to 1).
    pupil: float = 0  # The radius of the black middle, 0 without one.
    core: tuple = (0, 0)  # Between these two distances from the middle the iris stays red above the black shapes.
    about: str = ""  # A line under the name in the picture of overview.py.


# ------------------------------------------------- Reading shapes -------------------------------------------------


def path(d, steps=60):
    """The outline of an SVG path with straight lines, curves and circular arcs."""
    words = re.findall(r"[MLCAZmlcaz]|-?\d+(?:\.\d+)?", d)
    points, i, command, at = [], 0, None, (0.0, 0.0)

    def take(count):
        nonlocal i
        values = [float(word) for word in words[i : i + count]]
        i += count
        return values

    while i < len(words):
        if words[i].isalpha():
            command = words[i]
            i += 1
        if command in "Zz":
            continue
        base = at if command.islower() else (0.0, 0.0)
        kind = command.upper()
        if kind in "ML":
            x, y = take(2)
            at = (base[0] + x, base[1] + y)
            points.append(at)
            if kind == "M":
                command = "l" if command.islower() else "L"
        elif kind == "C":
            v = take(6)
            p = [at] + [(base[0] + v[k], base[1] + v[k + 1]) for k in (0, 2, 4)]
            for step in range(1, steps + 1):
                t = step / steps
                w = ((1 - t) ** 3, 3 * t * (1 - t) ** 2, 3 * t * t * (1 - t), t**3)
                points.append(tuple(sum(w[k] * p[k][axis] for k in range(4)) for axis in (0, 1)))
            at = p[3]
        elif kind == "A":
            r, _, _, large, sweep, x, y = take(7)
            end = (base[0] + x, base[1] + y)
            points += arc(at, end, r, bool(large), bool(sweep), steps)
            at = end
    return Polygon(points).buffer(0)


def arc(start, end, r, large, sweep, steps):
    mx, my = (start[0] + end[0]) / 2, (start[1] + end[1]) / 2
    dx, dy = end[0] - start[0], end[1] - start[1]
    chord = math.hypot(dx, dy)
    r = max(r, chord / 2)
    height = math.sqrt(max(r * r - chord * chord / 4, 0)) * (1 if large == sweep else -1)
    cx, cy = mx + height * dy / chord, my - height * dx / chord
    first = math.atan2(start[1] - cy, start[0] - cx)
    turn = math.atan2(end[1] - cy, end[0] - cx) - first
    if sweep and turn < 0:
        turn += math.tau
    if not sweep and turn > 0:
        turn -= math.tau
    return [(cx + r * math.cos(first + turn * k / steps), cy + r * math.sin(first + turn * k / steps))
            for k in range(1, steps + 1)]


def spline(points, closed=False, steps=24):
    """A smooth line through points given from the middle of the eye."""
    p = [np.array(point, float) for point in points]
    count = len(p)
    result = []
    for k in range(count if closed else count - 1):
        a, b = p[k], p[(k + 1) % count]
        before = p[k - 1] if closed or k > 0 else 2 * a - b
        after = p[(k + 2) % count] if closed or k + 2 < count else 2 * b - a
        for step in range(steps):
            t = step / steps
            result.append(0.5 * (2 * a + (b - before) * t + (2 * before - 5 * a + 4 * b - after) * t * t
                                 + (3 * a - before - 3 * b + after) * t**3))
    if not closed:
        result.append(p[-1])
    return [(x + 150, y + 150) for x, y in result]


def sides(*lines):
    """A shape between smooth lines that meet in corners."""
    return Polygon([point for line in lines for point in spline(line)]).buffer(0)


def disc(x, y, r):
    return Point(x, y).buffer(r, quad_segs=64)


def turned(shape, degrees):
    return affinity.rotate(shape, degrees, origin=MIDDLE)


def sector(degrees, part, radius=200):
    """A slice around a direction (0 is right, clockwise)."""
    angles = [math.radians(degrees - part / 2 + part * k / 40) for k in range(41)]
    return Polygon([MIDDLE] + [(150 + radius * math.cos(a), 150 + radius * math.sin(a)) for a in angles])


def to_rim(shape, degrees, part):
    """The drawings end at a black border that the watch does not have."""
    border = sector(degrees, part).intersection(disc(150, 150, 153)).difference(disc(150, 150, 137))
    return unary_union([shape, border]).buffer(0.01)


# ------------------------------------------- What several eyes are made of -------------------------------------------

# From the drawing "Sharingan simple.svg" on Wikimedia Commons, under CC BY-SA 3.0: see main/apps/app_eyes/CREDITS.md.
TOMOE = unary_union([
    disc(60, 150, 20),
    path("M 60,170 59.4,152.9 C 43.9,152.9 28.7,154.1 18.8,133.3 22.4,156 32.8,170 60,170 z"),
])


def tomoe(orbit, scale, degrees):
    """The dot sits at this distance from the middle; 0 degrees is right."""
    small = affinity.scale(TOMOE, scale, scale, origin=(60, 150))
    return turned(affinity.translate(small, 90 - orbit, 0), degrees - 180)


def hook(orbit, degrees):
    """The small tomoe of the Rinnegan: its tail bends round more."""
    tail = sides([(-8.1, 0), (-6.6, -7.6), (-0.4, -12), (8, -11.6), (15.4, -5.4)],
                 [(15.4, -5.4), (10.4, -7.2), (6.8, -5), (6, 0)], [(6, 0), (-8.1, 0)])
    return turned(affinity.translate(unary_union([disc(150, 150, 8.1), tail]), 0, -orbit), degrees + 90)


def lines(width, *radii):
    """The rings of a Rinnegan, all of one width."""
    return [(r, width, 0.92) for r in radii]


RED = ((0x5C, 0x00, 0x00), (0xD8, 0x0C, 0x08), (0x9A, 0x04, 0x02))
PURPLE = ((0xB4, 0xA8, 0xD0), (0x9C, 0x88, 0xC4), (0x6C, 0x54, 0x9C))
CRIMSON = ((0xB0, 0x08, 0x06), (0xDC, 0x14, 0x0C), (0xA0, 0x06, 0x04))
GOLD = ((0xF4, 0xCC, 0x50), (0xEC, 0xB8, 0x30), (0xB0, 0x7C, 0x10))
BLUE = ((0x90, 0xA8, 0xE4), (0x68, 0x84, 0xD0), (0x3C, 0x50, 0xA0))
