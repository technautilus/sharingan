"""The ordinary eye of Naruto Uzumaki: clear blue, with a round pupil and one light at its left. His other eyes are
kyuubi, sennin and rikudo_sennin. Own drawings after the look of the anime."""

from drawing import Eye, disc, path

# A shape is black, and a highlight is white: so it is a hole in the pupil, and the middle of the iris is white. Tall and
# at the left, as the anime has it.
LIGHT = path("M 114,113 A 14,20 0 0 1 114,153 A 14,20 0 0 1 114,113 z")
PUPIL = disc(150, 150, 60).difference(LIGHT)

EYE = Eye(
    name="うずまきナルト",
    about="Naruto Uzumaki · his own eye",
    kind="tomoe",
    shapes=[(PUPIL, 1)],
    # Two flat tones of blue with clean edges, like a cel, and the thick black line around them.
    colours=[(0, (255, 255, 255)), (0.37, (255, 255, 255)), (0.39, (28, 78, 164)), (0.52, (28, 78, 164)),
             (0.54, (62, 132, 226)), (0.895, (62, 132, 226)), (0.915, (4, 8, 20)), (1, (4, 8, 20))],
    upright=1,
)
