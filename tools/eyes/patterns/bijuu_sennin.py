"""The eye of Naruto Uzumaki when Sage Mode and the Nine-Tails work together: the bar of the toad and the slit of the
fox lie across each other, and make a cross in a bright yellow iris."""

from drawing import Eye, path

SLIT = path("M 150,82 C 156,82 160,92 162,108 C 164,122 166,130 174,134 L 174,166 C 166,170 164,178 162,192 "
            "C 160,208 156,218 150,218 C 144,218 140,208 138,192 C 136,178 134,170 126,166 L 126,134 "
            "C 134,130 136,122 138,108 C 140,92 144,82 150,82 z")
BAR = path("M 80,150 C 80,142 90,139 104,138 C 116,137 122,136 128,132 L 172,132 C 178,136 184,137 196,138 "
           "C 210,139 220,142 220,150 C 220,158 210,161 196,162 C 184,163 178,164 172,168 L 128,168 "
           "C 122,164 116,163 104,162 C 90,161 80,158 80,150 z")

EYE = Eye(
    name="九尾仙人",
    about="Naruto Uzumaki · Sage Mode with the Nine-Tails",
    level="Eternal",
    shapes=[(SLIT.union(BAR), 1)],
    colours=[(0, (255, 236, 110)), (0.80, (255, 230, 80)), (0.82, (250, 204, 50)), (0.97, (250, 204, 50)),
             (0.99, (16, 8, 0)), (1, (16, 8, 0))],
    upright=2,
    turns=False,
)
