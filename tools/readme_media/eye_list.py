#!/usr/bin/env python3
"""The list of all eyes in the README of each language. It is made from the packs, and nobody writes it by hand:

    python3 tools/readme_media/make_media.py list      makes the pictures of the list, and writes it into them all
    python3 tools/readme_media/eye_list.py --check     writes nothing, and says whether the list is what the packs say

Which eyes a pack has, and in which order, is its line EYES_ORDER. What they are called stands on the page of the pack,
in the table under "In the list of the README": the first line has the series in English, in Chinese and in Japanese, the
line "The pack" the name of the pack, and each other line an eye. The Chinese and the Japanese name may be left out: the
English one stands for it. An eye without a line there is listed all the same, by the name of its file and the name in its
drawing. The list calls a pack by its folder, which is its name for a build; the living page shows its name.

The check needs nothing but Python. The pictures need what make_media.py needs, which calls this.
"""

from dataclasses import dataclass
import html
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
PACKS = ROOT / "main/apps/app_eyes/packs"
PATTERNS = ROOT / "tools/eyes/patterns"
PICTURES = "docs/images/eyes"
COMMAND = "python3 tools/readme_media/make_media.py list"
WATCH = "uchiha"  # The pack of the watch as it comes: what a pack leaves out is as there. It is the first of the list.
LANGUAGES = ("English", "Chinese", "Japanese")  # The columns of the table, after the eye.
PAGES = {  # Each page with the list: the column of its language, what is between two names, and the words of a picture.
    "README.md": (0, ", ", "The eyes of the pack {}"),
    "README.zh-CN.md": (1, "、", "{} 包里的眼睛"),
    "README.ja.md": (2, "、", "パック {} の目"),
}
NOT_LISTED = {"example"}  # It is there to be copied, and its eye is nobody's.
HEADING = "In the list of the README"
THE_PACK = "The pack"  # The line of the table with the name of the pack. An eye has the name of its file there.
BEGIN = f"<!-- The list of the eyes, made by `{COMMAND}`: do not change it here. -->"
END = "<!-- The end of the list. -->"

# A picture has the eyes of a pack in a row. Those of a large pack stand in rows of nine, without their lids: at that
# size a lid would leave nothing of the pattern. All is drawn twice as large as the page shows it.
IN_A_ROW = 9
SIDE, SMALL_SIDE, GAP = 116, 72, 12


@dataclass
class Eye:
    file: str
    names: tuple  # In each of LANGUAGES.


