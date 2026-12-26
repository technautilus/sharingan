"""Shin. Drawn for this app: see main/apps/app_eyes/CREDITS.md."""

from shapely.geometry import Polygon
from shapely.ops import unary_union

from drawing import RED, Eye, disc, sector

FIN = Polygon([(150 + x, 150 + y) for x, y in [(-23.1, -78), (2.3, -133), (26.6, -78)]])
PART = unary_union([FIN, disc(150, 150, 88.3).intersection(sector(-90, 124))])

EYE = Eye(
    name="宇智波信",
    about="二级 万花筒 · 遥控做过标记的物体",
    level="Mangekyo",
    shapes=[(PART, 3)],
    colours=RED,
)
