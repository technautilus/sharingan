"""The Rinnegan of Nagato and Madara. Its rings were drawn for this app: see main/apps/app_eyes/CREDITS.md.

The rings of the Rinnegan are not the same in all pictures of them, so every eye has its own."""

from drawing import PURPLE, Eye, lines

EYE = Eye(
    name="长门 · 斑",
    about="四级 轮回眼 · 六道之术",
    kind="rinnegan",
    white=False,
    colours=PURPLE,
    rings=lines(4.4, 23.6, 44.2, 65.2, 85.1, 105.8, 126.8),
    pupil=5.3,
)
