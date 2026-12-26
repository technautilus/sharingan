"""Baru. Drawn for this app: see main/apps/app_eyes/CREDITS.md."""

import math

from shapely.geometry import LineString

from drawing import RED, Eye, sides

# Each side of the triangle belongs to one black shape, which begins under it.
TIP = 141.2
LINE = LineString([(150, 150 - TIP), (150 + TIP * math.sin(math.tau / 3), 150 - TIP * math.cos(math.tau / 3))])
LINE = LINE.buffer(2.35, cap_style="square")
SIDE = [(0, -TIP), (35.3, -80.1)]
LOWER = [(35.3, -80.1), (45, -85.8), (55.8, -87.3), (71.9, -86.2), (86.8, -80.2), (100, -70.8), (111.9, -59.9),
         (123.4, -48.5), (134.5, -37), (145.5, -25.5), (153.5, -17)]
RIM = [(155 * math.cos(math.radians(a)), 155 * math.sin(math.radians(a))) for a in range(-7, -92, -4)]

EYE = Eye(
    name="宇智波巴鲁",
    about="二级 万花筒 · 能力未公开 (动画)",
    level="Mangekyo",
    shapes=[(LINE, 3), (sides(SIDE, LOWER, RIM), 3)],
    colours=RED,
    pupil=25,
)
