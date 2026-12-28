#!/usr/bin/env python3
"""Writes the words of the page into one file, words.js: the build calls this, see CMakeLists.txt.

    python3 tools/eyes_web/words.py <words.js> <pack> ...

It has every language of page/words/ and, from the page of each pack, what the pack, its series and its eyes are called in
the languages that its table has. The list in the README is made from the same table, so an eye has one name in both.
Whoever makes a pack writes that table and nothing here. A name that it leaves out is no mistake: the page shows the
English one, and `missing` tells the test which these are.

From the same page it has who the eyes are, under "On the living page": in one sentence each what makes an eye known, what
it never does, and how it takes being shaken. A pack without that table, or an eye without a line in it, has none.

From its pack.h it has the powers that the module of the pack can show. The editor offers those of all packs.

From the file of each pack, pack.bin, it has the size of the iris and the words: by these the page finds the pack in
which the file of a visitor can be shown. It has the credits of the drawings, for a file that the page writes. And it has
the name that each drawing has in such a file, from the table that tools/eyes/bake_eyes.py writes.
"""

import json
from pathlib import Path
import re
import struct
import sys

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent / "readme_media"), str(HERE.parent / "eyes")]
sys.dont_write_bytecode = True

from eye_list import LANGUAGES as COLUMNS, read_pack  # noqa: E402
from write_packs import PACKS, SHARED, credits_of  # noqa: E402

# Of the table on the page of a pack, in the order of its columns and of the switch.
LANGUAGES = ("en", "zh", "ja")


def said_by(pack):
    """The iris, the kinds and the tags of the file of a pack: main/apps/app_eyes/engine/pack/FORMAT.md says where they are."""
    data, at, found = (PACKS / pack / "pack.bin").read_bytes(), 24, {}
    for _ in range(struct.unpack_from("<I", data, 20)[0]):
        record, _, length = struct.unpack_from("<HHI", data, at)
        at += 8
        if record in (2, 3):  # Of `sizes` and `kinds` every field is a few numbers or a text.
            place = at + 4
            for _ in range(struct.unpack_from("<H", data, at)[0]):
                field, kind, count = struct.unpack_from("<HBB", data, place)
                size = {3: 2, 6: 4}.get(kind, 0) * count
                place += 4
                if kind == 7:
                    size = struct.unpack_from("<I", data, place)[0]
                    place += 4
                found[record, field] = data[place:place + size]
                place += (size + 3) // 4 * 4
        at += (length + 3) // 4 * 4
    return {"iris": struct.unpack("<f", found[2, 9])[0], "kinds": found[3, 1].decode(), "tags": found[3, 2].decode()}


def powers_of(pack):
    """The effects that the module of a pack has, by the line EYES_EFFECTS of its pack.h."""
    text = re.sub(r"//.*|\\\\\n", "", (PACKS / pack / "pack.h").read_text(encoding="utf-8"))
    line = re.search(r"^#define EYES_EFFECTS\s+(.*)$", text, re.MULTILINE)
    return [name.strip() for name in line[1].split(",")] if line else []


TOLD = "On the living page"
WHAT = {"Signature": "signature", "Never": "never", "Shaken": "shaken"}  # The lines of an eye, and their names in the page.


def told(pack, files):
    """Who the eyes of a pack are: for the file of an eye each of WHAT, in each language."""
    text = (PACKS / pack / "README.md").read_text(encoding="utf-8")
    part = re.search(rf"^## {TOLD}\n(.*?)(?=^## |\Z)", text, re.MULTILINE | re.DOTALL)
    rows = [[cell.strip() for cell in row.strip().strip("|").split("|")]
            for row in (part[1].splitlines() if part else ()) if row.startswith("|")][2:]
    found, file = {}, ""
    for row in rows:
        file = row[0].strip("`") or file
        if file not in files or len(row) != 2 + len(LANGUAGES) or row[1] not in WHAT or not all(row[2:]) or WHAT[row[1]] in found.get(file, {}):
            sys.exit(f"packs/{pack}/README.md, {TOLD}: each line has an eye of the pack, one of {', '.join(WHAT)}, and a "
                     f"sentence in {len(LANGUAGES)} languages, and not {row}")
        found.setdefault(file, {})[WHAT[row[1]]] = dict(zip(LANGUAGES, row[2:]))
    if short := [file for file, lines in found.items() if len(lines) < len(WHAT)]:
        sys.exit(f"packs/{pack}/README.md, {TOLD}: {', '.join(short)} has not all of {', '.join(WHAT)}")
    return found


def drawings():
    """Each drawing that is from somebody else's, with what its licence asks to be passed on, as write_packs.py has it."""
    files = sorted(file.stem for file in (HERE.parent / "eyes/patterns").glob("*.py"))
    return {file: [line.removeprefix(f"{file}: ") for line in lines] for file in files if (lines := credits_of([file]))}


def called():
    """The name of each drawing in the file of a pack. The tables on the pages of the packs may call it otherwise."""
    table = (PACKS / "eye_designs.cpp").read_text(encoding="utf-8")
    return dict(re.findall(r'constexpr EyeDesign (\w+) = \{"([^"]*)"', table))


def main():
    target, names = Path(sys.argv[1]), sys.argv[2:]
    packs = {name: read_pack(name) for name in names}
    named = {name: {"called": dict(zip(LANGUAGES, pack.called)), "series": dict(zip(LANGUAGES, pack.series)),
                    "eyes": {eye.file: dict(zip(LANGUAGES, eye.names)) for eye in pack.eyes},
                    "missing": {language: pack.english[column] + pack.nameless
                                for language, column in zip(LANGUAGES, COLUMNS)},
                    "told": told(name, [eye.file for eye in pack.eyes]), "powers": powers_of(name), **said_by(name)}
             for name, pack in packs.items()}
    # A language that the tables do not know comes after those.
    files = sorted((HERE / "page/words").glob("*.js"), key=lambda file: ((*LANGUAGES, file.stem).index(file.stem), file.stem))
    target.write_text("// Written by tools/eyes_web/words.py.\n"
                      f"const NAMES = {json.dumps(named, ensure_ascii=False, indent=1)};\n"
                      f"const CREDITS = {json.dumps({'licence': SHARED, 'drawings': drawings()}, ensure_ascii=False, indent=1)};\n"
                      f"const CALLED = {json.dumps(called(), ensure_ascii=False, indent=1)};\n"
                      "const WORDS = {};\n\n" +
                      "\n".join(file.read_text(encoding="utf-8") for file in files), encoding="utf-8")


if __name__ == "__main__":
    main()
