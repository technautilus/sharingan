"""The eye of Naruto Uzumaki in Sage Mode: golden, with the lying bar of a toad's eye as its pupil."""

from drawing import Eye, path

# It begins at its left end, so that its outline has a point at the middle of either end: then it flows evenly into the
# cross of bijuu_sennin.
BAR = path("M 57,150 C 57,132 62,118 86,118 H 214 C 238,118 243,132 243,150 C 243,168 238,182 214,182 H 86 "
           "C 62,182 57,168 57,150 z")

EYE = Eye(
    name="仙人",
    about="Naruto Uzumaki · Sage Mode",
    level="Eternal",
    shapes=[(BAR, 1)],
    colours=[(0, (255, 190, 50)), (0.66, (255, 184, 44)), (0.76, (240, 160, 28)), (0.78, (214, 132, 20)),
             (0.88, (214, 132, 20)), (0.90, (12, 6, 0)), (1, (12, 6, 0))],
)
