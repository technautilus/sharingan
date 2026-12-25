#!/usr/bin/env python3
"""Draws three designs for the launcher icon of Talk and writes them as PAM files. Needs Pillow.

Every shape is drawn 8 times larger than the icon and averaged down, so all edges are smooth. The look follows the
stock icons: a coloured light behind frosted glass, a thin bright edge lit from the top left, and a glow on black.
The result is spread over the colours of the panel (RGB565) here, because bake_image.py only cuts the lower bits off.
"""

import math
from pathlib import Path

from PIL import Image, ImageChops, ImageDraw, ImageFilter

SIZE = 200  # The icon, in pixels. All lengths below are in these pixels.
SCALE = 8
FULL = SIZE * SCALE

# Colours of the Talk screen, from main/apps/app_talk/view/theme.h.
TALK = (0xFF, 0x40, 0x50)
TALK_WARM = (0xFF, 0x8A, 0x3C)
HANDS_FREE = (0x3A, 0xA0, 0xFF)
HANDS_FREE_DEEP = (0x8A, 0x6C, 0xFF)
WHITE = (255, 255, 255)
BLACK = (0, 0, 0)


def mix(first, second, part):
    return tuple(round(a + (b - a) * part) for a, b in zip(first, second))


# ---------------------------------- Shapes: masks of FULL x FULL, 255 inside ----------------------------------


def empty():
    return Image.new("L", (FULL, FULL), 0)


def draw_on(mask):
    pen = ImageDraw.Draw(mask)

    def box(x0, y0, x1, y1):
        return [round(x0 * SCALE), round(y0 * SCALE), round(x1 * SCALE) - 1, round(y1 * SCALE) - 1]

    return pen, box


def disc(x, y, radius, mask=None):
    mask = mask or empty()
    pen, box = draw_on(mask)
    pen.ellipse(box(x - radius, y - radius, x + radius, y + radius), fill=255)
    return mask


def pill(x0, y0, x1, y1, mask=None):
    """A bar with fully round ends."""
    mask = mask or empty()
    pen, box = draw_on(mask)
    pen.rounded_rectangle(box(x0, y0, x1, y1), radius=min(x1 - x0, y1 - y0) * SCALE / 2, fill=255)
    return mask


def cradle(x, y, radius, width, top, mask=None):
    """The U that holds a microphone: half a ring below y, with straight arms up to top."""
    mask = mask or empty()
    ring = ImageChops.subtract(disc(x, y, radius + width / 2), disc(x, y, radius - width / 2))
    pen, box = draw_on(ring)
    pen.rectangle(box(0, 0, SIZE, y), fill=0)
    mask.paste(255, mask=ring)
    for side in (x - radius, x + radius):
        pill(side - width / 2, top, side + width / 2, y + width / 2, mask)
        # The lower end of the arm is part of the ring, so only its upper end is round.
    return ImageChops.lighter(mask, ring)


def union(*masks):
    result = masks[0]
    for mask in masks[1:]:
        result = ImageChops.lighter(result, mask)
    return result


def cut(mask, hole):
    return ImageChops.subtract(mask, hole)


def blur(image, radius):
    return image.filter(ImageFilter.GaussianBlur(radius * SCALE))


def soften_corners(mask, radius):
    """Rounds every corner, inner ones too."""
    return blur(mask, radius).point(lambda value: 255 if value >= 128 else 0)


def shrink(mask, width):
    """The mask without a band of this width along its edge."""
    result = mask
    for step in range(32):
        angle = math.tau * step / 32
        moved = ImageChops.offset(
            mask, round(math.cos(angle) * width * SCALE), round(math.sin(angle) * width * SCALE)
        )
        result = ImageChops.darker(result, moved)
    return result


def opacity(mask, part):
    return mask.point(lambda value: round(value * part))


# ---------------------------------------------- Colours and light ----------------------------------------------


def ramp(stops, start, end):
    """A straight colour gradient through (place 0..1, colour) stops, from start to end in icon pixels."""
    small = Image.new("RGB", (SIZE, SIZE))
    dx, dy = end[0] - start[0], end[1] - start[1]
    length = dx * dx + dy * dy
    pixels = []
    for y in range(SIZE):
        for x in range(SIZE):
            place = min(1.0, max(0.0, ((x + 0.5 - start[0]) * dx + (y + 0.5 - start[1]) * dy) / length))
            for (low, first), (high, second) in zip(stops, stops[1:]):
                if place <= high:
                    pixels.append(mix(first, second, (place - low) / (high - low)))
                    break
    small.putdata(pixels)
    return small.resize((FULL, FULL), Image.Resampling.BICUBIC)


