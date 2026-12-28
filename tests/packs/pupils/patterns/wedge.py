"""An eye for the tests: a slit that is wider above than below. Its middle lies above that of the eye, so its
outline is stored in a frame that is turned by a quarter."""

from drawing import Eye, path

WEDGE = path("M 150,76 C 171,100 172.5,128 150,204 C 127.5,128 129,100 150,76 z")

EYE = Eye(
    name="Wedge",
    kind="mangekyo",
    shapes=[(WEDGE, 1)],
    colours=[(0, (255, 190, 50)), (0.62, (252, 184, 48)), (0.80, (244, 168, 36)), (0.82, (218, 142, 28)),
             (0.935, (218, 142, 28)), (0.955, (12, 6, 0)), (1, (12, 6, 0))],
    upright=1,
    slit=WEDGE,
)
