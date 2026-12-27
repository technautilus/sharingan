"""The Byakugan at work: the pupil shows as an upright oval in a thin line, with a wreath of short hairs around it.

Drawn for this app after a picture of the anime. The hairs stand apart, but each outline that the watch turns costs it
work: so seven of them hang on one thread that is far too thin to be seen, and nine such pieces make the wreath. No line
is thinner than 3 units: a finer one is lost at the size of the watch.
"""

import math
import random

from drawing import Eye
from shapely.geometry import Polygon

THREAD = 0.02  # Units, on each side of the thread: about a thirtieth of a pixel, which nobody sees.
WIDE, HIGH = 29, 41  # Of the pupil: half of its width and of its height.
HAIR = 1.5  # Half of the width of a hair.


def at(radius, degrees):
    a = math.radians(degrees)
    return 150 + radius * math.sin(a), 150 - radius * math.cos(a)


def side(radius, degrees, lean, aside):
    """A point of a hair, so many units beside its middle line: it leans a little, and is as wide everywhere."""
    x, y = at(radius, degrees + lean * (radius - 92))
    a = math.radians(degrees)
    return x + aside * math.cos(a), y + aside * math.sin(a)


def bow(middle, part):
    """A piece of the outline of the pupil, which is higher than wide: thickest in its middle, at the top or below."""
    out, back = [], []
    for t in (k / 24 for k in range(25)):
        a, half = math.radians(middle - part / 2 + part * t), 1.5 + 0.8 * math.sin(math.pi * t)
        out.append((150 + (WIDE + half) * math.sin(a), 150 - (HIGH + half) * math.cos(a)))
        back.append((150 + (WIDE - half) * math.sin(a), 150 - (HIGH - half) * math.cos(a)))
    return Polygon(out + back[::-1])


def hairs(start, part, bunches, dice):
    """Bunches of hairs that point to the middle, no two alike, on a thread at half their height."""
    far, near = [], []
    for k, count in enumerate(bunches):
        # The hairs of a bunch stand close to each other, at about the same height, and lean the same way. Between
        # bunches there is room, now more and now less.
        middle, wide = 92 + dice.uniform(-4.5, 4.5), part / len(bunches)
        aim, lean = dice.uniform(-1.6, 1.6), dice.uniform(-0.12, 0.12)
        for n in range(count):
            a = start + wide * (k + 0.5) + aim + (n - (count - 1) / 2) * dice.uniform(3.6, 3.9)
            up, down = middle + dice.uniform(4.5, 11), middle - dice.uniform(4.5, 11)
            far += [side(92 + THREAD, a, lean, -HAIR), side(up, a, lean, -HAIR), side(up, a, lean, HAIR),
                    side(92 + THREAD, a, lean, HAIR)]
            near += [side(92 - THREAD, a, lean, -HAIR), side(down, a, lean, -HAIR), side(down, a, lean, HAIR),
                     side(92 - THREAD, a, lean, HAIR)]
    return Polygon(far + near[::-1])


DICE = random.Random(11)
BUNCHES = [(3, 2, 2), (2, 3, 2), (2, 2, 3), (3, 2, 2)]
PIECES = 9
WREATH = [(hairs(360 / PIECES * k, 360 / PIECES, BUNCHES[k % len(BUNCHES)], DICE), 1) for k in range(PIECES)]

EYE = Eye(
    name="白眼 · 开",
    about="看穿一切 · 近三百六十度",
    level="Tomoe",
    shapes=[(bow(0, 158), 1), (bow(180, 158), 1), *WREATH],
    colours=[(0, (255, 250, 255)), (0.70, (250, 241, 254)), (1, (226, 214, 242))],
    upright=1,
)
