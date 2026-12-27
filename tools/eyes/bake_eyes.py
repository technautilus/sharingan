#!/usr/bin/env python3
"""Turns the drawings of the eyes into the outlines of the app Sharingan.

    python tools/eyes/bake_eyes.py            writes main/apps/app_eyes/model/eye_designs.cpp
    python tools/eyes/bake_eyes.py --check    writes nothing, and says whether that file is what the drawings give

An eye is one file of patterns/, and order.py names the eyes of the watch in their order. patterns/example.py is the
smallest eye, drawing.py holds what an eye is drawn with, and sketch.py shows one eye on its sheet without a build.

Needs numpy and shapely: requirements.txt names the versions that give the table in the repository.
"""

import argparse
import importlib
import math
from pathlib import Path
import re
import sys

import numpy as np

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))  # The eyes import drawing.py and each other from here, however the tool was started.

from drawing import LEVELS, Eye, Wrong, stops, three  # noqa: E402
from order import ORDER  # noqa: E402

ROOT = HERE.parents[1]
TABLE = ROOT / "main/apps/app_eyes/model/eye_designs.cpp"
POINTS = 64
UNIT = 64  # Of a stored point: steps in a pixel.
SCALE = 233 / 150  # Pixels for one unit of a drawing.
FILE_LETTERS = 31  # Of the name of a file: the table has room for so many.


# ---------------------------------------------------- The eyes ----------------------------------------------------


def load(file):
    """The eye of patterns/<file>.py."""
    if not re.fullmatch("[a-z][a-z0-9]*(_[a-z0-9]+)*", file) or len(file) > FILE_LETTERS:
        raise Wrong("the table names what it holds after the file: small letters and digits, in words joined by one _, "
                    f"and no more than {FILE_LETTERS} letters in all")
    if not (HERE / "patterns" / f"{file}.py").is_file():
        raise Wrong("order.py names it, and there is no such file")
    eye = getattr(importlib.import_module(f"patterns.{file}"), "EYE", None)
    if not isinstance(eye, Eye):
        raise Wrong("it must say EYE = Eye(...)")
    if not eye.name or any(letter in eye.name for letter in '"\\\n'):
        raise Wrong("its name must be a line of text without quotes")
    if eye.level not in LEVELS:
        raise Wrong(f"its level is {eye.level!r}, and must be one of {', '.join(LEVELS)}")
    line = stops(eye.colours)
    if line and (len(line) < 2 or line[0][0] != 0 or line[-1][0] != 1 or any(
            b[0] <= a[0] for a, b in zip(line, line[1:]))):
        raise Wrong("its colours with distances must go from (0, colour) to (1, colour), each further out than the last")
    given = [colour for _, colour in line] or eye.colours
    if (not line and len(given) != 3) or any(len(colour) != 3 for colour in given) or any(
            value not in range(256) for colour in given for value in colour):
        raise Wrong("its colours must be three of (red, green, blue), each a whole number up to 255, or a list of "
                    "(distance, colour)")
    for shape, repeat in eye.shapes:
        if getattr(shape, "geom_type", None) not in ("Polygon", "MultiPolygon") or shape.is_empty:
            raise Wrong("a shape must have an area: a line gets one from .buffer(half its width)")
        if repeat not in range(1, 256):
            raise Wrong("a shape is repeated a whole number of times, from 1 to 255")
    if any(len(ring) != 3 for ring in eye.rings):
        raise Wrong("a ring is (radius, width, strength)")
    if eye.pupil < 0 or len(eye.core) != 2 or not 0 <= eye.core[0] <= eye.core[1]:
        raise Wrong("its pupil and its core must be distances from the middle, the core from the smaller to the larger")
    return eye


def eyes():
    """Those of the watch, in their order."""
    return [load(file) for file in ORDER]


def spare():
    """The files of patterns/ that order.py does not name."""
    return sorted({file.stem for file in (HERE / "patterns").glob("*.py")} - set(ORDER) - {"__init__"})


# ---------------------------------------------- Outlines of 64 points ----------------------------------------------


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
    if len(sections) > POINTS:
        raise Wrong(f"an outline has {len(sections)} corners, and the watch stores {POINTS} points of each")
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
            if np.hypot(x, y).max() >= 270:
                raise Wrong("a shape reaches too far out: the watch counts up to 511 pixels, with the middle at 233")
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


