#!/usr/bin/env python3
"""Makes the launcher icon of Sharingan from a picture of the preview: three tomoe. Needs Pillow.

    python tools/icons/sharingan.py build/eyes_preview/out/eye-03.png
"""

import sys

from PIL import Image, ImageDraw, ImageFilter

from brushes import save_pam, to_panel_colours

SIZE = 200  # As the other icons.
EYE = 164
IRIS = 196  # Pixels that the iris takes in the picture, from its middle: feel::IrisSize of the screen.

screen = Image.open(sys.argv[1]).convert("RGB")
left, top = (screen.width - IRIS) // 2, (screen.height - IRIS) // 2
eye = screen.crop((left, top, left + IRIS, top + IRIS)).resize((EYE, EYE), Image.Resampling.LANCZOS)
border = (SIZE - EYE) // 2
sharp = Image.new("RGB", (SIZE, SIZE))
sharp.paste(eye, (border, border))
picture = sharp.filter(ImageFilter.GaussianBlur(9)).point(lambda value: round(value * 0.55))  # The light around it.
disc = Image.new("L", (SIZE * 4, SIZE * 4))
ImageDraw.Draw(disc).ellipse([border * 4 + 2, border * 4 + 2, (SIZE - border) * 4 - 3, (SIZE - border) * 4 - 3], fill=255)
picture.paste(sharp, mask=disc.resize((SIZE, SIZE), Image.Resampling.LANCZOS))
save_pam(to_panel_colours(picture), "icon_eyes")
