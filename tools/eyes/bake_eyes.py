#!/usr/bin/env python3
"""Turns the drawings of the eyes into the outlines and the fonts of the app Sharingan.

Needs numpy, shapely and Pillow, and the two fonts named in main/assets/fonts/noto/README.md:

    python tools/eyes/bake_eyes.py NotoSerifSC.ttf NotoSansSC.ttf

Every drawing is 300 units wide, as on Wikimedia Commons, with the middle of the eye at (150, 150). One part of a
symmetric eye is enough: the watch repeats it around the middle, so the symmetry is exact.
"""

import math
from pathlib import Path
import re
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFont
from shapely import affinity
from shapely.geometry import LineString, Point, Polygon
from shapely.ops import unary_union

ROOT = Path(__file__).resolve().parents[2]
APP = ROOT / "main/apps/app_eyes"
POINTS = 64
UNIT = 64  # Of a stored point: steps in a pixel.
SCALE = 233 / 150  # Pixels for one unit of a drawing.
MIDDLE = (150, 150)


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


# ---------------------------------------------------- The shapes ----------------------------------------------------
# From Wikimedia Commons, see main/apps/app_eyes/CREDITS.md. A shape is (outline, repeats).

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


def itachi():
    whole = path("M 177.6,10.7 C 135,68.4 155.4,100.7 179.8,118.5 C 260.9,160.6 274.8,214.5 255.9,244.9 "
                 "C 237.3,191.9 198,172.4 158.5,194.9 C 86.9,238.6 40.7,231.2 15.7,196.6 "
                 "C 58.2,203.1 109.1,193.5 107.9,128.3 C 109.5,97.6 111.5,16.6 177.6,10.7 z")
    # The drawing is not exactly symmetric. One arm, cut where it is hidden, is used three times.
    return [(whole.intersection(sector(-105, 124, 60).union(sector(-105, 170).difference(disc(150, 150, 55)))), 3)]


ELLIPSE = path("M200,150 C 200,215 170,275 150,295 C 130,275 100,215 100,150 C 100,85 130,25 150,5 "
               "C 170,25 200,85 200,150 z")
SASUKE = [
    (ELLIPSE.buffer(2.5, join_style="mitre").difference(ELLIPSE.buffer(-2.5, join_style="mitre")), 3),
    (path("M 275,77.5 C 260,40 200,0 150,5 C 170,30 183.4,55.1 190,80 C 215,75 244.2,71.7 275,77.5 z"), 6),
]
MADARA = [
    (disc(150, 60, 37.5).difference(disc(150, 60, 22.5)), 3),
    (path("M 151.1 24.6 L 174.1 43.1 L 180 82.5 C 240.9 62.8 255 166.9 244.1 161.2 C 255 183.2 264.5 185 262.9 181.9 "
          "C 260.5 177.2 260.8 175.4 260.8 171 C 264.9 103.6 227 34 151.1 24.6 z"), 3),
]


def izuna():
    bar = path("M 115,75 L 115,10 L 150,5 L 185,10 L 185,75 L 115,75 z")
    bar = to_rim(bar, -90, 27)
    return [(unary_union([bar, disc(150, 150, 95).intersection(sector(-90, 124))]), 3)]


def shin():
    fin = Polygon([(150 + x, 150 + y) for x, y in [(-23.1, -78), (2.3, -133), (26.6, -78)]])
    return [(unary_union([fin, disc(150, 150, 88.3).intersection(sector(-90, 124))]), 3)]


def sarada():
    base = [(77 * math.sin(math.radians(a)), -77 * math.cos(math.radians(a))) for a in range(-20, 21, 4)]
    return [(Polygon([(150 + x, 150 + y) for x, y in base + [(0, -136)]]), 8)]


