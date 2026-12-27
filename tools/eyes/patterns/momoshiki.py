"""The Rinnegan of Momoshiki. Its rings were drawn for this app: see main/apps/app_eyes/CREDITS.md."""

from drawing import CRIMSON, Eye, lines

EYE = Eye(
    name="大筒木桃式",
    about="四级 轮回眼 · 吸收忍术 放大奉还",
    kind="rinnegan",
    white=False,
    colours=CRIMSON,
    rings=lines(3.5, 21, 40.8, 64.2, 85.8, 108.2, 129.6),
    pupil=6.4,
)
