"""An eye for the tests: a slit that is wider above than below, so it stands upright in one position only. It swings
back faster than others, and its power may not turn it."""

from drawing import Eye, path

WEDGE = path("M 150,88 C 171,108 172.5,136 150,210 C 127.5,136 129,108 150,88 z")

EYE = Eye(
    name="Wedge",
    level="Mangekyo",
    shapes=[(WEDGE, 1)],
    colours=[(0, (48, 168, 124)), (0.80, (48, 168, 124)), (0.88, (36, 136, 102)), (0.94, (34, 128, 96)),
             (0.96, (14, 58, 46)), (1, (8, 34, 28))],
    upright=1,
    upright_pace=9,
    turns=False,
)
