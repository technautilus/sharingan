"""Makima, of Chainsaw Man. Drawn after the character art of the anime: rings of red in an iris of gold, around a small
dark pupil. It is colours alone, and has no black shape."""

from drawing import Eye

PUPIL, GOLD, PALE, RED, RIM = (84, 14, 10), (255, 212, 76), (255, 228, 112), (210, 50, 26), (132, 28, 14)

EYE = Eye(
    name="玛奇玛",
    about="电锯人 · 玛奇玛",
    level="Mangekyo",
    colours=[(0, PUPIL), (0.075, PUPIL), (0.095, PALE), (0.265, GOLD), (0.285, RED), (0.365, RED), (0.385, PALE),
             (0.575, GOLD), (0.595, RED), (0.675, RED), (0.695, PALE), (0.895, GOLD), (0.915, RED), (0.96, RIM),
             (1, RIM)],
)
