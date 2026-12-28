#!/usr/bin/env python3
"""Counts what the drawing asks of the processor of the watch, without a watch.

    idf.py -B build/measure -DIDF_TARGET=esp32s3 -DSTOPWATCH_EYES_PROFILE=ON build       # the measuring firmware
    python3 tools/watch_count/count.py build/measure sasuke_eternal Glow                 # an eye, and its power
    python3 tools/watch_count/count.py build/measure sasuke_eternal fight 130 170        # or a fight, and which pictures

It takes the objects of that firmware as the compiler of the watch has made them, and links them with one scene (scene.cpp)
and with the bytes of the pack that is in it. It runs that on a machine that does each instruction as the watch does it (machine.cpp). So it shows two things that
no other test on a computer shows: how many cycles each part of a picture takes, by the names of the PARTS line of the
measuring firmware, and that the code of the watch still draws the same: the number behind "their pixels".

A count is no time. It leaves out the waiting for the flash and the slow memory, and guesses how long a division takes. For
the edges and the pixels of the outlines a watch took up to a fifth more than the count. Beside each instruction
build/watch_count/<firmware>.txt has how often it is done in a picture, and its cycles: there the loops can be read.

It needs a shell in which ESP-IDF is active, and a C++20 compiler of this computer.
"""

import json
import os
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
OUT = ROOT / "build/watch_count"
TOOLS = "xtensa-esp32s3-elf-"
HOOKS = ("_Znwj __divsf3 atan2f ceilf cosf esp_timer_get_time exp2f expf floorf fmodf hypotf logf lroundf memchr memcmp memcpy "
         "memmove memset powf remainderf roundf sinf sqrtf strlen sim_drawn sim_given sim_picture sim_room").split()


def run(*command, **more):
    return subprocess.run([str(part) for part in command], check=True, **more)


def names_of(macro, pack):
    """What the pack of the build names in one of its lists, or what is left to a pack that does not say it."""
    packs = ROOT / "main/apps/app_eyes/packs"
    for file in (packs / pack / "pack.h", packs / "left_out.h"):
        text = file.read_text(encoding="utf-8").replace("\\\n", " ")
        if found := re.search(rf"#define\s+{macro}\b([^\n]*)", text):
            return re.findall(r"\w+", found[1])
    sys.exit(f"No pack has {macro}.")


def main():
    if len(sys.argv) not in (4, 6):
        sys.exit(__doc__)
    if not shutil.which(TOOLS + "g++"):
        sys.exit("The compiler of the watch is not there: it needs a shell where ESP-IDF v5.5.5 is active.")
    firmware, eye, power = Path(sys.argv[1]).resolve(), sys.argv[2], sys.argv[3]
    first, last = (int(word) for word in sys.argv[4:6]) if len(sys.argv) == 6 else (120, 150)
    commands = json.loads((firmware / "compile_commands.json").read_text(encoding="utf-8"))
    engine = [entry for entry in commands if re.search(r"app_eyes/engine/view/", entry["file"])]
    model = next(entry for entry in engine if entry["file"].endswith("eye_screen.cpp"))
    words = shlex.split(model["command"])
    if "-DSTOPWATCH_EYES_PROFILE=1" not in words:
        sys.exit(f"{firmware} is not the measuring firmware: only that has the times of the parts.")
    # The engine does not know its pack: only this file does.
    says = shlex.split(next(entry for entry in commands if entry["file"].endswith("app_eyes/pack_says.cpp"))["command"])
    pack = next((word.split("=", 1)[1] for word in says if word.startswith("-DEYES_PACK=")), "uchiha")
    eyes, effects = names_of("EYES_ORDER", pack), names_of("EYES_EFFECTS", pack)
    if eye not in eyes or power not in [*effects, "fight"]:
        sys.exit(f"The eyes are {', '.join(eyes)}, and the powers {', '.join(effects)}, fight.")

    OUT.mkdir(parents=True, exist_ok=True)
    program, listing = (OUT / f"{firmware.name}.{end}" for end in ("elf", "s"))
    made = []
    words.append(f'-DPOWER="{power if power in effects else ""}"')
    for source in (HERE / "scene.cpp", firmware / "esp-idf/main/eyes_of_the_pack.cpp"):
        made.append(OUT / f"{firmware.name}.{source.stem}.o")
        words[words.index("-o") + 1] = str(made[-1])
        words[words.index("-c") + 1] = str(source)
        run(*words, cwd=model["directory"])
    objects = [firmware / shlex.split(entry["command"])[shlex.split(entry["command"]).index("-o") + 1]
               for entry in engine]
    run(TOOLS + "g++", "-nostartfiles", "-nostdlib", "-Wl,--gc-sections", "-Wl,--no-warn-rwx-segments", "-T", HERE / "scene.ld",
        *(f"-Wl,--defsym={name}={0x43000000 + 16 * i}" for i, name in enumerate(HOOKS)), "-o", program, *made, *objects, "-lgcc")
    with open(listing, "w", encoding="utf-8") as file:
        run(TOOLS + "objdump", "-d", "-C", program, stdout=file)
    machine = OUT / "machine"
    if not machine.exists() or machine.stat().st_mtime < (HERE / "machine.cpp").stat().st_mtime:
        run(os.environ.get("CXX", "c++"), "-std=c++20", "-O2", "-ffp-contract=off", "-o", machine, HERE / "machine.cpp")
    print(f"{firmware.name}, {eye}, {power}: the pictures {first} to {last}. It is asked for its power in picture 90.", flush=True)
    run(machine, program, listing, ",".join(HOOKS), first, OUT / f"{firmware.name}.txt", eyes.index(eye), last, first)


if __name__ == "__main__":
    main()
