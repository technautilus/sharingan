"""The smallest eye: one blade, three times around a pupil. The pack `example` has it in its watch."""

from drawing import RED, Eye, path

BLADE = path("M 150,22 L 176,104 L 124,104 z")  # As the `d` of a path in an SVG file that is 300 wide.

EYE = Eye(
    name="example",
    level="Mangekyo",
    shapes=[(BLADE, 3)],
    colours=RED,
    pupil=26,
)
