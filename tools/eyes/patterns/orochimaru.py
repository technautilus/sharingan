"""The snake's eye of Orochimaru: a narrow upright slit in brown, with a band of gold around it, a ragged fringe of fine
dark strokes on both sides, and a heavy black rim. Drawn after frames of the series."""

from math import sqrt

from drawing import Eye, path

SLIT = path("M 150,46 C 163,96 163,196 150,258 C 137,196 137,96 150,46 z")


def stroke(side, height, length):
    """A level stroke at the left (-1) or the right (1) of the slit, so far below its middle. Its thick end is in the
    brown, and it runs out thinly in the gold."""
    start = 150 + side * (sqrt(82**2 - height**2) - 0.42 * length)
    end = start + side * length
    y = 150 + height
    return path(f"M {start},{y - 2.9} L {end},{y - 1.2} L {end},{y + 1.2} L {start},{y + 2.9} z")


# The fringe where the gold begins. All strokes are level, none stands above or below the slit, and no two neighbours
# are alike: at equal distances and lengths they are the marks of a dial.
FRINGE = [stroke(-1, *at) for at in ((-50, 44), (-34, 21), (-21, 32), (0, 44), (17, 21), (39, 32))]
FRINGE += [stroke(1, *at) for at in ((-44, 32), (-30, 44), (-8, 21), (10, 32), (30, 21), (47, 44))]

BROWN, GOLD, DARK = (122, 100, 46), (222, 190, 100), (24, 18, 8)

EYE = Eye(
    name="大蛇丸",
    about="Orochimaru · the snake",
    level="Eternal",
    shapes=[(SLIT, 1), *((one, 1) for one in FRINGE)],
    colours=[(0, BROWN), (0.52, BROWN), (0.56, GOLD), (0.80, GOLD), (0.84, BROWN), (0.90, BROWN), (0.93, DARK), (1, (0, 0, 0))],
    upright=1,
    turns=False,
)