@dataclass
class Pack:
    name: str
    called: tuple  # In each of LANGUAGES, as the series and the names of the eyes.
    series: tuple
    eyes: list
    nameless: list  # The files of the eyes for which the page of the pack has no line.
    english: dict  # For a language: what the page of the pack says only in English. The series is the first line's.

    @property
    def is_large(self):
        return len(self.eyes) > IN_A_ROW

    @property
    def picture(self):
        return f"{PICTURES}/{self.name}.png"

    @property
    def size(self):
        """Of its picture, in pixels."""
        side, count = SMALL_SIDE if self.is_large else SIDE, len(self.eyes)
        columns, rows = min(count, IN_A_ROW), -(-count // IN_A_ROW)
        return columns * (side + GAP) - GAP, rows * (side + GAP) - GAP


def order(pack):
    """The files of the eyes that a pack names."""
    for name in (pack, WATCH):
        lines = (PACKS / name / "pack.h").read_text(encoding="utf-8").replace("\\\n", " ")
        if found := re.search(r"^#define\s+EYES_ORDER\s+(.*?)\s*(?://.*)?$", lines, re.MULTILINE):
            return [file.strip() for file in found[1].split(",")]
    sys.exit(f"packs/{WATCH}/pack.h has no line EYES_ORDER")


def in_all(names):
    """The names in each language, and the English one where there is none."""
    return tuple(name or names[0] for name in names)


def read_pack(name):
    page = PACKS / name / "README.md"
    text = page.read_text(encoding="utf-8") if page.is_file() else ""
    part = re.search(rf"^## {HEADING}\n(.*?)(?=^## |\Z)", text, re.MULTILINE | re.DOTALL)
    rows = [[cell.strip() for cell in row.strip().strip("|").split("|")]
            for row in (part[1].splitlines() if part else ()) if row.startswith("|")]
    if wrong := [row for row in rows if not 2 <= len(row) <= 1 + len(LANGUAGES) or not all(row[:2])]:
        sys.exit(f"packs/{name}/README.md, {HEADING}: each line has the eye, its English name, and its Chinese and its "
                 f"Japanese one if there are any, and not {wrong[0]}")
    rows = [row + [""] * (1 + len(LANGUAGES) - len(row)) for row in rows]
    heading = re.match(rf"# {re.escape(name)}: ([^,\n]+)", text)
    none = [""] * (len(LANGUAGES) - 1)
    first = ["the series", *(rows[0][1:] if rows else [heading[1] if heading else name, *none])]
    # Without its line a pack has the name of its folder.
    its = next((row for row in rows[2:] if row[0] == THE_PACK), [THE_PACK, name.replace("_", " ").capitalize(), *none])
    of_eyes = [[row[0].strip("`"), *row[1:]] for row in rows[2:] if row[0] != THE_PACK]
    english = {language: [row[0] for row in (first, its, *of_eyes) if not row[column]]
               for column, language in enumerate(LANGUAGES, 1)}
    names = {row[0]: in_all(row[1:]) for row in of_eyes}
    eyes, nameless = [], []
    for file in order(name):
        if file not in names:
            drawing = (PATTERNS / f"{file}.py").read_text(encoding="utf-8")
            called = re.search(r'\bname="([^"]+)"', drawing)
            names[file] = in_all([file.replace("_", " ").title(), called[1] if called else "", ""])
            nameless.append(file)
        eyes.append(Eye(file, names[file]))
    if gone := names.keys() - {eye.file for eye in eyes}:
        sys.exit(f"packs/{name}/README.md, {HEADING}: the pack has no eye {', '.join(sorted(gone))}")
    return Pack(name, in_all(its[1:]), in_all(first[1:]), eyes, nameless, english)


def read_packs():
    """All packs of the list: the watch as it comes, the others of its series, and then series by series."""
    names = {file.parent.name for file in PACKS.glob("*/pack.h")} - NOT_LISTED
    packs = [read_pack(name) for name in names]
    first = next(pack for pack in packs if pack.name == WATCH).series[0]
    return sorted(packs, key=lambda pack: (pack.name != WATCH, pack.series[0] != first, pack.series[0], pack.name))


def row(pack, wide, language, between, words):
    """A pack in the list: the series with a link to the pack, its picture, and the names of its eyes."""
    names = between.join(eye.names[language] for eye in pack.eyes)
    page = f"main/apps/app_eyes/packs/{pack.name}/README.md"
    return f"""  <tr>
    <td><b>{html.escape(pack.series[language], False)}</b><br><a href="{page}">{pack.name}</a></td>
    <td width="{wide}"><img src="{pack.picture}" width="{pack.size[0] // 2}" alt="{words.format(pack.name)}"></td>
    <td>{html.escape(names, False)}</td>
  </tr>
"""


def pages(packs):
    """All pages with the list: (the file, as it is, as it should be)."""
    for name, page in PAGES.items():
        file = ROOT / name
        text = file.read_text(encoding="utf-8")
        if text.count(BEGIN) != 1 or text.count(END) != 1 or text.index(BEGIN) > text.index(END):
            sys.exit(f"{name} needs these two lines, with the list between them:\n{BEGIN}\n{END}")
        # The names would squeeze the pictures, if this column did not say how wide it is.
        wide = max(pack.size[0] for pack in packs) // 2 + 28
        table = "".join(row(pack, wide, *page) for pack in packs)
        yield file, text, (text[: text.index(BEGIN)] + f"{BEGIN}\n<table>\n{table}</table>\n" + text[text.index(END) :])


def write(packs):
    for file, _, text in pages(packs):
        file.write_text(text, encoding="utf-8")
    print(f"The READMEs list {sum(len(pack.eyes) for pack in packs)} eyes in {len(packs)} packs")
    for pack in packs:
        if pack.nameless:
            called = ", ".join("/".join(eye.names) for eye in pack.eyes if eye.file in pack.nameless)
            print(f"packs/{pack.name}/README.md does not say what to call {', '.join(pack.nameless)}. The list has now: "
                  f"{called}, of {'/'.join(pack.series)}. To change that, give them a line under '{HEADING}', as the "
                  "page of the pack example has it, and run this again.")
        for language, lines in pack.english.items():
            if lines:
                print(f"packs/{pack.name}/README.md has no {language} name for {', '.join(lines)}: the English one stands "
                      "for it.")


def label(pack):
    """What the picture of a pack says of itself, as a part of the PNG file: the eyes that it shows."""
    return ", ".join(eye.file for eye in pack.eyes)


def label_of(file):
    """What a picture says of itself."""
    data, at = file.read_bytes(), 8
    while at < len(data):  # Each part: its length, its kind, what is in it, and a sum.
        size, kind = int.from_bytes(data[at : at + 4], "big"), data[at + 4 : at + 8]
        if kind == b"tEXt" and data[at + 8 :].startswith(b"eyes\0"):
            return data[at + 13 : at + 8 + size].decode("latin-1")
        at += size + 12
    return ""


def check(packs):
    """What is wrong with the list, as lines of text."""
    for file, now, wanted in pages(packs):
        rows = [set(re.findall(r"  <tr>\n.*?  </tr>\n", text[text.index(BEGIN) : text.index(END)], re.DOTALL))
                for text in (now, wanted)]
        for which, says in ((rows[1] - rows[0], "does not list, or not as the pack says now"),
                            (rows[0] - rows[1], "lists, but no pack says it")):
            for line in sorted(which):
                pack = re.search(r"packs/(\w+)/README", line)
                eyes = re.findall(r"<td>(.*?)</td>", line)
                yield f"{file.name} {says}: {pack[1] if pack else 'a line'}: {eyes[-1] if eyes else line}"
        if now != wanted and rows[0] == rows[1]:
            yield f"{file.name}: the packs of the list are in another order, or something else stands between them"
    for pack in packs:
        file = ROOT / pack.picture
        if not file.is_file():
            yield f"There is no {pack.picture}"
        elif label_of(file) != label(pack):
            yield f"{pack.picture} does not show the eyes that the pack has now"
    known = {pack.picture for pack in packs}
    for file in sorted((ROOT / PICTURES).glob("*.png")):
        if file.relative_to(ROOT).as_posix() not in known:
            yield f"{file.relative_to(ROOT).as_posix()} belongs to no pack"


def main():
    if sys.argv[1:] != ["--check"]:
        sys.exit(__doc__)
    packs = read_packs()
    if wrong := list(check(packs)):
        sys.exit("\n".join(wrong) + f"\nThe list is made from the packs. Run: {COMMAND}")
    print(f"The READMEs list {sum(len(pack.eyes) for pack in packs)} eyes in {len(packs)} packs, as the packs have them")


if __name__ == "__main__":
    main()
