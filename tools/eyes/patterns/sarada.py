"""Sarada. Drawn for this app: see main/apps/app_eyes/CREDITS.md."""

import math

from shapely.geometry import Polygon

from drawing import RED, Eye

BASE = [(77 * math.sin(math.radians(a)), -77 * math.cos(math.radians(a))) for a in range(-20, 21, 4)]
SPIKE = Polygon([(150 + x, 150 + y) for x, y in BASE + [(0, -136)]])

EYE = Eye(
    name="宇智波佐良娜",
    about="二级 万花筒 · 大日孁 操控重力",
    level="Mangekyo",
    shapes=[(SPIKE, 8)],
    colours=RED,
    pupil=29,
)
