"""Imu of One Piece as a shadow on the throne, before the face was seen: a red eye that shines in the dark, with a pale
ring in its middle. Drawn for this app after the anime."""

from drawing import Eye
from patterns.mihawk import stroke

EYE = Eye(
    name="虚の玉座",
    about="One Piece · Imu",
    level="Eternal",
    shapes=[(stroke(78, 2, 6, 80), 1), (stroke(112, 2, 6, 260), 1)],
    colours=[(0, (255, 48, 76)), (0.21, (255, 48, 76)), (0.23, (255, 224, 224)), (0.28, (255, 224, 224)),
             (0.30, (255, 48, 76)), (0.72, (244, 32, 60)), (0.94, (196, 16, 44)), (0.96, (64, 0, 16)), (1, (40, 0, 8))],
    pupil=0,
)
