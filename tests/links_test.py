#!/usr/bin/env python3
"""Looks whether every link between the pages of the repository leads somewhere: to a file, a folder or a heading. And
whether every file and folder that AGENTS.md names is there: an agent believes that page, and goes where it says.

    python3 tests/links_test.py

It asks no address of the internet. It needs Python and git.
"""

from pathlib import Path, PurePosixPath
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
AGENTS = "AGENTS.md"
APP = "main/apps/app_eyes/"  # That page names the files of the app from here, too.
MADE = ("build", "components")  # What a build or a tool makes: git does not know it.
FOREIGN = {"idf.py", "esptool.py", "espefuse.py"}  # Tools of ESP-IDF.


def headings(page):
    """The names that GitHub gives to the headings of a page, and those that the page gives itself."""
    text = re.sub(r"^```.*?^```", "", page.read_text(encoding="utf-8"), flags=re.S | re.M)
    names, seen = set(re.findall(r'\b(?:id|name)="([^"]+)"', text)), {}
    for heading in re.findall(r"^#+[ \t]+(.+?)[ \t]*$", text, re.M):
        shown = re.sub(r"\[([^\]]*)\]\([^)]*\)", r"\1", heading)
        name = re.sub(r"[^\w\- ]", "", shown.lower()).replace(" ", "-")
        names.add(f"{name}-{seen[name]}" if name in seen else name)  # The second of the same name has a number.
        seen[name] = seen.get(name, 0) + 1
    return names


def named(text):
    """The files and folders that a page names in code, in a line or in a block: (as written, the path to look for).

    Of packs/<name>/pack.h or tools/eyes/patterns/*.py that is the folder in front of the place that is left open."""
    code = re.findall(r"^[ \t]*```.*?\n(.*?)^[ \t]*```", text, flags=re.S | re.M)
    code += re.findall(r"`([^`\n]+)`", re.sub(r"^[ \t]*```.*?^[ \t]*```", "", text, flags=re.S | re.M))
    for word in re.split(r"[\s,;()]+", "\n".join(code)):
        word = word.strip("\"':")
        if not re.fullmatch(r"[\w.<>*/-]+", word) or word.startswith("-") or word in FOREIGN:
            continue
        if "/" not in word and not re.search(r"\w\.(?:md|py|h|cpp|cmake|txt|json|csv|yml|defaults)$", word):
            continue
        path = re.split(r"[<*]", word)[0]
        if path != word:
            path = path.rpartition("/")[0]
        if path and path.split("/")[0] not in MADE:
            yield word, path.rstrip("/")


def missing(page):
    """What a page names and the repository does not have."""
    files = subprocess.run(["git", "ls-files", "-z", "--cached", "--others", "--exclude-standard"], cwd=ROOT, check=True,
                           stdout=subprocess.PIPE).stdout.decode().split("\0")
    there = {path for file in files if file and (ROOT / file).is_file()
             for path in (file, *map(str, PurePosixPath(file).parents))}
    names = {path.rpartition("/")[2] for path in there}
    count, wrong = 0, []
    for word, path in named((ROOT / page).read_text(encoding="utf-8")):
        count += 1
        # A name without a folder is short for a file that the page has named in full.
        if not (path in there or APP + path in there or "/" not in word and path in names):
            wrong.append(f"{page}: {word} is not there")
    return count, sorted(set(wrong))


def main():
    pages = [ROOT / file for file in subprocess.run(["git", "ls-files", "-z", "*.md"], cwd=ROOT, check=True,
                                                    stdout=subprocess.PIPE).stdout.decode().split("\0")
             if file and not file.startswith("web/esptool-js/") and (ROOT / file).is_file()]
    count, wrong = 0, []
    for page in pages:
        text = re.sub(r"^[ \t]*```.*?^[ \t]*```", "", page.read_text(encoding="utf-8"), flags=re.S | re.M)
        text = re.sub(r"`[^`\n]*`(?!\])", "", text)
        for link in re.findall(r"\]\(([^)\s]+)", text) + re.findall(r'\b(?:src|href)="([^"]+)"', text):
            if re.match(r"[a-z]+:", link):
                continue
            count += 1
            path, _, heading = link.partition("#")
            target = (page.parent / path).resolve() if path else page
            if not target.exists() or heading and target.suffix == ".md" and heading not in headings(target):
                wrong.append(f"{page.relative_to(ROOT)}: {link}")
    print(*wrong, sep="\n", end="\n" if wrong else "")
    print(f"{count} links in {len(pages)} pages, {len(wrong)} lead nowhere")
    paths, gone = missing(AGENTS)
    print(*gone, sep="\n", end="\n" if gone else "")
    print(f"{paths} times {AGENTS} names a file or a folder, {len(gone)} of them are not there")
    return 1 if wrong or gone or not count or not paths else 0


if __name__ == "__main__":
    sys.exit(main())
