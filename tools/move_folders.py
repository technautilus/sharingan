#!/usr/bin/env python3
"""Moves the files of the app with the eye into its three places, and changes every path that names one of them:

    the front end   app_eyes.cpp, app_eyes.h, partner.h, profile.h, soak.h: they stay where they are
    engine/         model/, view/ and play/, and in kinds/ the types of the parts: effect.h, change.h, character.h, ...
    the content     the shelves styles/, characters/, effects/ and changes/, and packs/ with the table of the eyes

    python3 tools/move_folders.py            in a tree without changes: moves and rewrites, and commits nothing
    python3 tools/move_folders.py <folder>   the same in another copy of the repository

It can be run again at any time: what has moved stays, and a new file in an old folder follows the others. So a branch
that began before the move gets across it without a conflict from it. MOVE is the commit of the move on main:

    git merge MOVE^                          main as it was just before the move; what conflicts here is of your work
    python3 tools/move_folders.py && git commit -am "Eyes: the folders of this branch, as on main"
    git merge -s ours MOVE                   the move of main is what the script has just done here: nothing to take
    git merge main                           and what came after it, as always

It is deleted when every branch is across.
"""

from pathlib import Path, PurePosixPath
import posixpath
import re
import subprocess
import sys

APP = "main/apps/app_eyes"
# What an #include may begin at, beside the folder of the file: the include folders of the builds.
ROOTS = ("main", APP)
SHELVES = ("styles", "characters", "effects", "changes")
TABLE = "eye_designs.cpp"
# The types of the parts, which the engine reads, and what a style is made with. style.h and habits.h are not on main
# yet: they are the tables of the numbers of a style and of a character, and come with a look for each eye.
KINDS = {"effects/effect.h", "changes/change.h", "characters/character.h", "characters/habits.h",
         "styles/outline.h", "styles/mirror.h", "styles/style.h"}
TEXTS = {".h", ".cpp", ".cmake", ".txt", ".py", ".md", ".yml", ".js", ".mjs", ".html", ".css"}
LEAVE = ("web/esptool-js/", "tools/move_folders.py")


def moved(path):
    """Where a file of the app lies after the move. Both paths are from the folder of the app."""
    folder, _, name = path.partition("/")
    if path == f"model/{TABLE}":
        return f"packs/{TABLE}"
    if folder in ("model", "view"):
        return f"engine/{path}"
    return f"engine/kinds/{name}" if path in KINDS else path


def now(path):
    """The same for a path from the top of the repository."""
    return f"{APP}/{moved(path[len(APP) + 1:])}" if path.startswith(APP + "/") else path


def before(path):
    """Where a file lay before the move."""
    inside = path[len(APP) + 1:] if path.startswith(APP + "/") else ""
    if inside == f"packs/{TABLE}":
        return f"{APP}/model/{TABLE}"
    if inside.startswith(("engine/model/", "engine/view/")):
        return f"{APP}/{inside[len('engine/'):]}"
    for kind in KINDS:
        if inside == moved(kind):
            return f"{APP}/{kind}"
    return path