# ----------------------------------------------------- Writing -----------------------------------------------------


def bake(files):
    """The table of these eyes as the text of eye_designs.cpp, and the number of its outlines.

    What an eye puts into the table is named after its file, and stands in lines of its own: so one more eye is a few
    more lines, wherever it is put, and two people who add an eye each do not change the same lines. An outline that
    several eyes share is named after the first of them.
    """
    lines = ["// Generated by tools/eyes/bake_eyes.py from the drawings in tools/eyes/patterns/: "
             "change those, not this.",
             "// Outlines made from the drawings named in CREDITS.md are under CC BY-SA 3.0.",
             "// clang-format off", '#include "eye_design.h"', "", "namespace eyes {", "namespace {", ""]
    entries, known, names = [], {}, set()
    for file in files:
        try:
            eye = load(file)
            if eye.name in names:
                raise Wrong(f"another eye is called {eye.name} already")
            names.add(eye.name)
            contours = []
            for shape, repeat in eye.shapes:
                for points, radius, angle, times, hole in contours_of(shape, repeat):
                    key = points.tobytes()
                    if key not in known:
                        known[key] = f"{file}_{len(contours)}"
                        values = ", ".join(str(v) for v in points.flatten())
                        lines.append(f"constexpr int16_t {known[key]}[] = {{{values}}};")
                    contours.append(f"{{{known[key]}, {radius:.4f}f, {angle:.6f}f, {times}, {str(hole).lower()}}}")
        except Wrong as wrong:
            sys.exit(f"patterns/{file}.py: {wrong}")
        if contours:
            lines.append(f"constexpr Contour {file}_shapes[] = {{{', '.join(contours)}}};")
        if eye.rings:
            values = ", ".join(f"{{{r * SCALE:.3f}f, {w * SCALE:.3f}f, {s:.2f}f}}" for r, w, s in eye.rings)
            lines.append(f"constexpr Ring {file}_rings[] = {{{values}}};")
        def braces(colour):
            return "{" + ", ".join(str(v) for v in colour) + "}"

        if line := stops(eye.colours):
            values = ", ".join(f"{{{at:.4f}f, {braces(colour)}}}" for at, colour in line)
            lines.append(f"constexpr Stop {file}_stops[] = {{{values}}};")
        rgb = ", ".join(braces(colour) for colour in three(eye.colours))
        entries.append(f'    {{"{eye.name}", Level::{eye.level}, {f"{file}_shapes" if contours else "{}"}, {rgb}, '
                       f'{f"{file}_rings" if eye.rings else "{}"}, {eye.pupil * SCALE:.3f}f, '
                       f"{eye.core[0] * SCALE:.3f}f, {eye.core[1] * SCALE:.3f}f"
                       f'{f", {file}_stops" if line else ""}}},')
    # The names of the files are letters in a table of their own, and no texts beside those of the eyes: so a
    # firmware that never asks for them is linked without them.
    lines += ["", "constexpr EyeDesign Designs[] = {", *entries, "};", "",
              f"constexpr char Files[][{FILE_LETTERS + 1}] = {{", *(f'    "{file}",' for file in files), "};", "",
              "}  // namespace", "", "std::span<const EyeDesign> designs()", "{", "    return Designs;", "}", "",
              "const char* design_file(int index)", "{", "    return Files[index];", "}", "",
              "}  // namespace eyes", ""]
    return "\n".join(lines), len(known)


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--check", action="store_true",
                        help="write nothing, and say whether the table in the repository is what the drawings give")
    check = parser.parse_args().check

    text, outlines = bake(ORDER)
    print(len(ORDER), "eyes,", outlines, "outlines,", outlines * POINTS * 4, "bytes")
    others = spare()
    for file in others:
        bake([file])  # Whoever takes one of them as a beginning must find it whole.
    if others:
        print("not on the watch:", ", ".join(others))

    table = TABLE.relative_to(ROOT)
    if not check:
        TABLE.write_text(text, encoding="utf-8", newline="\n")
    elif TABLE.read_text(encoding="utf-8") == text:
        print(table, "is what the drawings give")
    else:
        sys.exit(f"{table} is not what the drawings give: run the tool without --check, and commit what it writes")


if __name__ == "__main__":
    main()
