"""Ulquiorra Cifer, of Bleach: green, with a short slit in a darker middle. The line around the iris is thin."""

from drawing import Eye, path

# How the slit of all his forms is drawn: short, and widest a little above its middle.
SLIT = path("M 150,88 C 164,108 165,136 150,210 C 135,136 136,108 150,88 z")

EYE = Eye(
    name="ウルキオラ",
    about="Bleach",
    level="Mangekyo",
    shapes=[(SLIT, 1)],
    colours=[(0, (20, 92, 72)), (0.40, (24, 104, 80)), (0.52, (40, 156, 116)), (0.88, (52, 172, 128)),
             (0.92, (18, 74, 58)), (1, (8, 34, 28))],
)
