"""An eye for the tests, a lamp: light and nothing else. No pupil, no shape, no ring, no white."""

from drawing import Eye

EYE = Eye(
    name="Lamp",
    kind="ghost",
    colours=[(0, (236, 255, 240)), (0.18, (176, 250, 226)), (0.42, (72, 196, 190)), (0.7, (18, 84, 104)), (0.88, (4, 24, 36)), (1, (0, 0, 0))],
    white=False,
)
