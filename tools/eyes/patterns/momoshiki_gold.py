"""The golden Rinnegan of Momoshiki. Its rings were drawn for this app: see main/apps/app_eyes/CREDITS.md."""

from drawing import GOLD, Eye, lines

RINGS = lines(3.5, 21.3, 41.4, 65.2, 87, 109.5, 131.2)

EYE = Eye(
    name="桃式 · 金色",
    about="四级 轮回眼 · 吞噬金式之后",
    kind="rinnegan",
    white=False,
    colours=GOLD,
    rings=RINGS,
    pupil=7.1,
)