def naori():
    # The right half of a red leaf. What is black lies between two of them.
    side = [(85.6, -58.2), (86, -66), (84.4, -77), (80.3, -88), (75.2, -97.1), (69.4, -105.5), (62.8, -113.2), (55.6, -120.5),
            (48, -127.2), (38, -135), (24, -144), (8, -154)]
    leaf = Polygon([(150, 141.2)] + spline(side) + [(300 - x, y) for x, y in reversed(spline(side))])
    return [(disc(150, 150, 155).intersection(sector(-30, 120)).difference(unary_union([leaf, turned(leaf, 120)])), 3)]


def naka():
    inner = [(-8, -155), (-18, -145), (-26.1, -135.7), (-32.1, -127.4), (-35.7, -117.8), (-36.1, -107.6), (-33.8, -97.5),
             (-29.1, -88.4), (-20, -80)]
    lower = [(-20, -80), (10.4, -83.2), (38.8, -81.1), (65.9, -72.2), (89.7, -56.6), (109.3, -35.8), (125, -12), (137.9, 13.5),
             (148.7, 38)]
    rim = [(155 * math.cos(math.radians(a)), 155 * math.sin(math.radians(a))) for a in range(14, -93, -4)]
    return [(sides(inner, lower, rim), 3)]


def baru():
    # Each side of the triangle belongs to one black shape, which begins under it.
    tip = 141.2
    line = LineString([(150, 150 - tip), (150 + tip * math.sin(math.tau / 3), 150 - tip * math.cos(math.tau / 3))])
    line = line.buffer(2.35, cap_style="square")
    side = [(0, -tip), (35.3, -80.1)]
    lower = [(35.3, -80.1), (45, -85.8), (55.8, -87.3), (71.9, -86.2), (86.8, -80.2), (100, -70.8), (111.9, -59.9),
             (123.4, -48.5), (134.5, -37), (145.5, -25.5), (153.5, -17)]
    rim = [(155 * math.cos(math.radians(a)), 155 * math.sin(math.radians(a))) for a in range(-7, -92, -4)]
    return [(line, 3), (sides(side, lower, rim), 3)]


def rai():
    outer = [(-96.5, -122), (-97.6, -108), (-97.1, -96.6), (-93.7, -75.4), (-87.8, -54.7), (-80.3, -34.6), (-71.1, -15.2),
             (-60.1, 3.3), (-46.1, 19.5)]
    inner = [(-46.1, 19.5), (-51, 9), (-54.3, -2), (-58.7, -23.8), (-61.2, -45.8), (-61, -68), (-57.8, -90), (-51.4, -111.3),
             (-42.3, -131.5), (-32, -152)]
    line = [(0, -50), (1.8, -59), (4.2, -67.9), (9.3, -83.5), (17.7, -98.4), (28.3, -112.5), (41.6, -125.3), (62, -141)]
    return [(sides(outer, inner), 3), (LineString(spline(line)).buffer(1.15, cap_style="flat"), 3)]


def fugaku():
    """After a close view in the anime: three rings joined to the pupil, a blade that grows out of each, and a loose dot
    in the bend of each blade."""
    outer = [(-14.5, 52), (-16.5, 66), (-14.5, 80), (-6, 93), (8, 107), (25, 117.5), (45, 123.5), (66, 124.5), (85, 119.5),
             (104, 110)]
    inner = [(104, 110), (85, 114.5), (66, 117), (50, 116.5), (36, 111), (27, 102), (24, 93), (28, 82), (35, 71), (35, 58)]
    ring = disc(150 + 9.3, 150 + 60.5, 25.5)
    arm = unary_union([ring, sides(outer, inner), disc(150, 150, 43.5).intersection(sector(81.3, 124))])
    arm = arm.buffer(4).buffer(-4).difference(disc(150 + 9.3, 150 + 60.5, 11))
    return [(arm, 3), (disc(150 + 68.1, 150 + 91.3, 11.7), 3)]


