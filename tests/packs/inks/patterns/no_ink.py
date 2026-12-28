"""An eye for the tests: the black shapes of facets.py, without its ink."""

from drawing import Eye, disc

EYE = Eye(
    name="No ink",
    kind="mangekyo",
    colours=((150, 150, 150), (150, 150, 150), (150, 150, 150)),
    shapes=[(disc(150, 70, 20), 6), (disc(150, 150, 40), 1)],
    core=(20, 30),
)
