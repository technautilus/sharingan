#!/usr/bin/env python3
"""Turns the drawings of the eyes into the outlines of the app.

    python tools/eyes/bake_eyes.py            writes main/apps/app_eyes/packs/eye_designs.cpp, and after it the file
                                              pack.bin of every pack that is another one now
    python tools/eyes/bake_eyes.py --check    writes nothing, and says whether these files are what the drawings give

It does the same for the eyes that only the tests have: tests/packs/<pack>/patterns/ gives the table beside it.

An eye is one file of patterns/, and the table holds them all. Which of them a watch has, and in which order, says
its pack: main/apps/app_eyes/packs/. patterns/example.py is the smallest eye, drawing.py holds what an eye is drawn
with, and sketch.py shows one eye on its sheet without a build.

Needs numpy and shapely: requirements.txt names the versions that give the table in the repository. And a C++20 compiler
for the files of the packs: see write_packs.py.
"""

import argparse
import importlib.util
import math
from pathlib import Path
import re
import sys

import numpy as np
from shapely.geometry import Point, Polygon

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))  # The eyes import drawing.py and each other from here, however the tool was started.

from drawing import MIDDLE, Eye, Ink, Wrong, stops, three  # noqa: E402
import write_packs  # noqa: E402

ROOT = HERE.parents[1]
TABLE = ROOT / "main/apps/app_eyes/packs/eye_designs.cpp"
PATTERNS = HERE / "patterns"
PACKS = ROOT / "main/apps/app_eyes/packs"
TESTS = ROOT / "tests/packs"  # Packs whose eyes no watch has.
WATCH = "uchiha"  # The pack of the watch as it comes.
POINTS = 64
UNIT = 64  # Of a stored point: steps in a pixel.
INKS = 4  # That an eye can have: MostInks in engine/model/eye_design.h.
SCALE = 233 / 150  # Pixels for one unit of a drawing.
FAST = 152  # Units from the middle: the picture of a fast turn ends there, two units beyond the rim. See feel::Reach.
FILE_LETTERS = 31  # Of the name of a file: the table has room for so many.
# An eye stands in the table under the name of its file. These words mean something else to the compiler.
WORDS = set("""alignas alignof and and_eq asm auto bitand bitor bool break case catch char char8_t char16_t char32_t class
    compl concept const consteval constexpr constinit const_cast continue co_await co_return co_yield decltype default
    delete do double dynamic_cast else enum explicit export extern false float for friend goto if inline int long
    mutable namespace new noexcept not not_eq nullptr operator or or_eq private protected public register
    reinterpret_cast requires return short signed sizeof static static_assert static_cast struct switch template this
    thread_local throw true try typedef typeid typename union unsigned using virtual void volatile wchar_t while xor
    xor_eq eyes std""".split())


# ---------------------------------------------------- The eyes ----------------------------------------------------


