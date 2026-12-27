"""Nezuko Kamado, of Demon Slayer: Kimetsu no Yaiba. Drawn after stills of the anime: built like her brother's eye, in
plum and pink that pales to the lower rim, with finer teeth and a white diamond for a pupil."""

from drawing import Eye, path

from patterns.tanjiro import cap

PUPIL = path("M 150,120 Q 152,124 171,146 Q 152,168 150,172 Q 148,168 129,146 Q 148,124 150,120 z")
DARK = cap(low=40, side=2, teeth=13, deep=15, seed=1.9, sharp=0.26).difference(PUPIL)

EYE = Eye(
    name="灶门祢豆子",
    about="鬼灭之刃 · 灶门祢豆子",
    level="Mangekyo",
    shapes=[(DARK, 1)],
    colours=[(0, (255, 255, 255)), (0.19, (255, 255, 255)), (0.22, (180, 40, 132)), (0.48, (226, 92, 170)),
             (0.76, (246, 160, 206)), (0.915, (253, 216, 232)), (0.935, (132, 34, 100)), (1, (104, 22, 78))],
    upright=1,
)
