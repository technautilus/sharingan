"""The Byakugan at work: the pupil shows as a broken ring, with a wreath of short hairs around it.

Drawn for this app after a picture of the anime. The hairs stand apart, but each outline that the watch turns costs it
work: so seven or eight of them hang on one thread that is far too thin to be seen, and nine such pieces make the
wreath.
"""

import math
import random

from drawing import Eye
from shapely.geometry import Polygon

THREAD = 0.02  # Units, on each side of the thread: about a thirtieth of a pixel, which nobody sees.


def at(radius, degrees):
    a = math.radians(degrees)
    return 150 + radius * math.sin(a), 150 - radius * math.cos(a)


def arc(middle, part, radius, thick):
    """A stroke of the ring: thick in its middle, and it runs out into points."""
    steps = [k / 24 for k in range(25)]
    out = [at(radius + thick / 2 * math.sin(math.pi * t) ** 0.7, middle - part / 2 + part * t) for t in steps]
    back = [at(radius - thick / 2 * math.sin(math.pi * t) ** 0.7, middle - part / 2 + part * t) for t in steps]
    return Polygon(out + back[1:-1][::-1])


def hairs(start, part, bunches, dice):
    """Bunches of hairs that point to the middle, no two alike, on a thread at half their height."""
    far, near = [], []
    for k, count in enumerate(bunches):
        # The hairs of a bunch stand close to each other and at about the same height. Between bunches there is room.
        middle, wide = 92 + dice.uniform(-4, 4), part / len(bunches)
        for n in range(count):
            a = start + wide * (k + 0.5) + (n - (count - 1) / 2) * dice.uniform(3.0, 3.9)
            half, thick = dice.uniform(3.5, 8.0), math.degrees(dice.uniform(0.70, 1.05) / 92)
            far += [at(92 + THREAD, a - thick), at(middle + half, a - thick * 0.7), at(middle + half, a + thick * 0.7),
                    at(92 + THREAD, a + thick)]
            near += [at(92 - THREAD, a - thick), at(middle - half, a - thick * 0.7),
                     at(middle - half, a + thick * 0.7), at(92 - THREAD, a + thick)]
    return Polygon(far + near[::-1])


DICE = random.Random(5)
BUNCHES = [(3, 2, 3), (2, 3, 2), (3, 3, 2), (2, 2, 3)]
PIECES = 9
WREATH = [(hairs(360 / PIECES * k, 360 / PIECES, BUNCHES[k % len(BUNCHES)], DICE), 1) for k in range(PIECES)]

EYE = Eye(
    name="白眼 · 开",
    about="看穿一切 · 近三百六十度",
    level="Tomoe",
    shapes=[(arc(0, 128, 33, 4.2), 1), (arc(180, 128, 33, 4.2), 1), *WREATH],
    colours=[(0, (255, 250, 255)), (0.70, (250, 241, 254)), (1, (226, 214, 242))],
)
