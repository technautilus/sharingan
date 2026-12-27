"""Imu of One Piece as a shadow on the throne, before the face was seen: a flat red that shines in the dark, with one thin
pale ring and a small upright mark in it. Drawn for this app after the anime. It wants the lids of
styles/imu_shadow.h, which leave only two small triangles of white."""

from drawing import Eye, path

MARK = path("M 150,134 C 156,142 156,158 150,166 C 144,158 144,142 150,134 z")

EYE = Eye(
    name="虚の玉座",
    about="One Piece · Imu",
    level="Eternal",
    shapes=[(MARK, 1)],
    colours=[(0, (240, 36, 68)), (0.27, (248, 40, 72)), (0.29, (255, 176, 192)), (0.34, (255, 176, 192)),
             (0.36, (248, 40, 72)), (0.80, (240, 36, 68)), (1, (216, 24, 56))],
    pupil=0,
)
