#!/usr/bin/env python3
"""Writes the file of each pack, packs/<name>/pack.bin, from the table of the eyes and from what the pack says of itself.

    python3 tools/eyes/write_packs.py              every pack
    python3 tools/eyes/write_packs.py kimetsu      only this one
    python3 tools/eyes/write_packs.py --check      writes nothing, and says whether the files are what they should be
    python3 tools/eyes/write_packs.py ../../../../tests/packs/two_skins --to build/two_skins.bin
                                                   the file of a pack that lies elsewhere, as EYES_PACK names it: a build
                                                   of such a pack asks for this by itself

It is asked for after a change of a pack.h, of the page of a pack, or of a file of styles/, characters/, effects/ or
changes/, which may be a part of several packs. After a change of a drawing bake_eyes.py makes the table and then calls this: so one command is
enough each time.

The eyes are those of EYES_ORDER in pack.h, and the styles, the characters, the effects and the changes those that it
names. The page of the pack, its README.md, gives the title, which is its heading, and under "Made by" the author and the licence. For an
eye that comes from somebody else's drawing the table in CREDITS.md says whose it is, and that goes into the file with
the eye.

A conflict in a pack.bin has no side that is right: write it again after the merge.

It needs a C++20 compiler, as the tests do: the one that CXX names, or c++. engine/pack/FORMAT.md describes the file.
"""

import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
APP = ROOT / "main/apps/app_eyes"
PACKS = APP / "packs"
TOOL = "Irisling, tools/eyes/write_packs.py"
SHARED = "CC-BY-SA-3.0"  # The licence of the drawings that CREDITS.md lists.


class Wrong(Exception):
    pass


def plain(markdown):
    """The text of a line of a page, without its links and marks."""
    return re.sub(r"[*`]", "", re.sub(r"\[([^\]]*)\]\([^)]*\)", r"\1", markdown)).strip()


def order(pack):
    """The files of the eyes that a pack names, or that the pack names which it includes for all that it does not say."""
    file = PACKS / pack / "pack.h"
    while file.is_file():
        lines = file.read_text(encoding="utf-8").replace("\\\n", " ")
        if found := re.search(r"^#define\s+EYES_ORDER\s+(.*)$", lines, re.MULTILINE):
            return [eye.strip() for eye in found.group(1).split(",")]
        found = re.search(r'^#include\s+"(.*pack\.h)"', lines, re.MULTILINE)
        if not found:
            break
        file = file.parent / found.group(1)
    raise Wrong(f"packs/{pack}/pack.h names no eye: it needs the line #define EYES_ORDER one_eye, another")


def credits_of(eyes):
    """What the licence of the drawings asks to be passed on: a line for each drawing that one of these eyes is from."""
    lines = []
    for row in (APP / "CREDITS.md").read_text(encoding="utf-8").splitlines():
        cells = [cell.strip() for cell in row.strip("| ").split(" | ")]
        files = re.findall(r"`(\w+)`", cells[1]) if len(cells) == 5 else []
        if unknown := [file for file in files if not (ROOT / f"tools/eyes/patterns/{file}.py").is_file()]:
            raise Wrong(f"CREDITS.md names {', '.join(unknown)}: there is no such file in tools/eyes/patterns/")
        if from_it := [eye for eye in eyes if eye in files]:
            name, address = re.fullmatch(r"\[([^\]]+)\]\((.+)\)", cells[2]).groups()
            lines.append(f'{", ".join(from_it)}: after "{name}" by {cells[3]}, {address}, {SHARED}, changed')
    return lines


def about(pack):
    """Title, author, licence, credits and tool, as the page of the pack has them."""
    page = PACKS / pack / "README.md"
    text = page.read_text(encoding="utf-8") if page.is_file() else ""
    name = Path(pack).name
    title = re.match(r"# " + re.escape(name) + r": ([^,\n]+)", text)
    made = re.search(r"^## Made by\n+(.+)$", text, re.MULTILINE)
    lines = credits_of(order(pack))
    if not text:
        print(f"packs/{pack} has no README.md: its file does not say who made it")
        return [name, "", SHARED if lines else "", "\n".join(lines), TOOL]
    if not title or not made:
        raise Wrong(f"packs/{pack}/README.md must begin with '# {pack}: ' and its title, and have a part 'Made by'")
    author = re.match(r"(.+?)\.(?: |$)", plain(made[1]))
    licence = re.search(r"([\w.+-]+) licen[cs]e\b", plain(made[1]))
    if not author or not licence:
        raise Wrong(f"packs/{pack}/README.md must say under 'Made by' who made the pack, and its licence: "
                    "'Somebody. MIT licence.'")
    title = plain(title[1])
    return [title[0].upper() + title[1:], author[1], licence[1] + (f" AND {SHARED}" if lines else ""), "\n".join(lines), TOOL]


