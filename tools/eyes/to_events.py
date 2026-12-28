#!/usr/bin/env python3
"""Rewrites a character that still says OnShake, AfterShake, OnFinger, Effects, Gestures and the like, each in a line of
its own, into one table: Events (main/apps/app_eyes/engine/kinds/events.h).

    python3 tools/eyes/to_events.py main/apps/app_eyes/characters/mine.h ...

The table takes the place of the line OnShake, or of the first of these lines. A comment behind a line stays with its
row. A comment that stands above a line goes with it if no other line is below. Read the file afterwards. It needs only
Python.
"""

from pathlib import Path
import re
import sys
import textwrap

ROWS = ("Rest", "Tap", "Finger", "AfterFinger", "ShakeLight", "AfterShakeLight", "ShakeHard", "AfterShakeHard")
OLD = {"OnShake": "ShakeLight", "OnShakeHard": "ShakeHard", "AfterShake": "AfterShakeLight",
       "AfterShakeHard": "AfterShakeHard", "OnFinger": "Finger"}
LINE = re.compile(r"^inline constexpr [\w:]+ (OnShake|OnShakeHard|AfterShake|AfterShakeHard|OnFinger|FingerBlinks|"
                  r"FingerCasts|Effects|Gestures)(?:\[\])?\s*=\s*([^;]*);[ \t]*(//.*(?:\n[ \t]+//.*)*)?\n", re.M)


def rewritten(text):
    """The file with the table, or None if it has none of the old lines."""
    found = list(LINE.finditer(text))
    if not found:
        return None
    said = {one[1]: re.sub(r"\s+", " ", one[2]) for one in found}
    notes = {one[1]: [re.sub(r"^\s*//\s?", "", line) for line in (one[3] or "").splitlines()] for one in found}
    rows, above, gone = {}, {}, set()
    place = next((one for one in found if one[1] == "OnShake"), found[0])

    # A comment above lines that all go, with nothing of the file below it.
    for one in found:
        before = re.search(r"\n\n((?://.*\n)+)$", text[:one.start()])
        after = LINE.sub("", text[one.start():])
        if before and (after.startswith("\n") or after.startswith("}")):
            run = text[one.start():one.start() + text[one.start():].index("\n\n") + 1]
            if place[0] in run:
                continue
            above[one[1]] = " ".join(line[2:].strip() for line in before[1].splitlines())
            gone.add(before[1])

    def row(event, does, effects="", of=()):
        rows[event] = (does, effects, [line for name in of for line in notes.get(name, [])],
                       " ".join(above[name] for name in of if name in above))

    for name, event in OLD.items():
        if name in said:
            does = said[name].split("::")[-1]
            row(event, "AsLight" if does == "AsWeak" else does, of=(name,))
    if "FingerBlinks" in said or "FingerCasts" in said:
        yes = {name for name in ("FingerBlinks", "FingerCasts") if said.get(name) in ("1", "true")}
        does = "Power" if "FingerCasts" in yes else "Blink" if yes else "Nothing"
        row("AfterFinger", does, of=("FingerBlinks", "FingerCasts"))
    effects = re.sub(r"\{ ", "{", said.get("Effects", ""))
    if effects:
        row("Tap", *(("Look",) if effects == '{{"none"}}' else ("Power", effects)), of=("Effects",))
    # After shaking the power is the first effect of the tap.
    first = re.match(r'\{\{(?:\.effect = )?"(\w+)"', effects)
    for event in ("AfterShakeLight", "AfterShakeHard"):
        if event in rows and rows[event][0] == "Power" and first and first[1] not in ("every", "none"):
            rows[event] = ("Power", '{{"%s"}}' % first[1], *rows[event][2:])
    gestures = said.get("Gestures", "")
    if gestures:
        often = re.search(r"\bGestureOf\s*=\s*(\d+)", text)
        shaken = next((event for event in ROWS if event in rows and rows[event][0] == "Gesture"), None)
        if gestures == '{{"none"}}':
            row("Rest", "Nothing", of=("Gestures",))
        elif shaken and not (often and int(often[1])):
            rows[shaken] = ("Gesture", gestures, rows[shaken][2] + notes["Gestures"],
                            f"{rows[shaken][3]} {above.get('Gestures', '')}".strip())
        else:
            row("Rest", "Gesture", gestures, of=("Gestures",))

    events = [event for event in ROWS if event in rows]
    wide = max(len(event) for event in events) + 1
    cells = [f"    {{On::{event + ',':<{wide}} Does::{rows[event][0]}" + (f", {rows[event][1]}" if rows[event][1] else "")
             + "}," for event in events]
    end = max((len(cell) for cell, event in zip(cells, events) if rows[event][2]), default=0)
    table = "// clang-format off\ninline constexpr Event Events[] = {\n"
    for cell, event in zip(cells, events):
        note = rows[event][2]
        table += "".join(f"    // {line}\n" for line in textwrap.wrap(rows[event][3], 113))
        table += cell + (f"{'':<{max(end - len(cell), 0)}}  // {note[0]}" if note else "") + "\n"
        table += "".join(f"{'':<{max(end, len(cell))}}  // {line}\n" for line in note[1:])
    table += "};\n// clang-format on\n"

    parts, last = [], 0
    for one in found:
        parts += [text[last:one.start()], table if one is place else ""]
        last = one.end()
    new = "".join(parts) + text[last:]
    for comment in gone:
        new = new.replace("\n" + comment, "", 1)
    return new


def main():
    for name in sys.argv[1:] or sys.exit(__doc__):
        path = Path(name)
        new = rewritten(path.read_text(encoding="utf-8"))
        if new is not None:
            path.write_text(new, encoding="utf-8")
            print(f"{path}: rewritten")


main()
