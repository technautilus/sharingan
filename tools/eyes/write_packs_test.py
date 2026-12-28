#!/usr/bin/env python3
"""A build stops if the file of a pack is older than what it was made from: write_packs.py --fresh. No compiler is asked.

Each case changes a copy of the repository as somebody would who forgets to run the tool.

    python3 tools/eyes/write_packs_test.py
"""

import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
APP = "main/apps/app_eyes"
WATCH = "uchiha"
RUN = "python3 tools/eyes/write_packs.py"


def need(kept, words):
    if not kept:
        sys.exit(f"Not kept: {words}")


def asked(here, pack):
    """What --fresh says of a pack, or nothing if its file is as new as its sources."""
    environment = {**os.environ, "CXX": "there_is_no_compiler", "PATH": ""}
    found = subprocess.run([sys.executable, str(here / "tools/eyes/write_packs.py"), "--fresh", pack], env=environment,
                           capture_output=True, text=True, encoding="utf-8")
    need((found.returncode == 0) == (not found.stderr), f"--fresh ends as it speaks: {found.stderr}")
    return found.stderr


def main():
    with tempfile.TemporaryDirectory() as folder:
        here = Path(folder) / "irisling"
        for part in (APP, "tools/eyes"):
            shutil.copytree(ROOT / part, here / part, ignore=shutil.ignore_patterns("__pycache__"))
        packs = sorted(file.parent.name for file in (here / APP / "packs").glob("*/pack.h"))
        need(len(packs) > 1, "there are packs")
        for pack in packs:
            need(not (says := asked(here, pack)), f"the repository has the file of {pack} as its sources give it. {says}")

        def with_change(file, old, new, pack, finds):
            """This pack, while a file is another one. `finds` is what the sentence names, or None if nothing stops."""
            path = here / APP / file
            before = path.read_text(encoding="utf-8")
            need(old in before, f"{file} has {old!r}: this test has to follow")
            path.write_text(before.replace(old, new, 1), encoding="utf-8")
            says = asked(here, pack)
            path.write_text(before, encoding="utf-8")
            if finds is None:
                need(not says, f"{new!r} in {file} is nothing to {pack}, and it says: {says}")
            else:
                need(finds in says and f"{RUN} {pack}" in says, f"{new!r} in {file} stops {pack} and is named: {says}")

        # What it is made from: each kind once.
        with_change("packs/kimetsu/pack.h", "EYES_CHANGES Kindle, Dilate", "EYES_CHANGES Dilate, Kindle", "kimetsu", "packs/kimetsu/pack.h")
        with_change("packs/left_out.h", "low, middle", "lower, middle", "kimetsu", "packs/left_out.h")
        with_change("styles/muzan.h", "inline constexpr", "inline constexpr float IrisTall = 1.1f; inline constexpr", "kimetsu", "styles/muzan.h")
        with_change("characters/itachi.h", "inline constexpr", "inline constexpr float TapLook = 0.5f; inline constexpr", WATCH,
                    "characters/itachi.h")
        with_change("effects/ring_push.h", "0.", "1.", WATCH, "effects/ring_push.h")
        with_change("changes/kindle.h", "0.", "1.", "kimetsu", "changes/kindle.h")
        with_change("engine/kinds/style.h", "0.42f", "0.43f", "kimetsu", "engine/kinds/style.h")
        with_change("engine/kinds/habits.h", "0.5f", "0.6f", "kimetsu", "engine/kinds/habits.h")
        with_change("engine/model/feel.h", "9.6f", "9.7f", "kimetsu", "engine/model/feel.h")
        with_change("packs/kimetsu/README.md", "# kimetsu: ", "# kimetsu: Another ", "kimetsu", "its title")
        # The outline of one eye may be that of others too.
        with_change("packs/eye_designs.cpp", "one_tomoe_P0[] = {1489", "one_tomoe_P0[] = {1490", WATCH,
                    "the drawing of one_tomoe, the drawing of two_tomoe, the drawing of three_tomoe")
        with_change("packs/eye_designs.cpp", "one_tomoe_P0[] = {1489", "one_tomoe_P0[] = {1490", "kimetsu", None)
        # What changes no byte.
        with_change("styles/muzan.h", "#pragma once", "#pragma once\n// A word.\n/* And\nmore. */\n", "kimetsu", None)
        with_change("styles/muzan.h", " = ", "   =\n    ", "kimetsu", None)
        with_change("styles/muzan.h", "inline constexpr", "inline constexpr float IrisTall = 1.1f; inline constexpr", WATCH, None)
        with_change("engine/model/life.h", "namespace eyes {", "namespace eyes { inline int other;", WATCH, None)

        # Half of a merge, and a list that nobody has written.
        file, sums = (here / APP / "packs/kimetsu" / name for name in ("pack.bin", "pack.sources"))
        bytes_before, sums_before = file.read_bytes(), sums.read_bytes()
        file.write_bytes(bytes_before[:-4] + b"\0\0\0\1")
        need("were not written together" in asked(here, "kimetsu"), "the file of one side and the list of the other")
        file.write_bytes(bytes_before)
        sums.unlink()
        need("has no pack.sources" in asked(here, "kimetsu"), "a pack without its list")
        sums.write_bytes(sums_before.replace(b"\n", b"\r\n"))
        need(not asked(here, "kimetsu"), "the ends of the lines are nothing")
        sums.write_bytes(sums_before)

        # And a build does ask, each time that it runs: also one that has everything already.
        if not shutil.which("cmake"):
            return print("a file that is older than its sources is found, by its name. No CMake: a build was not tried")
        (here / "CMakeLists.txt").write_text(f"""cmake_minimum_required(VERSION 3.16)
project(asks NONE)
include({APP}/choice.cmake)
eyes_pack_file(file kimetsu)
eyes_pack_source("${{CMAKE_CURRENT_BINARY_DIR}}/eyes.cpp" "${{file}}")
add_custom_target(eyes ALL DEPENDS "${{CMAKE_CURRENT_BINARY_DIR}}/eyes.cpp")
""", encoding="utf-8")
        python = f"-DEYES_PYTHON={sys.executable}"
        subprocess.run(["cmake", "-S", here, "-B", here / "out", python], check=True, stdout=subprocess.DEVNULL)

        def built():
            return subprocess.run(["cmake", "--build", here / "out"], stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                  text=True, encoding="utf-8")

        first = built()
        need(first.returncode == 0, f"a build with a file that is new enough goes on: {first.stdout}")
        style = here / APP / "styles/muzan.h"
        style.write_text(style.read_text(encoding="utf-8") + "\ninline constexpr int Other = 1;\n", encoding="utf-8")
        then = built()
        need(then.returncode != 0 and "older than what it is made from: styles/muzan.h" in then.stdout and
             f"{RUN} kimetsu" in then.stdout, f"a build with an older file stops and says what to run: {then.stdout}")
    print("a file that is older than its sources is found, by its name, and the build stops")


if __name__ == "__main__":
    main()
