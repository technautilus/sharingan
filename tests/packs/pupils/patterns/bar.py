"""An eye for the tests: a lying bar that is its pupil. It gets narrow from above and below."""

from drawing import Eye, path

BAR = path("M 76,150 C 76,140 80,134 92,134 H 208 C 220,134 224,140 224,150 C 224,160 220,166 208,166 H 92 "
           "C 80,166 76,160 76,150 z")

EYE = Eye(
    name="Bar",
    kind="eternal",
    shapes=[(BAR, 1)],
    colours=[(0, (255, 190, 50)), (0.62, (252, 184, 48)), (0.80, (244, 168, 36)), (0.82, (218, 142, 28)),
             (0.935, (218, 142, 28)), (0.955, (12, 6, 0)), (1, (12, 6, 0))],
    upright=2,
    slit=BAR,
)
