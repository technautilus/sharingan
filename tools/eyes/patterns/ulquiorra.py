"""Ulquiorra Cifer, of Bleach: one flat emerald with a short slit, a little darker at the rim, in a thin line."""

from shapely import affinity

from drawing import Eye, path

# The slit of his second release: short, and widest a little above its middle. Here it is half as wide again.
SLIT = path("M 150,88 C 164,108 165,136 150,210 C 135,136 136,108 150,88 z")

EYE = Eye(
    name="ウルキオラ",
    about="Bleach",
    level="Mangekyo",
    shapes=[(affinity.scale(SLIT, 1.5, 1, origin=(150, 150)), 1)],
    colours=[(0, (48, 168, 124)), (0.80, (48, 168, 124)), (0.88, (36, 136, 102)), (0.94, (34, 128, 96)),
             (0.96, (14, 58, 46)), (1, (8, 34, 28))],
    upright=1,
    turns=False,
)
