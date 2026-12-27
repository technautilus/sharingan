"""The Rinnegan of Urashiki: the tomoe and the rings of Sasuke's, in red. See main/apps/app_eyes/CREDITS.md."""

from drawing import CRIMSON, Eye
from patterns.sasuke_rinnegan import HOOKS, RINGS

EYE = Eye(
    name="大筒木浦式",
    about="四级 轮回眼 · 穿越空间 (动画)",
    kind="rinnegan",
    white=False,
    shapes=HOOKS,
    colours=CRIMSON,
    rings=RINGS,
    pupil=6.4,
)