def nanashi():
    left = [(-2, -149), (-10, -143.5), (-22.2, -135.8), (-44.4, -119.6), (-63.5, -99.8), (-79.1, -77.1), (-89.1, -51.5),
            (-92.9, -24.3), (-90.8, 6.5)]
    under = [(-90.8, 6.5), (-85.9, -22.6), (-76.9, -46.1), (-61.5, -66.1), (-40.9, -80.7), (-15.2, -89.3)]
    inner = [(-15.2, -89.3), (1.7, -74.8), (13.8, -59.5), (23, -42.2), (29.3, -23.7), (34, 0.5)]
    right = [(34, 0.5), (39.6, -19), (41.6, -35.9), (42, -53), (40.5, -70), (37.2, -86), (32.6, -99.9), (27.1, -113.2),
             (20.5, -126.1), (11.7, -137.5), (0.5, -149)]
    return [(sides(left, under, inner, right), 3)]


def indra():
    """A spiral that grows out of the pupil and runs into the rim, in pieces that share their ends."""
    # The outer edge of the line, every 15 degrees against the clock from 15 degrees below the right, where it leaves
    # the pupil. Its turns are not evenly far apart: it is made of arcs.
    edge = [12.2, 13.0, 14.1, 15.2, 16.2, 17.3, 18.4, 19.4, 20.7, 22.2, 24.1, 26.1, 28.3, 30.6, 33.0, 35.5, 37.9, 40.5,
            43.1, 45.5, 47.8, 50.0, 52.3, 54.5, 56.5, 58.0, 59.2, 60.4, 61.5, 62.6, 63.8, 64.9, 66.4, 68.3, 70.5, 72.8,
            75.2, 77.6, 79.8, 82.2, 84.6, 86.9, 89.1, 91.3, 93.6, 96.0, 98.7, 101.0, 103.0, 104.5, 105.7, 106.8, 107.8,
            108.7, 109.6, 110.6, 112.0, 114.2, 116.9, 119.6, 122.1, 124.4, 126.7, 129.0, 131.2, 133.2, 135.3, 137.3,
            139.5, 142.2, 145.2, 147.6, 149.9, 152.0, 154.0, 156.0, 158.0, 160.0, 162.0, 164.0]
    width, step, parts, fine = 10, 15, 10, 6

    def radius(t):
        """From the right, against the clock, in steps."""
        k = min(int(t), len(edge) - 2)
        a, b = edge[k], edge[k + 1]
        before, after = edge[k - 1] if k else 2 * a - b, edge[k + 2] if k + 2 < len(edge) else 2 * b - a
        t -= k
        return 0.5 * (2 * a + (b - before) * t + (2 * before - 5 * a + 4 * b - after) * t * t
                      + (3 * a - before - 3 * b + after) * t**3)

    def at(t, outside):
        r = radius(t)
        if outside:  # There the red between the line and the rim ends.
            r = min(r + 24 * min(max((t - 67.5) / 3.5, 0), 1) ** 2, 160)
        else:
            r -= width
        a = math.radians(15 - step * t)
        return 150 + r * math.cos(a), 150 + r * math.sin(a)

    ts = [k / fine for k in range((len(edge) - 1) * fine + 1)]
    along = np.concatenate([[0], np.cumsum([math.dist(at(a, False), at(b, False)) for a, b in zip(ts, ts[1:])])])
    cuts = np.interp(np.linspace(0, along[-1], parts + 1), along, ts)
    shapes = []
    for a, b in zip(cuts, cuts[1:]):
        line = [a + (b - a) * k / 60 for k in range(61)]
        shapes.append((Polygon([at(t, True) for t in line] + [at(t, False) for t in reversed(line)]).buffer(0), 1))
    return shapes


