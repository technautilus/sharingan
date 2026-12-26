#!/usr/bin/env python3
"""Puts one deliberate fault at a time into a copy of the app Sharingan and looks whether a test finds it.

    python3 tests/eye_faults.py [name ...]

Needs build/eyes_preview (see tools/eyes_preview/CMakeLists.txt). The copies are made in build/eye_faults and deleted
again. A fault that no test finds is a gap in the tests.
"""

from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/eye_faults"
SOURCES = ["model/eye_designs", "view/eye_figure", "view/eye_label", "view/eye_raster", "view/eye_screen", "view/iris",
           "view/lids"]
MODEL_TESTS = ["turntable_test", "eye_rhythm_test", "eye_shaking_test"]  # They need no other sources.
PICTURE_TESTS = ["eye_life_test", "eye_screen_test", "eye_rest_test", "eye_change_test", "eye_spin_test"]

FEEL, TURNTABLE, RHYTHM = "model/feel.h", "model/turntable.h", "model/rhythm.h"
LIFE, SHAKING, LIDS = "model/life.h", "model/shaking.h", "view/lids.cpp"
FIGURE, RASTER, SCREEN, LABEL, IRIS = (f"view/{name}.cpp" for name in ("eye_figure", "eye_raster", "eye_screen",
                                                                      "eye_label", "iris"))
FAULTS = {
    "no bounce at the end": (FEEL, "Bounce  = 0.046f", "Bounce  = 0.00011f"),
    "a bounce that is too large": (FEEL, "Bounce  = 0.046f", "Bounce  = 0.25f"),
    "the way back is not the way forward": (SCREEN, "possible && kind.backward", "false"),
    "a press forgets the speed of the hand": (FIGURE, "_speed = std::clamp(_speed + _hand_speed, -feel::TopSpeed, feel::TopSpeed);", "_speed = 0.0f;"),
    "a press drops the old shapes": (FIGURE, "_hand = _hand_speed = 0.0f;\n    freeze();", "_hand = _hand_speed = 0.0f;\n    _count = 0;"),
    "the eye turns against the finger": (FIGURE, "std::remainder(_hand + angle", "std::remainder(_hand - angle"),
    "holes are filled": (RASTER, "const int sign = down != hole", "const int sign = down != false"),
    "the end of the table by angle": (RASTER, "b >= 0 && b < Turn", "b >= 0 && b <= Turn"),
    "the kept table is used for another figure": (RASTER, "_store && figure.pattern() == _pattern", "_store"),
    "a blur of a whole turn without its table": (RASTER, "if (_even) flatten();", ""),
    "every second row of the iris is dark": (IRIS, "gain = s < RimStep ? light :", "gain = half ? light / 2 : s < RimStep ? light :"),
    "the brother's pattern does not come from the rim": (SCREEN, "backward, own_contours(to)", "backward, 1000"),
    "the own pattern does not land in its place": (FIGURE, "landing(pattern, direction, change.turn).value_or(change.turn)", "change.turn"),
    "a brother's part joins a pattern that is not there": (SCREEN, "_figure->holds((kind.backward ? to : from).contours)", "true"),
    "the own pattern is lost under the brother's part": (RASTER, "(cover >> 3) + kept[i]", "(cover >> 3)"),
    "a tap does not show the name": (SCREEN, "if (_wheel.touch(down, x, y, now)) _label.toggle();", "_wheel.touch(down, x, y, now);"),
    "the name stays bright when the app is left": (LABEL, "_presence * _words * light", "_presence * _words"),
    "a press brakes a fast eye": (FIGURE, "-feel::TopSpeed, feel::TopSpeed", "-MaxSpeed, MaxSpeed"),
    "a press brakes a fast eye a picture later": (FIGURE, "std::max(MaxSpeed, std::fabs(_speed))", "MaxSpeed"),
    "the pupil does not cover the gaps": (FEEL, ".swell    = 14.0f", ".swell    = 0.0f"),
    "outlines of an eye at rest are kept in a spin": (RASTER, "= !_turning && resting;", "= _kept || (!_turning && resting);"),
    "a tap with a small shake turns the eye": (TURNTABLE, "(_down || _lifted) && !_follows", "_down && !_follows"),
    "a tap counts at once": (TURNTABLE, "now - _up_time >= LostMs", "true"),
    "a lost finger cannot be a tap": (TURNTABLE, "            _lifted = false;\n            follow(x, y, now);", "            _lifted = false;\n            _tapped = true;\n            follow(x, y, now);"),
    "a stall counts for the start of the next pictures": (RHYTHM, "std::min(now - _began, Refresh)", "now - _began"),
    "a stall counts for how far a picture falls behind": (RHYTHM, "std::clamp(behind, int32_t(0), int32_t(Refresh))", "behind"),
    "refreshes are cut off instead of rounded": (RHYTHM, "(time < 0 ? time - half : time + half)", "(time + half)"),
    "no time to spare for a picture that falls further behind": (RHYTHM, "LastChance = 600", "LastChance = 100"),
    "nobody asks how far the strips may fall behind": (RHYTHM, "std::max(_behind, behind)", "_behind"),
    "no signal of the panel for 36 minutes": (RHYTHM, "if (since > UINT32_MAX - Refresh)", "if (int32_t(since) < 0)"),
    "a knock counts as a stroke": (SHAKING, "lasts >= feel::StrokeLeast", "true"),
    "a swing in one direction counts as shaking": (SHAKING, "times(now, last) > Against * strong * size", "false"),
    "a finger that pushes the watch counts as shaking": (SHAKING, "in_use ? feel::ShakeWait", "false ? feel::ShakeWait"),
    "the eye lives while it is used": (SCREEN, "_life.update(seconds, idle(), _shaken);", "_life.update(seconds, true, _shaken);"),
    "a fight goes to the same point again": (LIFE, "(_point + 1 + next() % (Points - 1)) % Points", "next() % Points"),
    "the iris is not narrower where it looks": (RASTER, "_next_gaze.less    = 1.0f - quick_root(narrow);", "_next_gaze.less    = 0.0f;"),
    "an old look is kept at rest": (RASTER, " || !(_gaze == _next_gaze)", ""),
    "the lids cut the resting iris": (LIDS, "int upper         = pose.open_upper + moved;", "int upper         = pose.open_upper + moved + 12 * Sub;"),
    "light between the closed lids": (LIDS, "const int over = Over * _closed >> 8;", "const int over = -Over * _closed >> 8;"),
}


