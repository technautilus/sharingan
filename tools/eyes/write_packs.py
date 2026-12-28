#!/usr/bin/env python3
"""Writes the file of each pack, packs/<name>/pack.bin, from the table of the eyes and from what the pack says of itself.

    python3 tools/eyes/write_packs.py              every pack
    python3 tools/eyes/write_packs.py kimetsu      only this one
    python3 tools/eyes/write_packs.py --check      writes nothing, and says whether the files are what they should be
    python3 tools/eyes/write_packs.py --fresh kimetsu
                                                   stops if the file is older than what it was made from. Every build asks
                                                   this, and it needs no compiler
    python3 tools/eyes/write_packs.py ../../../../tests/packs/two_skins --to build/two_skins.bin
                                                   the file of a pack that lies elsewhere, as EYES_PACK names it: a build
                                                   of such a pack asks for this by itself
    python3 tools/eyes/write_packs.py uchiha --to build/cold.bin --style cold
                                                   with another style, or --character, in place of that of the pack

It is asked for after a change of a pack.h, of the page of a pack, or of a file of styles/, characters/, effects/ or
changes/, which may be a part of several packs. After a change of a drawing bake_eyes.py makes the table and then calls this: so one command is
enough each time.

The eyes are those of EYES_ORDER in pack.h, and the styles, the characters, the effects and the changes those that it
names. The page of the pack, its README.md, gives the title, which is its heading, and under "Made by" the author and the licence. For an
eye that comes from somebody else's drawing the table in CREDITS.md says whose it is, and that goes into the file with
the eye.

Beside each pack.bin it writes pack.sources: a fingerprint of the file and of everything that it was made from. A watch
shows what is in the file, so a change that never got into it would not be seen. By this list a build knows, and stops
with the name of what has changed.

A conflict in a pack.bin or a pack.sources has no side that is right: write them again after the merge.

It needs a C++20 compiler, as the tests do: the one that CXX names, or c++. engine/pack/FORMAT.md describes the file.
"""

import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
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
RUN = "python3 tools/eyes/write_packs.py"
# What a drawing, a style, a character, an effect or a change has where its own file says nothing. Everything else of the engine that
# has a say in the bytes is a matter of who changes the engine: --check compares the bytes themselves.
LEFT_OUT = ("engine/kinds/style.h", "engine/kinds/outline.h", "engine/kinds/habits.h", "engine/kinds/events.h",
            "engine/kinds/change.h", "engine/play/track.h", "engine/model/feel.h", "engine/model/eye_design.h")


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


def fingerprint(text):
    """Of a piece of C++, without its comments and its spaces: they change nothing."""
    bare = re.sub(r'("(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])\')|//[^\n]*|/\*.*?\*/|\\\n|\s+', lambda found: found[1] or "", text,
                  flags=re.DOTALL)
    return hashlib.sha256(bare.encode()).hexdigest()[:16]


def named(text, macro):
    """What a line of a pack.h names, as one text, or nothing."""
    found = re.search(rf"^#define\s+{macro}\s+(.*)$", text.replace("\\\n", " "), re.MULTILINE)
    return re.sub(r"//.*", "", found[1]).strip() if found else ""


def shelves(pack):
    """The files of the shelves that a pack names, and packs/left_out.h for what it does not name."""
    texts = [(PACKS / pack / "pack.h").read_text(encoding="utf-8"), (PACKS / "left_out.h").read_text(encoding="utf-8")]
    says = lambda macro: next(filter(None, (named(text, macro) for text in texts)), "")
    files = [PACKS / pack / "pack.h", PACKS / "left_out.h"]
    for macro, folder in (("EYES_STYLE", "styles"), ("EYES_CHARACTER", "characters")):
        for name in [says(macro), *re.findall(r"\(\s*(\w+)", says(macro + "S"))]:
            files.append(APP / folder / f"{name}.h")
    for macro, folder in (("EYES_EFFECTS", "effects"), ("EYES_CHANGES", "changes")):
        for name in re.findall(r"\w+", says(macro)):
            files.append(APP / folder / (re.sub(r"(?<!^)(?=[A-Z])", "_", name).lower() + ".h"))
    # And what those include of their own shelf.
    for file in files:
        if not file.is_file():
            raise Wrong(f"packs/{pack}/pack.h asks for {file.relative_to(APP).as_posix()}, and there is no such file")
        for other in re.findall(r'^#include\s+"([^"]+)"', file.read_text(encoding="utf-8"), re.MULTILINE):
            other = (file.parent / other).resolve()
            if other.is_file() and other not in files and APP / "engine" not in other.parents:
                files.append(other)
    return files


def drawn(eyes):
    """For each of these eyes its lines in the table: the design, and the outlines and the like that it is made of."""
    lines = {}
    for line in (PACKS / "eye_designs.cpp").read_text(encoding="utf-8").splitlines():
        if found := re.match(r"(?:\[\[maybe_unused\]\] )?constexpr \w+ (\w+)(?:\[\])? = ", line):
            lines[found[1]] = line
    all_of = {}
    for eye in eyes:
        if eye not in lines:
            raise Wrong(f"packs/eye_designs.cpp has no eye {eye}: run tools/eyes/bake_eyes.py")
        its = [eye]
        for name in its:
            its += [other for other in dict.fromkeys(re.findall(r"\w+", lines[name])) if other in lines and other not in its]
        all_of[f"the drawing of {eye}"] = "\n".join(lines[name] for name in its)
    return all_of


