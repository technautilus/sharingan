#!/usr/bin/env python3
"""Tests tools/make_site.py with every pack of the repository and a firmware that is made up. It needs nothing but Python
and git. So a pack without a heading or a picture for the page shows here, and not on the day of a release."""

import hashlib
import json
from pathlib import Path
import re
import struct
import tempfile
import zipfile

import make_site

# As in partitions.csv: the type, the subtype, the place and the size.
TABLE = {"nvs": (1, 2, 0x9000, 0x4000), "otadata": (1, 0, 0xD000, 0x2000), "phy_init": (1, 1, 0xF000, 0x1000),
         "ota_0": (0, 0x10, 0x20000, 0x4F0000), "ota_1": (0, 0x11, 0x510000, 0x4F0000),
         "storage": (1, 0x81, 0xA00000, 0x400000), "packs": (1, 0x40, 0xE10000, 0x100000)}
OFFSETS = {"0x0": "bootloader/bootloader.bin", "0x8000": "partition_table/partition-table.bin",
           "0xd000": "ota_data_initial.bin", "0x20000": "app.bin"}


def firmware(folder, sizes=None, app="0x20000"):
    """What a build leaves behind, as far as make_site.py reads it. sizes: of the files at these offsets."""
    offsets = {app if offset == "0x20000" else offset: file for offset, file in OFFSETS.items()}
    component = folder / "component"
    component.mkdir(parents=True)
    (component / "LICENSE").write_text("Take it.")
    (folder / "idf").mkdir()
    (folder / "idf/LICENSE").write_text("Take this too.")
    table = b"".join(struct.pack("<HBBII16sI", 0x50AA, kind, subtype, offset, size, name.encode(), 0)
                     for name, (kind, subtype, offset, size) in TABLE.items())
    for offset, file in offsets.items():
        (folder / file).parent.mkdir(exist_ok=True)
        content = table if offset == "0x8000" else file.encode()
        (folder / file).write_bytes(content.ljust((sizes or {}).get(offset, 0xC00), b"\xff"))
    (folder / "app.map").write_text("esp-idf/part/libpart.a(a.obj)\nDiscarded input sections\nesp-idf/unused/libunused.a")
    (folder / "flasher_args.json").write_text(json.dumps(
        {"write_flash_args": ["--flash_mode", "dio", "--flash_size", "16MB"], "flash_files": offsets,
         "partition-table": {"offset": "0x8000", "file": OFFSETS["0x8000"]}}))
    (folder / "project_description.json").write_text(json.dumps(
        {"app_elf": "app.elf", "idf_path": str(folder / "idf"),
         "build_component_info": {"part": {"dir": str(component)}, "unused": {"dir": str(folder / "nowhere")}}}))
    return folder


def fails(work, *arguments):
    try:
        work(*arguments)
    except ValueError:
        return True
    return False


def main():
    packs = make_site.all_packs()
    assert packs[0] == make_site.check.WATCH and len(packs) == len(set(packs))
    with tempfile.TemporaryDirectory() as folder:
        folder = Path(folder)
        built = firmware(folder / "build")
        make_site.write(folder / "out", "v0.0.0", packs, lambda pack: built)
        site = folder / "out/site"
        page = (site / "index.html").read_text(encoding="utf-8")
        assert "{{" not in page, "something is not filled in"
        shown = json.loads((site / "packs.json").read_text(encoding="utf-8"))["packs"]
        assert [pack["pack"] for pack in shown] == packs
        for pack in shown:
            assert pack["title"] and pack["text"] and pack["alt"], f"{pack} has nothing to show or to say"
            assert (site / pack["picture"]).is_file()
            assert [part["offset"] for part in pack["parts"]] == [int(offset, 0) for offset in OFFSETS]
            for part in pack["parts"]:
                assert hashlib.sha256((site / part["file"]).read_bytes()).hexdigest() == part["sha256"]
        # Every file that the page asks for is there, and no program comes from elsewhere.
        for link in re.findall(r'(?:src|href)="([^"{]+)"', page):
            assert link.startswith("https://") or (site / link).is_file(), link
        assert not re.search(r'<script[^>]*src="http', page)
        script = (site / "install.js").read_text(encoding="utf-8")
        assert re.findall(r'from "([^"]+)"', script) == ["./esptool-js/bundle.js"]
        assert (site / "esptool-js/bundle.js").is_file()
        assert "eraseAll: false" in script and script.count('"keep"') == 3, "the page would change more than it says"
        texts = (site / "licences/parts.txt").read_text(encoding="utf-8")
        assert "Take it." in texts and "Take this too." in texts and "unused" not in texts
        for pack in packs:
            [file] = (folder / "out/files").glob(f"*-{pack}.zip")
            with zipfile.ZipFile(file) as package:
                names = {Path(name).name: name for name in package.namelist()}
                assert package.read(names["flash_args"]).decode().splitlines() == [
                    "--flash_mode dio --flash_size 16MB", "0x0 bootloader.bin", "0x8000 partition-table.bin",
                    "0xd000 ota_data_initial.bin", "0x20000 app.bin"]
                assert {"README.txt", "LICENSE.txt", "THIRD_PARTY.md", "CREDITS.md", "parts.txt"} <= set(names)

        # Up to the end of its place is allowed. Into the next file, or into what the watch has saved, is not.
        def refused(name, *how):
            return fails(make_site.parts_of, firmware(folder / name, *how))

        assert not refused("full", {"0x0": 0x8000, "0x8000": 0x1000, "0xd000": 0x2000})
        assert refused("bootloader into the table", {"0x0": 0x8001})
        assert refused("table into the settings", {"0x8000": 0x1001})
        assert refused("choice of the app into the next partition", {"0xd000": 0x2001})
        assert not refused("app in the second place", {}, "0x510000")
        for name in ("nvs", "phy_init", "storage", "packs"):
            assert refused(f"app over {name}", {}, hex(TABLE[name][2]))
        assert not refused("app at the end of its place", {}, "0x50f000")
        assert refused("app beyond its place", {"0x50f000": 0x1001}, "0x50f000")
        nameless = folder / "nameless"
        nameless.mkdir()
        assert fails(make_site.describe, nameless)
        (nameless / "README.md").write_text("# nameless: a pack\n\nWithout a picture.\n")
        assert fails(make_site.describe, nameless)
    for pack in shown:
        print(f"{pack['pack']:12}{pack['title']}: {pack['text']}")


if __name__ == "__main__":
    main()
