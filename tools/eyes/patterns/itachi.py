"""Itachi. From the drawing "Mangekyou Sharingan Itachi.svg" on Wikimedia Commons, under CC BY-SA 3.0: see
main/apps/app_eyes/CREDITS.md."""

from drawing import RED, Eye, disc, path, sector

WHOLE = path("M 177.6,10.7 C 135,68.4 155.4,100.7 179.8,118.5 C 260.9,160.6 274.8,214.5 255.9,244.9 "
             "C 237.3,191.9 198,172.4 158.5,194.9 C 86.9,238.6 40.7,231.2 15.7,196.6 "
             "C 58.2,203.1 109.1,193.5 107.9,128.3 C 109.5,97.6 111.5,16.6 177.6,10.7 z")
# The drawing is not exactly symmetric. One arm, cut where it is hidden, is used three times.
ARM = WHOLE.intersection(sector(-105, 124, 60).union(sector(-105, 170).difference(disc(150, 150, 55))))

EYE = Eye(
    name="宇智波鼬",
    about="二级 万花筒 · 月读 天照 须佐能乎",
    kind="mangekyo",
    tags=["bleeds"],
    shapes=[(ARM, 3)],
    colours=RED,
    core=(0, 20),
)