def shade(first, second, start, end):
    """The same gradient as a mask, first and second are 0..1."""
    return ramp([(0, (round(first * 255),) * 3), (1, (round(second * 255),) * 3)], start, end).getchannel("R")


def lay(picture, colour, mask):
    """Paints a colour or an image over the picture where the mask is."""
    if isinstance(colour, tuple):
        colour = Image.new("RGB", (FULL, FULL), colour)
    return Image.composite(colour, picture, mask)


def shine(picture, colour, mask):
    """Adds light, as a glow does on black."""
    light = lay(Image.new("RGB", (FULL, FULL)), colour, mask)
    return ImageChops.screen(picture, light)


def edge(picture, mask, bright=0.95, dim=0.35, width=1.0):
    """The thin line of light on the edge of a piece of glass, brightest at the top left."""
    line = cut(mask, shrink(mask, width))
    left, top, right, bottom = (value / SCALE for value in mask.getbbox())
    light = shade(bright, dim, (left, top), (right, bottom))
    return lay(picture, WHITE, ImageChops.multiply(line, light))


def inner_shadow(picture, mask, depth, part, colour=BLACK):
    """Darkens the inside along the edge, which makes glass look thick."""
    outside = blur(ImageChops.invert(mask), depth)
    return lay(picture, colour, ImageChops.multiply(opacity(outside, part), mask))


def glass(picture, mask, frost=(0.46, 0.30), blurred=5.0, shadow=0.45):
    """A piece of frosted glass over the picture: what is behind it blurs and gets a veil of white."""
    left, top, right, bottom = (value / SCALE for value in mask.getbbox())
    behind = blur(picture, blurred)
    behind = lay(behind, WHITE, shade(*frost, (left, top), (right, bottom)))
    picture = Image.composite(behind, picture, mask)
    picture = inner_shadow(picture, mask, 5.0, shadow)
    return edge(picture, mask)


def symbol(picture, mask, shadow=(0, 0, 0), part=0.30):
    """A white sign on top of everything, with a soft shadow below it."""
    dark = ImageChops.offset(blur(mask, 2.5), 0, round(1.5 * SCALE))
    picture = lay(picture, shadow, opacity(dark, part))
    top, bottom = mask.getbbox()[1] / SCALE, mask.getbbox()[3] / SCALE
    return lay(picture, ramp([(0, WHITE), (1, (0xEC, 0xE6, 0xF4))], (0, top), (0, bottom)), mask)


def fade_out(picture, width=14):
    """Ends every glow before the border, where the launcher would show the cut as a straight line."""
    small = Image.new("L", (SIZE, SIZE))
    near = [min(1.0, min(at, SIZE - 1 - at) / width) for at in range(SIZE)]
    ease = [part * part * (3 - 2 * part) for part in near]
    small.putdata([round(255 * across * down) for down in ease for across in ease])
    return lay(black(), picture, small.resize((FULL, FULL), Image.Resampling.BICUBIC))


def black():
    return Image.new("RGB", (FULL, FULL))


# --------------------------------------------------- Designs ---------------------------------------------------


def design_a():
    """The microphone itself is the object: a red-hot core in a glass capsule, on a glass stand."""
    x = 100
    shell = pill(x - 38, 19, x + 38, 129)
    core = pill(x - 27, 30, x + 27, 118)
    stand = union(
        cradle(x, 91, 54, 13, 81),
        pill(x - 7, 141, x + 7, 177),
        pill(x - 32, 167, x + 32, 182),
    )
    stand = soften_corners(stand, 2.0)
    heat = ramp([(0, TALK_WARM), (0.55, mix(TALK_WARM, TALK, 0.75)), (1, TALK)], (80, 30), (120, 118))

    picture = shine(black(), heat, opacity(blur(shell, 10), 0.85))
    picture = shine(picture, heat, opacity(blur(disc(x, 138, 26), 14), 0.75))
    picture = shine(picture, heat, opacity(blur(core, 5), 0.8))
    picture = glass(picture, stand, frost=(0.46, 0.34), shadow=0.25)
    picture = glass(picture, shell, frost=(0.36, 0.22))
    picture = lay(picture, heat, core)
    picture = inner_shadow(picture, core, 6, 0.45, (0xB0, 0x10, 0x28))
    picture = edge(picture, core, 0.8, 0.45)

    # The grille is made of dots, as the rings of the Talk screen.
    grille = empty()
    for row, count in enumerate((2, 3, 2)):
        for column in range(count):
            disc(x + (column - (count - 1) / 2) * 15.5, 60 + row * 13.5, 5.0, grille)
    return symbol(picture, grille, (0x90, 0x08, 0x20))


