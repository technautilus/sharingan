"""Sasuke, Eternal. From the drawing "Mangekyou Sharingan Sasuke (Eternal).svg" on Wikimedia Commons, under
CC BY-SA 3.0: see main/apps/app_eyes/CREDITS.md."""

from drawing import RED, Eye, path
from patterns.sasuke import EYE as OWN

ARM = path("M 150,258.7 C 141,244 131.5,195.8 128.6,162.4 L 150,150 171.4,162.4 "
           "C 168.5,195.8 159,244 150,258.7 z")

EYE = Eye(
    name="佐助 · 永恒",
    about="三级 永恒万花筒 · 融合鼬 不再失明",
    kind="eternal",
    tags=["bleeds"],
    # It begins with all the shapes of his own Mangekyo: by that the watch knows that the two belong together.
    shapes=OWN.shapes + [(ARM, 3)],
    colours=RED,
    core=(0, 20),
)
