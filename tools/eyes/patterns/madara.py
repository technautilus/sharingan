"""Madara. From the drawing "Mangekyou Sharingan Madara.svg" on Wikimedia Commons, under CC BY-SA 3.0: see
main/apps/app_eyes/CREDITS.md."""

from drawing import RED, Eye, disc, path

RING = disc(150, 60, 37.5).difference(disc(150, 60, 22.5))
TAIL = path("M 151.1 24.6 L 174.1 43.1 L 180 82.5 C 240.9 62.8 255 166.9 244.1 161.2 C 255 183.2 264.5 185 262.9 181.9 "
            "C 260.5 177.2 260.8 175.4 260.8 171 C 264.9 103.6 227 34 151.1 24.6 z")

EYE = Eye(
    name="宇智波斑",
    about="二级 万花筒 · 须佐能乎",
    level="Mangekyo",
    shapes=[(RING, 3), (TAIL, 3)],
    colours=RED,
    pupil=28,
)
