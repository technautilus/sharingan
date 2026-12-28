"""An eye for the tests: its pupil is a hole, through which the light middle of the iris is seen, in a dark cap."""

from drawing import Eye, disc, path

HOLE = path("M 150,120 Q 152,124 171,146 Q 152,168 150,172 Q 148,168 129,146 Q 148,124 150,120 z")
CAP = disc(150, 140, 62).difference(HOLE)

EYE = Eye(
    name="Cap",
    kind="mangekyo",
    shapes=[(CAP, 1)],
    colours=[(0, (255, 255, 255)), (0.25, (255, 255, 255)), (0.35, (226, 92, 170)), (0.9, (253, 216, 232)), (1, (104, 22, 78))],
    upright=1,
    slit=HOLE,
)
