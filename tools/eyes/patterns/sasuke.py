"""Sasuke. From the drawing "Mangekyou Sharingan Sasuke.svg" on Wikimedia Commons, under CC BY-SA 3.0: see
main/apps/app_eyes/CREDITS.md."""

from drawing import RED, Eye, path

ELLIPSE = path("M200,150 C 200,215 170,275 150,295 C 130,275 100,215 100,150 C 100,85 130,25 150,5 "
               "C 170,25 200,85 200,150 z")
LINE = ELLIPSE.buffer(2.5, join_style="mitre").difference(ELLIPSE.buffer(-2.5, join_style="mitre"))
BLADE = path("M 275,77.5 C 260,40 200,0 150,5 C 170,30 183.4,55.1 190,80 C 215,75 244.2,71.7 275,77.5 z")

EYE = Eye(
    name="宇智波佐助",
    about="二级 万花筒 · 天照 加具土命 须佐能乎",
    kind="mangekyo",
    tags=["bleeds"],
    shapes=[(LINE, 3), (BLADE, 6)],
    colours=RED,
    pupil=20,
)
