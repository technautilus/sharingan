#!/usr/bin/env python3
"""Rewrites drawings of eyes from before a pack had words of its own: level="Mangekyo" becomes kind="mangekyo".

    python3 tools/eyes/words_for_levels.py                  every eye in patterns/, and those of the tests
    python3 tools/eyes/words_for_levels.py <file.py> ...    only these

An eye of the last level also gets white=False, and the four eyes that an effect or a change knew by their names get their
tag. A file without a `level` stays as it is, so the tool can be run as often as one likes. On a branch with drawings
in the old form, run it before the merge and commit what it did: then only lines that both sides changed are in
conflict. The table packs/eye_designs.cpp is written anew by bake_eyes.py after the merge. An effect or a test of that
branch that asks for a `Level` is changed by hand: an effect gets a tag. It needs nothing but Python.
"""

from pathlib import Path
import re
import sys

HERE = Path(__file__).resolve().parent
FOLDERS = [HERE / "patterns", *sorted((HERE.parents[1] / "tests/packs").glob("*/patterns"))]
TAGS = {"itachi": "bleeds", "sasuke": "bleeds", "sasuke_eternal": "bleeds", "obito_kakashi": "kamui"}
LEVEL = re.compile(r"""^(?P<before>[^\n#]*?)\blevel=(["'])(?P<level>Tomoe|Mangekyo|Eternal|Rinnegan)\2(?P<comma>,?)""",
                   re.MULTILINE)


def rewritten(text, file):
    """The text of a drawing with its level in the new words. `file` is its name without .py."""
    def words(match):
        before, level = match["before"], match["level"]
        said = [f'kind="{level.lower()}"']
        if level == "Rinnegan":
            said.append("white=False")
        if file in TAGS:
            said.append(f'tags=["{TAGS[file]}"]')
        # In a line of its own each of them gets one too, and else they stand in that line.
        between = ",\n" + before if before.isspace() else ", "
        return before + between.join(said) + match["comma"]
    return LEVEL.sub(words, text)


def main():
    files = [Path(name) for name in sys.argv[1:]] or [file for folder in FOLDERS for file in sorted(folder.glob("*.py"))]
    changed = 0
    for file in files:
        old = file.read_text(encoding="utf-8")
        new = rewritten(old, file.stem)
        if new != old:
            file.write_text(new, encoding="utf-8", newline="\n")
            changed += 1
    print(changed, "of", len(files), "drawings rewritten")


if __name__ == "__main__":
    main()
