"""A soft, sparkling eye in the manner of a romantic comedy: a large pupil with two highlights, in an iris that goes from
violet to pink. It goes with the style and the character of the same name."""

from drawing import Eye, disc, path

SPARK = path("M 124,82 Q 128,119 160,124 Q 128,129 124,166 Q 120,129 88,124 Q 120,119 124,82 z")
# A shape is black, and a highlight is white: so it is a hole in the pupil, and the middle of the iris is white.
PUPIL = disc(150, 150, 74).difference(SPARK).difference(disc(181, 180, 13)).difference(disc(186, 120, 6))

EYE = Eye(
    name="金平糖",
    about="Own design · romantic comedy",
    level="Mangekyo",
    shapes=[(PUPIL, 1)],
    colours=[(0, (255, 250, 255)), (0.45, (255, 250, 255)), (0.49, (70, 28, 130)), (0.62, (132, 52, 184)),
             (0.80, (240, 112, 196)), (0.91, (255, 190, 220)), (0.94, (120, 40, 130)), (1, (72, 20, 96))],
)