RED = ((0x5C, 0x00, 0x00), (0xD8, 0x0C, 0x08), (0x9A, 0x04, 0x02))
PURPLE = ((0xB4, 0xA8, 0xD0), (0x9C, 0x88, 0xC4), (0x6C, 0x54, 0x9C))
CRIMSON = ((0xB0, 0x08, 0x06), (0xDC, 0x14, 0x0C), (0xA0, 0x06, 0x04))
GOLD = ((0xF4, 0xCC, 0x50), (0xEC, 0xB8, 0x30), (0xB0, 0x7C, 0x10))
BLUE = ((0x90, 0xA8, 0xE4), (0x68, 0x84, 0xD0), (0x3C, 0x50, 0xA0))

def lines(width, *radii):
    return [(r, width, 0.92) for r in radii]


ORBIT = [(90, 2.6, 0.32)]
# The lines of the Rinnegan are not the same in all pictures of them.
NAGATO = lines(4.4, 23.6, 44.2, 65.2, 85.1, 105.8, 126.8)
SASUKES = lines(3.3, 24, 45.4, 66.4, 87, 108, 129.4)
MOMOSHIKI = lines(3.5, 21, 40.8, 64.2, 85.8, 108.2, 129.6)
MOMOSHIKI_GOLD = lines(3.5, 21.3, 41.4, 65.2, 87, 109.5, 131.2)
SIX = [(hook(24, -90), 3), (hook(45.4, 90), 3)]
WAVES = [(49.9, 3, 1), (87, 3, 1), (122.6, 3, 1)]
NINE = [(tomoe(49, 0.5, -89), 3), (tomoe(85.4, 0.51, 90), 3), (tomoe(122, 0.5, -89.5), 3)]

LEVELS = {"一级": "Tomoe", "二级": "Mangekyo", "三级": "Eternal", "四级": "Rinnegan", "五级": "Rinnegan"}

