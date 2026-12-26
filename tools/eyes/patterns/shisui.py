"""Shisui. From the drawing "Mangekyou Sharingan Shisui.svg" on Wikimedia Commons, under CC BY-SA 3.0: see
main/apps/app_eyes/CREDITS.md."""

from drawing import RED, Eye, path

STAR = path("m 72,135 c -26.4,-1.9 -42.4,-5 -59.2,-9.9 39.1,43.2 79,76.5 123.2,102.7 -1.9,26.4 -5,42.4 -9.9,59.2 "
            "43.2,-39.1 76.5,-79 102.7,-123.2 26.4,1.9 42.4,5 59.2,9.9 -39.1,-43.2 -79,-76.5 -123.2,-102.7 "
            "1.9,-26.4 5,-42.4 9.9,-59.2 -43.2,39.1 -76.5,79 -102.7,123.2 z")

EYE = Eye(
    name="宇智波止水",
    about="二级 万花筒 · 别天神 须佐能乎",
    level="Mangekyo",
    shapes=[(STAR, 1)],
    colours=RED,
    pupil=12,
    core=(12, 32),
)
