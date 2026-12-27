"""The green eye of Sakura Haruno: clear green, a darker disc of the same green around a small pupil. Drawn after frames of
the series."""

from drawing import Eye, disc

PUPIL = disc(150, 150, 19)

EYE = Eye(
    name="春野樱",
    about="Sakura Haruno",
    kind="tomoe",
    shapes=[(PUPIL, 1)],
    colours=[(0, (70, 122, 96)), (0.33, (76, 130, 102)), (0.37, (134, 230, 182)), (0.86, (142, 236, 190)),
             (0.94, (96, 184, 146)), (1, (50, 110, 88))],
)
