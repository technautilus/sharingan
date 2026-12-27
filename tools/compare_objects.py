#!/usr/bin/env python3
"""Says which objects of the firmware differ between two builds, and by how many bytes.

    idf.py build && cp -R build/esp-idf/main build/objects-before     # the one commit
    git switch <the other commit>
    idf.py build                                                      # in the same folder, with the same options
    python3 tools/compare_objects.py build/objects-before build/esp-idf/main [part of a path]

What is compared is what gets to the watch: code, constants, room for variables, and what they refer to. Lines, comments
and names for the debugger do not count. Both must be built in the same folder of the disk: some constants hold its name.
Ends with 0 if all objects are the same, with 1 if one differs, and with 2 if there is nothing to compare.
"""

from pathlib import Path
import struct
import sys

SYMTAB, RELA, NOBITS, ALLOC = 2, 4, 8, 2  # As the ELF format numbers them.


def text(table, at):
    return table[at:table.index(b"\0", at)].decode()


def sections(file):
    """What an object puts on the watch: (name, how many of that name before it) -> (bytes or None, size, references)."""
    data = file.read_bytes()
    if data[:6] != b"\x7fELF\x01\x01":
        sys.exit(f"{file} is not an object of the watch")
    start, = struct.unpack_from("<I", data, 32)
    each, count, names = struct.unpack_from("<HHH", data, 46)
    heads = [struct.unpack_from("<10I", data, start + i * each) for i in range(count)]
    content = [b"" if head[1] == NOBITS else data[head[4]:head[4] + head[5]] for head in heads]
    name = [text(content[names], head[0]) for head in heads]

    symbols = []
    for head, table in zip(heads, content):
        if head[1] != SYMTAB:
            continue
        for at, value, _, info, _, section in struct.iter_unpack("<IIIBBH", table):
            # One that only this object knows is a place in a section. The compiler numbers their names anew each time.
            local = info >> 4 == 0 and 0 < section < count
            symbols.append((name[section], value) if local else (text(content[head[6]], at), 0))
    refers = {}
    for head, table in zip(heads, content):
        if head[1] == RELA:
            refers[head[7]] = sorted((at, info & 255, symbols[info >> 8][0], symbols[info >> 8][1] + more)
                                     for at, info, more in struct.iter_unpack("<IIi", table))
    found, seen = {}, {}
    for i, head in enumerate(heads):
        if head[2] & ALLOC and head[5] > 0:
            seen[name[i]] = seen.get(name[i], 0) + 1
            found[name[i], seen[name[i]]] = (None if head[1] == NOBITS else content[i], head[5], refers.get(i, []))
    return found


def compare(before, after):
    """One line for each section that differs."""
    lines = []
    for key in sorted(before.keys() | after.keys()):
        old, new = before.get(key), after.get(key)
        if old == new:
            continue
        if old is None or new is None:
            what = f"new, {new[1]:,} bytes" if old is None else f"gone, {old[1]:,} bytes"
        elif old[1] != new[1]:
            what = f"{old[1]:,} -> {new[1]:,} bytes ({new[1] - old[1]:+,})"
        elif old[0] != new[0]:
            what = f"{old[1]:,} bytes, {sum(a != b for a, b in zip(old[0] or b'', new[0] or b'')):,} of them differ"
        else:
            what = f"{old[1]:,} bytes, the same, but they refer to something else"
        lines.append(f"    {key[0]}: {what}")
    return lines


def main():
    if len(sys.argv) not in (3, 4):
        sys.exit(__doc__)
    folders, only = [Path(folder) for folder in sys.argv[1:3]], sys.argv[3] if len(sys.argv) == 4 else ""
    before, after = ({str(file.relative_to(folder)): file for file in folder.rglob("*.obj") if only in str(file.relative_to(folder))}
                     for folder in folders)
    if not before or not after:
        print(f"No objects in {folders[0] if not before else folders[1]}")
        return 2
    differ = 0
    for path in sorted(before.keys() | after.keys()):
        old, new = (sections(files[path]) if path in files else {} for files in (before, after))
        lines = compare(old, new)
        if not lines and path in before and path in after:
            continue
        differ += 1
        sizes = [sum(size for _, size, _ in found.values()) for found in (old, new)]
        there = "" if path in before and path in after else " (new)" if path in after else " (gone)"
        print(f"{path.split('.dir/')[-1]}{there}: {sizes[0]:,} -> {sizes[1]:,} bytes ({sizes[1] - sizes[0]:+,})")
        print("\n".join(lines))
    print(f"{differ} of {len(before.keys() | after.keys())} objects differ")
    return 1 if differ else 0


if __name__ == "__main__":
    sys.exit(main())
