"""The Jogan of Boruto: a ring of pale light around a blue pupil, in an eye whose white is dark.

Drawn for this app after the anime. Its iris is small: it takes the inner half of the drawing, and beyond it lies the
dark ball of the eye. Of an eye without a white the watch carries the colour at 0.55 on to the corners.

DARK is lighter than the ball that you see: on the watch, with its shade, it is about (96, 92, 88).
"""

from drawing import Eye

DARK = (110, 104, 97)

EYE = Eye(
    name="净眼",
    about="博人 · 右眼",
    kind="rinnegan",
    white=False,
    colours=[(0, (190, 226, 246)), (0.17, (176, 217, 243)), (0.215, (150, 196, 228)), (0.24, (214, 240, 250)),
             (0.32, (248, 254, 255)), (0.40, (222, 244, 250)), (0.455, (150, 200, 220)), (0.475, (8, 10, 14)),
             (0.53, (8, 10, 14)), (0.55, DARK), (1, DARK)],
    rings=[(75, 1, 0), (150, 1, 0)],
    turns=False,
)
