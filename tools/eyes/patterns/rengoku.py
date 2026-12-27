"""Kyojuro Rengoku, of Demon Slayer: Kimetsu no Yaiba. Drawn after stills of the anime: a white dot in a red disc, in a
ring of gold. It is colours alone, and has no black shape."""

from drawing import Eye

WHITE, RED, PALE, GOLD, DEEP = (255, 255, 255), (214, 32, 20), (255, 228, 130), (255, 190, 52), (252, 166, 36)
LINE, RIM = (214, 112, 16), (104, 44, 6)

EYE = Eye(
    name="炼狱杏寿郎",
    about="鬼灭之刃 · 炼狱杏寿郎",
    level="Mangekyo",
    colours=[(0, WHITE), (0.115, WHITE), (0.135, RED), (0.50, RED), (0.52, PALE), (0.60, GOLD), (0.86, DEEP),
             (0.875, LINE), (0.90, LINE), (0.915, DEEP), (0.955, DEEP), (0.975, RIM), (1, RIM)],
)
