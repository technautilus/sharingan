"""The eye of Gaara: small, pale and without a pupil, a thin line around it. Drawn after frames of the series."""

from drawing import Eye, disc

LINE = disc(150, 150, 152).difference(disc(150, 150, 142))
PALE = (196, 242, 230)  # One flat tone: anything lighter or darker in the middle would be a pupil, and he has none.

EYE = Eye(
    name="我爱罗",
    about="Gaara",
    kind="mangekyo",
    shapes=[(LINE, 1)],
    colours=[(0, PALE), (1, PALE)],
)
