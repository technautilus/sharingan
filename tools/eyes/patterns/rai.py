"""Rai. Drawn for this app: see main/apps/app_eyes/CREDITS.md."""

from shapely.geometry import LineString

from drawing import RED, Eye, sides, spline

OUTER = [(-96.5, -122), (-97.6, -108), (-97.1, -96.6), (-93.7, -75.4), (-87.8, -54.7), (-80.3, -34.6), (-71.1, -15.2),
         (-60.1, 3.3), (-46.1, 19.5)]
INNER = [(-46.1, 19.5), (-51, 9), (-54.3, -2), (-58.7, -23.8), (-61.2, -45.8), (-61, -68), (-57.8, -90),
         (-51.4, -111.3), (-42.3, -131.5), (-32, -152)]
LINE = [(0, -50), (1.8, -59), (4.2, -67.9), (9.3, -83.5), (17.7, -98.4), (28.3, -112.5), (41.6, -125.3), (62, -141)]

EYE = Eye(
    name="宇智波雷",
    about="二级 万花筒 · 能力未公开 (动画)",
    level="Mangekyo",
    shapes=[(sides(OUTER, INNER), 3), (LineString(spline(LINE)).buffer(1.15, cap_style="flat"), 3)],
    colours=RED,
    rings=[(50, 2.6, 0.9)],
    pupil=19.5,
)
