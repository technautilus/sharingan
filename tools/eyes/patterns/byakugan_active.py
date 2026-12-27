"""The Byakugan at work: the pupil shows as an upright oval in a thin line, with a wreath of short hairs around it.

Drawn for this app after a picture of the anime. The hairs stand apart, but each outline that the watch turns costs it
work, and so does each of its corners. So ten hairs hang on one thread without any width, which is not seen: it goes
there and back over the same points. Five such pieces make the wreath, and the pupil is one more outline. No line is
thinner than 3 units: a finer one is lost at the size of the watch.

A watch has measured how much that matters: with 63 hairs in nine pieces the pictures of its glow left room for only a
quarter of a millisecond more. So thirteen hairs were taken out, and none was moved.
"""

import math
import random

from drawing import Eye
from shapely.geometry import Polygon

WIDE, HIGH = 29, 41  # Of the pupil: half of its width and of its height.
HAIR = 1.5  # Half of the width of a hair.


def at(radius, degrees):
    a = math.radians(degrees)
    return 150 + radius * math.sin(a), 150 - radius * math.cos(a)


def bow(middle, part):
    """The two edges of a piece of the outline of the pupil, which is higher than wide: thickest in its middle, at the
    top or below."""
    out, back = [], []
    for t in (k / 24 for k in range(25)):
        a, half = math.radians(middle - part / 2 + part * t), 1.5 + 0.8 * math.sin(math.pi * t)
        out.append((150 + (WIDE + half) * math.sin(a), 150 - (HIGH + half) * math.cos(a)))
        back.append((150 + (WIDE - half) * math.sin(a), 150 - (HIGH - half) * math.cos(a)))
    return out, back


def pupil(part):
    """Its upper and its lower bow, on a thread between their ends at the right."""
    (upper, upper_back), (lower, lower_back) = bow(0, part), bow(180, part)
    return Polygon([*upper, *lower, *lower_back[::-1], lower[0], upper[-1], *upper_back[::-1]])


def hair(degrees, lean, near, far):
    """Its four corners, clockwise from the inner left one. It leans a little, and is as wide everywhere."""
    a, corners = math.radians(degrees), []
    for radius, aside in ((near, -HAIR), (far, -HAIR), (far, HAIR), (near, HAIR)):
        x, y = at(radius, degrees + lean * (radius - 92))
        corners.append((x + aside * math.cos(a), y + aside * math.sin(a)))
    return corners


def wreath(dice):
    """All hairs that there might be: bunches of two and three that point to the middle, no two alike."""
    hairs = []
    for piece in range(9):
        bunches = [(3, 2, 2), (2, 3, 2), (2, 2, 3), (3, 2, 2)][piece % 4]
        for k, count in enumerate(bunches):
            # The hairs of a bunch stand close to each other, at about the same height, and lean the same way. Between
            # bunches there is room, now more and now less.
            middle, wide = 92 + dice.uniform(-4.5, 4.5), 40 / len(bunches)
            aim, lean = dice.uniform(-1.6, 1.6), dice.uniform(-0.12, 0.12)
            for n in range(count):
                a = 40 * piece + wide * (k + 0.5) + aim + (n - (count - 1) / 2) * dice.uniform(3.6, 3.9)
                far, near = middle + dice.uniform(4.5, 11), middle - dice.uniform(4.5, 11)
                hairs.append(hair(a, lean, near, far))
    return hairs


def threaded(hairs):
    """One outline of several hairs. From each to the next the thread takes the shorter way, along their inner ends or
    along the outer ones, and comes back over the same corners."""
    # The corner at which it leaves a hair, 3 or 2, and the one at which it comes to the next, 0 or 1.
    ways = [min(((3, 0), (2, 1)), key=lambda way: math.dist(one[way[0]], other[way[1]]))
            for one, other in zip(hairs, hairs[1:])]
    there, back = [], []
    for k, corners in enumerate(hairs):
        come = ways[k - 1][1] if k > 0 else 0
        go = ways[k][0] if k < len(ways) else 3
        there += corners[come:go + 1]
        back.append([corners[n % 4] for n in range(go, come + 5)])
    return Polygon(there + [point for points in back[::-1] for point in points])


# Left out of the wreath, by their number: so it has bunches of one, two and three. The first thread begins with the
# hair FIRST of the others: from there on the threads end where there is much room to the next hair.
LEFT_OUT = {5, 9, 14, 23, 27, 28, 33, 37, 42, 46, 55, 56, 61}
FIRST, EACH = 5, 10

HAIRS = [one for k, one in enumerate(wreath(random.Random(11))) if k not in LEFT_OUT]
HAIRS = HAIRS[FIRST:] + HAIRS[:FIRST]
WREATH = [(threaded(HAIRS[k:k + EACH]), 1) for k in range(0, len(HAIRS), EACH)]

EYE = Eye(
    name="白眼 · 开",
    about="看穿一切 · 近三百六十度",
    kind="tomoe",
    shapes=[(pupil(158), 1), *WREATH],
    colours=[(0, (255, 250, 255)), (0.70, (250, 241, 254)), (1, (226, 214, 242))],
    upright=1,
    turns=False,
)
