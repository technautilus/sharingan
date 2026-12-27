"""Imu of One Piece, as the author coloured the eye on the cover of volume 116: a black pupil in a red middle, and amber
and yellow around it, with one bold line between two colours. Drawn for this app. It wants the lids of
styles/throne.h, which leave little of it but the yellow."""

from drawing import Eye
from patterns.mihawk import stroke

EYE = Eye(
    name="イム",
    about="One Piece · Imu",
    level="Eternal",
    shapes=[(stroke(53, 6, 12, 200), 1), (stroke(99, 5, 9, 20), 1)],
    colours=[(0, (232, 64, 48)), (0.34, (216, 44, 36)), (0.36, (255, 176, 16)), (0.65, (255, 192, 8)),
             (0.67, (255, 236, 0)), (0.96, (255, 230, 0)), (0.98, (12, 8, 0)), (1, (8, 4, 0))],
    pupil=20,
)
