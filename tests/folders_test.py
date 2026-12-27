#!/usr/bin/env python3
"""Keeps the boundary between the engine of the eye and its content, as main/apps/app_eyes/README.md describes it.

    python3 tests/folders_test.py

The engine is main/apps/app_eyes/engine/, and it has three rules:

1. It includes itself and standard C++, and nothing else. To the content there is one door, choice.h: what a pack names
   comes in as EYES_FILE(<folder>, EYES_STYLE), and the list of a shelf as EYES_FILE(<folder of the shelf>, effects).
2. It knows nothing of the chip: no ESP-IDF, no FreeRTOS, no hal/. Two files are the seams to it: SEAMS.
3. It names no eye, and no kind of eye. An effect and a change name no eye either: they are for every pack.

What breaks the third rule today is in KNOWN and LEVELS below, and goes when packs have kinds and tags of their own.
It needs nothing but Python, and compiles nothing.
"""

from pathlib import Path
import posixpath
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT / "main/apps/app_eyes"
SHELVES = ("styles", "characters", "effects", "changes")
SEAMS = ("engine/view/fast_memory.h", "engine/view/part_times.h")
# The eyes that a file names although it should not, by the names of their files.
KNOWN = {"effects/blood.h": {"itachi", "sasuke", "sasuke_eternal"},
         "changes/kamui.h": {"obito_kakashi"}}
# How many lines of a file of the engine ask for the kind of an eye (Level), which is one of the four kinds of a series.
LEVELS = {"engine/kinds/change.h": 1, "engine/model/eye_design.h": 2, "engine/model/life.h": 3,
          "engine/pack/fields.h": 1, "engine/play/track.h": 3, "engine/view/iris.cpp": 1}


def code_of(text):
    """The text without its comments: a comment may name an eye as an example."""
    def one(match):
        return match[0] if match[0][0] in "\"'" else "\n" * match[0].count("\n")
    return re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])\'|//[^\n]*|/\*.*?\*/', one, text, flags=re.S)


def eyes():
    """Every eye that is drawn: the name of its file, and what may stand for it in code."""
    table = (APP / "packs/eye_designs.cpp").read_text(encoding="utf-8")
    found = re.findall(r'EyeDesign (\w+) = \{"([^"]+)"', table)
    if not found:
        sys.exit("packs/eye_designs.cpp has no eye in it: this test does not know its form any more.")
    # itachi, Itachi, "sasuke_eternal", SasukeEternal, and the name that the drawing gives the eye.
    return {file: re.compile(rf"(?<![A-Za-z0-9])(?:{file}|{file.replace('_', '')})(?![A-Za-z0-9])|"
                             f'"{re.escape(name)}"', re.IGNORECASE) for file, name in found}


def includes(file, code):
    """What is wrong with the includes of a file of the engine: (line, what)."""
    folder = posixpath.dirname(file)
    for number, line in enumerate(code.split("\n"), 1):
        match = re.match(r"\s*#\s*include\b\s*(.*)", line)
        if not match:
            continue
        what = match[1].strip()
        if door := re.fullmatch(r"EYES_FILE\(\s*([^,\s]+)\s*,\s*(\w+)\s*\)", what):
            shelf, name = posixpath.normpath(posixpath.join(folder, door[1])), door[2]
            if shelf not in SHELVES:
                yield number, f"{what} leads to {shelf}, which is no shelf"
            elif name != shelf and not name.startswith("EYES_"):
                yield number, f"{what} names a part of {shelf}/: only a pack does that"
        elif standard := re.fullmatch(r"<([^>]+)>", what):
            if re.search(r"[./]", standard[1]) and file not in SEAMS:
                yield number, f"{what} is not standard C++: the engine knows no chip and no system"
        elif quoted := re.fullmatch(r'"([^"]+)"', what):
            target = posixpath.normpath(posixpath.join(folder, quoted[1]))
            if not (APP / target).is_file():
                yield number, f"{what} is no file beside this one"
            elif not target.startswith("engine/") and target != "choice.h":
                yield number, f"{what} is outside of the engine: what a pack names comes in through choice.h"
        else:
            yield number, f"{what} is an include that this test cannot read"


def main():
    wrong, drawn = [], eyes()
    files = sorted(file.relative_to(APP).as_posix() for folder in ("engine", "effects", "changes")
                   for file in (APP / folder).rglob("*") if file.suffix in (".h", ".cpp"))
    if not any(file.startswith("engine/") for file in files):
        sys.exit("There is no engine/.")
    for file in files:
        code = code_of((APP / file).read_text(encoding="utf-8"))
        lines = code.split("\n")
        known = KNOWN.get(file, set())
        named = {eye: number for number, line in enumerate(lines, 1) if not line.lstrip().startswith("#include")
                 for eye, names in drawn.items() if names.search(line)}
        wrong += [f"{file}:{named[eye]}: it names the eye {eye}: only a pack does that" for eye in sorted(named.keys() - known)]
        if known - named.keys():
            wrong.append(f"{file}: it does not name {', '.join(sorted(known - named.keys()))} any more. Good: take that out "
                         "of KNOWN in this test, so that it stays so")
        if not file.startswith("engine/"):
            continue
        wrong += [f"{file}:{number}: {what}" for number, what in includes(file, code)]
        asking = [number for number, line in enumerate(lines, 1) if re.search(r"\b[Ll]evel\b", line)]
        if len(asking) > LEVELS.get(file, 0):
            wrong.append(f"{file}: {len(asking)} lines ask for the kind of an eye (Level), and {LEVELS.get(file, 0)} are "
                         f"known: {', '.join(map(str, asking))}. The engine is for eyes of every series")
        elif len(asking) < LEVELS.get(file, 0):
            wrong.append(f"{file}: only {len(asking)} lines ask for the kind of an eye (Level) now. Good: write that in "
                         "LEVELS of this test, so that it stays so")
    if gone := [file for file in (*SEAMS, *KNOWN, *LEVELS) if file not in files]:
        wrong.append(f"This test knows files that are not there: {', '.join(gone)}")
    for line in wrong:
        print(line)
    print(f"{len(files)} files, {len(drawn)} eyes: {f'{len(wrong)} things are wrong' if wrong else 'the engine knows no more of the content than is written here'}")
    return 1 if wrong else 0


if __name__ == "__main__":
    sys.exit(main())
