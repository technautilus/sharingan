#!/usr/bin/env python3
"""Says which objects of the firmware differ between two builds, and by how many bytes, or whether two images do.

    idf.py build && cp -R build/esp-idf/main build/objects-before     # the one commit
    git switch <the other commit>
    idf.py build                                                      # in the same folder, with the same options
    python3 tools/compare_objects.py build/objects-before build/esp-idf/main [part of a path]

What is compared is what gets to the watch: code, constants, room for variables, and what they refer to. Lines, comments
and names for the debugger do not count. Both must be built in the same folder of the disk: some constants hold its name.
A function or a constant that only has another name is the same on the watch: such an object is told apart, as "renamed
only", and does not count as one that differs.

Two objects belong together if they have the same path. One that is gone and one that is new belong together too if they
have the same file name, and no other one that is gone or new has it: the file has moved. They are told as "moved", and
compared as all others. If there are more of that name, the tool says so and does not guess: they stay gone and new.

    python3 tools/compare_objects.py build/before.bin build/irisling.bin

With two linked images of the firmware (build/irisling.bin) it compares what the watch is flashed with, segment by
segment. The hash of the ELF file in the head, and the checksum and the hash at the end, say nothing by themselves: they
follow from everything else, and from what is there for the debugger only.

Ends with 0 if all is the same, with 1 if something differs, and with 2 if there is nothing to compare.
"""

from collections import Counter
import hashlib
from pathlib import Path
import struct
import sys

SYMTAB, RELA, NOBITS, ALLOC = 2, 4, 8, 2  # As the ELF format numbers them.
IMAGE = 0xE9  # The first byte of an image of the firmware.


def text(table, at):
    return table[at:table.index(b"\0", at)].decode()


def sections(file):
    """What an object puts on the watch: (name, how many of that name before it) -> (bytes or None, size, references).

    And the same without a name of this object, as a number that is the same for the same thing: see nameless()."""
    data = file.read_bytes()
    if data[:6] != b"\x7fELF\x01\x01":
        sys.exit(f"{file} is not an object of the watch")
    start, = struct.unpack_from("<I", data, 32)
    each, count, names = struct.unpack_from("<HHH", data, 46)
    heads = [struct.unpack_from("<10I", data, start + i * each) for i in range(count)]
    content = [b"" if head[1] == NOBITS else data[head[4]:head[4] + head[5]] for head in heads]
    name = [text(content[names], head[0]) for head in heads]

    symbols, places = [], []
    for head, table in zip(heads, content):
        if head[1] != SYMTAB:
            continue
        for at, value, _, info, _, section in struct.iter_unpack("<IIIBBH", table):
            # One that only this object knows is a place in a section. The compiler numbers their names anew each time.
            local = info >> 4 == 0 and 0 < section < count
            symbols.append((name[section], value) if local else (text(content[head[6]], at), 0))
            # Where it is in this object, whoever knows it, or the name of what another object has.
            places.append((section, value) if 0 < section < count else (text(content[head[6]], at), 0))
    refers, points = {}, {}
    for head, table in zip(heads, content):
        if head[1] == RELA:
            refers[head[7]] = sorted((at, info & 255, symbols[info >> 8][0], symbols[info >> 8][1] + more)
                                     for at, info, more in struct.iter_unpack("<IIi", table))
            points[head[7]] = sorted(((at, info & 255, places[info >> 8][0], places[info >> 8][1] + more)
                                      for at, info, more in struct.iter_unpack("<IIi", table)), key=lambda point: point[:2])
    marks = nameless([(head[1] == NOBITS, head[5], data) for head, data in zip(heads, content)], points)
    found, seen = {}, {}
    for i, head in enumerate(heads):
        if head[2] & ALLOC and head[5] > 0:
            seen[name[i]] = seen.get(name[i], 0) + 1
            found[name[i], seen[name[i]]] = (None if head[1] == NOBITS else content[i], head[5], refers.get(i, []))
            found[name[i], seen[name[i]]] += (marks[i],)
    return found


def nameless(things, points):
    """For each section a number that follows from its bytes, and from those of all that it refers to, but from no name
    that this object gives. What another object has is known by its name only.

    First each has the number of its bytes. Then, again and again, one of its last number and those of the sections at
    the places that it refers to. A few times are enough: a section that differs has another number from the first time
    on, wherever it is."""
    mark = [hashlib.sha256(repr(thing).encode()).digest() for thing in things]
    for _ in range(8):
        mark = [hashlib.sha256(repr((mark[i], [(at, kind, mark[where] if isinstance(where, int) else where, more)
                                               for at, kind, where, more in points.get(i, [])])).encode()).digest()
                for i in range(len(mark))]
    return mark


def compare(before, after):
    """One line for each section that differs, and how many have only another name."""
    apart = [key for key in before.keys() | after.keys()
             if key not in before or key not in after or before[key][:3] != after[key][:3]]
    # Sections that are the same, but for a name: of the one build as many as of the other.
    pairs = Counter(before[key][3] for key in apart if key in before) & Counter(after[key][3] for key in apart if key in after)
    renamed = {}
    for side, found in (("before", before), ("after", after)):
        left = Counter(pairs)
        renamed[side] = set()
        for key in sorted(apart):
            if key in found and left[found[key][3]] > 0:
                left[found[key][3]] -= 1
                renamed[side].add(key)
    lines = []
    for key in sorted(apart):
        old = None if key in renamed["before"] else before.get(key)
        new = None if key in renamed["after"] else after.get(key)
        if old is None and new is None:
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
    return lines, sum(pairs.values())


