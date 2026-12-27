"""The eye of Naruto Uzumaki when the power of the Nine-Tails breaks out in him: red, with the upright slit of a fox."""

from drawing import Eye, path

SLIT = path("M 150,56 C 164,92 172,122 172,150 C 172,178 164,208 150,244 C 136,208 128,178 128,150 "
            "C 128,122 136,92 150,56 z")

EYE = Eye(
    name="九尾",
    about="Naruto Uzumaki · the Nine-Tails",
    level="Mangekyo",
    shapes=[(SLIT, 1)],
    colours=[(0, (255, 78, 28)), (0.60, (250, 58, 20)), (0.76, (238, 42, 14)), (0.78, (194, 20, 6)),
             (0.895, (194, 20, 6)), (0.915, (14, 2, 2)), (1, (14, 2, 2))],
    upright=2,
    turns=False,
)
