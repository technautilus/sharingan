#!/usr/bin/env python3
"""Draws one eye of patterns/ on its sheet, as a picture that a browser shows.

    python tools/eyes/sketch.py example example.svg

It is the drawing and not the watch: flat, without the lids and the light. But it needs no build, and shows what the
tool reads: the sheet of 300 units, the rim of the iris, the shape as it is given and where the watch repeats it, and
what of it lies beyond the rim and is not drawn. patterns/example.svg is made with it.
"""

import sys

from bake_eyes import HERE, load
from drawing import MIDDLE, Wrong, stops

RIM = 150  # The radius of the iris, in the units of the drawing.
ROOM = 40  # Around the sheet, for what is written there.


def outline(shape):
    """A shape as the `d` of a path, with its holes."""
    polygons = [shape] if shape.geom_type == "Polygon" else list(shape.geoms)
    rings = [ring for polygon in polygons for ring in (polygon.exterior, *polygon.interiors)]
    return " ".join("M " + " L ".join(f"{x:.2f},{y:.2f}" for x, y in ring.coords[:-1]) + " Z" for ring in rings)


def sketch(eye):
    x, y = MIDDLE
    line = stops(eye.colours) or list(zip((0, 0.5, 1), eye.colours))
    tones = "".join('<stop offset="%g" stop-color="rgb(%d,%d,%d)"/>' % (at, *colour) for at, colour in line)
    size = 300 + 2 * ROOM
    lines = [
        f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="{-ROOM} {-ROOM} {size} {size}" width="{size}" '
        f'height="{size}" font-family="sans-serif" font-size="10">',
        f'<rect x="{-ROOM}" y="{-ROOM}" width="{size}" height="{size}" fill="#f2f2f2"/>',
        "<defs>",
        f'<radialGradient id="iris">{tones}</radialGradient>',
        f'<clipPath id="rim"><circle cx="{x}" cy="{y}" r="{RIM}"/></clipPath>',
        "</defs>",
        f'<circle cx="{x}" cy="{y}" r="{RIM}" fill="url(#iris)"/>',
    ]
    for radius, width, strength in eye.rings:
        lines.append(f'<circle cx="{x}" cy="{y}" r="{radius:.2f}" fill="none" stroke="black" '
                     f'stroke-width="{width:.2f}" stroke-opacity="{strength:.2f}" clip-path="url(#rim)"/>')
    paints = [(shape, repeat, "black", 1) for shape, repeat in eye.shapes]
    for ink in eye.inks:
        paints += [(shape, repeat, "rgb(%d,%d,%d)" % tuple(ink.colour), ink.strength) for shape, repeat in
                   list(ink.shapes) + list(ink.lights)]
    for shape, repeat, paint, strength in paints:
        d = outline(shape)
        fill = "" if paint == "black" else f'fill="{paint}" '
        # The shape as it is given, and paler where the watch repeats it. Within the rim it is filled; its line
        # alone shows what lies beyond.
        for k in range(repeat):
            turn = f'transform="rotate({360 * k / repeat:.3f} {x} {y})"'
            lines.append(f'<g {turn}><path d="{d}" {fill}fill-rule="evenodd" fill-opacity="{(0.5 if k else 1) * strength:g}" '
                         f'clip-path="url(#rim)"/><path d="{d}" fill="none" stroke="#555" stroke-width="0.6" '
                         'stroke-dasharray="3 2"/></g>')
    if eye.pupil > 0:
        lines.append(f'<circle cx="{x}" cy="{y}" r="{eye.pupil:.2f}"/>')
    lines += [
        '<rect x="0" y="0" width="300" height="300" fill="none" stroke="#555" stroke-width="0.6"/>',
        f'<path d="M {x - 5},{y} H {x + 5} M {x},{y - 5} V {y + 5}" stroke="white" stroke-width="0.8"/>',
        '<g fill="#333">',
        '<text x="0" y="-6">0</text><text x="150" y="-6" text-anchor="middle">150</text>'
        '<text x="300" y="-6" text-anchor="end">300 units, x to the right</text>',
        '<text x="-6" y="8" text-anchor="end">0</text><text x="-6" y="153" text-anchor="end">150</text>'
        '<text x="-6" y="300" text-anchor="end">300</text>',
        '<text x="-22" y="230" transform="rotate(-90 -22 230)" text-anchor="middle">y downwards</text>',
        '<text x="150" y="317" text-anchor="middle">The rim of the iris is 150 units from the middle: it touches '
        "the sheet.</text>",
        '<text x="150" y="331" text-anchor="middle">Black: a shape as it is drawn. Paler: where the watch repeats it. '
        "Dashed: its line.</text>",
        "</g>",
        "</svg>",
        "",
    ]
    return "\n".join(lines)


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__.strip())
    file, out = sys.argv[1], sys.argv[2]
    if not (HERE / "patterns" / f"{file}.py").is_file():
        sys.exit(f"there is no patterns/{file}.py: an eye is given by the name of its file, without the ending")
    try:
        eye = load(file)
    except Wrong as wrong:
        sys.exit(f"patterns/{file}.py: {wrong}")
    with open(out, "w", encoding="utf-8", newline="\n") as picture:
        picture.write(sketch(eye))
    print(out)


if __name__ == "__main__":
    main()