# Eyes that belong together are neighbours. The kind of change follows from the eyes themselves, not from their number:
# from the level that begins the small line, and from the shapes, as an Eternal Mangekyo begins with all those of the
# person's own Mangekyo.
#
# name, small line, shapes, colours, rings (radius, width, strength), pupil, red ring above the shapes (from, to)
EYES = [
    ("一勾玉", "一级 写轮眼 · 初次开眼", [(tomoe(90, 1, -90), 1)], RED, ORBIT, 25, (0, 0)),
    ("二勾玉", "一级 写轮眼 · 洞察更强", [(tomoe(90, 1, -90), 2)], RED, ORBIT, 25, (0, 0)),
    ("三勾玉", "一级 写轮眼 · 完全成熟", [(tomoe(90, 1, -90), 3)], RED, ORBIT, 25, (0, 0)),
    ("宇智波鼬", "二级 万花筒 · 月读 天照 须佐能乎", itachi(), RED, [], 0, (0, 20)),
    ("宇智波佐助", "二级 万花筒 · 天照 加具土命 须佐能乎", SASUKE, RED, [], 20, (0, 0)),
    ("佐助 · 永恒", "三级 永恒万花筒 · 融合鼬 不再失明",
     SASUKE + [(path("M 150,258.7 C 141,244 131.5,195.8 128.6,162.4 L 150,150 171.4,162.4 "
                     "C 168.5,195.8 159,244 150,258.7 z"), 3)], RED, [], 0, (0, 20)),
    ("宇智波佐良娜", "二级 万花筒 · 大日孁 操控重力", sarada(), RED, [], 29, (0, 0)),
    ("宇智波富岳", "二级 万花筒 · 能力未公开 (动画)", fugaku(), RED, [(81.5, 3.6, 0.45)], 0, (0, 12.5)),
    ("宇智波止水", "二级 万花筒 · 别天神 须佐能乎", [
        (path("m 72,135 c -26.4,-1.9 -42.4,-5 -59.2,-9.9 39.1,43.2 79,76.5 123.2,102.7 -1.9,26.4 -5,42.4 -9.9,59.2 "
              "43.2,-39.1 76.5,-79 102.7,-123.2 26.4,1.9 42.4,5 59.2,9.9 -39.1,-43.2 -79,-76.5 -123.2,-102.7 "
              "1.9,-26.4 5,-42.4 9.9,-59.2 -43.2,39.1 -76.5,79 -102.7,123.2 z"), 1)],
     RED, [], 12, (12, 32)),
    ("带土 · 卡卡西", "二级 万花筒 · 神威 须佐能乎", [
        (path("M 107.5,150 C 110,100 130,20 150,0 C 170,20 190,100 192.5,150 C 168,150 132,150 107.5,150 z"), 3),
        (path("M 250.2,181.2 C 261.8,142 250.4,46.8 157.4,10 C 154.9,31.7 161.1,51.3 178.8,67.3 "
              "C 216.6,76 258.3,118.6 244.6,175.2 C 224.9,193.2 242.3,203.3 250.2,181.2 z"), 3)],
     RED, [], 0, (0, 28)),
    ("宇智波信", "二级 万花筒 · 遥控做过标记的物体", shin(), RED, [], 0, (0, 0)),
    ("宇智波治里", "二级 万花筒 · 能力未公开 (动画)", naori(), RED, [], 24.6, (0, 0)),
    ("宇智波南贺", "二级 万花筒 · 能力未公开 (动画)", naka(), RED, [(25, 2.4, 0.9)], 14, (0, 0)),
    ("宇智波雷", "二级 万花筒 · 能力未公开 (动画)", rai(), RED, [(50, 2.6, 0.9)], 19.5, (0, 0)),
    ("宇智波巴鲁", "二级 万花筒 · 能力未公开 (动画)", baru(), RED, [], 25, (0, 0)),
    ("无名 · 宇智波光", "二级 万花筒 · 月读 天照 八千矛 (游戏)", nanashi(), RED, [], 22, (0, 0)),
    ("大筒木因陀罗", "二级 万花筒 · 须佐能乎", indra(), RED, [], 12.2, (0, 0)),
    ("宇智波泉奈", "二级 万花筒 · 能力未公开", izuna(), RED, [], 0, (0, 18)),
    ("宇智波斑", "二级 万花筒 · 须佐能乎", MADARA, RED, [], 28, (0, 0)),
    ("斑 · 永恒", "三级 永恒万花筒 · 融合泉奈 不再失明",
     MADARA + [(to_rim(path("M 115,250 L 115,290 L 150,295 L 185,290 L 185,250 L 115,250 z"), 90, 27), 3)], RED, [], 28, (0, 0)),
    ("长门 · 斑", "四级 轮回眼 · 六道之术", [], PURPLE, NAGATO, 5.3, (0, 0)),
    ("佐助 · 六勾玉", "四级 轮回眼 · 天手力 交换位置", SIX, PURPLE, SASUKES, 6, (0, 0)),
    ("大筒木桃式", "四级 轮回眼 · 吸收忍术 放大奉还", [], CRIMSON, MOMOSHIKI, 6.4, (0, 0)),
    ("桃式 · 金色", "四级 轮回眼 · 吞噬金式之后", [], GOLD, MOMOSHIKI_GOLD, 7.1, (0, 0)),
    ("大筒木浦式", "四级 轮回眼 · 穿越空间 (动画)", SIX, CRIMSON, SASUKES, 6.4, (0, 0)),
    ("浦式 · 蓝色", "四级 轮回眼 · 回到过去 (动画)", [], BLUE, MOMOSHIKI_GOLD, 7.1, (0, 0)),
    ("辉夜 · 十尾 · 斑", "五级 轮回写轮眼 · 无限月读", NINE, CRIMSON, WAVES, 13.9, (0, 0)),
]


# ------------------------------------------------- Outlines of 64 points -------------------------------------------------


