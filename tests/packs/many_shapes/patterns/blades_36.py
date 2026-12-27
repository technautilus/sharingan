"""An eye for the tests: 36 shapes, which are 3 outlines repeated twelve times each."""

from drawing import RED, Eye, path

ARM = path("M 150,8 C 186,40 190,84 158,128 L 150,136 C 164,92 160,52 150,8 z")
TOOTH = path("M 172,3 C 190,22 196,46 186,70 C 182,46 176,24 172,3 z")
INNER = path("M 150,72 C 166,86 168,108 156,122 C 156,102 154,88 150,72 z")

EYE = Eye(
    name="Blades 36",
    kind="mangekyo",
    shapes=[(ARM, 12), (TOOTH, 12), (INNER, 12)],
    colours=RED,
)