def design_b():
    """The Talk screen in small: the voice leaves the microphone as rings of dots."""
    x = y = 100
    slots = 18
    tint = ramp([(0, HANDS_FREE), (1, HANDS_FREE_DEEP)], (45, 35), (155, 165))
    dots, light = empty(), empty()
    for ring, (radius, size, strength) in enumerate([(58, 4.0, 1.0), (69.5, 5.0, 0.92), (81.5, 6.0, 0.82)]):
        for slot in range(slots):
            turn = (slot + 0.5 * (ring % 2)) / slots
            # Two soft arms, as on the Talk screen while it listens.
            wave = 0.5 + 0.5 * math.cos(math.tau * (2 * turn - 0.25 - 0.12 * ring))
            angle = math.tau * turn
            place = x + math.sin(angle) * radius, y - math.cos(angle) * radius, size * (0.72 + 0.28 * wave)
            disc(*place, dots)
            light.paste(round(255 * strength * (0.70 + 0.30 * wave)), mask=disc(*place))
    orb = disc(x, y, 48)

    picture = shine(black(), tint, opacity(blur(orb, 11), 0.75))
    picture = shine(picture, tint, opacity(blur(light, 5), 0.60))
    picture = lay(picture, BLACK, dots)
    picture = lay(picture, tint, light)
    picture = lay(picture, tint, orb)
    picture = lay(picture, WHITE, ImageChops.multiply(orb, shade(0.34, 0.0, (66, 66), (134, 134))))
    picture = inner_shadow(picture, orb, 6, 0.35, (0x20, 0x10, 0x80))
    picture = edge(picture, orb)
    sign = union(
        pill(x - 11.5, 66, x + 11.5, 105),
        cradle(x, 94, 20, 6, 90),
        pill(x - 3, 112, x + 3, 129),
        pill(x - 12.5, 125, x + 12.5, 131),
    )
    return symbol(picture, sign, (0x20, 0x10, 0x80))


def design_c():
    """Words: a glass speech bubble, lit warm and cool from behind, with the wave of a voice in it."""
    body = disc(101, 95, 74)
    pen, _ = draw_on(body)
    tail = [(38, 126), (94, 165), (31, 177)]
    pen.polygon([(px * SCALE, py * SCALE) for px, py in tail], fill=255)
    bubble = soften_corners(body, 5)

    picture = shine(black(), TALK_WARM, opacity(blur(disc(69, 128, 44), 11), 1.0))
    picture = shine(picture, TALK, opacity(blur(disc(80, 74, 48), 11), 0.95))
    picture = shine(picture, HANDS_FREE_DEEP, opacity(blur(disc(130, 98, 47), 11), 1.0))
    picture = glass(picture, bubble, frost=(0.30, 0.18), blurred=8)
    wave = empty()
    for index, half in enumerate((11, 27, 40, 21, 11)):
        middle = 101 + (index - 2) * 21
        pill(middle - 6, 95 - half, middle + 6, 95 + half, wave)
    return symbol(picture, wave, (0x50, 0x08, 0x40))


DESIGNS = {"a": design_a, "b": design_b, "c": design_c}


# ----------------------------------------------------- Output -----------------------------------------------------


def to_panel_colours(image):
    """Rounds to RGB565 and hands the error on to the next pixels, so soft glows show no steps. Black stays black."""
    width, height = image.size
    source = image.tobytes()
    result = bytearray(len(source))
    for channel, bits in enumerate((5, 6, 5)):
        top = (1 << bits) - 1
        below = [0.0] * (width + 2)
        for y in range(height):
            ahead, here, below = 0.0, below, [0.0] * (width + 2)
            for x in range(width):
                at = (y * width + x) * 3 + channel
                if max(source[at - channel : at - channel + 3]) < 3:
                    ahead = 0.0
                    continue
                wanted = source[at] + ahead + here[x + 1]
                level = min(top, max(0, round(wanted * top / 255)))
                error = wanted - level * 255 / top
                result[at] = level << (8 - bits) | level >> (2 * bits - 8)
                ahead = error * 7 / 16
                below[x] += error * 3 / 16
                below[x + 1] += error * 5 / 16
                below[x + 2] += error / 16
    return Image.frombytes("RGB", image.size, bytes(result))


def save_pam(image, path):
    header = f"P7\nWIDTH {image.width}\nHEIGHT {image.height}\nDEPTH 3\nMAXVAL 255\nTUPLTYPE RGB\nENDHDR\n"
    path.write_bytes(header.encode("ascii") + image.tobytes())


def main():
    folder = Path(__file__).resolve().parent
    for name, design in DESIGNS.items():
        path = folder / f"icon_talk_{name}.pam"
        save_pam(to_panel_colours(fade_out(design()).reduce(SCALE)), path)
        print(path)


if __name__ == "__main__":
    main()
