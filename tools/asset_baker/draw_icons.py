"""Draw the launcher icons of Talk, Monitor and Settings as PAM images. Needs Pillow.

python3 tools/asset_baker/draw_icons.py [output directory]
"""

import math
from pathlib import Path
import sys

from PIL import Image, ImageChops, ImageDraw, ImageFilter

SIZE = 280  # IconSize in launcher_scene.h.
FINE = 4    # Drawn this much larger, then scaled down.
WIDE = SIZE * FINE
MIDDLE = WIDE / 2
IMAGES = Path(__file__).resolve().parents[2] / "main/assets/images"


def mask():
    return Image.new("L", (WIDE, WIDE), 0)


def at(radius, degrees):
    """A place that far from the middle, clockwise from the top."""
    angle = math.radians(degrees)
    return MIDDLE + radius * FINE * math.sin(angle), MIDDLE - radius * FINE * math.cos(angle)


def disc(target, center, radius):
    x, y = center
    radius *= FINE
    ImageDraw.Draw(target).ellipse((x - radius, y - radius, x + radius, y + radius), fill=255)


def circle(radius, center=(MIDDLE, MIDDLE)):
    shape = mask()
    disc(shape, center, radius)
    return shape


def stroke(points, width):
    """A line of round dots, so that its ends and corners are round."""
    shape = mask()
    for (x0, y0), (x1, y1) in zip(points, points[1:]):
        steps = max(1, int(math.hypot(x1 - x0, y1 - y0) / 2))
        for i in range(steps + 1):
            disc(shape, (x0 + (x1 - x0) * i / steps, y0 + (y1 - y0) * i / steps), width / 2)
    return shape


def arc(radius, width, start, end):
    steps = int(abs(end - start) * 2)
    return stroke([at(radius, start + (end - start) * i / steps) for i in range(steps + 1)], width)


def spot(x, y):
    """Relative to the middle, in pixels of the icon."""
    return MIDDLE + x * FINE, MIDDLE + y * FINE


def diagonal(first, second):
    """A gradient from the upper left to the lower right."""
    small = Image.new("RGB", (64, 64))
    small.putdata([tuple(round(a + (b - a) * (x + y) / 126) for a, b in zip(first, second))
                   for y in range(64) for x in range(64)])
    return small.resize((WIDE, WIDE), Image.Resampling.BICUBIC)


def radial(first, second, radius):
    small = Image.new("RGB", (140, 140))
    small.putdata([tuple(round(a + (b - a) * min(1.0, math.hypot(x - 69.5, y - 69.5) * SIZE / 140 / radius))
                         for a, b in zip(first, second)) for y in range(140) for x in range(140)])
    return small.resize((WIDE, WIDE), Image.Resampling.BICUBIC)


def scaled(shape, part):
    return shape.point(lambda value: round(value * part))


def glow(picture, shape, paint, blur, strength):
    # Blurred at the final size. It is the same, and much quicker.
    soft = shape.resize((SIZE, SIZE), Image.Resampling.BOX).filter(ImageFilter.GaussianBlur(blur))
    picture.paste(paint, (0, 0), scaled(soft.resize((WIDE, WIDE), Image.Resampling.BICUBIC), strength))


def edge(picture, shape, color, width, strength):
    inner = shape.filter(ImageFilter.MinFilter(2 * round(width * FINE / 2) + 1))
    picture.paste(Image.new("RGB", (WIDE, WIDE), color), (0, 0), scaled(ImageChops.subtract(shape, inner), strength))


