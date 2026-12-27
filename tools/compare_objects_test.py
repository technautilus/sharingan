#!/usr/bin/env python3
"""Tests which objects tools/compare_objects.py takes for the same one in two builds. The objects are made up here: it
needs nothing but Python."""

from pathlib import Path
import struct
import subprocess
import sys
import tempfile

TOOL = Path(__file__).with_name("compare_objects.py")


def thing(code):
    """An object of the watch with these bytes as its code, and with nothing else in it."""
    names = b"\0.text\0.names\0"
    heads = [(0,) * 10, (1, 1, 6, 0, 52, len(code), 0, 0, 4, 0), (7, 3, 0, 0, 52 + len(code), len(names), 0, 0, 1, 0)]
    head = struct.pack("<16sHHIIIIIHHHHHH", b"\x7fELF\x01\x01\x01", 1, 94, 1, 0, 0, 52 + len(code) + len(names), 0, 52,
                       0, 0, 40, len(heads), 2)
    return head + code + names + b"".join(struct.pack("<10I", *section) for section in heads)


def compare(before, after, *only):
    """What the tool ends with and says of two builds, each a path and its code for every object."""
    with tempfile.TemporaryDirectory() as folder:
        for build, objects in (("before", before), ("after", after)):
            for path, code in objects.items():
                file = Path(folder, build, f"{path}.cpp.obj")
                file.parent.mkdir(parents=True, exist_ok=True)
                file.write_bytes(thing(code))
        done = subprocess.run([sys.executable, TOOL, Path(folder, "before"), Path(folder, "after"), *only],
                              stdout=subprocess.PIPE, text=True, encoding="utf-8")
        return done.returncode, done.stdout


def expect(result, code, *says):
    assert result[0] == code, result
    for words in says:
        assert words in result[1], (words, result[1])


STAYS = {"app/main": b"main"}
MOVED = "app/engine/view/iris.cpp.obj (moved, it was app/view/iris.cpp.obj)"

# Without a move it is as ever.
expect(compare(STAYS, STAYS), 0, "0 of 1 objects differ\n")
expect(compare(STAYS, {"app/main": b"MAIN"}), 1, "app/main.cpp.obj: 4 -> 4 bytes", "1 of 1 objects differ\n")
expect(compare(STAYS, STAYS | {"app/more": b"more"}), 1, "app/more.cpp.obj (new): 0 -> 4 bytes", "1 of 2 objects differ\n")
expect(compare(STAYS | {"app/more": b"more"}, STAYS), 1, "app/more.cpp.obj (gone): 4 -> 0 bytes", "1 of 2 objects differ\n")
# One that has moved is one object, and is compared.
old, new = STAYS | {"app/view/iris": b"iris"}, STAYS | {"app/engine/view/iris": b"iris"}
expect(compare(old, new), 0, f"{MOVED}: the same\n", "0 of 2 objects differ; 1 have moved\n")
expect(compare(old, STAYS | {"app/engine/view/iris": b"IRIS!"}), 1, f"{MOVED}: 4 -> 5 bytes", "1 of 2 objects differ; 1 have moved\n")
# A part of a path may be that of the old or of the new place.
for part in ("app/view/", "engine/"):
    expect(compare(old, new, part), 0, "0 of 1 objects differ; 1 have moved\n")
# Another name is another object, although it holds the same.
expect(compare(old, STAYS | {"app/view/colours": b"iris"}), 1, "iris.cpp.obj (gone)", "colours.cpp.obj (new)", "2 of 3 objects differ\n")
# One that is still in its place has not moved.
expect(compare(old, old | {"app/engine/view/iris": b"iris"}), 1, "app/engine/view/iris.cpp.obj (new)", "1 of 3 objects differ\n")
# Two of one name: nobody guesses, also if the content would tell them apart.
two = {"app/a/view": b"one", "app/b/view": b"two"}
result = compare(two, {"app/c/a/view": b"one", "app/c/b/view": b"two"})
expect(result, 1, "view.cpp.obj: 2 of this name are gone and 2 are new", "4 of 4 objects differ\n")
assert "(moved" not in result[1]
expect(compare(two, {"app/c/view": b"one"}), 1, "view.cpp.obj: 2 of this name are gone and 1 are new", "3 of 3 objects differ\n")
print("compare_objects.py finds the objects that belong together")
