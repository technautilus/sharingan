"""The lens of a machine, in the manner of a story about robots: a lit core, rings of light, and a broken ring that turns.
It goes with the style and the character of the same name."""

from drawing import Eye, disc, path, sector


def band(radius, width, degrees, part):
    """A piece of a ring, around a direction."""
    ring = disc(150, 150, radius + width / 2).difference(disc(150, 150, radius - width / 2))
    return ring.intersection(sector(degrees, part))


CORE, GLASS, LIGHT, METAL = (224, 255, 255), (0, 30, 44), (40, 220, 240), (0, 92, 116)
AMBER = (255, 150, 20)

EYE = Eye(
    name="レンズ",
    about="Own design · machines",
    level="Mangekyo",
    shapes=[(band(112, 20, -90, 84), 3), (path("M 150,64 L 159,80 L 141,80 z"), 3), (band(140, 10, -60, 5), 12)],
    colours=[(0, CORE), (0.09, CORE), (0.13, LIGHT), (0.17, GLASS), (0.28, GLASS), (0.30, LIGHT), (0.34, LIGHT),
             (0.36, METAL), (0.60, METAL), (0.62, AMBER), (0.645, AMBER), (0.665, METAL), (0.84, LIGHT),
             (0.87, METAL), (1, GLASS)],
)