def talk():
    picture = Image.new("RGB", (WIDE, WIDE))
    colors = diagonal((58, 158, 255), (132, 92, 246))
    dots = mask()
    for radius, size, turn in ((92, 5.0, 10), (109, 7.0, 0), (128, 9.0, 10)):
        for i in range(18):
            disc(dots, at(radius, turn + 20 * i), size)
    glow(picture, dots, colors, 5, 0.55)
    picture.paste(colors, (0, 0), scaled(dots, 0.85))
    plate = circle(78)
    glow(picture, plate, colors, 8, 0.75)
    picture.paste(diagonal((112, 178, 255), (112, 84, 250)), (0, 0), plate)
    edge(picture, plate, (225, 235, 255), 1.6, 0.8)
    microphone = stroke([spot(0, -36), spot(0, -10)], 40)
    cup = [spot(35 * math.cos(math.radians(a)), -8 + 35 * math.sin(math.radians(a))) for a in range(0, 181, 3)]
    for part in (stroke(cup, 8), stroke([spot(0, 27), spot(0, 46)], 8), stroke([spot(-16, 47), spot(16, 47)], 8)):
        microphone = ImageChops.lighter(microphone, part)
    picture.paste(diagonal((255, 255, 255), (232, 230, 250)), (0, 0), microphone)
    return picture


def monitor():
    picture = Image.new("RGB", (WIDE, WIDE))
    for radius, end, first, second in ((121, 62, (84, 158, 246), (66, 148, 250)), (84, 4, (240, 130, 72), (238, 112, 50))):
        track = arc(radius, 28, -137, 137)
        picture.paste(Image.new("RGB", (WIDE, WIDE), (44, 44, 48)), (0, 0), track)
        edge(picture, track, (150, 150, 156), 1.4, 0.6)
        bar = arc(radius, 28, -137, end)
        paint = diagonal(first, second)
        shine = Image.new("RGB", (WIDE, WIDE))
        glow(shine, bar, paint, 6, 0.8)
        picture = ImageChops.lighter(picture, shine)
        picture.paste(paint, (0, 0), bar)
        edge(picture, bar, (235, 240, 250), 1.6, 0.7)
    pulse = stroke([spot(-50, 3), spot(-26, 3), spot(-8, -34), spot(12, 38), spot(27, 3), spot(50, 3)], 11)
    picture.paste(diagonal((255, 255, 255), (232, 230, 250)), (0, 0), pulse)
    return picture


def settings():
    picture = Image.new("RGB", (WIDE, WIDE))
    corners = []
    for tooth in range(8):
        for turn, radius in ((-19.5, 105), (-12.5, 133), (12.5, 133), (19.5, 105)):
            corners.append(at(radius, 45 * tooth + 22.5 + turn))
    gear = mask()
    ImageDraw.Draw(gear).polygon(corners, fill=255)
    # Rounds the corners.
    gear = gear.filter(ImageFilter.GaussianBlur(5 * FINE)).point(lambda value: 255 if value >= 128 else 0)
    glow(picture, gear, Image.new("RGB", (WIDE, WIDE), (38, 190, 205)), 9, 0.45)
    picture.paste(radial((84, 232, 244), (112, 116, 122), 122), (0, 0), gear)
    edge(picture, gear, (232, 244, 246), 1.8, 0.85)
    hub = circle(49)
    glow(picture, hub, Image.new("RGB", (WIDE, WIDE), (90, 240, 255)), 9, 0.7)
    picture.paste(radial((74, 240, 255), (48, 214, 234), 49), (0, 0), hub)
    edge(picture, hub, (225, 252, 255), 1.8, 0.9)
    return picture


def main():
    output = Path(sys.argv[1]) if len(sys.argv) > 1 else IMAGES
    for name, draw in (("talk", talk), ("monitor", monitor), ("setup", settings)):
        picture = draw().resize((SIZE, SIZE), Image.Resampling.LANCZOS)
        header = f"P7\nWIDTH {SIZE}\nHEIGHT {SIZE}\nDEPTH 3\nMAXVAL 255\nTUPLTYPE RGB\nENDHDR\n"
        (output / f"icon_{name}.pam").write_bytes(header.encode("ascii") + picture.tobytes())


if __name__ == "__main__":
    main()
