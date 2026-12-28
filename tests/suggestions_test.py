#!/usr/bin/env python3
"""Looks whether the guide "What suits whom" (docs/DEVELOPMENT.md) can be believed: every line that it names for a character
exists, and the eyes that it names as examples say these lines, have these effects and give these answers.

    python3 tests/suggestions_test.py

The numbers beside a line are a range to begin in, and an eye may leave it: they are not compared. It needs only Python.
"""

from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT / "main/apps/app_eyes"
PAGE = ROOT / "docs/DEVELOPMENT.md"
LISTS = {"Powers", "Changes", "Never"}
NOBODY = ("", "No eye yet")  # What the last column says where no eye does it.


def code(path):
    """A file without its comments: a line that is only spoken of is not said."""
    return re.sub(r"//.*|/\*.*?\*/", lambda m: "" if m[0].startswith("//") else " ", path.read_text(encoding="utf-8"))


def names():
    """All that a suggestion may name: the numbers of a character and of a style, its lists, answers, effects and
    their channels."""
    number = re.compile(r"number\(\d+, [\w:]+, \w+, (\w+),")
    of_habits = set(number.findall((APP / "engine/kinds/habits.h").read_text(encoding="utf-8")))
    of_styles = set(number.findall((APP / "engine/kinds/style.h").read_text(encoding="utf-8")))
    answers = {f"{kind}::{word}" for kind in ("On", "Does")
               for word in re.findall(r"\b([A-Z]\w*)", re.search(rf"enum class {kind}\b[^{{]*\{{([^}}]*)\}}",
                                                                  code(APP / "engine/kinds/events.h"))[1])}
    effects = {name for path in (APP / "effects").glob("*.h")
               for name in re.findall(r"^(?:struct|class|using|inline constexpr \w+) (\w+)", code(path), re.M)}
    track = re.search(r"enum class Channel[^{]*\{([^}]*)\}", code(APP / "engine/play/track.h"))
    channels = set(re.findall(r"\b([A-Z]\w*)", track[1])) if track else set()
    return of_habits, of_styles, answers, effects, channels


def answered(text):
    """The table of a character, as {event: (answer, what stands beside it)}."""
    return {on: (does, rest) for on, does, rest in re.findall(r"^    \{On::(\w+),\s*Does::(\w+)(.*)$", text, re.M)}


def rows(text):
    """The rows of the tables of the guide: (kind of person, what is seen, the lines, who does it)."""
    part = re.search(r"^### What suits whom$(.*?)^### ", text, re.S | re.M)
    kind = ""
    for line in part[1].splitlines() if part else ():
        if line.startswith("#### "):
            kind = line[5:]
        cells = [cell.strip() for cell in re.split(r"(?<!\\)\|", line)[1:-1]]
        if kind and len(cells) == 3 and cells[0] != "What is seen" and not cells[0].startswith("---"):
            yield kind, *cells


def wrong(row, known):
    """What is not true in a row."""
    kind, seen, lines, who = row
    of_habits, of_styles, answers, effects, channels = known
    where = f'{kind}, "{seen}"'
    asked = re.findall(r"`([A-Z]\w*(?:::\w+)?)`", lines)
    # An event with its answer, and one with some effects of which an eye has one at the least.
    events = re.findall(r"`On::(\w+)`(?: `Does::(\w+)`)?([^,`]*(?:`[A-Z]\w*`(?:, | or )?)*)", lines)
    for name in asked:
        if name not in of_habits | of_styles | LISTS | answers | effects | channels:
            yield f"{where}: nothing is called {name}"
    if who in NOBODY:
        if not who and "Not possible yet" not in lines:
            yield f"{where}: names no eye that does it"
        return
    left_out = set(re.findall(r"\bno `(\w+)`", lines))
    if lines.startswith("Leave out"):
        left_out |= set(asked)
    for eye in re.findall(r"`([^`]+)`", who):
        path = APP / (eye if "/" in eye else f"characters/{eye}.h")
        if not path.is_file():
            yield f"{where}: there is no {path.relative_to(ROOT)}"
            continue
        text = code(path)
        said = set(re.findall(r"^inline constexpr [\w:]+ (\w+)(?:\[\])?\s*=", text, re.M))
        numbers = of_styles if "/" in eye else of_habits | LISTS
        for name in asked:
            if name in numbers and (name in said) == (name in left_out):
                yield f"{where}: {eye} {'says' if name in said else 'does not say'} {name}"
        table = answered(text)
        for on, does, rest in events:
            if on not in table or does and table[on][0] != does:
                yield f"{where}: {eye} does not answer to {on}{' with ' + does if does else ''}"
            shown = [name for name in re.findall(r"`(\w+)`", rest) if name in effects]
            if on in table and shown and not any(f'"{name}"' in table[on][1] for name in shown):
                yield f"{where}: {eye} has none of {', '.join(shown)} for {on}"


def main():
    found, known = list(rows(PAGE.read_text(encoding="utf-8"))), names()
    if len(found) < 50 or not all(known):
        sys.exit("The tables of the guide, or what a character may say, are not found: were they written in another way?")
    faults = [fault for row in found for fault in wrong(row, known)]
    # The test itself: a row with a fault of each kind is refused.
    for fault in (("a name", "`HoldsFrom` 1", "makima"), ("an eye", "`HoldFrom` 1", "`nobody_at_all`"),
                  ("a line", "`BlinkOf` 0", "`makima`"), ("an answer", "`On::ShakeLight` `Does::Dizzy`", "`makima`"),
                  ("an event", "`On::Rest` with `Strike`", "`makima`"), ("an effect", "`On::Tap` with `Strike`", "`makima`"),
                  ("one too many", "no `HoldFrom`", "`makima`"),
                  ("no eye", "`HoldFrom` 1", "")):
        if not list(wrong(("the test", *fault), known)):
            faults.append(f"this test does not find a wrong row: {fault[0]}")
    print(*faults, f"{len(found)} suggestions for characters, {len(faults)} of them not true", sep="\n")
    sys.exit(bool(faults))


if __name__ == "__main__":
    main()
