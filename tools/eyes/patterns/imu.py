"""Imu of One Piece, as the author coloured the eye on the cover of volume 116: a red middle with a black pupil, and
around it amber and yellow, with double lines between them. Drawn for this app."""

from drawing import Eye
from patterns.mihawk import stroke

EYE = Eye(
    name="イム",
    about="One Piece · Imu",
    level="Eternal",
    shapes=[(stroke(54, 9, 17, 200), 1), (stroke(93, 3, 6, 20), 1), (stroke(101, 3, 6, 130), 1),
            (stroke(137, 3, 7, 300), 1)],
    colours=[(0, (228, 60, 48)), (0.34, (212, 40, 36)), (0.36, (255, 176, 16)), (0.63, (255, 192, 8)),
             (0.65, (255, 236, 0)), (0.95, (255, 230, 0)), (0.97, (12, 8, 0)), (1, (8, 4, 0))],
    pupil=22,
)
