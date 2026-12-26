"""One tomoe: the eye as it first opens."""

from drawing import RED, Eye, tomoe

TOP = tomoe(90, 1, -90)  # On the thin ring, above the pupil.

EYE = Eye(
    name="一勾玉",
    about="一级 写轮眼 · 初次开眼",
    level="Tomoe",
    shapes=[(TOP, 1)],
    colours=RED,
    rings=[(90, 2.6, 0.32)],
    pupil=25,
)
