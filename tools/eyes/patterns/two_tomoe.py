"""Two tomoe: the same eye with one more."""

from dataclasses import replace

from patterns.one_tomoe import EYE as ONE, TOP

EYE = replace(ONE, name="二勾玉", about="一级 写轮眼 · 洞察更强", shapes=[(TOP, 2)])
