"""The eye of a small round creature that is falling asleep: a big soft pupil with one round glint and a small one, in the
brown of milk tea. The glint is what it has on its mind, and here that is nothing at all. In the two other eyes of the
pack `utouto` something else lies in the same place."""

from drawing import Eye, disc

# A shape is black, so a light in the pupil is a hole in it, and the middle of the iris under it is nearly white.
SMALL_GLINT = disc(184, 181, 11)
PUPIL = disc(150, 150, 78).difference(disc(130, 127, 27)).difference(SMALL_GLINT)

EYE = Eye(
    name="うとうと",
    about="Own design · desk mascot",
    level="Tomoe",
    shapes=[(PUPIL, 1)],
    colours=[(0, (255, 248, 232)), (0.48, (255, 248, 232)), (0.50, (96, 52, 28)), (0.62, (146, 88, 48)),
             (0.84, (216, 156, 96)), (0.93, (232, 180, 120)), (0.95, (92, 50, 28)), (1, (72, 38, 22))],
)
