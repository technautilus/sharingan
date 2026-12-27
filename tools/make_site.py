#!/usr/bin/env python3
"""Makes the page that installs a ready firmware from the browser, and the files of a release. In a shell where ESP-IDF
is active, after `python3 fetch_repos.py`:

    python3 tools/make_site.py <folder> <version>                  every pack
    python3 tools/make_site.py <folder> <version> uchiha kimetsu   only these

It builds the firmware of each pack as tools/check.py does, and writes to the folder, which must not exist yet:

    site/    the page. Any host with https can show it, and so can this computer:
             python3 -m http.server -d <folder>/site 8000    then http://localhost:8000 in Chrome or Edge
    files/   a ZIP file for each pack, for those who would rather use esptool

What a pack is called and looks like on the page comes from its README: the heading, the first picture, and the first
sentence. The name of the project is in web/site.json, and only there.

The four files of a firmware stay apart, as `idf.py flash` writes them. One file from the beginning of the flash to the
end of the app would also write over the settings of the watch, which lie between them.

The page needs nothing from another address, and all its links are relative: it can lie in a folder of a larger site.
"""

import hashlib
import html
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import zipfile

import check

ROOT = check.ROOT
WEB = ROOT / "web"
SECTOR = 0x1000
FLASH_WITH = "esptool.py --chip esp32s3 -p PORT write_flash @flash_args"
NO_LICENCES_OF = {".git", "test", "tests", "test_apps", "example", "examples", "docs", "tools", "contrib", "hw"}


# ---------------------------------------------------- The packs ----------------------------------------------------


def plain(markdown):
    """The text of a line of a README, without its links and marks."""
    return re.sub(r"[*`]", "", re.sub(r"\[([^\]]*)\]\([^)]*\)", r"\1", markdown)).strip()


def describe(folder):
    """What the page shows of a pack, from the README in its folder."""
    name, page = folder.name, folder / "README.md"
    text = page.read_text(encoding="utf-8") if page.is_file() else ""
    heading = re.match(r"# " + re.escape(name) + r": (.+)\n", text)
    if not heading:
        raise ValueError(f"{page}: it must begin with '# {name}: ' and what the pack is called")
    picture = re.search(r'!\[(?P<alt>[^\]]*)\]\((?P<file>[^)]+)\)|<img src="(?P<src>[^"]+)"[^>]*alt="(?P<says>[^"]*)"', text)
    if not picture:
        raise ValueError(f"{page}: it needs a picture of the pack")
    file = (folder / (picture["file"] or picture["src"])).resolve()
    if not file.is_file():
        raise ValueError(f"{page}: there is no {file}")
    first = next((part for part in text.split("\n\n")[1:] if re.match(r"[A-Za-z*`\[]", part)), None)
    if not first:
        raise ValueError(f"{page}: it needs a sentence about the pack")
    title = heading[1].split(",")[0]
    return {"pack": name, "title": title[0].upper() + title[1:], "text": re.split(r"(?<=\.) ", plain(first))[0],
            "alt": html.unescape(picture["alt"] or picture["says"] or ""), "file": file}


def all_packs():
    """The names of all packs: the watch as it comes first, and the example last."""
    names = (file.parent.name for file in check.PACKS.glob("*/pack.h"))
    return sorted(names, key=lambda name: (name != check.WATCH, name == "example", name))


# --------------------------------------------------- The firmware ---------------------------------------------------


def partitions(table):
    """The partitions in a table as it is built: name, place, and whether a firmware may write there."""
    found = []
    for at in range(0, len(table), 32):
        magic, kind, subtype, offset, size, name = struct.unpack_from("<HBBII16s", table, at)
        if magic != 0x50AA:
            break
        # An app, or the data that says which of the two apps starts (type data, subtype ota).
        found.append((name.rstrip(b"\0").decode(), range(offset, offset + size), kind == 0 or (kind, subtype) == (1, 0)))
    return found


