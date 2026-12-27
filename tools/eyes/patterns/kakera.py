"""Five splinters of flint around the pupil, all of them straight lines. An eye of nobody in the series, designed and
drawn for this app."""

from drawing import RED, Eye, path

# No splinter is the mirror image of itself: so the eye says at rest which way it turns.
SPLINTER = path("M 150,-2 L 186.9,94.6 L 152.3,117.1 L 120.6,109.5 z")

EYE = Eye(
    name="欠片",
    about="Own design · five splinters",
    level="Mangekyo",
    shapes=[(SPLINTER, 5)],
    colours=RED,
    pupil=20,
)
