"""An eye for the tests: 24 shapes, which are 2 outlines repeated twelve times each."""

from drawing import RED, Eye, path

ARM = path("M 150,8 C 186,40 190,84 158,128 L 150,136 C 164,92 160,52 150,8 z")
TOOTH = path("M 172,3 C 190,22 196,46 186,70 C 182,46 176,24 172,3 z")

EYE = Eye(
    name="Blades 24",
    kind="mangekyo",
    shapes=[(ARM, 12), (TOOTH, 12)],
    colours=RED,
)