def parts_of(build):
    """The files of a firmware and their places in the flash, from the folder in which it was built. None of them may
    touch what a watch has saved: its settings, its files, its packs."""
    flasher = json.loads((build / "flasher_args.json").read_text(encoding="utf-8"))
    parts = sorted((int(offset, 0), build / file) for offset, file in flasher["flash_files"].items())
    table = partitions((build / flasher["partition-table"]["file"]).read_bytes())
    if not table:
        raise ValueError(f"{build} has no table of partitions")
    end = 0
    for offset, file in parts:
        if offset < end:
            raise ValueError(f"{file} begins within the file before it")
        end = offset + -(-file.stat().st_size // SECTOR) * SECTOR  # The flash is erased in whole sectors.
        for name, place, free in table:
            if offset < place.stop and end > place.start and not (free and offset >= place.start and end <= place.stop):
                raise ValueError(f"{file} would write over the partition {name}")
    return parts, " ".join(flasher["write_flash_args"])


def licences_of(build):
    """The licence texts of all components of which something is in the firmware."""
    described = json.loads((build / "project_description.json").read_text(encoding="utf-8"))
    linked = (build / Path(described["app_elf"]).with_suffix(".map")).read_text(encoding="utf-8", errors="replace")
    linked = linked.split("\nDiscarded input sections")[0]  # Before it: which file was taken, and for what.
    texts, silent = {}, []
    sources = {"ESP-IDF": Path(described["idf_path"])}
    for name, component in described["build_component_info"].items():
        if f"esp-idf/{name}/lib" in linked or component["dir"] in linked:
            sources[name] = Path(component["dir"])
    for name, folder in sorted(sources.items()):
        found = []
        for place, folders, files in os.walk(folder):
            folders[:] = [] if name == "ESP-IDF" else sorted(set(folders) - NO_LICENCES_OF)
            found += [Path(place) / file for file in sorted(files)
                      if re.match(r"(?i)(licen[sc]e|copying|copyright|notice|ofl)\b", file)]
        for file in found:
            texts.setdefault(file.read_text(encoding="utf-8", errors="replace").strip(), []).append(
                f"{name}: {file.relative_to(folder)}")
        if not found and not folder.is_relative_to(sources["ESP-IDF"]):
            silent.append(name)
    out = ["The licences of the parts of others in this firmware. THIRD_PARTY.md says which part is under which."]
    if silent:
        out.append("Without a file of their own, and named in THIRD_PARTY.md: " + ", ".join(silent) + ".")
    return "\n\n".join(out + ["=" * 100 + "\n" + "\n".join(names) + "\n" + "=" * 100 + "\n\n" + text
                              for text, names in texts.items()]) + "\n"


# ----------------------------------------------- The page and the files -----------------------------------------------


def write(out, version, packs, build):
    """Writes site/ and files/. build(pack) makes the firmware of a pack, and says in which folder it is."""
    project = json.loads((WEB / "site.json").read_text(encoding="utf-8"))
    commit = subprocess.run(["git", "rev-parse", "HEAD"], cwd=ROOT, check=True, stdout=subprocess.PIPE,
                            text=True).stdout.strip()
    described = [describe(check.PACKS / name) for name in packs]  # First: a mistake in one shows before the long work.
    site, files = out / "site", out / "files"
    site.mkdir(parents=True)
    files.mkdir()
    (site / "pictures").mkdir()
    licences = site / "licences"
    licences.mkdir()
    shutil.copy(ROOT / "LICENSE", licences / "LICENSE.txt")
    shutil.copy(ROOT / "THIRD_PARTY.md", licences)
    shutil.copy(ROOT / "main/apps/app_eyes/CREDITS.md", licences)
    shutil.copytree(WEB / "esptool-js", site / "esptool-js")
    shutil.copy(WEB / "install.js", site)

    for pack in described:
        built = build(pack["pack"])
        parts, how = parts_of(built)
        if not (licences / "parts.txt").exists():  # The packs have the same components.
            (licences / "parts.txt").write_text(licences_of(built), encoding="utf-8")
        firmware = site / "firmware" / pack["pack"]
        firmware.mkdir(parents=True)
        for _, file in parts:
            shutil.copy(file, firmware)
        pack["parts"] = [{"file": f"firmware/{pack['pack']}/{file.name}", "offset": offset,
                          "sha256": hashlib.sha256(file.read_bytes()).hexdigest()} for offset, file in parts]
        pack["picture"] = f"pictures/{pack['pack']}{pack['file'].suffix}"
        shutil.copy(pack["file"], site / pack["picture"])

        name = f"{project['name'].lower()}-{version}-{pack['pack']}"
        with zipfile.ZipFile(files / f"{name}.zip", "w", zipfile.ZIP_DEFLATED) as package:
            for _, file in parts:
                package.write(file, f"{name}/{file.name}")
            package.writestr(f"{name}/flash_args",
                             "\n".join([how, *(f"{offset:#x} {file.name}" for offset, file in parts)]) + "\n")
            package.writestr(f"{name}/README.txt",
                             f"{project['name']} {version}, the pack {pack['pack']}, for the M5Stack StopWatch.\n\n"
                             f"In this folder, with the port of the watch in place of PORT:\n\n    {FLASH_WITH}\n\n"
                             "The watch starts in its launcher: open Sharingan there.\n\n"
                             "The settings of the watch stay. A badge from the WorkOS conference init() is another case:\n"
                             "its flash is laid out differently. We have not tried whether its profile survives:\n"
                             "make a copy of the whole flash first, as the README of the project says.\n\n"
                             f"{project['repository']}\n")
            for file in sorted(licences.iterdir()):
                package.write(file, f"{name}/licences/{file.name}")

    shown = [{key: pack[key] for key in ("pack", "title", "text", "alt", "picture", "parts")} for pack in described]
    (site / "packs.json").write_text(json.dumps({"version": version, "commit": commit, "packs": shown}, indent=2,
                                                ensure_ascii=False) + "\n", encoding="utf-8")
    page = (WEB / "index.html").read_text(encoding="utf-8")
    for key, value in {"NAME": project["name"], "CHINESE": project["chinese"], "REPOSITORY": project["repository"],
                       "VERSION": version, "COMMIT": commit}.items():
        page = page.replace("{{" + key + "}}", html.escape(value))
    (site / "index.html").write_text(page, encoding="utf-8")
    (files / "SHA256SUMS").write_text("".join(f"{hashlib.sha256(file.read_bytes()).hexdigest()}  {file.name}\n"
                                              for file in sorted(files.glob("*.zip"))), encoding="utf-8")


def main():
    if len(sys.argv) < 3 or sys.argv[1].startswith("-"):
        sys.exit(__doc__)
    out, version, packs = Path(sys.argv[1]).resolve(), sys.argv[2], sys.argv[3:] or all_packs()
    if out.exists():
        sys.exit(f"{out} is there already.")
    if not re.fullmatch(r"[A-Za-z0-9][A-Za-z0-9._-]*", version):
        sys.exit(f"{version} cannot be a version: it becomes the name of a file.")
    if unknown := set(packs) - set(all_packs()):
        sys.exit(f"There is no pack {', '.join(sorted(unknown))}. The packs are: {', '.join(all_packs())}")

    def build(pack):
        check.build_firmware(f"EYES_PACK={pack}", pack="" if pack == check.WATCH else pack)
        return check.FIRMWARE

    try:
        write(out, version, packs, build)
    except ValueError as wrong:
        sys.exit(str(wrong))
    print(f"\n{out / 'site'}: the page, with {', '.join(packs)}\n{out / 'files'}: the files of the release")


if __name__ == "__main__":
    main()
