#!/usr/bin/env python3
"""Puts pictures of one or more films of gaze_preview on one PNG, a film below the other:

    python3 tools/eyes_preview/sheet.py out.png one.rgb two.rgb
    python3 tools/eyes_preview/sheet.py out.png --from 0.5 --to 3 --every 0.1 --across 8 film.rgb
    python3 tools/eyes_preview/sheet.py out.png --size 466 --pictures 0,5,6 poses.rgb

Without a choice it takes 24 pictures of each film, evenly spread. It needs nothing but Python, and the notes that lie
next to every film (film.rgb.txt); it prints which picture stands where.
"""

import argparse
from pathlib import Path
import struct
import sys
import zlib

GAP = 2  # Grey lines between the pictures.
GREY = 80


def numbers(text):
    return [int(part) for part in text.split(",")]


class Film:
    """The raw pictures of a film, and what its notes say of each."""

    def __init__(self, path):
        self.name = path.name
        notes = Path(f"{path}.txt")
        if not path.is_file() or not notes.is_file():
            sys.exit(f"{path} and its notes {notes.name} must be there: gaze_preview writes both.")
        self.notes = [line.split(" ", 1)[1] for line in notes.read_text().splitlines()]
        self.bytes = path.read_bytes()
        self.side = round((len(self.bytes) / 3 / max(len(self.notes), 1)) ** 0.5)
        if not self.notes or self.side * self.side * 3 * len(self.notes) != len(self.bytes):
            sys.exit(f"{path} does not fit its notes. Make it again.")

    def time(self, picture):
        """In seconds, or nothing: the pictures of poses have a name instead."""
        try:
            return float(self.notes[picture].split(" ", 1)[0])
        except ValueError:
            return None

    def choose(self, args):
        """The pictures that are asked for."""
        last = len(self.notes) - 1
        if args.pictures:
            if wrong := [number for number in args.pictures if not 0 <= number <= last]:
                sys.exit(f"{self.name} has the pictures 0 to {last}, not {wrong[0]}.")
            return args.pictures
        if self.time(0) is None:
            return list(range(last + 1))
        times = [self.time(picture) for picture in range(last + 1)]
        begin = times[0] if args.begin is None else args.begin
        end = times[-1] if args.end is None else args.end
        every = args.every or max((end - begin) / 23, 0.001)
        chosen = []
        for step in range(int((end - begin) / every + 1.001)):
            nearest = min(range(last + 1), key=lambda picture: abs(times[picture] - begin - step * every))
            if nearest not in chosen:
                chosen.append(nearest)
        return chosen

    def rows(self, picture, size):
        """The rows of one picture at another size: each pixel is the mean of those that it stands for."""
        start = picture * self.side * self.side * 3
        whole = self.bytes[start:start + self.side * self.side * 3]
        if size == self.side:
            return [whole[y * size * 3:(y + 1) * size * 3] for y in range(size)]
        starts = [i * self.side // size for i in range(size + 1)]
        spans = [(start, max(after, start + 1)) for start, after in zip(starts, starts[1:])]
        rows = []
        for top, bottom in spans:
            row = bytearray()
            lines = [whole[y * self.side * 3:(y + 1) * self.side * 3] for y in range(top, bottom)]
            for left, right in spans:
                for colour in range(3):
                    values = [value for line in lines for value in line[left * 3 + colour:right * 3:3]]
                    row.append(sum(values) // len(values))
            rows.append(bytes(row))
        return rows


def write_png(path, width, rows):
    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))

    head = struct.pack(">IIBBBBB", width, len(rows), 8, 2, 0, 0, 0)
    data = zlib.compress(b"".join(b"\0" + row for row in rows), 6)
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", head) + chunk(b"IDAT", data) + chunk(b"IEND", b""))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("out", type=Path, help="the PNG file")
    parser.add_argument("films", type=Path, nargs="+", help="films of gaze_preview")
    parser.add_argument("--from", dest="begin", type=float, metavar="SECOND", help="the first picture")
    parser.add_argument("--to", dest="end", type=float, metavar="SECOND", help="the last picture")
    parser.add_argument("--every", type=float, metavar="SECONDS", help="from one picture to the next")
    parser.add_argument("--pictures", type=numbers, metavar="0,5,6", help="these, by their numbers in the notes")
    parser.add_argument("--across", type=int, default=8, help="pictures in a row (8)")
    parser.add_argument("--size", type=int, default=160, help="pixels of a picture (160)")
    args = parser.parse_args()
    if args.across < 1 or args.size < 1 or (args.every is not None and args.every <= 0):
        parser.error("--across, --size and --every must be more than nothing")

    width = args.across * (args.size + GAP) - GAP
    grey = bytes([GREY]) * 3
    rows, line = [], 0
    for path in args.films:
        film = Film(path)
        chosen = film.choose(args)
        for first in range(0, len(chosen), args.across):
            group = chosen[first:first + args.across]
            line += 1
            told = [film.notes[number] if film.time(number) is None else f"{film.time(number):.2f}" for number in group]
            print(f"row {line}, {film.name}: " + ", ".join(told) + ("" if film.time(0) is None else " s"))
            if rows:
                rows += [grey * width] * GAP
            cells = [film.rows(number, args.size) for number in group]
            empty = b"\0" * (args.size * 3)
            for y in range(args.size):
                parts = [cell[y] for cell in cells] + [empty] * (args.across - len(cells))
                rows.append((grey * GAP).join(parts))
    if not rows:
        sys.exit("No picture lies there.")
    write_png(args.out, width, rows)
    print(f"{args.out}: {width} x {len(rows)}")


if __name__ == "__main__":
    main()
