#!/usr/bin/env python3
"""Writes the words of the page into one file, words.js: the build calls this, see CMakeLists.txt.

    python3 tools/eyes_web/words.py <words.js> <pack> ...

It has every language of page/words/ and, from the page of each pack, what the pack, its series and its eyes are called in
the languages that its table has. The list in the README is made from the same table, so an eye has one name in both.
Whoever makes a pack writes that table and nothing here. A name that it leaves out is no mistake: the page shows the
English one, and `missing` tells the test which these are.
"""

import json
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "readme_media"))
sys.dont_write_bytecode = True

from eye_list import LANGUAGES as COLUMNS, read_pack  # noqa: E402

# Of the table on the page of a pack, in the order of its columns and of the switch.
LANGUAGES = ("en", "zh", "ja")


def main():
    target, names = Path(sys.argv[1]), sys.argv[2:]
    packs = {name: read_pack(name) for name in names}
    named = {name: {"called": dict(zip(LANGUAGES, pack.called)), "series": dict(zip(LANGUAGES, pack.series)),
                    "eyes": {eye.file: dict(zip(LANGUAGES, eye.names)) for eye in pack.eyes},
                    "missing": {language: pack.english[column] + pack.nameless
                                for language, column in zip(LANGUAGES, COLUMNS)}}
             for name, pack in packs.items()}
    # A language that the tables do not know comes after those.
    files = sorted((HERE / "page/words").glob("*.js"), key=lambda file: ((*LANGUAGES, file.stem).index(file.stem), file.stem))
    target.write_text("// Written by tools/eyes_web/words.py.\n"
                      f"const NAMES = {json.dumps(named, ensure_ascii=False, indent=1)};\nconst WORDS = {{}};\n\n" +
                      "\n".join(file.read_text(encoding="utf-8") for file in files), encoding="utf-8")


if __name__ == "__main__":
    main()
