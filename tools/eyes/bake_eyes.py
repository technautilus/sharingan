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
    fin = sides([(-24, -70), (-20, -87), (-9, -108), (0, -131)], [(0, -131), (9, -108), (20, -87), (24, -70)])
    return [(unary_union([fin, disc(150, 150, 89).intersection(sector(-90, 124))]), 3)]


def sarada():
    base = [(77 * math.sin(math.radians(a)), -77 * math.cos(math.radians(a))) for a in range(-20, 21, 4)]
    return [(Polygon([(150 + x, 150 + y) for x, y in base + [(0, -136)]]), 8)]


def naori():
    half = path("M 150,150 150,290 A 140 140 0 0,0 271.14,220 A 62.5 62.5 0 0,1 162.99,157.5 z")
    mirrored = affinity.scale(half, -1, 1, origin=MIDDLE)
    return [(to_rim(unary_union([half, mirrored]), 90, 122), 3)]


def naka():
    inner = [(-25, -141), (-34, -128), (-37, -110), (-32, -92), (-20, -80.5)]
    lower = [(-20, -80.5), (14, -84), (59, -73), (100, -41), (124, -11), (140, 17)]
    rim = [(155 * math.cos(math.radians(a)), 155 * math.sin(math.radians(a))) for a in range(7, -101, -4)]
    return [(sides(inner, lower, rim), 3)]


def baru():
    line = LineString([(150, 11), (150 + 139 * math.sin(math.radians(120)), 150 - 139 * math.cos(math.radians(120)))])
    line = line.buffer(2.6, cap_style="square")
    side = [(0, -139), (40, -85)]
    lower = [(38, -82), (59, -88), (89, -81.5), (117, -59), (137, -34), (150, -28)]
    rim = [(155 * math.cos(math.radians(a)), 155 * math.sin(math.radians(a))) for a in range(-12, -92, -4)]
    return [(line, 3), (sides(side, lower, rim), 3)]


def rai():
    outer = [(-104, -106), (-93, -72), (-76, -26), (-51, 20)]
    inner = [(-46, 16), (-59, -20), (-63, -60), (-57, -98), (-44, -145)]
    line = LineString(spline([(0, -50), (2.5, -72), (12, -97), (30, -117), (60, -138)])).buffer(1.4, cap_style="flat")
    return [(sides(outer, inner), 3), (line, 3)]


def fugaku():
    left = [(-49, 30), (-46, 66), (-37, 108), (-14, 146)]
    right = [(-14, 146), (-26, 104), (-29, 76), (-24, 58), (-10, 50)]
    inside = [(-10, 50), (-32, 39), (-49, 30)]
    return [(sides(left, right, inside), 3), (disc(157, 234, 17.5), 3)]


def nanashi():
    left = [(-23, -141), (-50, -115), (-72, -84), (-86, -46), (-89, 6)]
    under = [(-89, 6), (-79, -32), (-54, -70), (-14, -90)]
    inner = [(-14, -90), (12, -65), (28, -34), (35, 2)]
    right = [(35, 2), (42, -34), (39, -82), (30, -114), (16, -141)]
    rim = [(16, -141), (-3, -150), (-23, -141)]
    return [(sides(left, under, inner, right, rim), 3)]


def indra():
    """A spiral line in pieces that share their ends."""
    parts, turns, start = 10, 3.42, -0.62
    shapes = []

    def at(t, side):
        r = max(150 * (0.204 + 0.304 * t), 0)
        width = 9.4 * min(1, max(0.35, (t - start) / 0.3 + 0.35))
        a = math.radians(180) - t * math.tau
        return (r + side * width / 2) * math.cos(a), (r + side * width / 2) * math.sin(a)

    for part in range(parts):
        # Equal lengths, not equal angles.
        ts = [start + turns * math.sqrt((part + k / 30) / parts) for k in range(31)]
        line = [at(t, 1) for t in ts] + [at(t, -1) for t in reversed(ts)]
        shapes.append((Polygon([(150 + x, 150 + y) for x, y in line]).buffer(0), 1))
    return shapes


RED = ((0x5C, 0x00, 0x00), (0xD8, 0x0C, 0x08), (0x9A, 0x04, 0x02))
PURPLE = ((0xB4, 0xA8, 0xD0), (0x9C, 0x88, 0xC4), (0x6C, 0x54, 0x9C))
CRIMSON = ((0xB0, 0x08, 0x06), (0xDC, 0x14, 0x0C), (0xA0, 0x06, 0x04))
GOLD = ((0xF4, 0xCC, 0x50), (0xEC, 0xB8, 0x30), (0xB0, 0x7C, 0x10))
BLUE = ((0x90, 0xA8, 0xE4), (0x68, 0x84, 0xD0), (0x3C, 0x50, 0xA0))

RIPPLES = [(21.5 * k, 3.0, 0.92) for k in range(1, 7)]
ORBIT = [(90, 2.6, 0.32)]
SIX = [(tomoe(21.5, 0.40, -90), 3), (tomoe(43, 0.40, 90), 3)]
WAVES = [(48, 2.6, 1), (83, 2.6, 1), (117, 2.6, 1)]
NINE = [(tomoe(48, 0.5, -90), 3), (tomoe(83, 0.5, 90), 3), (tomoe(117, 0.5, -90), 3)]

