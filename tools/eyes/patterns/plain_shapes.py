"""Four plain shapes for an eye that is put together from what is there: a square, a dot, a bar and a highlight."""

from shapely import affinity
from shapely.geometry import box

from drawing import Eye, Ink, disc

SQUARE = box(120, 120, 180, 180)
DOT = disc(150, 58, 18)
BAR = box(60, 226, 240, 246)
HIGHLIGHT = affinity.rotate(affinity.scale(disc(98, 92, 1), 24, 15), -40)

EYE = Eye(
    name="Plain shapes",
    shapes=[(SQUARE, 1), (DOT, 1), (BAR, 1)],
    inks=[Ink((255, 255, 255), [(HIGHLIGHT, 1)])],
    colours=((0x9C, 0xB4, 0xC4), (0x84, 0xA0, 0xB4), (0x4C, 0x64, 0x78)),
    upright=1,
)