def sources(pack):
    """The fingerprint of each thing that the file of a pack is made from. It needs no compiler."""
    files = [*dict.fromkeys([*shelves(pack), *(APP / file for file in LEFT_OUT)])]
    texts = {file.relative_to(APP).as_posix(): file.read_text(encoding="utf-8") for file in files}
    texts |= drawn(order(pack))
    texts["its title, its author and its credits"] = json.dumps(about(pack))
    return {name: fingerprint(text) for name, text in texts.items()}


def listed(pack, made):
    """pack.sources, for these bytes of pack.bin."""
    lines = [f"{found} {name}" for name, found in sources(pack).items()]
    return "\n".join([f"# What pack.bin is made from. {TOOL.split(', ')[1]} writes both, and every build compares.",
                      f"{hashlib.sha256(made).hexdigest()[:16]} pack.bin", *lines, ""])


def fresh(pack):
    """Stops if the file of a pack is not the one that its sources give, as far as their fingerprints say."""
    file, sums = PACKS / pack / "pack.bin", PACKS / pack / "pack.sources"
    then = f"Run this, and build again: {RUN} {pack}"
    for one in (file, sums):
        if not one.is_file():
            raise Wrong(f"packs/{pack} has no {one.name}. {then}")
    was = {name: found for found, name in (line.split(" ", 1) for line in sums.read_text(encoding="utf-8").splitlines()
                                           if re.match(r"[0-9a-f]{16} ", line))}
    if was.pop("pack.bin", "") != hashlib.sha256(file.read_bytes()).hexdigest()[:16]:
        raise Wrong(f"packs/{pack}/pack.bin and pack.sources were not written together. {then}")
    now = sources(pack)
    if changed := [name for name in now if was.get(name) != now[name]] or [name for name in was if name not in now]:
        more = f" and {len(changed) - 3} more" if len(changed) > 3 else ""
        raise Wrong(f"packs/{pack}/pack.bin is older than what it is made from: {', '.join(changed[:3])}{more}. The watch "
                    f"would show the old eyes. {then}")


def written(pack, folder, instead=()):
    """The bytes of the file of a pack. `instead`: what the compiler is told of a style or a character in place of its own."""
    program, file = folder / Path(pack).name, folder / f"{Path(pack).name}.bin"
    # A pack of the tests may have eyes that no watch has, in a table of its own.
    table = (PACKS / pack / "eye_designs.cpp").resolve()
    own = [f'-DEYES_TABLE="{table}"', f"-I{PACKS}"] if table.is_file() else []
    made = subprocess.run([*compiler(), "-std=c++20", f"-DEYES_PACK={pack}", *own, *instead, f"-I{ROOT / 'main'}", f"-I{ROOT}",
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
            file, sums = PACKS / pack / "pack.bin", PACKS / pack / "pack.sources"
            other = not file.is_file() or file.read_bytes() != made
            made_from = listed(pack, made)
            if other or not sums.is_file() or sums.read_text(encoding="utf-8") != made_from:
                changed.append(pack)
                if not check:
                    file.write_bytes(made)
                    sums.write_text(made_from, encoding="utf-8", newline="\n")
                    print(f"packs/{pack}/pack.bin is " + (f"written, {len(made)} bytes" if other else
                                                          "the same, and pack.sources is written"))
    if check and changed:
        raise Wrong(f"pack.bin or pack.sources of {', '.join(changed)} is not what it should be: run tools/eyes/write_packs.py, "
                    "and commit what it writes")
    if not changed:
        print("pack.bin is what it should be, of", f"the pack {packs[0]}" if len(packs) == 1 else f"all {len(packs)} packs")
    return changed


def write_to(pack, file, style, character):
    """Writes the file of one pack, which may lie outside of packs/, to a place that somebody names. A style or a character
    takes the place of that of the pack, as with -DEYES_STYLE and -DEYES_CHARACTER."""
    if not (PACKS / pack / "pack.h").is_file():
        raise Wrong(f"there is no {PACKS / pack / 'pack.h'}")
    instead = [f"-DEYES_BUILD_{part}={name}" for part, name in (("STYLE", style), ("CHARACTER", character)) if name]
    with tempfile.TemporaryDirectory() as folder:
        file.write_bytes(written(pack, Path(folder), instead))


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("packs", nargs="*", help="only these")
    parser.add_argument("--check", action="store_true", help="write nothing, and say whether the files are right")
    parser.add_argument("--fresh", metavar="PACK", help="stop if the file of this pack is older than its sources")
    parser.add_argument("--to", type=Path, metavar="FILE", help="write the file of one pack here, wherever that pack lies")
    parser.add_argument("--style", metavar="NAME", help="with --to: this file of styles/ in place of what the pack names")
    parser.add_argument("--character", metavar="NAME", help="with --to: this file of characters/ in the same way")
    given = parser.parse_args()
    if (given.style or given.character) and not given.to:
        parser.error("--style and --character are for --to: the file of a pack in its folder has what the pack names")
    if given.to and (len(given.packs) != 1 or given.check):
        parser.error("--to is for one pack, and not with --check")
    if given.fresh and (given.packs or given.check or given.to):
        parser.error("--fresh stands alone")
    try:
        if given.fresh:
            return fresh(given.fresh)
        if given.to:
            return write_to(given.packs[0], given.to, given.style, given.character)
        write(given.packs, given.check)
    except Wrong as wrong:
        sys.exit(str(wrong))


if __name__ == "__main__":
    main()
