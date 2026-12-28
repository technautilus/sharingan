#!/usr/bin/env python3
"""What path() of drawing.py makes of the paths of an SVG file, and what it says to those that it cannot read. And how
the colours of an iris are read, and how a pattern stands.

    python tools/eyes/drawing_test.py
"""

import math
from pathlib import Path
import sys
import tempfile

from bake_eyes import bake, listed, load, strange_words
from drawing import MIDDLE_AT, RED, Eye, Wrong, path, stops, three
from words_for_levels import rewritten

# A drawing that is written anew within a second, and just as long, would be taken from the copy that Python keeps.
sys.dont_write_bytecode = True


def same(a, b, apart=1e-9):
    return a.symmetric_difference(b).area <= apart


def lines():
    """Capital letters give places and small ones ways from the last point; H and V are lines along an axis."""
    square = path("M 10,10 L 110,10 L 110,110 L 10,110 z")
    assert abs(square.area - 10000) < 1e-9
    for d in ["M10 10H110V110H10Z", "m10,10 h100 v100 h-100 z", "M10,10 110,10 110,110 10,110",
              "m10,10 100,0 0,100 -100,0", "M10 10l100 0 0 100-100 0z", "M1e1,10L1.1e2,10L110,+110L10,110",
              "\n M10,10\tL110,10\n110,110,10,110\n"]:
        assert same(path(d), square), d
    # Numbers need nothing between them where one ends by itself.
    assert same(path("M.5.5L10.5.5 10.5 10.5 .5 10.5z"), path("M0.5,0.5 L10.5,0.5 L10.5,10.5 L0.5,10.5 z"))


def curves():
    """A Q is the C that is pulled two thirds of the way to its point. S and T go on from the curve before them."""
    q = path("M 0,0 Q 60,90 120,0 L 120,-20 L 0,-20 z")
    assert same(q, path("M 0,0 C 40,60 80,60 120,0 L 120,-20 L 0,-20 z"))
    assert same(q, path("M0,0 q60,90 120,0 l0,-20 l-120,0 z"))
    wave = path("M 0,0 C 10,40 40,40 50,0 C 60,-40 90,-40 100,0 L 100,-80 L 0,-80 z")
    assert same(wave, path("M 0,0 C 10,40 40,40 50,0 S 90,-40 100,0 L 100,-80 L 0,-80 z"))
    assert same(wave, path("M0,0 c10,40 40,40 50,0 s40,-40 50,0 l0,-80 l-100,0 z"))
    hills = path("M 0,0 Q 25,50 50,0 Q 75,-50 100,0 Q 125,50 150,0 L 150,-80 L 0,-80 z")
    assert same(hills, path("M 0,0 Q 25,50 50,0 T 100,0 T 150,0 L 150,-80 L 0,-80 z"))
    assert same(hills, path("M0,0 q25,50 50,0 t50,0 t50,0 l0,-80 l-150,0 z"))
    # After anything else they begin where the path is.
    rest = "L 100,-80 L 0,-80 z"
    assert same(path(f"M 0,0 L 50,0 S 90,-40 100,0 {rest}"), path(f"M 0,0 L 50,0 C 50,0 90,-40 100,0 {rest}"))
    assert same(path(f"M 0,0 L 50,0 T 100,0 {rest}"), path(f"M 0,0 L 50,0 L 100,0 {rest}"))
    assert same(path(f"M 0,0 C 10,40 40,40 50,0 T 100,0 {rest}"), path(f"M 0,0 C 10,40 40,40 50,0 L 100,0 {rest}"))


def arcs():
    """Two points and a radius leave four arcs of a circle: the short or the long one, against the clock or with it."""
    r, half = 50, 30
    angle = 2 * math.asin(half / r)
    cap = r * r / 2 * (angle - math.sin(angle))
    for large in (0, 1):
        for sweep in (0, 1):
            shape = path(f"M 0,0 A {r},{r} 0 {large} {sweep} {2 * half},0 z", steps=400)
            assert abs(shape.area - (math.pi * r * r - cap if large else cap)) < 0.3
            assert (shape.centroid.y < 0) == bool(sweep)  # With the clock from left to right: over the top.
    circle = path("M 100,150 A 50,50 0 1 1 200,150 A 50,50 0 1 1 100,150 z", steps=400)
    assert abs(circle.area - math.pi * 2500) < 0.2 and abs(circle.centroid.x - 150) < 1e-6
    # The two choices of an arc may stand without anything between them, or before the next number.
    assert same(circle, path("M100,150a50,50 0 11100,0a50 50 0 11-100 0z", steps=400))
    # A radius that is too small grows until the arc reaches. Without a radius it is a line, and to where the path
    # is already it is nothing.
    assert abs(path("M 0,0 A 10,10 0 0 1 60,0 z", steps=400).area - math.pi * 900 / 2) < 0.05
    corner = path("M 0,0 L 50,50 L 100,0 z")
    assert same(corner, path("M 0,0 L 50,50 A 0,20 0 0 1 100,0 z"))
    assert same(corner, path("M 0,0 L 50,50 A 20,20 0 0 1 50,50 L 100,0 z"))


