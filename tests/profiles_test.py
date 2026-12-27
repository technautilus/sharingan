#!/usr/bin/env python3
"""Says which eyes of the packs have a profile on the page of their pack, and what is missing in it.

    python3 tests/profiles_test.py              every pack
    python3 tests/profiles_test.py chainsaw     one pack, or several

The profile says who an eye is: main/apps/app_eyes/packs/README.md, "The profile of an eye", has the form. It stands
under a heading that names the eye by its file in backquotes, has every line of the form filled in, and names a source: a
link, a chapter, an episode or a page, or that it is an invention of its maker. Whether the source says so is for a person
to read.

tools/check.py runs it for the packs of its list PROFILED: those that were there before the form get their profiles one
by one.
"""

from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/readme_media"))
import eye_list  # noqa: E402: it knows which eyes a pack names.

FORM = ("Who", "Signature", "Turning", "Habits", "A tap", "A finger", "Shaking", "Effects", "Never", "Not known")
SOURCE = re.compile(r"\]\(https?://|\bchapter \d|\bepisode \d|\bpage \d|\binvention\b", re.IGNORECASE)


def missing(page, eye):
    """What the page of a pack lacks of the profile of an eye."""
    text = re.sub(r"^```.*?^```", "", page, flags=re.S | re.M)  # The form itself is no profile.
    part = re.search(rf"^(#+) [^\n]*`{re.escape(eye)}`[^\n]*\n(.*?)(?=^#|\Z)", text, re.S | re.M)
    if not part:
        return ["no profile"]
    rows = dict(re.findall(r"^\| *([^|\n]+?) *\| *([^\n]*?) *\|$", part[2], re.M))
    lacks = [f"no line '{line}'" for line in FORM if not rows.get(line)]
    sources = part[2].partition("**Sources.**")[2]
    return lacks + ([] if SOURCE.search(sources) else ["no source"])


def main():
    packs = sys.argv[1:] or sorted({file.parent.name for file in eye_list.PACKS.glob("*/pack.h")} - eye_list.NOT_LISTED)
    count = complete = 0
    for pack in packs:
        page = (eye_list.PACKS / pack / "README.md").read_text(encoding="utf-8")
        lacks = {eye: missing(page, eye) for eye in eye_list.order(pack)}
        good = sum(not what for what in lacks.values())
        count, complete = count + len(lacks), complete + good
        print(f"{pack}: {good} of {len(lacks)} eyes have a profile")
        for eye, what in lacks.items():
            if what and what != ["no profile"]:
                print(f"    {eye}: {', '.join(what)}")
    print(f"{complete} of {count} eyes have a profile")
    return 0 if complete == count else 1


if __name__ == "__main__":
    sys.exit(main())
