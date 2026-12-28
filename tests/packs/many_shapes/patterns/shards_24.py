"""An eye for the tests: 24 shapes, each with an outline of its own, and none of them repeated."""

from drawing import RED, Eye, path, turned


def shard(place):
    """One of them: a curved splinter from the rim inwards. Every one has another length and another width."""
    long, wide, bent = 74 + 17 * (place * 5 % 4), 7 + place * 7 % 5, 5 + place * 3 % 7
    return turned(path(f"M {150 - wide},{6 + place % 3 * 3} L {150 + wide},{6 + place % 3 * 3} "
                       f"Q {150 + wide + bent},{6 + long / 2} 150,{6 + long} "
                       f"Q {150 - wide + bent},{6 + long / 2} {150 - wide},{6 + place % 3 * 3} z"), place * 360 / 24)


EYE = Eye(
    name="Shards 24",
    kind="eternal",
    shapes=[(shard(place), 1) for place in range(24)],
    colours=RED,
)
