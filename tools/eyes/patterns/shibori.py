"""The six blades of a shutter that stands open: a red hexagon with the pupil free in its middle. An eye of nobody in the
series, designed and drawn for this app."""

import math

from drawing import RED, Eye, path

OPEN = 74  # From the middle to a corner of the hexagon.
RIM = 152  # Just beyond the rim of the iris. A fast turn draws nothing farther out, and a slow one would.
STEP = 60  # Degrees from one blade to the next.


def at(radius, degrees):
    """A point on the sheet; 0 degrees is up, clockwise."""
    a = math.radians(degrees - 90)
    return f"{150 + radius * math.cos(a):.2f},{150 + radius * math.sin(a):.2f}"


def edge(start, end):
    """Where a bowed edge from a corner of the hexagon to the rim is pulled."""
    return at((OPEN + RIM) / 2, (start + end) / 2 - 24)


# One side of the hexagon, and an edge to the rim from each of its ends. Between two blades stays a red slit, as thin as
# a hair at the hexagon and wide at the rim.
THIN = 1.5
FROM, TO = 86, STEP + 60  # Where the blade begins and ends at the rim.
BLADE = path(f"M {at(OPEN, THIN)} Q {edge(THIN, FROM)} {at(RIM, FROM)} A {RIM} {RIM} 0 0 1 {at(RIM, TO)} "
             f"Q {edge(STEP - THIN, TO)} {at(OPEN, STEP - THIN)} z")

EYE = Eye(
    name="絞り",
    about="Own design · the blades of a shutter",
    level="Mangekyo",
    shapes=[(BLADE, 6)],
    colours=RED,
    pupil=23,
)
