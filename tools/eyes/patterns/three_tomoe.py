"""Three tomoe: the same eye, full grown."""

from dataclasses import replace

from patterns.one_tomoe import EYE as ONE, TOP

EYE = replace(ONE, name="三勾玉", about="一级 写轮眼 · 完全成熟", shapes=[(TOP, 3)])
