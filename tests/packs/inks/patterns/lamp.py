"""An eye for the tests: a square lamp in one ink, and a paler bar across it in another one. Nothing is black."""

from shapely.geometry import box

from drawing import Eye, Ink

EYE = Eye(
    name="Lamp",
    kind="mangekyo",
    colours=((40, 40, 120), (40, 40, 120), (40, 40, 120)),
    inks=[Ink((255, 200, 0), [(box(100, 100, 200, 200), 1)]), Ink((255, 255, 255), [(box(80, 140, 220, 160), 1)], 0.5, lit_strength=0)],
)
