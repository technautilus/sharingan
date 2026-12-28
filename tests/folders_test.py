#!/usr/bin/env python3
"""Keeps the boundary between the engine of the eye and its content, as main/apps/app_eyes/README.md describes it.

    python3 tests/folders_test.py

The engine is main/apps/app_eyes/engine/, and it has three rules:

1. It includes itself and standard C++, and nothing else. To the content there is one door, choice.h: what a pack names
   comes in as EYES_FILE(<folder>, EYES_STYLE), and the list of a shelf as EYES_FILE(<folder of the shelf>, effects).
2. It knows nothing of the chip: no ESP-IDF, no FreeRTOS, no hal/. Two files are the seams to it: SEAMS.
3. It is for eyes of every series. It names no eye, no kind of eye and nobody who has one, not even in a comment: WORDS.
   Nor does the app around it: APP_FILES. An effect and a change name no eye either, as they are for every pack.

Nor do the three look a word up in the lists of the build, with kind_of() or tags_of(): that number is wrong as soon as a
pack is taken from a file. An effect and a change say the word in their description.

What an eye is, the engine learns from the pack, as numbers: engine/model/words.h.
It needs nothing but Python, and compiles nothing.
"""

from pathlib import Path
import posixpath
import re
import sys
import unicodedata

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT / "main/apps/app_eyes"
SHELVES = ("styles", "characters", "effects", "changes")
SEAMS = ("engine/view/fast_memory.h", "engine/view/part_times.h")
# What no file of the engine says, in any case and as a part of a longer word too: the kinds of the eyes of one series, its
# clans and people, and what stands for them. Whoever draws eyes of another series adds the words of that one.
WORDS = ("tomoe", "mangek", "eternal", "rinne", "sharingan", "byakugan", "tenseigan", "jogan", "jougan",
         "senringan", "amaterasu", "kamui", "susanoo", "tsukuyomi", "izanagi", "uchiha", "hyuga", "hyuuga", "otsutsuki",
         "uzumaki", "itachi", "sasuke", "sarada", "fugaku", "shisui", "obito", "kakashi", "naori", "nanashi", "indra",
         "izuna", "madara", "nagato", "momoshiki", "urashiki", "kaguya", "naruto", "boruto", "kyuubi", "orochimaru",
         "brother", "last eyes")
# Names that are parts of other words, as whole words only.
SHORT_WORDS = ("shin", "naka", "rai", "baru")
APP_FILES = ("app_eyes.cpp", "app_eyes.h", "partner.h", "profile.h", "soak.h", "by_itself.h")
SAID = re.compile("|".join(WORDS) + r"|(?<![a-z])(?:" + "|".join(SHORT_WORDS) + ")(?![a-z])", re.IGNORECASE)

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


def said(text):
    """What a file says of one series, comments and all: (line, what)."""
    for number, line in enumerate(text.split("\n"), 1):
        for word in SAID.finditer(line):
            yield number, f'it says "{word[0].strip()}", and it is for the eyes of every series'
        for letter in line:
            if letter.isalpha() and not unicodedata.name(letter, "").startswith("LATIN"):
                yield number, f"{letter} is no Latin letter: it may be the name of an eye"
                break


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
    files += [file for file in APP_FILES if (APP / file).is_file()]
    if not any(file.startswith("engine/") for file in files):
        sys.exit("There is no engine/.")
    for file in files:
        text = (APP / file).read_text(encoding="utf-8")
        code = code_of(text)
        lines = code.split("\n")
        named = {eye: number for number, line in enumerate(lines, 1) if not line.lstrip().startswith("#include")
                 for eye, names in drawn.items() if names.search(line)}
        wrong += [f"{file}:{named[eye]}: it names the eye {eye}: only a pack does that" for eye in sorted(named)]
        if file != "engine/model/words.h":
            wrong += [f"{file}:{number}: {match[0]}() is the number in the pack of the build: an effect and a change say the word"
                      for number, line in enumerate(lines, 1) if (match := re.search(r"\b(kind_of|tags_of)\b", line))]
        if file.startswith("engine/") or file in APP_FILES:
            wrong += [f"{file}:{number}: {what}" for number, what in said(text)]
        if not file.startswith("engine/"):
            continue
        wrong += [f"{file}:{number}: {what}" for number, what in includes(file, code)]
    if gone := [file for file in (*SEAMS, *APP_FILES) if file not in files]:
        wrong.append(f"This test knows files that are not there: {', '.join(gone)}")
    for line in wrong:
        print(line)
    print(f"{len(files)} files, {len(drawn)} eyes: {f'{len(wrong)} things are wrong' if wrong else 'the engine knows nothing of the content'}")
    return 1 if wrong else 0


if __name__ == "__main__":
    sys.exit(main())