def load(file, folder=PATTERNS):
    """The eye of patterns/<file>.py."""
    if not re.fullmatch("[a-z][a-z0-9]*(_[a-z0-9]+)*", file) or len(file) > FILE_LETTERS:
        raise Wrong("the table names what it holds after the file: small letters and digits, in words joined by one _, "
                    f"and no more than {FILE_LETTERS} letters in all")
    if file in WORDS:
        raise Wrong("the table names what it holds after the file, and this is a word of the language it is written in")
    if not (folder / f"{file}.py").is_file():
        raise Wrong("there is no such file")
    if re.search(r"^[^#\n]*\blevel=", (folder / f"{file}.py").read_text(encoding="utf-8"), re.MULTILINE):
        raise Wrong("an eye has a kind now, and no level: run tools/eyes/words_for_levels.py")
    if re.search(r"^[^#\n]*\bturns=", (folder / f"{file}.py").read_text(encoding="utf-8"), re.MULTILINE):
        raise Wrong("a drawing does not say whether the eye turns: take the line turns= out. Its character says it, with "
                    "Turns = true or false, and without a word it does not turn")
    if folder == PATTERNS:
        module = importlib.import_module(f"patterns.{file}")
    else:
        spec = importlib.util.spec_from_file_location(f"{folder.parent.name}_{file}", folder / f"{file}.py")
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
    eye = getattr(module, "EYE", None)
    if not isinstance(eye, Eye):
        raise Wrong("it must say EYE = Eye(...)")
    if not eye.name or any(letter in eye.name for letter in '"\\\n'):
        raise Wrong("its name must be a line of text without quotes")
    if type(eye.tags) not in (list, tuple):
        raise Wrong('tags is a list of words: tags=["..."]')
    for word in [eye.kind] * (eye.kind != "") + list(eye.tags):
        if not isinstance(word, str) or not re.fullmatch("[a-z][a-z0-9_]*", word):
            raise Wrong(f"its kind and its tags are words of small letters, digits and _, and {word!r} is none")
    if type(eye.white) is not bool:
        raise Wrong("white is True or False: whether the eye has one")
    line = stops(eye.colours)
    if line and (len(line) < 2 or line[0][0] != 0 or line[-1][0] != 1 or any(
            b[0] <= a[0] for a, b in zip(line, line[1:]))):
        raise Wrong("its colours with distances must go from (0, colour) to (1, colour), each further out than the last")
    given = [colour for _, colour in line] or eye.colours
    if (not line and len(given) != 3) or any(len(colour) != 3 for colour in given) or any(
            value not in range(256) for colour in given for value in colour):
        raise Wrong("its colours must be three of (red, green, blue), each a whole number up to 255, or a list of "
                    "(distance, colour)")
    if len(eye.inks) > INKS or any(not isinstance(ink, Ink) for ink in eye.inks):
        raise Wrong(f"inks is a list of up to {INKS}, each Ink(colour, shapes)")
    for ink in eye.inks:
        for colour in (ink.colour, ink.lit):
            if len(colour) != 3 or any(value not in range(256) for value in colour):
                raise Wrong("the colour of an ink is (red, green, blue), each a whole number up to 255")
        if not 0 <= ink.strength <= 1 or not 0 <= ink.lit_strength <= 1:
            raise Wrong("the strength of an ink goes from 0 to 1")
        if not 0 <= ink.wave <= 1:
            raise Wrong("the wave of an ink goes from 0 to 1")
        if not ink.shapes and not ink.lights:
            raise Wrong("an ink has a shape or a light at least")
    for shape, repeat in all_shapes(eye):
        if getattr(shape, "geom_type", None) not in ("Polygon", "MultiPolygon") or shape.is_empty:
            raise Wrong("a shape must have an area: a line gets one from .buffer(half its width)")
        if repeat not in range(1, 256):
            raise Wrong("a shape is repeated a whole number of times, from 1 to 255")
    if any(len(ring) != 3 for ring in eye.rings):
        raise Wrong("a ring is (radius, width, strength)")
    if eye.pupil < 0 or len(eye.core) != 2 or not 0 <= eye.core[0] <= eye.core[1]:
        raise Wrong("its pupil and its core must be distances from the middle, the core from the smaller to the larger")
    if type(eye.upright) is not int or not 0 <= eye.upright <= 12:
        raise Wrong("upright is in how many positions it stands as it should: a whole number up to 12, and 0 for an eye "
                    "that stays as the finger leaves it")
    if eye.slit is not None:
        if getattr(eye.slit, "geom_type", None) != "Polygon" or eye.slit.is_empty:
            raise Wrong("slit is the shape that is its pupil, in one piece")
        found = sum(times if is_slit(ring, eye.slit) else 0 for shape, times in all_shapes(eye) for ring, _ in rings_of(shape))
        if found != 1:
            raise Wrong(f"slit must be one of its shapes, or a hole in one, that is there once: it is there {found} times")
    return eye


