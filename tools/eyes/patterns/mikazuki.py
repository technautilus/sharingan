"""Four crescent moons that stand back to back around the pupil and chase each other. An eye of nobody in the series,
designed and drawn for this app."""

from drawing import RED, Eye, disc

# The moon above the pupil: a disc, and the red one that covers it from the upper right. Its back comes so near to the
# next moon that the four hold a small red square between them, and one of its horns nearly reaches the rim.
MOON = disc(150, 65, 59).difference(disc(168, 47, 48))

EYE = Eye(
    name="三日月",
    about="Own design · four crescent moons",
    level="Mangekyo",
    shapes=[(MOON, 4)],
    colours=RED,
    pupil=22,
)