def ellipses():
    """Every point of an arc of an ellipse lies on the ellipse, also when that is turned."""
    for degrees in (0, 30, -75):
        turn = math.radians(degrees)
        dx, dy = 100 * math.cos(turn), 100 * math.sin(turn)
        (ax, ay), (bx, by) = (150 - dx, 100 - dy), (150 + dx, 100 + dy)  # The two ends of the long axis.
        whole = path(f"M {ax},{ay} A 100,40 {degrees} 1 1 {bx},{by} A 100,40 {degrees} 1 1 {ax},{ay} z", steps=400)
        assert abs(whole.area - math.pi * 100 * 40) < 0.3
        for x, y in whole.exterior.coords:
            along = (x - 150) * math.cos(turn) + (y - 100) * math.sin(turn)
            across = (y - 100) * math.cos(turn) - (x - 150) * math.sin(turn)
            assert abs((along / 100) ** 2 + (across / 40) ** 2 - 1) < 1e-9
    # The long way round and the short one are the two parts of one ellipse.
    for sweep in (0, 1):
        long = path(f"M 100,100 A 100,40 0 1 {sweep} 200,100 z", steps=800)
        short = path(f"M 100,100 A 100,40 0 0 {1 - sweep} 200,100 z", steps=800)
        assert abs(long.area + short.area - math.pi * 100 * 40) < 0.5 and long.area > short.area
        assert (long.centroid.y < 100) == bool(sweep)
    # Too small for its two points, it grows with both radii.
    assert abs(path("M 0,0 A 20,10 0 0 1 100,0 z", steps=400).area - math.pi * 50 * 25 / 2) < 0.1


def refused():
    """What it cannot read it names, with the place: it never draws something else in silence."""
    for d, words in [
        ("M 10,10 R 5,5 z", "'R' is no command of a path"),
        ("M 10,10 L 20 z", "L takes 2 numbers"),
        ("M 0,0 C 1,2 3,4 5 z", "C takes 6 numbers"),
        ("M 0,0 A 5,5 0 2 1 10,10 z", "A takes 7 numbers"),
        ("L 10,10 20,20 30,10", "a path begins with M"),
        ("10,10 20,20", "neither a command nor a number"),
        ("M 0,0 L 10,0 # 10,10", "neither a command nor a number"),
        ("M 0,0 L 10,0 10,10 z 5", "neither a command nor a number"),
        ("M 0,0 L 10,0 10,10 z M 2,2 L 4,2 4,4 z", "a path is one outline"),
        ("M 0,0 L 10,0 10,10 M 2,2 L 4,2 4,4", "a path is one outline"),
        ("M 0,0 L 10,0 10,10 z L 5,5", "a path is one outline"),
        ("M 0,0 L 10,10", "three points or more"),
        ("", "three points or more"),
    ]:
        try:
            path(d)
        except Wrong as wrong:
            assert words in str(wrong), (d, str(wrong))
        else:
            raise AssertionError(f"path() took {d!r}")


def colours():
    """Three colours stay as they are. Of a list with distances, the watch also gets the three at its own distances."""
    assert stops(RED) == [] and three(RED) == tuple(RED)
    line = [(0, (0, 0, 0)), (MIDDLE_AT - 0.05, (100, 0, 0)), (MIDDLE_AT + 0.05, (200, 50, 0)), (1, (0, 0, 255))]
    assert stops(line) == line
    assert three(line) == ((0, 0, 0), (150, 25, 0), (0, 0, 255))


def stands():
    """An eye that says nothing of how it stands gives the line that it always gave, and what cannot be is refused."""
    text = """from drawing import RED, Eye, disc
EYE = Eye(name="one", kind="tomoe", shapes=[(disc(150, 80, 20), 2)], colours=RED, {})
"""
    with tempfile.TemporaryDirectory(dir=Path(__file__).resolve().parents[2] / "tests") as folder:
        folder = Path(folder)

        def line(more):
            (folder / "one.py").write_text(text.format(more), encoding="utf-8")
            return next(line for line in bake(["one"], folder)[0].splitlines() if "EyeDesign one" in line)

        assert line("") == line("upright=0") and line("").endswith("0.000f, 0.000f};")
        assert line("upright=2").endswith("0.000f, {}, 2};")
        for more, word in [("upright=13", "upright"), ("upright=-1", "upright"), ("upright=1.5", "upright"),
                           ("upright=True", "upright"), ("turns=False", "a drawing does not say whether the eye turns")]:
            (folder / "one.py").write_text(text.format(more), encoding="utf-8")
            try:
                load("one", folder)
            except Wrong as wrong:
                assert str(wrong).startswith(word), str(wrong)
            else:
                raise AssertionError(f"the tool took {more}")


