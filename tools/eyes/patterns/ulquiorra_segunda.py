"""Ulquiorra Cifer in his second release, of Bleach: a yellow iris with his slit, and a heavy line around it. The eye
around it is green, which is a matter of the style."""

from drawing import Eye
from patterns.ulquiorra import SLIT

EYE = Eye(
    name="ウルキオラ · 第二階層",
    about="Bleach",
    level="Eternal",
    shapes=[(SLIT, 1)],
    colours=[(0, (150, 128, 20)), (0.34, (178, 154, 28)), (0.46, (224, 202, 48)), (0.84, (240, 220, 60)),
             (0.88, (24, 24, 12)), (1, (12, 18, 12))],
    upright=1,
    turns=False,
)
