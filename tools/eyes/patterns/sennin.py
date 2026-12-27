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
    colours=[(0, (255, 190, 50)), (0.62, (252, 184, 48)), (0.72, (240, 166, 34)), (0.74, (214, 138, 26)),
             (0.84, (214, 138, 26)), (0.86, (12, 6, 0)), (1, (12, 6, 0))],
)