def listed(line, pack=WATCH):
    """The names in a line of a pack, such as EYES_ORDER. What the pack leaves out is said by packs/left_out.h."""
    for file in (PACKS / pack / "pack.h", PACKS / "left_out.h"):
        lines = file.read_text(encoding="utf-8").replace("\\\n", " ")
        found = re.search(rf"^[ \t]*#[ \t]*define[ \t]+{line}\b(.*)$", lines, re.MULTILINE)
        if found:
            names = re.sub(r"//.*|/\*.*?\*/", "", found.group(1))
            return [name.strip() for name in names.split(",") if name.strip()]
    sys.exit(f"packs/{pack}/pack.h must have the line: #define {line} ...")


def order(pack=WATCH):
    """The files of the eyes that a pack names, in their order."""
    return listed("EYES_ORDER", pack)


def strange_words(eye, kinds, tags):
    """What an eye says of itself that its pack does not list. A pack may have no kinds at all, or no tags."""
    if kinds and not eye.kind:
        yield "has no kind"
    if kinds and eye.kind and eye.kind not in kinds:
        yield f"is of the kind {eye.kind!r}"
    if tags:
        yield from (f"has the tag {tag!r}" for tag in eye.tags if tag not in tags)


def eyes(pack=WATCH):
    """Those of a pack, in their order."""
    return [load(file) for file in order(pack)]


def drawn():
    """Every file of patterns/: first the eyes of the watch as it comes, in their order, then the others by name.

    So an eye that is added stands in lines of its own, behind those that were there, and the table of the watch as
    it comes stays the same to the byte.
    """
    first = order()
    others = {file.stem for file in (HERE / "patterns").glob("*.py")} - set(first) - {"__init__"}
    return first + sorted(others)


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


def all_shapes(eye):
    """Its black shapes, then those of its inks, and then its lights."""
    return list(eye.shapes) + [shape for ink in eye.inks for shape in ink.shapes] + [
        shape for ink in eye.inks for shape in ink.lights]


def reach(eye):
    """How far the shapes of an eye go from the middle, in units of the drawing."""
    return max((shape.hausdorff_distance(Point(MIDDLE)) for shape, _ in all_shapes(eye)), default=0.0)


def rings_of(shape):
    """Every outline of a shape, and whether it is that of a hole."""
    polygons = [shape] if shape.geom_type == "Polygon" else [g for g in shape.geoms if g.area > 1]
    for polygon in polygons:
        yield from [(polygon.exterior, False)] + [(inner, True) for inner in polygon.interiors]


def is_slit(ring, slit):
    """Whether this outline is that of the pupil: a shape that was put together may have moved it by a hair."""
    return slit is not None and Polygon(ring).symmetric_difference(slit).area < 0.02 * slit.area


def contours_of(shape, repeat, slit=None):
    for ring, hole in rings_of(shape):
        points = (resample(ring) - 150) * SCALE
        x, y = points[:, 0], points[:, 1]
        if np.hypot(x, y).max() >= 270:
            raise Wrong(f"a shape reaches {np.hypot(x, y).max() / SCALE:.0f} units from the middle: no more than "
                        f"173 will do, and it should end at {FAST}, as the rim of the iris is at 150")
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
        yield np.round(local * UNIT).astype(int), radius, angle, repeat, hole, is_slit(ring, slit)


# ----------------------------------------------------- Writing -----------------------------------------------------


def words(eye):
    """What an eye is, as the table says it: the compiler looks the words up in the lists of the pack of the build."""
    kind = f'kind_of("{eye.kind}")' if eye.kind else "NoKind"
    tags = f'tags_of("{", ".join(eye.tags)}")' if eye.tags else "0"
    return f"{kind}, {str(eye.white).lower()}, {tags}"


