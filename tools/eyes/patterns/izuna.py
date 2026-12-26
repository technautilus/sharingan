"""Izuna. From the drawing "Mangekyou Sharingan Izuna.svg" on Wikimedia Commons, under CC BY-SA 3.0: see
main/apps/app_eyes/CREDITS.md."""

from shapely.ops import unary_union

from drawing import RED, Eye, disc, path, sector, to_rim

BAR = to_rim(path("M 115,75 L 115,10 L 150,5 L 185,10 L 185,75 L 115,75 z"), -90, 27)
PART = unary_union([BAR, disc(150, 150, 95).intersection(sector(-90, 124))])

EYE = Eye(
    name="宇智波泉奈",
    about="二级 万花筒 · 能力未公开",
    level="Mangekyo",
    shapes=[(PART, 3)],
    colours=RED,
    core=(0, 18),
)
