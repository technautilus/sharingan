"""The eye of Naruto Uzumaki in Sage Mode: golden, with the lying bar of a toad's eye as its pupil."""

from drawing import Eye, path

# It begins at its left end, so that its outline has a point at the middle of either end: then it flows evenly into the
# cross of rikudo_sennin.
BAR = path("M 78,150 C 78,130 86,122 100,122 H 200 C 214,122 222,130 222,150 C 222,170 214,178 200,178 H 100 "
           "C 86,178 78,170 78,150 z")

EYE = Eye(
    name="仙人",
    about="Naruto Uzumaki · Sage Mode",
    kind="eternal",
    shapes=[(BAR, 1)],
    colours=[(0, (255, 190, 50)), (0.62, (252, 184, 48)), (0.80, (244, 168, 36)), (0.82, (218, 142, 28)),
             (0.935, (218, 142, 28)), (0.955, (12, 6, 0)), (1, (12, 6, 0))],
    upright=2,
    turns=False,
)
