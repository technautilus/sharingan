#!/usr/bin/env python3
"""The sums of the pictures of every pack, tests/pictures/<pack>.txt: what its eyes show, to the bit.

    python3 tests/pictures.py                writes the sums of all packs anew
    python3 tests/pictures.py kimetsu        of this one

Write them when a pack, a style, a character, an effect, a change or the drawing is meant to show something else, and
commit them with the change. Each line names an eye and what it does: so the lines that differ say what looks different
now. Look at that before you commit: tools/eyes_preview makes a film of it. If nothing was to look different, the change
has a fault.

The tests `pictures_*` compare: `--same PACK PROGRAM [ARGUMENT ...]` runs a program of tests/pictures.cpp. The sums are
the same on every computer: tests/same_math.cpp says how.
"""

import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
PACKS, SUMS = ROOT / "main/apps/app_eyes/packs", ROOT / "tests/pictures"
BUILD = ROOT / "build/eyes_preview"
HEAD = "# What the eyes of this pack show, as sums. tests/pictures.py writes this file and says what it is for.\n"
SHOWN = 12  # Lines of a difference: more of them say no more.


def run(command):
    """What a program of tests/pictures.cpp says."""
    ended = subprocess.run([str(part) for part in command], stdout=subprocess.PIPE, encoding="utf-8")
    if ended.returncode != 0:
        sys.exit(f"{command[0]} has failed: {ended.stdout[-500:]}")
    return ended.stdout


def differences(kept, said):
    """The lines that are not the same: by what they are about, which stands before the first ": "."""
    kept, said = ({line.split(": ")[0]: line for line in text.splitlines() if not line.startswith("#")} for text in (kept, said))
    return [f"{name}: " + ("is new" if name not in kept else "is gone" if name not in said else "shows something else")
            for name in [*kept, *(name for name in said if name not in kept)] if kept.get(name) != said.get(name)]


def same(pack, command):
    file, said = SUMS / f"{pack}.txt", run(command)
    then = f"If that is meant, look at it, run this and commit the file: python3 tests/pictures.py {pack}"
    if not file.exists():
        sys.exit(f"There is no {file.relative_to(ROOT)}. {then}")
    kept = file.read_text(encoding="utf-8")
    if kept == HEAD + said:
        print(f"{pack}: {len(said.splitlines())} lines, all as they are kept")
        return
    found = differences(kept, said) or ["the lines are in another order"]
    more = [f"and {len(found) - SHOWN} more"] if len(found) > SHOWN else []
    sys.exit("\n".join([f"{pack} does not show what tests/pictures/{pack}.txt says:", *found[:SHOWN], *more, then]))


def write(packs):
    for pack in packs:
        if not (PACKS / pack / "pack.h").exists():
            sys.exit(f"There is no pack {pack}")
        if subprocess.run([sys.executable, str(ROOT / "tools/eyes/write_packs.py"), "--fresh", pack]).returncode != 0:
            sys.exit(1)
    jobs = os.environ.get("CHECK_JOBS", str(os.cpu_count() or 2))
    for command in (["cmake", "-S", ROOT / "tools/eyes_preview", "-B", BUILD, "-G", "Ninja"],
                    ["cmake", "--build", BUILD, "-j", jobs, "--target", "pictures_of_a_file"]):
        if subprocess.run([str(part) for part in command], stdout=subprocess.DEVNULL).returncode != 0:
            sys.exit(1)
    SUMS.mkdir(exist_ok=True)
    with ThreadPoolExecutor(int(jobs)) as pool:
        said = pool.map(lambda pack: run([BUILD / "pictures_of_a_file", PACKS / pack / "pack.bin"]), packs)
        for pack, text in zip(packs, said):
            file = SUMS / f"{pack}.txt"
            was = file.read_text(encoding="utf-8") if file.exists() else ""
            file.write_text(HEAD + text, encoding="utf-8", newline="\n")
            print(f"{pack}: " + (f"{len(differences(was, text))} lines are new" if was != HEAD + text else "as it was"))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("packs", nargs="*", help="only these")
    parser.add_argument("--same", nargs=argparse.REMAINDER, metavar="PACK PROGRAM", help="for the tests: compare")
    given = parser.parse_args()
    if given.same:
        return same(given.same[0], given.same[1:])
    write(given.packs or sorted(folder.parent.name for folder in PACKS.glob("*/pack.h")))


if __name__ == "__main__":
    main()
