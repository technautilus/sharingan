"""Writes a launcher icon in the colours of the panel. Needs Pillow.

A picture is spread over the colours of the panel (RGB565) here, because bake_image.py only cuts the lower bits off.
"""

from pathlib import Path

from PIL import Image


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


def save_pam(image, name):
    """Writes the icon to main/assets/images, where the build takes it from."""
    path = Path(__file__).resolve().parents[2] / f"main/assets/images/{name}.pam"
    header = f"P7\nWIDTH {image.width}\nHEIGHT {image.height}\nDEPTH 3\nMAXVAL 255\nTUPLTYPE RGB\nENDHDR\n"
    path.write_bytes(header.encode("ascii") + image.tobytes())
    print(path)
