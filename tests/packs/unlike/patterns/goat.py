"""An eye for the tests, a goat: an amber iris with streaks, and a wide pupil that lies."""

from drawing import Eye, path

# A bar with round ends that sag a little. It is wider than two thirds of the iris.
PUPIL = path("M 52,150 C 52,128 66,122 88,124 L 212,124 C 234,122 248,128 248,150 "
             "C 248,172 234,180 212,176 L 88,176 C 66,180 52,172 52,150 z")
STREAK = path("M 148.6,26 L 151.4,26 L 150.6,72 L 149.4,72 z")

EYE = Eye(
    name="Goat",
    kind="grazer",
    shapes=[(PUPIL, 1), (STREAK, 24)],
    colours=[(0, (150, 92, 24)), (0.35, (206, 148, 44)), (0.7, (226, 178, 74)), (0.9, (150, 96, 30)), (1, (74, 44, 16))],
    upright=2,
)
