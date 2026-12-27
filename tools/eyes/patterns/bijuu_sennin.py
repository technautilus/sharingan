"""The eye of Naruto Uzumaki when Sage Mode and the Nine-Tails work together: the bar of the toad and the slit of the
fox lie across each other, and make a cross in a bright yellow iris."""

from drawing import Eye, path

SLIT = path("M 150,64 C 160,88 167,112 170,130 L 170,170 C 167,188 160,212 150,236 C 140,212 133,188 130,170 "
            "L 130,130 C 133,112 140,88 150,64 z")
BAR = path("M 82,136 C 102,132 116,130 130,130 L 170,130 C 184,130 198,132 218,136 C 228,140 228,160 218,164 "
           "C 198,168 184,170 170,170 L 130,170 C 116,170 102,168 82,164 C 72,160 72,140 82,136 z")

EYE = Eye(
    name="九尾仙人",
    about="Naruto Uzumaki · Sage Mode with the Nine-Tails",
    level="Eternal",
    shapes=[(SLIT.union(BAR), 1)],
    colours=[(0, (255, 236, 110)), (0.76, (255, 230, 80)), (0.78, (250, 194, 36)), (0.90, (250, 194, 36)),
             (0.92, (16, 8, 0)), (1, (16, 8, 0))],
)