def image(file):
    """The parts of a linked image, each with its name: what is in its head, its segments, and what is at its end."""
    data = file.read_bytes()
    parts = {"head": data[:24]}
    at = 24
    for number in range(data[1]):
        address, size = struct.unpack_from("<II", data, at)
        name = f"segment {number} at 0x{address:08x}"
        parts[name] = data[at + 8:at + 8 + size]
        at += 8 + size
        if number == 0 and parts[name][:4] == b"\x32\x54\xcd\xab":
            # The firmware begins with a description of itself (esp_app_desc_t in the SDK).
            segment = parts[name]
            parts["version"], parts["time of the build"] = segment[16:48], segment[80:112]
            parts["hash of the ELF file"] = segment[144:176]
            parts[name] = segment[:16] + segment[48:80] + segment[112:144] + segment[176:]
    parts["checksum and hash at the end"] = data[at:]
    return parts


def compare_images(before, after):
    """The parts that differ, and whether one of them is more than a hash or a checksum."""
    old, new = image(before), image(after)
    follow = {"hash of the ELF file", "checksum and hash at the end"}
    apart = [name for name in dict.fromkeys([*old, *new]) if old.get(name) != new.get(name)]
    for name in apart:
        one, other = old.get(name, b""), new.get(name, b"")
        differ = sum(a != b for a, b in zip(one, other))
        size = f"{len(one):,} bytes" if len(one) == len(other) else f"{len(one):,} -> {len(other):,} bytes"
        print(f"{name}: {size}, {differ:,} of them differ{' (follows from the rest)' if name in follow else ''}")
    real = [name for name in apart if name not in follow]
    if real:
        print(f"The images differ: {', '.join(real)}")
    elif apart:
        print("The images are the same but for the hash of the ELF file and what is at their end")
    else:
        print("The images are the same")
    return 1 if real else 0


def together(before, after):
    """The objects of two builds that belong together, by their paths: (the old one or None, the new one or None). And a
    line for each file name that would fit more than once, with the paths that it is about."""
    pairs = [(path, path) for path in before & after]
    names = {}
    for side, paths in enumerate((before - after, after - before)):
        for path in sorted(paths):
            names.setdefault(path.rsplit("/", 1)[-1], ([], []))[side].append(path)
    unclear = []
    for name, (gone, new) in sorted(names.items()):
        if len(gone) == len(new) == 1:
            pairs.append((gone[0], new[0]))
            continue
        pairs += [(path, None) for path in gone] + [(None, path) for path in new]
        if gone and new:
            unclear.append((gone + new, f"{name}: {len(gone)} of this name are gone and {len(new)} are new, so nothing says which has "
                           "moved where: they are not compared"))
    return sorted(pairs, key=lambda pair: pair[1] or pair[0]), unclear


def main():
    if len(sys.argv) not in (3, 4):
        sys.exit(__doc__)
    files = [Path(file) for file in sys.argv[1:3]]
    if all(file.is_file() for file in files):
        for file in files:
            if file.read_bytes()[:1] != bytes([IMAGE]):
                sys.exit(f"{file} is not an image of the firmware")
        return compare_images(*files)
    folders, only = [Path(folder) for folder in sys.argv[1:3]], sys.argv[3] if len(sys.argv) == 4 else ""
    before, after = ({file.relative_to(folder).as_posix(): file for file in folder.rglob("*.obj")} for folder in folders)
    pairs, unclear = together(before.keys(), after.keys())
    pairs = [pair for pair in pairs if any(only in path for path in pair if path)]
    for side, folder in enumerate(folders):
        if not any(pair[side] for pair in pairs):
            print(f"No objects in {folder}")
            return 2
    differ = only_names = moved = 0
    for was, path in pairs:
        old, new = (sections(files[path]) if path else {} for files, path in ((before, was), (after, path)))
        lines, renamed = compare(old, new)
        name = (path or was).split(".dir/")[-1]
        if was and path and was != path:
            moved += 1
            name += f" (moved, it was {was.split('.dir/')[-1]})"
        elif not was or not path:
            name += " (new)" if path else " (gone)"
        if not lines and was and path:
            if renamed:
                only_names += 1
                print(f"{name}: renamed only ({renamed} sections)")
            elif was != path:
                print(f"{name}: the same")
            continue
        differ += 1
        sizes = [sum(size for _, size, *_ in found.values()) for found in (old, new)]
        print(f"{name}: {sizes[0]:,} -> {sizes[1]:,} bytes ({sizes[1] - sizes[0]:+,})")
        print("\n".join(lines))
        if renamed:
            print(f"    {renamed} more sections: renamed only")
    for paths, line in unclear:
        if any(only in path for path in paths):
            print(line)
    print(f"{differ} of {len(pairs)} objects differ"
          + (f", and {only_names} more have only other names" if only_names else "")
          + (f"; {moved} have moved" if moved else ""))
    return 1 if differ else 0


if __name__ == "__main__":
    sys.exit(main())
