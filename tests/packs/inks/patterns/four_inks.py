"""An eye for the tests: as many inks as an eye can have, one behind the other."""

from drawing import Eye, Ink, disc

EYE = Eye(
    name="Four inks",
    kind="mangekyo",
    colours=((90, 90, 90), (90, 90, 90), (90, 90, 90)),
    shapes=[(disc(150, 150, 30), 1)],
    inks=[Ink((255, 0, 0), [(disc(150, 60, 24), 3)]), Ink((0, 255, 0), [(disc(180, 60, 24), 3)], 0.9),
          Ink((0, 0, 255), [(disc(150, 80, 24), 3)], 0.8), Ink((255, 255, 255), [(disc(165, 66, 10), 3)], 0.7)],
)
