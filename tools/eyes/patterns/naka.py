"""Naka. Drawn for this app: see main/apps/app_eyes/CREDITS.md."""

import math

from drawing import RED, Eye, sides

INNER = [(-8, -155), (-18, -145), (-26.1, -135.7), (-32.1, -127.4), (-35.7, -117.8), (-36.1, -107.6), (-33.8, -97.5),
         (-29.1, -88.4), (-20, -80)]
LOWER = [(-20, -80), (10.4, -83.2), (38.8, -81.1), (65.9, -72.2), (89.7, -56.6), (109.3, -35.8), (125, -12),
         (137.9, 13.5), (148.7, 38)]
RIM = [(155 * math.cos(math.radians(a)), 155 * math.sin(math.radians(a))) for a in range(14, -93, -4)]

EYE = Eye(
    name="宇智波南贺",
    about="二级 万花筒 · 能力未公开 (动画)",
    level="Mangekyo",
    shapes=[(sides(INNER, LOWER, RIM), 3)],
    colours=RED,
    rings=[(25, 2.4, 0.9)],
    pupil=14,
)
