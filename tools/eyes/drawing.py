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
MIDDLE_AT = 0.55  # Of the radius: where the second of three colours is. As MiddleAt in engine/view/iris.cpp.


@dataclass(frozen=True)
class Ink:
    """A colour for shapes that are not black. They lie above the black ones, and above the core."""

    colour: tuple  # (red, green, blue) up to 255.
    # As those of an eye: (shape, how often it is repeated around the middle).
    shapes: list = field(default_factory=list)
    strength: float = 1  # How much of what lies below they cover, from 0 to 1.
    lights: list = field(default_factory=list)  # The same for shapes that do not turn with the pattern, as a highlight.
    # What an effect makes of it when it lights it up: this colour and this strength. With a wave above 0, up to 1, the
    # repeats of a shape light up one after the other.
    lit: tuple = (255, 255, 255)
    lit_strength: float = 1
    wave: float = 0


@dataclass(frozen=True)
class Eye:
    """One eye. All lengths are in the units of the drawing."""

    name: str  # As the films and the tests call it: the watch shows no names.
    # Of the iris: in the middle, half way out and at the rim, each (red, green, blue) up to 255. Or as many as you like
    # at the distances you like: a list of (distance, colour) from the middle, 0, to the rim, 1. Two that lie 0.02 apart
    # make a clean edge, so a ring of any colour is four of them.
    colours: tuple
    shapes: list = field(default_factory=list)  # The black shapes: (shape, how often it is repeated around the middle).
    # Shapes in other colours, up to four of them: Ink(colour, shapes), and the last one lies on top.
    inks: list = field(default_factory=list)
    rings: list = field(default_factory=list)  # Thin dark circles: (radius, width, strength from 0 to 1).
    # What the eye is, in words of its pack (EYES_KINDS and EYES_TAGS in its pack.h). The kind says what its power costs
    # it and which of two eyes is the lesser one, and an effect or a change can be for eyes of a kind or with a tag.
    kind: str = ""
    tags: list = field(default_factory=list)
    white: bool = True  # False: it has none, and with two rings or more they go on to the corners of the eye.
    pupil: float = 0  # The radius of the black middle, 0 without one.
    core: tuple = (0, 0)  # Between these two distances from the middle the iris stays red above the black shapes.
    # In how many positions, evenly around, the pattern stands as it should, up to 12: a slit has 2, and one that is wider
    # at one end has 1. When the finger has gone it swings back to the nearest. 0: it stays where the finger leaves it.
    upright: int = 0
    # The one of its shapes that is its pupil, if effects are to narrow and open it: slit=SLIT. It may also be the hole that
    # a.difference(SLIT) cuts in a shape. It gets narrow across its shorter side. None: the pupil stays as it is.
    slit: object = None
    about: str = ""  # A line under the name in the picture of overview.py. It may be left out.


def stops(colours):
    """The colours of an iris as (distance, colour), if they are given that way, and else nothing."""
    return list(colours) if colours and len(colours[0]) == 2 else []


def colour_at(line, place):
    """The colour at a distance, on the way between the two stops around it."""
    for (a, one), (b, other) in zip(line, line[1:]):
        if a <= place <= b:
            return tuple(round(x + (y - x) * (place - a) / (b - a)) for x, y in zip(one, other))
    return line[-1][1]


def three(colours):
    """The three colours of an iris at the distances where the watch has them."""
    line = stops(colours)
    return tuple(colour_at(line, place) for place in (0, MIDDLE_AT, 1)) if line else tuple(colours)


# ------------------------------------------------- Reading shapes -------------------------------------------------


class Wrong(Exception):
    """What does not work in an eye, in words for the one who drew it."""


# The commands of an SVG path, and how many numbers each of them takes. A small letter counts from the last point.
NUMBERS = {"M": 2, "L": 2, "H": 1, "V": 1, "C": 6, "S": 4, "Q": 4, "T": 2, "A": 7, "Z": 0}
BETWEEN = r"[\s,]*"
LETTER = re.compile(BETWEEN + r"([A-Za-z])")
NUMBER = re.compile(BETWEEN + r"([-+]?(?:\d+\.?\d*|\.\d+)(?:[eE][-+]?\d+)?)")
FLAG = re.compile(BETWEEN + r"([01])")  # The two of an arc may stand without anything between them.
END = re.compile(BETWEEN + r"$")


