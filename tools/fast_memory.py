#!/usr/bin/env python3
"""Counts what a firmware takes of the fast memory of the watch, and how much of it stays free, without a watch.

    python3 tools/fast_memory.py build                       # the folder of a build
    python3 tools/fast_memory.py build/kimetsu build         # and what it takes beyond another one

It reads the map file that the linker writes beside the firmware: the code in the fast memory, function by function or
file by file, and the tables of the eye. It adds them as the memory of the chip does. For four firmwares that a watch has
measured it gives the number of the line "fast memory left" to the byte: tools/fast_memory_test.py.

With --build it says nothing, unless less than 8 KB stay free: then one line with what to do. The build of the firmware
asks it that way.

It counts how much is left, and not how large the largest piece is. That, and whether each table has found a place, is only
in the log of the watch: "largest piece" and "parts outside".
"""

from pathlib import Path
import re
import sys

LEAST = 8 * 1024  # So much should stay free: for what the system asks for while the eye is open.

# What a watch has said, and what the firmware that it ran takes by this count: the end of its fixed data, and its tables.
# What the system and the other tasks take is in it, and is the same for all packs.
#   Measured: the default at d3e30f0c, 28,463 left. Normal: the default at bc53ab5, opened from the launcher, 39,359 left.
MEASURING = 28463 + 0x3FCB39D0 + 134428
NORMAL = 39359 + 0x3FCAFE78 + 134428

TABLE = "eyes_fast_table_"
FAST_CODE = re.compile(r"\.iram1\.\d+(\.literal)?$")


def taken(size):
    """What a table of this size takes: fast_taken() in engine/view/fast_memory.h."""
    whole = (size + 3) // 4 * 4
    step = max((1 << (whole.bit_length() - 1)) // 16, 4)
    return -(-whole // step) * step + 4


class Build:
    def __init__(self, text):
        # Every section of an object: its name, its size, and the object. A long name stands on a line of its own.
        self.tables, self.code, self.log = {}, {}, 0
        thrown_out, _, kept = text.partition("Linker script and memory map")
        section = re.compile(r"^ (\.\S+)\s+0x[0-9a-f]+\s+0x([0-9a-f]+)[ \t]+(\S.*)$", re.M)
        for name, size, _ in section.findall(thrown_out):
            if TABLE in name:
                self.tables[name.split(TABLE)[1]] = int(size, 16)
        start = re.search(r"0x([0-9a-f]+)\s+_heap_low_start = ", kept)
        if not self.tables or not start:
            raise ValueError("this is not the map of an Irisling firmware with the tables of the eye in it")
        self.start = int(start[1], 16)
        for name, size, of in section.findall(kept):
            if FAST_CODE.search(name) and "libmain.a" in of:
                file = re.search(r"\((.+?)(\.cpp)?\.obj\)", of)[1]
                self.code[file] = self.code.get(file, 0) + int(size, 16)
            elif name.startswith(".data.") and name.endswith("7profileE"):
                self.log = int(size, 16)
        self.measuring = self.log > 0
        self.tables = {name: size if size > 1 else 0 for name, size in self.tables.items()}

    def takes(self, table):
        size = self.tables.get(table, 0)
        return taken(size) if size else 0

    def left(self):
        return (MEASURING if self.measuring else NORMAL) - self.start - sum(self.takes(table) for table in self.tables)


def read(path):
    path = Path(path)
    if path.is_dir():
        path = path / "irisling.map"
    try:
        return Build(path.read_text(encoding="utf-8", errors="replace"))
    except (OSError, ValueError) as error:
        sys.exit(f"{path}: {error}")


def warning(build):
    """One line for a build that leaves too little, or nothing."""
    left = build.left()
    if left >= LEAST:
        return ""
    rest = f"only {left:,} bytes of the fast memory stay free" if left >= 0 else f"{-left:,} bytes of the fast memory are missing"
    return (f"WARNING: with this pack {rest}, and it should be {LEAST:,}: a smaller IrisSize, or no skin, gives some back "
            "(docs/PERFORMANCE.md, \"Too little fast memory\").")


def sheet(build, other):
    def line(what, size, was):
        print(f"{what:44}{size:>9,}" + (f"{was:>9,}{size - was:>+9,}" if other else ""))

    print(f"{'bytes of the fast memory':44}{'here':>9}" + (f"{'other':>9}{'more':>9}" if other else ""))
    for what, name in (("table", "tables"), ("code", "code")):
        ours = getattr(build, name)
        theirs = getattr(other, name) if other else {}
        size = build.takes if name == "tables" else lambda file: ours.get(file, 0)
        was = (other.takes if name == "tables" else lambda file: theirs.get(file, 0)) if other else lambda _: 0
        for one in sorted(ours.keys() | theirs.keys(), key=lambda one: -max(size(one), was(one))):
            if size(one) or was(one):
                line(f"{what} {one}", size(one), was(one))
    if build.log or (other and other.log):
        line("the log of the measuring firmware", build.log, other.log if other else 0)
    line("left, by count", build.left(), other.left() if other else 0)
    print("This is the measuring firmware. The normal one has no log, and leaves about 10 KB more." if build.measuring else
          "This is the normal firmware. The measuring one leaves about 10 KB less.")


def main():
    names = [name for name in sys.argv[1:] if name != "--build"]
    if not 1 <= len(names) <= 2:
        sys.exit(__doc__)
    build = read(names[0])
    if "--build" not in sys.argv:
        sheet(build, read(names[1]) if len(names) > 1 else None)
    if says := warning(build):
        print(says)


if __name__ == "__main__":
    main()
