"""An eye for the tests: black dots, three red ones, and a highlight of two shapes that does not turn with them."""

from drawing import Eye, Ink, disc

HIGHLIGHT = Ink((255, 255, 255), strength=0.9, lights=[(disc(110, 100, 20), 1), (disc(190, 200, 8), 1)])

EYE = Eye(
    name="Gleam",
    kind="mangekyo",
    colours=((90, 110, 90), (90, 110, 90), (90, 110, 90)),
    shapes=[(disc(150, 85, 14), 3), (disc(150, 150, 20), 1)],
    inks=[Ink((230, 20, 20), [(disc(150, 215, 16), 3)]), HIGHLIGHT],
)