def path(d, steps=60):
    """The outline of an SVG path: the `d` of a <path>, as a drawing program writes it.

    All commands of a path are read: M L H V C S Q T A Z, and their small letters. The path must be one closed
    outline. What consists of several is given piece by piece and put together: a.union(b) joins two shapes, and
    a.difference(b) cuts a hole. The numbers are taken as they stand: a `transform` of the file is not applied.
    """
    points, at, i, command = [], (0.0, 0.0), 0, None
    bend = None  # The kind of the last command, if it was a curve, and the point that it was pulled to last.

    def wrong(what):
        return Wrong(f"path(): {what}, at {d[max(i - 12, 0):i + 12].strip()!r}")

    def numbers(count):
        nonlocal i
        values = []
        for k in range(count):
            found = (FLAG if command in "Aa" and k in (3, 4) else NUMBER).match(d, i)
            if not found:
                raise wrong(f"{command} takes {count} numbers")
            values.append(float(found[1]))
            i = found.end()
        return values

    def curve(*control):
        """A curve from where the path is, pulled to one point or two on its way to the last one."""
        p = (at, *control)
        degree = len(control)
        for step in range(1, steps + 1):
            t = step / steps
            if degree == 3:
                w = ((1 - t) ** 3, 3 * t * (1 - t) ** 2, 3 * t * t * (1 - t), t**3)
            else:
                w = ((1 - t) ** 2, 2 * t * (1 - t), t * t)
            points.append(tuple(sum(w[k] * p[k][axis] for k in range(degree + 1)) for axis in (0, 1)))

    def onward(kinds):
        """Where S and T pull a curve that goes on: as far beyond this point as the last curve was pulled before it."""
        return (2 * at[0] - bend[1][0], 2 * at[1] - bend[1][1]) if bend and bend[0] in kinds else at

    while not END.match(d, i):
        if letter := LETTER.match(d, i):
            if points and (command in "Zz" or letter[1] in "Mm"):
                raise wrong("a path is one outline, and this one goes on with another: give each of them to path() "
                            "by itself, and join them with a.union(b) or cut a hole with a.difference(b)")
            command, i = letter[1], letter.end()
            if command.upper() not in NUMBERS:
                raise wrong(f"{command!r} is no command of a path: those are M L H V C S Q T A Z and their small "
                            "letters")
            if not points and command not in "Mm":
                raise wrong("a path begins with M")
            if command in "Zz":
                continue
        elif command is None or command in "Zz" or not NUMBER.match(d, i):
            raise wrong("this is neither a command nor a number")
        base = at if command.islower() else (0.0, 0.0)
        kind = command.upper()
        v = numbers(NUMBERS[kind])
        if kind in "MLT":
            end = (base[0] + v[0], base[1] + v[1])
        elif kind == "H":
            end = (base[0] + v[0], at[1])
        elif kind == "V":
            end = (at[0], base[1] + v[0])
        else:
            end = (base[0] + v[-2], base[1] + v[-1])
        if kind in "MLHV":
            points.append(end)
            bend = None
        elif kind in "CS":
            first = (base[0] + v[0], base[1] + v[1]) if kind == "C" else onward("CS")
            second = (base[0] + v[-4], base[1] + v[-3])
            curve(first, second, end)
            bend = (kind, second)
        elif kind in "QT":
            pull = (base[0] + v[0], base[1] + v[1]) if kind == "Q" else onward("QT")
            curve(pull, end)
            bend = (kind, pull)
        else:
            points.extend(oval(at, end, abs(v[0]), abs(v[1]), v[2], bool(v[3]), bool(v[4]), steps))
            bend = None
        at = end
        if kind == "M":
            command = "l" if command.islower() else "L"  # More numbers after it are lines.
    if len(points) < 3:
        raise Wrong(f"path(): an outline has three points or more, and {d.strip()!r} has {len(points)}")
    return Polygon(points).buffer(0)


def oval(start, end, rx, ry, degrees, large, sweep, steps):
    """An arc of an ellipse, as the A of a path gives it: its two radii, and how far it is turned."""
    if start == end:
        return []
    if rx == 0 or ry == 0:
        return [end]
    if rx == ry:
        return arc(start, end, rx, large, sweep, steps)
    # On a sheet that is turned back and stretched along one axis, the ellipse is a circle.
    c, s, stretch = math.cos(math.radians(degrees)), math.sin(math.radians(degrees)), rx / ry
    flat = [(x * c + y * s, (y * c - x * s) * stretch) for x, y in (start, end)]
    return [(x * c - y / stretch * s, x * s + y / stretch * c) for x, y in arc(*flat, rx, large, sweep, steps)]


def arc(start, end, r, large, sweep, steps):
    """An arc of a circle between two points: `large` takes the long way round, and `sweep` goes with the clock."""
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
