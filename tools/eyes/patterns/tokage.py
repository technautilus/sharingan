"""The eye of a reptile, in the manner of dark fantasy: a slit from rim to rim in gold and green, with fine fibres around
it. It goes with the style and the character of the same name."""

from drawing import Eye, path, turned

SLIT = path("M 150,10 Q 188,150 150,290 Q 112,150 150,10 z")
FIBRE = path("M 157,96 Q 160,60 151,24 Q 150,62 153,96 z")
# Not where the slit is: eight on one side, and the watch repeats them on the other.
FIBRES = [(turned(FIBRE, 27 + 18 * k), 2) for k in range(8)]

EYE = Eye(
    name="蜥蜴",
    about="Own design · dark fantasy",
    level="Mangekyo",
    shapes=[(SLIT, 1), *FIBRES],
    colours=[(0, (255, 214, 72)), (0.24, (255, 196, 40)), (0.45, (206, 190, 28)), (0.70, (96, 150, 32)),
             (0.88, (34, 92, 40)), (1, (10, 40, 24))],
)
