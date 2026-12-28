"""An eye for the tests: two dots, and a round pupil that is a number and no shape. No effect moves it."""

from drawing import Eye, disc

EYE = Eye(
    name="Round",
    kind="mangekyo",
    shapes=[(disc(150, 80, 14), 2)],
    colours=[(0, (255, 78, 28)), (0.60, (250, 58, 20)), (0.76, (238, 42, 14)), (0.78, (194, 20, 6)),
             (0.895, (194, 20, 6)), (0.915, (14, 2, 2)), (1, (14, 2, 2))],
    pupil=24,
)
