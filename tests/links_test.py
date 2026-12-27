#!/usr/bin/env python3
"""Looks whether every link between the pages of the repository leads somewhere: to a file, a folder or a heading.

    python3 tests/links_test.py

It asks no address of the internet. It needs Python and git.
"""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]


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
    return 1 if wrong or not count else 0


if __name__ == "__main__":
    sys.exit(main())