def compiler():
    for name in (os.environ.get("CXX"), "c++", "g++", "clang++"):
        if name and shutil.which(name.split()[0]):
            return name.split()
    raise Wrong("the files of the packs need a C++20 compiler. Name yours in the environment as CXX")


def written(pack, folder):
    """The bytes of the file of a pack."""
    program, file = folder / Path(pack).name, folder / f"{Path(pack).name}.bin"
    # A pack of the tests may have eyes that no watch has, in a table of its own.
    table = (PACKS / pack / "eye_designs.cpp").resolve()
    own = [f'-DEYES_TABLE="{table}"', f"-I{PACKS}"] if table.is_file() else []
    made = subprocess.run([*compiler(), "-std=c++20", f"-DEYES_PACK={pack}", *own, f"-I{ROOT / 'main'}", f"-I{ROOT}",
                           str(ROOT / "tools/eyes_pack/pack_write.cpp"), "-o", str(program)],
                          capture_output=True, text=True, encoding="utf-8", errors="replace")
    if made.returncode:
        raise Wrong(f"the pack {pack} does not compile:\n{made.stderr}")
    made = subprocess.run([str(program), str(file), *about(pack)], capture_output=True, text=True, encoding="utf-8")
    if made.returncode:
        raise Wrong(f"packs/{pack}: {made.stderr.strip()}")
    return file.read_bytes()


def write(packs=(), check=False):
    """Writes the files of these packs, or of all. With `check` it only looks. Returns the names of those that change."""
    there = sorted(file.parent.name for file in PACKS.glob("*/pack.h"))
    if unknown := [pack for pack in packs if pack not in there]:
        raise Wrong(f"there is no pack {', '.join(unknown)}. The packs are: {', '.join(there)}")
    packs, changed = list(packs) or there, []
    with tempfile.TemporaryDirectory() as folder, ThreadPoolExecutor(min(3, os.cpu_count() or 1)) as few:
        for pack, made in zip(packs, few.map(lambda pack: written(pack, Path(folder)), packs)):
            file = PACKS / pack / "pack.bin"
            if not file.is_file() or file.read_bytes() != made:
                changed.append(pack)
                if not check:
                    file.write_bytes(made)
                    print(f"packs/{pack}/pack.bin is written, {len(made)} bytes")
    if check and changed:
        raise Wrong(f"the file pack.bin of {', '.join(changed)} is not what it should be: run tools/eyes/write_packs.py, "
                    "and commit what it writes")
    if not changed:
        print("pack.bin is what it should be, of", f"the pack {packs[0]}" if len(packs) == 1 else f"all {len(packs)} packs")
    return changed


def write_to(pack, file):
    """Writes the file of one pack, which may lie outside of packs/, to a place that somebody names."""
    if not (PACKS / pack / "pack.h").is_file():
        raise Wrong(f"there is no {PACKS / pack / 'pack.h'}")
    with tempfile.TemporaryDirectory() as folder:
        file.write_bytes(written(pack, Path(folder)))


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("packs", nargs="*", help="only these")
    parser.add_argument("--check", action="store_true", help="write nothing, and say whether the files are right")
    parser.add_argument("--to", type=Path, metavar="FILE", help="write the file of one pack here, wherever that pack lies")
    given = parser.parse_args()
    if given.to and (len(given.packs) != 1 or given.check):
        parser.error("--to is for one pack, and not with --check")
    try:
        if given.to:
            return write_to(given.packs[0], given.to)
        write(given.packs, given.check)
    except Wrong as wrong:
        sys.exit(str(wrong))


if __name__ == "__main__":
    main()
