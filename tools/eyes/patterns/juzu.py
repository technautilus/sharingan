"""A string of prayer beads: four large ones in the gaps of a wide ring, four small ones on a thin ring between them.
An eye of nobody in the series, designed and drawn for this app."""

from drawing import RED, Eye, disc, sector, turned

ORBIT, BEAD = 104, 24  # How far the large beads are from the middle, and their radius.
CORD = 10  # Half the width of the wide ring.
HALO = 9  # The red around a large bead.
SMALL = 58  # The radius of the thin ring. The iris draws it: it is no shape.

LARGE_BEAD = disc(150, 150 - ORBIT, BEAD)
SMALL_BEAD = turned(disc(150, 150 - SMALL, 13), 45)
# A quarter of the wide ring, from one large bead to the next.
RING = disc(150, 150, ORBIT + CORD).difference(disc(150, 150, ORBIT - CORD))
AROUND = disc(150, 150 - ORBIT, BEAD + HALO)
PIECE = RING.intersection(sector(-45, 90)).difference(AROUND.union(turned(AROUND, 90)))

EYE = Eye(
    name="数珠",
    about="Own design · beads on two rings",
    level="Mangekyo",
    shapes=[(LARGE_BEAD, 4), (PIECE, 4), (SMALL_BEAD, 4)],
    colours=RED,
    rings=[(SMALL, 5, 0.95)],
    pupil=23,
)
