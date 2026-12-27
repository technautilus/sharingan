"""The same creature, awake, because it has thought of food: the glint in its pupil is a rice ball with its strip of
seaweed. The iris is the orange of a persimmon, with a few sesame seeds in it."""

from drawing import Eye, disc, path, turned
from patterns.utouto import SMALL_GLINT

RICE = path("M 128,81 Q 139,81 146,93 L 170,137 Q 180,164 156,165 L 100,165 Q 76,164 86,137 L 110,93 Q 117,81 128,81 z")
# Rice is seen all around the seaweed: at the edge the strip would be lost in the pupil, and the rice ball were a house.
SEAWEED = path("M 110,130 L 146,130 L 146,156 L 110,156 z")
PUPIL = disc(150, 150, 86).difference(RICE.difference(SEAWEED)).difference(SMALL_GLINT)
SEED = turned(path("M 150,30 Q 156,40 150,48 Q 144,40 150,30 z"), 18)

EYE = Eye(
    name="おむすび",
    about="Own design · desk mascot",
    level="Mangekyo",
    shapes=[(PUPIL, 1), (SEED, 7)],
    colours=[(0, (255, 252, 244)), (0.52, (255, 252, 244)), (0.54, (168, 44, 8)), (0.64, (224, 84, 16)),
             (0.84, (255, 150, 44)), (0.93, (255, 186, 84)), (0.95, (140, 40, 8)), (1, (104, 28, 8))],
)
