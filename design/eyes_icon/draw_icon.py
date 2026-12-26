#!/usr/bin/env python3
"""Makes the launcher icon of Sharingan from a picture of the preview: three tomoe. Needs Pillow.

    python design/eyes_icon/draw_icon.py build/eyes_preview/out/eye-03.png
"""

from pathlib import Path
import sys

from PIL import Image, ImageDraw, ImageFilter

SIZE = 200  # As the other icons.
EYE = 164
HERE = Path(__file__).resolve().parent
sys.dont_write_bytecode = True
sys.path.insert(0, str(HERE.parent / "talk_icon"))
from draw_icons import save_pam, to_panel_colours

eye = Image.open(sys.argv[1]).convert("RGB").resize((EYE, EYE), Image.Resampling.LANCZOS)
border = (SIZE - EYE) // 2
sharp = Image.new("RGB", (SIZE, SIZE))
sharp.paste(eye, (border, border))
picture = sharp.filter(ImageFilter.GaussianBlur(9)).point(lambda value: round(value * 0.55))  # The light around it.
disc = Image.new("L", (SIZE * 4, SIZE * 4))
ImageDraw.Draw(disc).ellipse([border * 4 + 2, border * 4 + 2, (SIZE - border) * 4 - 3, (SIZE - border) * 4 - 3], fill=255)
picture.paste(sharp, mask=disc.resize((SIZE, SIZE), Image.Resampling.LANCZOS))
path = HERE.parents[1] / "main/assets/images/icon_eyes.pam"
save_pam(to_panel_colours(picture), path)
print(path)