def attempt(name):
    file, old, new = FAULTS[name]
    copy = OUT / "".join(c if c.isalnum() else "_" for c in name)
    app = copy / "main/apps/app_eyes"
    shutil.rmtree(copy, ignore_errors=True)
    shutil.copytree(ROOT / "main/apps/app_eyes", app)
    shutil.copytree(ROOT / "tests", copy / "tests")
    text = (app / file).read_text()
    if text.count(old) < 1:
        return name, "CANNOT BE MADE: the code has changed"
    (app / file).write_text(text.replace(old, new))

    preview = ROOT / "build/eyes_preview/mooncake-ui"
    flags = ["-std=c++20", "-O2", "-w", f"-I{copy}/main", f"-I{ROOT}/main", f"-I{ROOT}/main/assets/fonts",
             f"-I{ROOT}/components/mooncake-ui/include"]
    libraries = [f"{preview}/libmcui_render.a", f"{preview}/libmcui_core.a"]

    def found(test, objects):
        subprocess.run(["c++", *flags, f"{copy}/tests/{test}.cpp", *objects, *(libraries if objects else []), "-o",
                        f"{copy}/{test}"], check=True)
        return subprocess.run([f"{copy}/{test}"], capture_output=True).returncode != 0

    def search():
        for test in MODEL_TESTS if file in (TURNTABLE, RHYTHM, SHAKING) else []:
            if found(test, []):
                return f"found by {test}"
        objects = []
        for source in SOURCES:
            objects.append(f"{copy}/{Path(source).name}.o")
            subprocess.run(["c++", *flags, "-c", f"{app}/{source}.cpp", "-o", objects[-1]], check=True)
        for test in PICTURE_TESTS:
            if found(test, objects):
                return f"found by {test}"
        return "NOT FOUND"

    result = search()
    shutil.rmtree(copy)
    return name, result


names = sys.argv[1:] or list(FAULTS)
missed = 0
with ThreadPoolExecutor(3) as pool:
    for name, result in pool.map(attempt, names):
        missed += not result.startswith("found")
        print(f"{name}: {result}", flush=True)
print(f"{len(names)} faults, {missed} not found")
sys.exit(missed > 0)