def resample(ring):
    """Keeps the corners, and puts more points where the line bends."""
    p = np.array(ring.coords)[:-1]
    keep = [k for k in range(len(p)) if np.hypot(*(p[k] - p[k - 1])) > 1e-3]
    p = p[keep]
    count = len(p)
    ahead = np.roll(p, -1, axis=0) - p
    length = np.hypot(ahead[:, 0], ahead[:, 1])
    direction = np.arctan2(ahead[:, 1], ahead[:, 0])
    bend = (direction - np.roll(direction, 1) + np.pi) % (2 * np.pi) - np.pi  # At the beginning of each line.
    corners = [k for k in range(count) if abs(bend[k]) > math.radians(14)] or [0]
    # The best distance between points goes with the root of the radius.
    curve = np.zeros(count)
    for k in range(count):
        a = 0 if k in corners else abs(bend[k])
        b = 0 if (k + 1) % count in corners else abs(bend[(k + 1) % count])
        curve[k] = (a + b) / 2 / max(length[k], 0.05)
    weight = length * (np.sqrt(np.minimum(curve, 0.4)) + 0.02)

    sections = []
    for number, start in enumerate(corners):
        end = corners[(number + 1) % len(corners)]
        members = [(start + k) % count for k in range((end - start - 1) % count + 1)]
        sections.append((start, end, members, weight[members].sum()))
    total = sum(section[3] for section in sections)
    assert len(sections) <= POINTS, len(sections)
    shares = [max(1, round(POINTS * section[3] / total)) for section in sections]
    while sum(shares) != POINTS:
        error = [POINTS * section[3] / total - share for section, share in zip(sections, shares)]
        if sum(shares) < POINTS:
            shares[int(np.argmax(error))] += 1
        else:
            shares[min((k for k in range(len(shares)) if shares[k] > 1), key=lambda k: error[k])] -= 1

    result = []
    for (start, end, members, _), share in zip(sections, shares):
        line = np.vstack([p[members], p[end]])
        along = np.concatenate([[0], np.cumsum(weight[members])])
        places = np.linspace(0, along[-1], share + 1)[:-1]
        result += list(zip(np.interp(places, along, line[:, 0]), np.interp(places, along, line[:, 1])))
    return np.array(result)


def contours_of(shape, repeat):
    polygons = [shape] if shape.geom_type == "Polygon" else [g for g in shape.geoms if g.area > 1]
    for polygon in polygons:
        for ring, hole in [(polygon.exterior, False)] + [(inner, True) for inner in polygon.interiors]:
            points = (resample(ring) - 150) * SCALE
            x, y = points[:, 0], points[:, 1]
            assert np.hypot(x, y).max() < 270, "the watch can only count up to 511 pixels, with the middle at 233"
            cross = x * np.roll(y, -1) - np.roll(x, -1) * y
            area = cross.sum() / 2
            middle = np.array([((x + np.roll(x, -1)) * cross).sum(), ((y + np.roll(y, -1)) * cross).sum()]) / (6 * area)
            if area > 0:  # All run the same way.
                points = points[::-1]
            radius, angle = np.hypot(*middle), math.atan2(middle[1], middle[0])
            if radius < 8:
                radius, angle = 0.0, 0.0
            c, s = math.cos(-angle), math.sin(-angle)
            local = points @ np.array([[c, s], [-s, c]])
            local[:, 0] -= radius
            yield np.round(local * UNIT).astype(int), radius, angle, repeat, hole


# ------------------------------------------------------- Writing -------------------------------------------------------


