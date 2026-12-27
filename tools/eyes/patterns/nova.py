"""Nova. Four ink strokes frame a pale eight-pointed compass rose."""

from drawing import Eye, path

# One quadrant. The long points stand on the axes, the shorter ones between them.
PETAL = path(
    "M 151,24 Q 156,117 164,118 Q 175,117 214,86 Q 183,125 182,136 Q 183,144 276,149 "
    "C 224,143 210,127 224,76 C 173,90 157,76 151,24 Z"
)

EYE = Eye(
    name="Nova",
    level="Mangekyo",
    shapes=[(PETAL, 4)],
    colours=[
        (0, (255, 250, 228)), (0.21, (255, 244, 252)), (0.37, (255, 192, 230)),
        (0.55, (255, 66, 156)), (0.69, (150, 40, 197)), (0.79, (67, 28, 151)),
        (0.88, (99, 103, 243)), (0.91, (64, 41, 147)), (1, (21, 14, 59)),
    ],
    upright=4,
    turns=False,
)
