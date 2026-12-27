#!/usr/bin/env python3
"""Tests what tools/fast_memory.py counts, against what a watch has said. The map files are made up here: it needs nothing
but Python."""

import importlib.util
from pathlib import Path
import subprocess
import sys
import tempfile

TOOL = Path(__file__).with_name("fast_memory.py")
spec = importlib.util.spec_from_file_location("fast_memory", TOOL)
fast_memory = importlib.util.module_from_spec(spec)
spec.loader.exec_module(fast_memory)

NAMES = ("iris", "outlines", "places", "shades", "figure", "lids", "halo", "skin")
MAIN = "esp-idf/main/libmain.a({}.obj)"


def map_file(start, sizes, log=0, code=()):
    """A map with these tables, 1 for one that is not there, with the fixed data up to this address, and this code."""
    lines = ["Discarded input sections", ""]
    for name, size in zip(NAMES, sizes):
        lines += [f" .bss.eyes_fast_table_{name}", f"                0x00000000 {size:#10x} {MAIN.format('app_eyes.cpp')}"]
    lines += ["", "Linker script and memory map", "", ".iram0.text     0x40374404    0x10000"]
    for name, size, file in code:
        lines.append(f" {name}        0x40374404 {size:#10x} {MAIN.format(file + '.cpp')}")
    if log:
        lines += [" .data._ZN12_GLOBAL__N_17profileE", f"                0x3fca4b70 {log:#10x} {MAIN.format('app_eyes.cpp')}"]
    lines += [".dram0.heap_start", f"                {start:#010x}                _heap_low_start = ABSOLUTE (.)"]
    return "\n".join(lines) + "\n"


DEFAULT = (40808, 43488, 2756, 7004, 19628, 8680, 9000, 1)
BYAKUGAN = (39744, 47328, 5112, 9588, 19628, 10264, 9008, 3040)

# What the watch has said: "fast memory left". Where the fixed data ends is known from the address of the first stack,
# which lies as far behind it in every firmware that measures.
for what, start, sizes, log, left in (
        ("the default, d3e30f0c", 0x3FCB39D0, DEFAULT, 17432, 28463),
        ("byakugan, d3e30f0c", 0x3FCB5540, BYAKUGAN, 17816, 7355),
        ("the default, bc53ab5", 0x3FCB37F0, DEFAULT, 17432, 28943),
        ("nova, 5c43dc3", 0x3FCB37F0, (40000, 46368, 4422, 8908, 19628, 8680, 9000, 1), 17432, 23055),
        ("drawn, train 1", 0x3FCB54F8, (40000, 46368, 4422, 8908, 19628, 10264, 9000, 3040), 17432, 10499),
        ("the default as people have it, bc53ab5", 0x3FCAFE78, DEFAULT, 0, 39359)):
    build = fast_memory.Build(map_file(start, sizes, log))
    assert build.left() == left, (what, build.left(), left)
    assert build.measuring == (log > 0), what
    assert bool(fast_memory.warning(build)) == (left < 8192), what

# The pieces that the chip hands out, from the addresses of one log.
for size, piece in ((40808, 0xA004), (43488, 0xB004), (47328, 0xC004), (2756, 0xB04), (7004, 0x1C04), (9588, 0x2604), (3040, 0xC04)):
    assert fast_memory.taken(size) == piece, size

# A table that is not there takes nothing, and code counts for its file, with its numbers.
build = fast_memory.Build(map_file(0x3FCB39D0, DEFAULT, 1, ((".iram1.0", 700, "skin"), (".iram1.0.literal", 20, "skin"), (".iram1.5", 50, "halo"))))
assert build.takes("skin") == 0 and build.code == {"skin": 720, "halo": 50}


def run(*maps, build=False):
    with tempfile.TemporaryDirectory() as folder:
        files = []
        for i, text in enumerate(maps):
            files.append(Path(folder, f"{i}.map"))
            files[-1].write_text(text, encoding="utf-8")
        done = subprocess.run([sys.executable, TOOL, *(["--build"] if build else []), *files], stdout=subprocess.PIPE,
                              stderr=subprocess.STDOUT, text=True, encoding="utf-8")
        return done.returncode, done.stdout


# A build hears one line if there is too little, and nothing else. It never fails for it.
code, says = run(map_file(0x3FCB39D0, DEFAULT, 1), build=True)
assert (code, says) == (0, "")
code, says = run(map_file(0x3FCB5540, BYAKUGAN, 1), build=True)
assert code == 0 and says.count("\n") == 1 and "7,355" in says and "8,192" in says and "IrisSize" in says, says
code, says = run(map_file(0x3FCB9000, BYAKUGAN, 1), build=True)
assert code == 0 and "are missing" in says, says
# The sheet, of one build and of two.
code, says = run(map_file(0x3FCB5540, BYAKUGAN, 1), map_file(0x3FCB39D0, DEFAULT, 1))
assert code == 0 and "table outlines" in says and "+4,096" in says and "-21,108" in says, says
# Another map is not taken for one of the eye.
code, says = run("Linker script and memory map\n")
assert code != 0 and "not the map" in says, says
print("fast_memory.py counts what the watch has said")
