"""Dracule Mihawk of One Piece, the hawk eyes: a small dark pupil in a golden iris, and two bold black rings
around it, one half way out and one that is the rim. Drawn for this app after the anime. The inner ring is drawn as if
with a brush, thicker on one side: so the eye is seen to turn."""

import math

from drawing import Eye, disc


def stroke(radius, thin, thick, degrees):
    """A ring as a brush draws it: thin on one side, and thick across from it in the direction that is given."""
    way = (thick - thin) / 2
    x, y = way * math.cos(math.radians(degrees)), way * math.sin(math.radians(degrees))
    outer, inner = radius + (thin + thick) / 4, radius - (thin + thick) / 4
    return disc(150 + x / 2, 150 + y / 2, outer).difference(disc(150 - x / 2, 150 - y / 2, inner))


EYE = Eye(
    name="鷹の目",
    about="One Piece · Dracule Mihawk",
    level="Mangekyo",
    shapes=[(stroke(79, 12, 20, 60), 1)],
    colours=[(0, (255, 232, 72)), (0.46, (255, 216, 32)), (0.56, (252, 176, 16)), (0.80, (236, 120, 8)),
             (0.83, (18, 10, 2)), (1, (8, 4, 0))],
    pupil=28,
)
