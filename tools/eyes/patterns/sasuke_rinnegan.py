"""The Rinnegan of Sasuke, with six tomoe. Its rings were drawn for this app: see main/apps/app_eyes/CREDITS.md."""

from drawing import PURPLE, Eye, hook, lines

HOOKS = [(hook(24, -90), 3), (hook(45.4, 90), 3)]
RINGS = lines(3.3, 24, 45.4, 66.4, 87, 108, 129.4)

EYE = Eye(
    name="佐助 · 六勾玉",
    about="四级 轮回眼 · 天手力 交换位置",
    kind="rinnegan",
    white=False,
    shapes=HOOKS,
    colours=PURPLE,
    rings=RINGS,
    pupil=6,
)
