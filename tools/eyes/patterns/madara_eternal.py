"""Madara, Eternal. From the drawing "Mangekyou Sharingan Madara (Eternal).svg" on Wikimedia Commons, under
CC BY-SA 3.0: see main/apps/app_eyes/CREDITS.md."""

from drawing import RED, Eye, path, to_rim
from patterns.madara import EYE as OWN

BAR = to_rim(path("M 115,250 L 115,290 L 150,295 L 185,290 L 185,250 L 115,250 z"), 90, 27)

EYE = Eye(
    name="斑 · 永恒",
    about="三级 永恒万花筒 · 融合泉奈 不再失明",
    level="Eternal",
    # It begins with all the shapes of his own Mangekyo: by that the watch knows that the two belong together.
    shapes=OWN.shapes + [(BAR, 3)],
    colours=RED,
    pupil=28,
)
