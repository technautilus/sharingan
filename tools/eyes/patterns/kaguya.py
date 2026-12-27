"""The Rinne Sharingan of Kaguya, the Ten-Tails and Madara: three wide rings with three tomoe each. Its rings were
drawn for this app: see main/apps/app_eyes/CREDITS.md."""

from drawing import CRIMSON, Eye, tomoe

EYE = Eye(
    name="辉夜 · 十尾 · 斑",
    about="五级 轮回写轮眼 · 无限月读",
    kind="rinnegan",
    white=False,
    shapes=[(tomoe(49, 0.5, -89), 3), (tomoe(85.4, 0.51, 90), 3), (tomoe(122, 0.5, -89.5), 3)],
    colours=CRIMSON,
    rings=[(49.9, 3, 1), (87, 3, 1), (122.6, 3, 1)],
    pupil=13.9,
)
