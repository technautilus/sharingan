"""The eye of Naruto Uzumaki when Sage Mode and the Nine-Tails work together: the bar of the toad and the slit of the
fox lie across each other, and make a cross in a bright yellow iris."""

from drawing import Eye, path

SLIT = path("M 150,64 C 155,88 158.5,112 160,140 L 160,160 C 158.5,188 155,212 150,236 C 145,212 141.5,188 140,160 "
            "L 140,140 C 141.5,112 145,88 150,64 z")
BAR = path("M 80,143 C 100,141 120,140 140,140 L 160,140 C 180,140 200,141 220,143 C 227,145 227,155 220,157 "
           "C 200,159 180,160 160,160 L 140,160 C 120,160 100,159 80,157 C 73,155 73,145 80,143 z")

EYE = Eye(
    name="九尾仙人",
    about="Naruto Uzumaki · Sage Mode with the Nine-Tails",
    level="Eternal",
    shapes=[(SLIT.union(BAR), 1)],
    colours=[(0, (255, 236, 110)), (0.80, (255, 230, 80)), (0.82, (250, 204, 50)), (0.97, (250, 204, 50)),
             (0.99, (16, 8, 0)), (1, (16, 8, 0))],
)
