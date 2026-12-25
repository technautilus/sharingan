"""Draws docs/mac-monitor-mockup.svg: three screen directions with values measured on this Mac by sampler.c."""
import math
from pathlib import Path

CPU, GPU, TRACK_CPU, TRACK_GPU = "#338ced", "#e76624", "#12304f", "#4a2210"
INK, FAINT = "#E8ECF0", "#808890"
# One run of sampler.c at 1 Hz while a GPU load ran for 8 s.
cpu = [84, 83, 81, 84, 87, 80, 75, 82, 71, 70, 81, 74, 79, 77, 78, 77]
gpu = [5, 5, 5, 5, 95, 98, 98, 98, 98, 98, 98, 98, 96, 5, 5, 5]
out = []

def text(x, y, s, size, fill=INK, anchor="middle", weight=400):
    out.append(f'<text x="{x}" y="{y}" font-size="{size}" fill="{fill}" text-anchor="{anchor}" font-weight="{weight}">{s}</text>')

def arc(cx, cy, r, part, color, width):
    start, sweep = 135, 270 * part
    p = lambda a: (cx + r * math.cos(math.radians(a)), cy + r * math.sin(math.radians(a)))
    (x0, y0), (x1, y1) = p(start), p(start + sweep)
    out.append(f'<path d="M{x0:.1f} {y0:.1f}A{r} {r} 0 {int(sweep > 180)} 1 {x1:.1f} {y1:.1f}" fill="none" stroke="{color}" '
               f'stroke-width="{width}" stroke-linecap="round"/>')

def dot(x, y, color):
    out.append(f'<circle cx="{x}" cy="{y}" r="6" fill="{color}"/>')

def screen(i, title):
    cx = 253 + i * 500
    out.append(f'<circle cx="{cx}" cy="253" r="233" fill="#000"/>')
    text(cx, 528, title, 24, "#191919", weight=600)
    return cx

# A: two rings
x = screen(0, "A  Rings")
for r, v, c, t in ((212, .74, CPU, TRACK_CPU), (182, .98, GPU, TRACK_GPU)):
    arc(x, 253, r, 1, t, 18); arc(x, 253, r, v, c, 18)
text(x, 262, "97°", 104, weight=600); text(x, 174, "CPU temp", 24, FAINT)
dot(x - 126, 306, CPU); text(x - 112, 314, "CPU 74%", 24, anchor="start")
dot(x + 16, 306, GPU); text(x + 30, 314, "GPU 98%", 24, anchor="start")
text(x, 372, "74 W", 28); text(x, 406, "25 of 36 GB", 22, FAINT)

# B: four numbers
x = screen(1, "B  Numbers")
for dx, y, name, value, unit, c in ((-88, 150, "CPU", "74", "%", CPU), (88, 150, "GPU", "98", "%", GPU),
                                    (-88, 306, "CPU temp", "97", "°", None), (88, 306, "GPU temp", "84", "°", None)):
    text(x + dx, y - 26, name, 24, FAINT)
    out.append(f'<text x="{x + dx}" y="{y + 46}" font-size="76" fill="{INK}" text-anchor="middle" font-weight="600">{value}<tspan font-size="{34 if unit == "%" else 76}" fill="{FAINT if unit == "%" else INK}">{unit}</tspan></text>')
    if c:
        dark = TRACK_CPU if c == CPU else TRACK_GPU
        out.append(f'<rect x="{x + dx - 60}" y="{y + 64}" width="120" height="8" rx="4" fill="{dark}"/>'
                   f'<rect x="{x + dx - 60}" y="{y + 64}" width="{1.2 * int(value)}" height="8" rx="4" fill="{c}"/>')
text(x, 410, "74 W", 26); text(x, 440, "25 of 36 GB", 20, FAINT)

# C: history, one plot for each
x = screen(2, "C  History")
for y, name, value, series, c, temp in ((196, "CPU", 74, cpu, CPU, "97°"), (340, "GPU", 98, gpu, GPU, "84°")):
    w = 300
    pts = [(x - w / 2 + w * k / 11, y - 60 * v / 100) for k, v in enumerate(series[:12])]
    line = " ".join(f"{a:.1f},{b:.1f}" for a, b in pts)
    out.append(f'<line x1="{x - w / 2}" x2="{x + w / 2}" y1="{y}" y2="{y}" stroke="#2a323c" stroke-width="1"/>'
               f'<polyline points="{line}" fill="none" stroke="{c}" stroke-width="3" stroke-linejoin="round" stroke-linecap="round"/>'
               f'<circle cx="{pts[-1][0]}" cy="{pts[-1][1]:.1f}" r="6" fill="{c}"/>')
    text(x - w / 2, y - 76, name, 24, FAINT, "start")
    text(x + w / 2, y - 76, f"{value}%  {temp}", 34, INK, "end", 600)
text(x, 396, "74 W", 26); text(x, 426, "25 of 36 GB", 20, FAINT)

svg = (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1506 550" width="1506" height="550" '
       f'font-family="-apple-system, Helvetica, Arial, sans-serif"><rect width="1506" height="550" fill="#fff"/>{"".join(out)}</svg>\n')
Path(__file__).resolve().parents[2].joinpath("docs/mac-monitor-mockup.svg").write_text(svg)
