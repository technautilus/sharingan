"""Fugaku. Drawn for this app after a close view in the anime: three rings joined to the pupil, a blade that grows
out of each, and a loose dot in the bend of each blade. See main/apps/app_eyes/CREDITS.md."""

from shapely.ops import unary_union

from drawing import RED, Eye, disc, sector, sides

OUTER = [(-14.5, 52), (-16.5, 66), (-14.5, 80), (-6, 93), (8, 107), (25, 117.5), (45, 123.5), (66, 124.5), (85, 119.5),
         (104, 110)]
INNER = [(104, 110), (85, 114.5), (66, 117), (50, 116.5), (36, 111), (27, 102), (24, 93), (28, 82), (35, 71), (35, 58)]
RING = disc(150 + 9.3, 150 + 60.5, 25.5)
ARM = unary_union([RING, sides(OUTER, INNER), disc(150, 150, 43.5).intersection(sector(81.3, 124))])
ARM = ARM.buffer(4).buffer(-4).difference(disc(150 + 9.3, 150 + 60.5, 11))
DOT = disc(150 + 68.1, 150 + 91.3, 11.7)

EYE = Eye(
    name="宇智波富岳",
    about="二级 万花筒 · 能力未公开 (动画)",
    level="Mangekyo",
    shapes=[(ARM, 3), (DOT, 3)],
    colours=RED,
    rings=[(81.5, 3.6, 0.45)],
    core=(0, 12.5),
)