def bake(files, folder=PATTERNS):
    """The table of these eyes as the text of eye_designs.cpp, and the number of its outlines.

    What an eye puts into the table is named after its file, and stands in lines of its own: so one more eye is a few
    more lines, and two people who add an eye each do not change the same lines. An outline that several eyes share
    is named after the first of them. The parts of an eye have a capital letter in their names, which the name of a
    file never has: so no file can be called as the part of another.
    """
    lines = [f"// Generated by tools/eyes/bake_eyes.py from the drawings in {folder.relative_to(ROOT).as_posix()}/: "
             "change those, not this.",
             "// Outlines made from the drawings named in CREDITS.md are under CC BY-SA 3.0.",
             "// clang-format off", '#include "../engine/model/eye_design.h"', '#include "../engine/model/eye_order.h"',
             '#include "../engine/model/words.h"', "#include <algorithm>", "",
             "namespace eyes {", "namespace {", ""]
    entries, known, names = [], {}, set()
    for file in files:
        try:
            eye = load(file, folder)
            if eye.name in names:
                raise Wrong(f"another eye is called {eye.name} already")
            names.add(eye.name)
            contours, lights = [], []
            drawn = [(*black, 0, contours) for black in eye.shapes]
            for part, to in (("shapes", contours), ("lights", lights)):
                drawn += [(*shape, number, to) for number, ink in enumerate(eye.inks, 1) for shape in getattr(ink, part)]
            for shape, repeat, ink, to in drawn:
                for points, radius, angle, times, hole, pupil in contours_of(shape, repeat, eye.slit):
                    key = points.tobytes()
                    if key not in known:
                        known[key] = f"{file}_P{len(contours) + len(lights)}"
                        values = ", ".join(str(v) for v in points.flatten())
                        lines.append(f"constexpr int16_t {known[key]}[] = {{{values}}};")
                    to.append(f"{{{known[key]}, {radius:.4f}f, {angle:.6f}f, {times}, {str(hole).lower()}"
                              f"{f', {str(bool(pupil)).lower()}, {ink}' if ink else ', true' if pupil else ''}}}")
        except Wrong as wrong:
            sys.exit(f"{(folder / file).relative_to(folder.parent)}.py: {wrong}")
        if contours:
            lines.append(f"constexpr Contour {file}_Shapes[] = {{{', '.join(contours)}}};")
        if lights:
            lines.append(f"constexpr Contour {file}_Lights[] = {{{', '.join(lights)}}};")
        if eye.rings:
            values = ", ".join(f"{{{r * SCALE:.3f}f, {w * SCALE:.3f}f, {s:.2f}f}}" for r, w, s in eye.rings)
            lines.append(f"constexpr Ring {file}_Rings[] = {{{values}}};")

        def braces(colour):
            return "{" + ", ".join(str(v) for v in colour) + "}"

        def lit(ink):  # Said only if it says more than an ink that lights up in white.
            if (tuple(ink.lit), ink.lit_strength, ink.wave) == ((255, 255, 255), 1, 0):
                return ""
            return f", {braces(ink.lit)}, {ink.lit_strength:.2f}f, {ink.wave:.2f}f"

        if line := stops(eye.colours):
            values = ", ".join(f"{{{at:.4f}f, {braces(colour)}}}" for at, colour in line)
            lines.append(f"constexpr Stop {file}_Stops[] = {{{values}}};")
        if eye.inks:
            values = ", ".join(f"{{{braces(ink.colour)}, {ink.strength:.2f}f{lit(ink)}}}" for ink in eye.inks)
            lines.append(f"constexpr Ink {file}_Inks[] = {{{values}}};")
        rgb = ", ".join(braces(colour) for colour in three(eye.colours))
        # What an eye leaves out is not said, so its line is as long as it was before there was more to say.
        more = f", {file}_Stops" if line else ", {}" if eye.upright or eye.inks else ""
        if eye.upright or eye.inks:
            more += f", {eye.upright}"
        if eye.inks:
            more += f", {file}_Inks"
        if lights:
            more += f", {file}_Lights"
        entries.append(f'[[maybe_unused]] constexpr EyeDesign {file} = {{"{eye.name}", {words(eye)}, '
                       f'{f"{file}_Shapes" if contours else "{}"}, {rgb}, '
                       f'{f"{file}_Rings" if eye.rings else "{}"}, {eye.pupil * SCALE:.3f}f, '
                       f"{eye.core[0] * SCALE:.3f}f, {eye.core[1] * SCALE:.3f}f{more}}};")
    lines += ["",
              "// Every eye that is drawn, under the name of its file. The pack of a build names those of its watch, in "
              "their order:", "// only they and their outlines are built into it, and the others are not used.",
              "namespace drawn {", *entries,
              "",
              "// The compiler stops at the next line if a pack names an eye that is not drawn above: a file of "
              "tools/eyes/patterns/", "// that is not there, or one that bake_eyes.py has not put into this table yet.",
              "constexpr EyeDesign Designs[] = {EYES_ORDER};", "}  // namespace drawn", "",
              "// The names of the files are letters in a table of their own, and no texts beside those of the eyes: "
              "so a firmware", "// that never asks for them is linked without them.",
              "constexpr auto Files = [] {",
              "    std::array<FileName, names_in(Order)> files{};",
              "    for (int i = 0; i < int(files.size()); ++i) {",
              "        const std::string_view name = name_in(Order, i);",
              "        std::copy(name.begin(), name.end(), files[i].begin());", "    }",
              "    return files;", "}();",
              "", "}  // namespace", "", "std::span<const EyeDesign> designs()", "{",
              "    return drawn::Designs;", "}", "", "const char* design_file(int index)", "{",
              "    return Files[index].data();", "}", "", "}  // namespace eyes", ""]
    return "\n".join(lines), len(known)


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--check", action="store_true",
                        help="write nothing, and say whether the table in the repository is what the drawings give")
    check = parser.parse_args().check

    files = drawn()
    text, outlines = bake(files)
    watch = order()
    print(len(files), "eyes,", outlines, "outlines,", outlines * POINTS * 4, "bytes;", len(watch),
          f"of them are in the watch as it comes (packs/{WATCH})")
    others = [file for file in files if file not in watch]
    if others:
        print("drawn, and in the watch of a pack that names them:", ", ".join(others))
    far = [f"{file} ({reach(load(file)):.0f})" for file in others if reach(load(file)) > FAST + 0.5]
    if far:
        print(f"beyond {FAST} units from the middle, where a fast turn draws nothing:", ", ".join(far)
              + ". An eye may do that, and some do. But if eye_change_test finds a wrong picture, let its shapes end there "
              "first")
    for pack in sorted(file.parent.name for file in PACKS.glob("*/pack.h")):
        missing = [file for file in order(pack) if file not in files]
        if missing:
            sys.exit(f"packs/{pack}/pack.h names an eye that has no file in patterns/: {', '.join(missing)}")
        kinds, tags = listed("EYES_KINDS", pack), listed("EYES_TAGS", pack)
        for file in order(pack):
            for what in strange_words(load(file), kinds, tags):
                sys.exit(f"the eye {file} {what}, and packs/{pack}/pack.h lists in EYES_KINDS and EYES_TAGS: "
                         f"{', '.join(kinds + tags)}")

    tables = {TABLE: text}
    for folder in sorted(TESTS.glob("*/patterns")):
        tables[folder.parent / TABLE.name] = bake(sorted(file.stem for file in folder.glob("*.py")), folder)[0]
    for file, text in tables.items():
        table = file.relative_to(ROOT)
        if not check:
            file.write_text(text, encoding="utf-8", newline="\n")
        elif file.is_file() and file.read_text(encoding="utf-8") == text:
            print(table, "is what the drawings give")
        else:
            sys.exit(f"{table} is not what the drawings give: run the tool without --check, and commit what it writes")
    try:
        write_packs.write(check=check)
    except write_packs.Wrong as wrong:
        sys.exit(str(wrong))


if __name__ == "__main__":
    main()