class Tree:
    def __init__(self, root):
        self.root = root
        self.changed = []
        self.unsure = []

    def git(self, *command):
        return subprocess.run(["git", "-C", str(self.root), *command], check=True, stdout=subprocess.PIPE,
                              encoding="utf-8").stdout

    def files(self):
        return [file for file in self.git("ls-files", "-z").split("\0") if file]

    def there(self, path):
        return not path.startswith("..") and (self.root / path).exists()

    def move(self):
        count = 0
        for file in self.files():
            if now(file) != file:
                (self.root / now(file)).parent.mkdir(parents=True, exist_ok=True)
                self.git("mv", file, now(file))
                count += 1
        return count

    def find(self, path, bases):
        """What a path of an #include or of a link means: the file as it lies now, and the folder that the path is
        written from. `bases` are pairs: a folder that it may have been written from, and the one it is written from
        now."""
        for base, here in bases:
            target = posixpath.normpath(posixpath.join(base, path))
            for place in (target, now(target)):
                if self.there(place):
                    return place, here
        return None, None

    def includes(self, file, text):
        """Every #include of a file."""
        folder, old = posixpath.dirname(file), posixpath.dirname(before(file))
        # The table of the eyes of a test is compiled as if it lay beside that of the watch.
        if posixpath.basename(file) == TABLE and file.startswith("tests/"):
            folder, old = f"{APP}/packs", f"{APP}/model"
        bases = [(folder, folder), (old, folder)] + [(root, root) for root in ROOTS]
        engine = file.startswith(f"{APP}/engine/")

        def one(match):
            begin, path, end = match["begin"], match["path"], match["end"]
            target, here = self.find(path, bases)
            if target is None:
                return match[0]
            shelf, _, name = target[len(APP) + 1:].partition("/")
            if engine and shelf in SHELVES and name == f"{shelf}.h":
                # The engine reaches the list of a shelf as it reaches the parts that a pack names: through choice.h.
                door = "" if re.search(r'^#include "[./]*choice\.h"', text, re.MULTILINE) else \
                    f'#include "{posixpath.relpath(f"{APP}/choice.h", folder)}"\n'
                return f"{door}#include EYES_FILE({posixpath.relpath(f'{APP}/{shelf}', folder)}, {shelf})"
            return f"{begin}{posixpath.relpath(target, here)}{end}"

        def macro(match):
            for base in (folder, old):
                target = posixpath.normpath(posixpath.join(base, match["path"]))
                if self.there(target):
                    return f"{match['begin']}{posixpath.relpath(target, folder)}{match['end']}"
            return match[0]

        text = re.sub(r'^(?P<begin>[ \t]*#include[ \t]+["<])(?P<path>[^">\n]+)(?P<end>[">])', one, text,
                      flags=re.MULTILINE)
        return re.sub(r"^(?P<begin>[ \t]*#include[ \t]+EYES_FILE\()(?P<path>[^,\n]+)(?P<end>,)", macro, text,
                      flags=re.MULTILINE)

    def links(self, file, text):
        """Every link of a page to a file of the repository."""
        folder, old = posixpath.dirname(file), posixpath.dirname(before(file))

        def one(match):
            path, mark, place = match["path"].partition("#")
            if not path or "://" in path or path.startswith("mailto:"):
                return match[0]
            target, _ = self.find(path, [(folder, folder), (old, folder)])
            if target is None:
                self.unsure.append(f"{file}: the link {path}")
                return match[0]
            written = posixpath.relpath(target, folder or ".") + ("/" if path.endswith("/") else "")
            return f"{match['begin']}{written}{mark}{place}{match['end']}"

        text = re.sub(r"(?P<begin>\]\()(?P<path>[^)\s]+)(?P<end>[)\s])", one, text)
        return re.sub(r'(?P<begin>\b(?:src|href)=")(?P<path>[^"]+)(?P<end>")', one, text)

    @staticmethod
    def mentions(text):
        """Every other place that names a file or a folder of the app: comments, texts, the lists of the builds."""
        def one(match):
            start, path = match["start"], match["path"]
            if start and not start.endswith(("app_eyes/", "${eyes}/", "{app}/")):
                return match[0]
            for end in ("", ".cpp", ".h"):  # view/iris is the two files of that name.
                if moved(path + end) != path + end and (end or "." in path):
                    new = moved(path + end)
                    return start + (new[:-len(end)] if end else new)
            return match[0]

        lines = text.split("\n")
        for i, line in enumerate(lines):
            if re.match(r"[ \t]*#include\b", line) or re.search(r"\]\([^)]*\)", line) and "`" not in line:
                continue
            # Not what a link points to: links() has done that.
            parts = re.split(r'(\]\([^)\s]+|\b(?:src|href)="[^"]+")', line)
            for j in range(0, len(parts), 2):
                parts[j] = re.sub(r"(?P<start>(?:[\w.${}<>-]*/)*?)(?P<path>\b(?:model|view|styles|characters|effects|"
                                  r"changes)/\w+(?:\.(?:h|cpp)\b)?)(?![\w/])", one, parts[j])
                # A folder: `view/`, and in the lists of the builds "${eyes}/view/*.cpp" and f"view/{name}.cpp".
                parts[j] = re.sub(r"((?:app_eyes|\$\{eyes\}|\{app\})/)(model|view)(?=[/\"`])", r"\1engine/\2", parts[j])
                parts[j] = re.sub(r"(?<=`)(model|view)/(?=`)", r"engine/\1/", parts[j])
                parts[j] = re.sub(r"(?<=f\")(model|view)(?=/\{)", r"engine/\1", parts[j])
            lines[i] = "".join(parts)
        return "\n".join(lines)

    @staticmethod
    def by_name(file, text):
        """The places that a rule would not find."""
        if file == f"{APP}/choice.cmake":
            # Files that lie on a shelf and are no part of it: those that have moved are not there any more.
            def have(match):
                stay = [name for name in match["names"].split() if name != '""'
                        and moved(f"{match['shelf']}/{name}.h") == f"{match['shelf']}/{name}.h"]
                return f"set({match['shelf']}_have {' '.join(stay) or chr(34) * 2})"
            text = re.sub(r"set\((?P<shelf>\w+)_have(?P<names>[^)]*)\)", have, text)
        elif file == "tools/eyes_preview/engine.cmake":
            text = text.replace('"${eyes}/model/*.cpp" "${eyes}/view/*.cpp"',
                                '"${eyes}/packs/*.cpp" "${eyes}/engine/model/*.cpp" "${eyes}/engine/view/*.cpp"')
        elif file == "tools/eyes_preview/CMakeLists.txt":
            # The table of a test includes what that of the watch includes.
            text = text.replace('PRIVATE "${eyes}/model")', 'PRIVATE "${eyes}/packs")')
        elif file == "tests/eye_faults.py":
            text = text.replace('f"-I{app}/model"', 'f"-I{app}/packs"')
        elif file == "tools/eyes/bake_eyes.py":
            for name in ("eye_design.h", "eye_order.h"):
                text = text.replace(f"'#include \"{name}\"'", f"'#include \"../engine/model/{name}\"'")
        return text

    def rewrite(self):
        for file in self.files():
            if PurePosixPath(file).suffix not in TEXTS or file.startswith(LEAVE):
                continue
            path = self.root / file
            old = path.read_bytes().decode("utf-8")
            text = self.by_name(file, old)
            if file.endswith((".h", ".cpp")):
                text = self.includes(file, text)
            if file.endswith(".md"):
                text = self.links(file, text)
            text = self.mentions(text)
            if text != old:
                path.write_bytes(text.encode("utf-8"))
                self.changed.append(file)


def main():
    if len(sys.argv) > 2 or sys.argv[1:] and sys.argv[1].startswith("-"):
        sys.exit(__doc__)
    tree = Tree(Path(sys.argv[1]).resolve() if sys.argv[1:] else Path(__file__).resolve().parents[1])
    if tree.git("status", "--porcelain", "--untracked-files=no"):
        sys.exit("There are changes that are in no commit. Commit them first: then the move is a commit of its own.")
    count = tree.move()
    tree.rewrite()
    tree.git("add", "--update")
    print(f"{count} files moved, and paths changed in {len(tree.changed)} files.")
    for place in tree.unsure:
        print(f"It leads nowhere, before the move and after it: {place}")
    if stray := [file for file in tree.files() if re.match(f"{APP}/(model|view)/", file)]:
        sys.exit("Still in the old folders: " + ", ".join(stray))
    print("Look at it with: git diff --cached -M --stat")


if __name__ == "__main__":
    main()
