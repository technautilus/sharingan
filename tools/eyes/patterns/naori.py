"""Naori. Drawn for this app: see main/apps/app_eyes/CREDITS.md."""

from shapely.geometry import Polygon
from shapely.ops import unary_union

from drawing import RED, Eye, disc, sector, spline, turned

# The right half of a red leaf. What is black lies between two of them.
SIDE = [(85.6, -58.2), (86, -66), (84.4, -77), (80.3, -88), (75.2, -97.1), (69.4, -105.5), (62.8, -113.2),
        (55.6, -120.5), (48, -127.2), (38, -135), (24, -144), (8, -154)]
LEAF = Polygon([(150, 141.2)] + spline(SIDE) + [(300 - x, y) for x, y in reversed(spline(SIDE))])
BETWEEN = disc(150, 150, 155).intersection(sector(-30, 120)).difference(unary_union([LEAF, turned(LEAF, 120)]))

EYE = Eye(
    name="宇智波治里",
    about="二级 万花筒 · 能力未公开 (动画)",
    level="Mangekyo",
    shapes=[(BETWEEN, 3)],
    colours=RED,
    pupil=24.6,
)