# name, small line, shapes, colours, rings (radius, width, strength), pupil, red ring above the shapes (from, to)
EYES = [
    ("一勾玉", "一级 写轮眼 · 初次开眼", [(tomoe(90, 1, -90), 1)], RED, ORBIT, 25, (0, 0)),
    ("二勾玉", "一级 写轮眼 · 洞察更强", [(tomoe(90, 1, -90), 2)], RED, ORBIT, 25, (0, 0)),
    ("三勾玉", "一级 写轮眼 · 完全成熟", [(tomoe(90, 1, -90), 3)], RED, ORBIT, 25, (0, 0)),
    ("宇智波鼬", "二级 万花筒 · 月读 天照 须佐能乎", itachi(), RED, [], 0, (0, 20)),
    ("带土 · 卡卡西", "二级 万花筒 · 神威 须佐能乎", [
        (path("M 107.5,150 C 110,100 130,20 150,0 C 170,20 190,100 192.5,150 C 168,150 132,150 107.5,150 z"), 3),
        (path("M 250.2,181.2 C 261.8,142 250.4,46.8 157.4,10 C 154.9,31.7 161.1,51.3 178.8,67.3 "
              "C 216.6,76 258.3,118.6 244.6,175.2 C 224.9,193.2 242.3,203.3 250.2,181.2 z"), 3)],
     RED, [], 0, (0, 28)),
    ("宇智波止水", "二级 万花筒 · 别天神 须佐能乎", [
        (path("m 72,135 c -26.4,-1.9 -42.4,-5 -59.2,-9.9 39.1,43.2 79,76.5 123.2,102.7 -1.9,26.4 -5,42.4 -9.9,59.2 "
              "43.2,-39.1 76.5,-79 102.7,-123.2 26.4,1.9 42.4,5 59.2,9.9 -39.1,-43.2 -79,-76.5 -123.2,-102.7 "
              "1.9,-26.4 5,-42.4 9.9,-59.2 -43.2,39.1 -76.5,79 -102.7,123.2 z"), 1)],
     RED, [], 12, (12, 32)),
    ("宇智波佐助", "二级 万花筒 · 天照 加具土命 须佐能乎", SASUKE, RED, [], 20, (0, 0)),
    ("宇智波斑", "二级 万花筒 · 须佐能乎", MADARA, RED, [], 28, (0, 0)),
    ("宇智波泉奈", "二级 万花筒 · 能力未公开", izuna(), RED, [], 0, (0, 18)),
    ("宇智波富岳", "二级 万花筒 · 能力未公开 (动画)", fugaku(), RED, [(50.5, 3.0, 1)], 25, (0, 0)),
    ("宇智波信", "二级 万花筒 · 遥控做过标记的物体", shin(), RED, [], 0, (0, 0)),
    ("宇智波佐良娜", "二级 万花筒 · 大日孁 操控重力", sarada(), RED, [], 29, (0, 0)),
    ("大筒木因陀罗", "二级 万花筒 · 须佐能乎", indra(), RED, [], 6, (0, 0)),
    ("宇智波治里", "二级 万花筒 · 能力未公开 (动画)", naori(), RED, [], 30, (0, 0)),
    ("宇智波南贺", "二级 万花筒 · 能力未公开 (动画)", naka(), RED, [(25, 2.4, 0.9)], 14, (0, 0)),
    ("宇智波雷", "二级 万花筒 · 能力未公开 (动画)", rai(), RED, [(50, 2.6, 0.9)], 19.5, (0, 0)),
    ("宇智波巴鲁", "二级 万花筒 · 能力未公开 (动画)", baru(), RED, [], 25, (0, 0)),
    ("无名 · 宇智波光", "二级 万花筒 · 月读 天照 八千矛 (游戏)", nanashi(), RED, [], 22, (0, 0)),
    ("佐助 · 永恒", "三级 永恒万花筒 · 融合鼬 不再失明",
     SASUKE + [(path("M 150,258.7 C 141,244 131.5,195.8 128.6,162.4 L 150,150 171.4,162.4 "
                     "C 168.5,195.8 159,244 150,258.7 z"), 3)], RED, [], 0, (0, 20)),
    ("斑 · 永恒", "三级 永恒万花筒 · 融合泉奈 不再失明",
     MADARA + [(to_rim(path("M 115,250 L 115,290 L 150,295 L 185,290 L 185,250 L 115,250 z"), 90, 27), 3)], RED, [], 28, (0, 0)),
    ("长门 · 斑", "四级 轮回眼 · 六道之术", [], PURPLE, RIPPLES, 6.5, (0, 0)),
    ("佐助 · 六勾玉", "四级 轮回眼 · 天手力 交换位置", SIX, PURPLE, RIPPLES, 6.5, (0, 0)),
    ("大筒木桃式", "四级 轮回眼 · 吸收忍术 放大奉还", [], CRIMSON, RIPPLES, 6.5, (0, 0)),
    ("桃式 · 金色", "四级 轮回眼 · 吞噬金式之后", [], GOLD, RIPPLES, 6.5, (0, 0)),
    ("大筒木浦式", "四级 轮回眼 · 穿越空间 (动画)", SIX, CRIMSON, RIPPLES, 6.5, (0, 0)),
    ("浦式 · 蓝色", "四级 轮回眼 · 回到过去 (动画)", [], BLUE, RIPPLES, 6.5, (0, 0)),
    ("辉夜 · 十尾 · 斑", "五级 轮回写轮眼 · 无限月读", NINE, CRIMSON, WAVES, 13.5, (0, 0)),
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
        entries.append(f'    {{"{name}", "{detail}", {f"C{index}" if contours else "{}"}, {rgb}, '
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