def pupils():
    """The shape that is the pupil is marked in the table, also where it is a hole, and an eye that says none gives the
    lines that it always gave."""
    text = """from drawing import RED, Eye, disc, path
SLIT = path("M 150,56 C 172,122 172,178 150,244 C 128,178 128,122 150,56 z")
EYE = Eye(name="one", kind="tomoe", shapes=[{}], colours=RED, {})
"""
    with tempfile.TemporaryDirectory(dir=Path(__file__).resolve().parents[2] / "tests") as folder:
        folder = Path(folder)

        def line(shapes, more):
            (folder / "one.py").write_text(text.format(shapes, more), encoding="utf-8")
            return next(line for line in bake(["one"], folder)[0].splitlines() if "one_Shapes[]" in line)

        dot, cap = "(disc(150, 80, 14), 2)", "(disc(150, 150, 120).difference(SLIT), 1)"
        assert line(f"(SLIT, 1), {dot}", "").count("true") == 0
        assert line(f"(SLIT, 1), {dot}", "slit=SLIT").endswith(", 1, false, true}, {one_P1, 108.7333f, -1.570802f, 2, false}};")
        assert line(cap, "slit=SLIT").endswith(", 1, false}, {one_P1, 0.0000f, 0.000000f, 1, true, true}};")
        for shapes, more, word in [(dot, "slit=SLIT", "there 0 times"), ("(SLIT, 2)", "slit=SLIT", "there 2 times"),
                                   ("(SLIT, 1)", "slit=True", "in one piece"), ("(SLIT, 1)", "slit=disc(150, 150, 60)", "there 0 times")]:
            (folder / "one.py").write_text(text.format(shapes, more), encoding="utf-8")
            try:
                load("one", folder)
            except Wrong as wrong:
                assert word in str(wrong), str(wrong)
            else:
                raise AssertionError(f"the tool took {shapes}, {more}")


def words():
    """What an eye is goes into the table as words. The old form is refused with the tool that rewrites it."""
    text = """from drawing import RED, Eye, disc
EYE = Eye(name="one", {}
    shapes=[(disc(150, 80, 20), 2)], colours=RED)
"""
    with tempfile.TemporaryDirectory(dir=Path(__file__).resolve().parents[2] / "tests") as folder:
        folder = Path(folder)

        def line(more):
            (folder / "one.py").write_text(text.format(more), encoding="utf-8")
            return next(line for line in bake(["one"], folder)[0].splitlines() if "EyeDesign one" in line)

        assert '{"one", NoKind, true, 0, one_Shapes' in line("")
        assert '{"one", kind_of("wild"), false, tags_of("glows, sings"), one_Shapes' in line(
            'kind="wild", white=False, tags=["glows", "sings"],')
        for more, word in [('kind="Wild",', "words"), ("kind=3,", "words"), ('tags="glows",', "tags is a list"),
                           ('tags=["a, b"],', "words"), ('tags=[""],', "words"), ("white=0,", "white is"),
                           ('level="Mangekyo",', "words_for_levels.py")]:
            (folder / "one.py").write_text(text.format(more), encoding="utf-8")
            try:
                load("one", folder)
            except Wrong as wrong:
                assert word in str(wrong), (more, str(wrong))
            else:
                raise AssertionError(f"the tool took {more}")

    def said(its_kinds, its_tags, **more):
        return list(strange_words(Eye(name="one", colours=RED, **more), its_kinds, its_tags))

    assert said(["calm", "wild"], ["glows"], kind="wild", tags=["glows"]) == []
    assert said(["calm"], [], kind="wild", tags=["glows"]) == ["is of the kind 'wild'"]
    assert said(["calm"], ["glows"], tags=["sings", "glows"]) == ["has no kind", "has the tag 'sings'"]
    assert said([], [], kind="wild", tags=["glows"]) == [] == said([], [])
    assert listed("EYES_KINDS")[0] == "tomoe" and len(listed("EYES_KINDS")) == 4
    # What a pack leaves out is that of nobody, and not that of the watch as it comes.
    assert listed("EYES_KINDS", "kimetsu") == ["low", "middle", "high", "highest"]
    assert listed("EYES_CHARACTER", "kimetsu") == ["tanjiro"] and listed("EYES_TAGS", "kimetsu") == []


def from_levels():
    """Every form in which a drawing may say its level becomes the new one, and nothing else in the file changes."""
    assert rewritten('EYE = Eye(\n    level="Mangekyo",\n    pupil=3,\n)\n', "one") == (
        'EYE = Eye(\n    kind="mangekyo",\n    pupil=3,\n)\n')
    assert rewritten("    level='Rinnegan',\n", "one") == '    kind="rinnegan",\n    white=False,\n'
    assert rewritten('    level="Eternal",\n', "sasuke_eternal") == '    kind="eternal",\n    tags=["bleeds"],\n'
    assert rewritten('EYE = Eye(name="a", level="Rinnegan")', "one") == 'EYE = Eye(name="a", kind="rinnegan", white=False)'
    for text in ('# level="Tomoe" was here\n', '    """A level stroke."""\n', '    kind="tomoe",\n', 'level = "Tomoe"\n'):
        assert rewritten(text, "itachi") == text


if __name__ == "__main__":
    lines()
    curves()
    arcs()
    ellipses()
    refused()
    colours()
    stands()
    pupils()
    words()
    from_levels()
    print("ok")
