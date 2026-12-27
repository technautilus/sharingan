"""The Jogan of Boruto: a ring of pale light around a blue pupil, in an eye whose white is dark.

Drawn for this app after the anime. Its iris is small: it takes the inner half of the drawing, and beyond it lies the
dark ball of the eye. Of an eye without a white the watch carries the colour at 0.55 on to the corners.

DARK is lighter than the ball that you see: on the watch, with its shade, it is about (96, 92, 88).
"""

from drawing import Eye

EYE = Eye(
    name="净眼",
    about="博人 · 右眼",
    kind="highest",
    colours=[(0, (190, 226, 246)), (0.32, (176, 217, 243)), (0.41, (150, 196, 228)), (0.455, (214, 240, 250)),
             (0.61, (248, 254, 255)), (0.76, (222, 244, 250)), (0.85, (170, 212, 228)), (0.875, (8, 10, 12)),
             (1, (0, 0, 0))],
    rings=[(75, 1, 0), (150, 1, 0)],
    turns=False,
)
