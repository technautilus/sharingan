"""An eye for the tests: black dots around a black ring, and between them six red facets, each with a hole."""

from drawing import Eye, Ink, disc

EYE = Eye(
    name="Facets",
    kind="mangekyo",
    colours=((150, 150, 150), (150, 150, 150), (150, 150, 150)),
    shapes=[(disc(150, 70, 20), 6), (disc(150, 150, 40), 1)],
    inks=[Ink((230, 20, 20), [(disc(190, 81, 24).difference(disc(190, 81, 8)), 6), (disc(150, 150, 15), 1)])],
    core=(20, 30),
)
