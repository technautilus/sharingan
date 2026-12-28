"""An eye for the tests, a machine: eight blades of steel around a hole with eight sides, in a blue ring."""

import math

from drawing import Eye
from shapely.geometry import Polygon

BLADES, HOLE = 8, 44


def corner(k, r=HOLE):
    a = math.radians(360 / BLADES * k)
    return (150 + r * math.sin(a), 150 - r * math.cos(a))


HOLE_SHAPE = Polygon([corner(k) for k in range(BLADES)])


def edge(width=3.4, far=151):
    """The edge of a blade: it goes on straight from a side of the hole, out to the rim, and bends a little."""
    (x0, y0), (x1, y1) = corner(0), corner(1)
    length = math.hypot(x1 - x0, y1 - y0)
    dx, dy = (x1 - x0) / length, (y1 - y0) / length
    left, right = [], []
    for k in range(25):
        t = -2 + (math.sqrt(far**2 - 30) + 14) * k / 24
        bend = 0.0014 * t * t  # Towards the outside, as a blade that is cut round.
        x, y = x0 + dx * t + dy * bend, y0 + dy * t - dx * bend
        if math.hypot(x - 150, y - 150) > far:
            break
        left.append((x + dy * width / 2, y - dx * width / 2))
        right.append((x - dy * width / 2, y + dx * width / 2))
    return Polygon(left + right[::-1]).buffer(0)


EYE = Eye(
    name="Shutter",
    kind="machine",
    shapes=[(HOLE_SHAPE, 1), (edge(), BLADES)],
    colours=[(0, (120, 128, 136)), (0.3, (196, 204, 212)), (0.62, (132, 142, 152)), (0.86, (176, 184, 192)), (0.9, (60, 64, 72)),
             (0.94, (96, 148, 214)), (1, (50, 84, 150))],
)