def bake_shapes():
    lines = ["// Generated by tools/eyes/bake_eyes.py.",
             "// Outlines made from the drawings named in CREDITS.md are under CC BY-SA 3.0.",
             "// clang-format off", '#include "eye_design.h"', "", "namespace eyes {", "namespace {", ""]
    entries, known = [], {}
    for index, (name, detail, shapes, colours, rings, pupil, core) in enumerate(EYES):
        contours = []
        for shape, repeat in shapes:
            for points, radius, angle, times, hole in contours_of(shape, repeat):
                key = points.tobytes()
                if key not in known:
                    known[key] = f"P{len(known)}"
                    values = ", ".join(str(v) for v in points.flatten())
                    lines.append(f"constexpr int16_t {known[key]}[] = {{{values}}};")
                contours.append(f"{{{known[key]}, {radius:.4f}f, {angle:.6f}f, {times}, {str(hole).lower()}}}")
        if contours:
            lines.append(f"constexpr Contour C{index}[] = {{{', '.join(contours)}}};")
        if rings:
            values = ", ".join(f"{{{r * SCALE:.3f}f, {w * SCALE:.3f}f, {s:.2f}f}}" for r, w, s in rings)
            lines.append(f"constexpr Ring R{index}[] = {{{values}}};")
        rgb = ", ".join("{" + ", ".join(str(v) for v in colour) + "}" for colour in colours)
        entries.append(f'    {{"{name}", "{detail}", Level::{LEVELS[detail[:2]]}, {f"C{index}" if contours else "{}"}, {rgb}, '
                       f'{f"R{index}" if rings else "{}"}, {pupil * SCALE:.3f}f, {core[0] * SCALE:.3f}f, '
                       f"{core[1] * SCALE:.3f}f}},")
    lines += ["", "constexpr EyeDesign Designs[] = {", *entries, "};", "", "}  // namespace", "",
              "std::span<const EyeDesign> designs()", "{", "    return Designs;", "}", "", "}  // namespace eyes", ""]
    (APP / "model/eye_designs.cpp").write_text("\n".join(lines))
    print(len(EYES), "eyes,", len(known), "outlines,", len(known) * POINTS * 4, "bytes")


def bake_font(source, symbol, text, size, weight):
    font = ImageFont.truetype(source, size)
    font.set_variation_by_axes([weight])
    ascent, descent = font.getmetrics()
    glyphs, data = [], bytearray()
    for letter in sorted(set(text)):
        left, top, right, bottom = font.getbbox(letter, anchor="ls")
        width, height = max(right - left, 0), max(bottom - top, 0)
        offset = len(data)
        if letter != " " and width and height:
            image = Image.new("L", (width, height))
            ImageDraw.Draw(image).text((-left, -top), letter, fill=255, font=font, anchor="ls")
            values = (np.asarray(image, dtype=int) * 15 + 127) // 255
            values = np.pad(values, ((0, 0), (0, width % 2)))
            data += bytes((values[:, 0::2] << 4 | values[:, 1::2]).astype(np.uint8).flatten())
        else:
            left = top = width = height = 0
        glyphs.append(f"    {{0x{ord(letter):04x}, {width}, {height}, {left}, {top}, "
                      f"{round(font.getlength(letter))}, {offset}}},")
    rows = [", ".join(f"0x{v:02x}" for v in data[k : k + 24]) + "," for k in range(0, len(data), 24)]
    (ROOT / f"main/assets/fonts/{symbol}.h").write_text("\n".join([
        "// Generated by tools/eyes/bake_eyes.py. Only the characters in use.", "#pragma once", "",
        '#include "mooncake_ui/render/font.h"', "",
        f"inline constexpr mcui::render::Glyph {symbol}Glyphs[] = {{", *glyphs, "};",
        f"inline constexpr uint8_t {symbol}Data[] = {{", *rows, "};",
        f"inline constexpr mcui::render::BitmapFont {symbol} = {{{ascent + descent}, {ascent}, "
        f"mcui::render::FontBpp::k4Bit, {symbol}Glyphs, {len(glyphs)}, {symbol}Data, {len(data)}}};", ""]))
    print(symbol, len(glyphs), "characters,", len(data), "bytes")


if __name__ == "__main__":
    bake_shapes()
    if len(sys.argv) == 3:
        bake_font(sys.argv[1], "EyeNameFont", "".join(eye[0] for eye in EYES), 46, 700)
        bake_font(sys.argv[2], "EyeDetailFont", "".join(eye[1] for eye in EYES), 23, 500)
