"""An eye for the tests: another pattern with other colours, and the highlight of `gleam`."""

from drawing import Eye, Ink, disc

HIGHLIGHT = Ink((255, 255, 255), strength=0.9, lights=[(disc(110, 100, 20), 1), (disc(190, 200, 8), 1)])

EYE = Eye(
    name="Gleam too",
    kind="mangekyo",
    colours=((90, 90, 130), (90, 90, 130), (90, 90, 130)),
    shapes=[(disc(150, 80, 18), 4)],
    inks=[Ink((20, 60, 230), [(disc(200, 100, 12), 4)]), Ink((230, 200, 20), [(disc(150, 150, 24), 1)]), HIGHLIGHT],
)
