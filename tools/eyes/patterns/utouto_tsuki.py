"""The same creature, far away in a dream: its pupil is as wide as in the dark, and a night with a crescent moon and four
stars lies in it. The iris around it is only a ring of blue."""

from drawing import Eye, disc, path
from patterns.utouto import SMALL_GLINT


def star(x, y, r):
    """Four points, with sides that bend inwards."""
    n = 0.16 * r
    return path(f"M {x},{y - r} Q {x + n},{y - n} {x + r},{y} Q {x + n},{y + n} {x},{y + r} "
                f"Q {x - n},{y + n} {x - r},{y} Q {x - n},{y - n} {x},{y - r} z")


MOON = disc(134, 133, 45).difference(disc(152, 119, 38))
PUPIL = disc(150, 150, 108)
for light in (MOON, SMALL_GLINT, star(196, 112, 22), star(140, 214, 17), star(216, 150, 11), star(76, 178, 12)):
    PUPIL = PUPIL.difference(light)

EYE = Eye(
    name="おつきさま",
    about="Own design · desk mascot",
    level="Eternal",
    shapes=[(PUPIL, 1)],
    colours=[(0, (255, 236, 160)), (0.68, (255, 236, 160)), (0.70, (24, 32, 104)), (0.80, (56, 84, 184)),
             (0.90, (132, 176, 240)), (0.93, (168, 208, 255)), (0.95, (28, 36, 108)), (1, (16, 20, 72))],
)
