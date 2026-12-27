"""Imu of One Piece, as the author coloured the eye on the cover of volume 116: a black pupil in a red middle, and amber
and yellow around it, with one bold line between two colours. Drawn for this app. The yellow is not here: it is the ball
of the eye, and the line before it the line around the iris. Both are in styles/imu.h, whose lids this eye wants."""

from drawing import Eye
from patterns.mihawk import stroke

EYE = Eye(
    name="イム",
    about="One Piece · Imu",
    level="Eternal",
    shapes=[(stroke(76, 9, 17, 200), 1)],
    colours=[(0, (232, 64, 48)), (0.49, (216, 44, 36)), (0.52, (255, 176, 16)), (1, (255, 192, 8))],
    pupil=27,
)
