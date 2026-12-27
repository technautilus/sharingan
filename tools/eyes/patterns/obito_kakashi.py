"""Obito and Kakashi. From the drawing "Mangekyou Sharingan Kakashi.svg" on Wikimedia Commons, under CC BY-SA 3.0:
see main/apps/app_eyes/CREDITS.md."""

from drawing import RED, Eye, path

STEM = path("M 107.5,150 C 110,100 130,20 150,0 C 170,20 190,100 192.5,150 C 168,150 132,150 107.5,150 z")
BLADE = path("M 250.2,181.2 C 261.8,142 250.4,46.8 157.4,10 C 154.9,31.7 161.1,51.3 178.8,67.3 "
             "C 216.6,76 258.3,118.6 244.6,175.2 C 224.9,193.2 242.3,203.3 250.2,181.2 z")

EYE = Eye(
    name="带土 · 卡卡西",
    about="二级 万花筒 · 神威 须佐能乎",
    kind="mangekyo",
    tags=["kamui"],
    shapes=[(STEM, 3), (BLADE, 3)],
    colours=RED,
    core=(0, 28),
)
