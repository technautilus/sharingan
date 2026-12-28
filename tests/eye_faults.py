#!/usr/bin/env python3
"""Puts one deliberate fault at a time into a copy of the app with the eye and looks whether a test finds it.

    python3 tests/eye_faults.py [name ...]

The copies are made in build/eye_faults and deleted again. A fault that no test finds is a gap in the tests.
"""

from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/eye_faults"
SOURCES = ["packs/eye_designs", "engine/view/eye_figure", "engine/view/eye_raster", "engine/view/eye_screen", "engine/view/halo", "engine/view/inversion", "engine/view/iris",
           "engine/view/lids", "engine/view/lid_line", "engine/view/skin", "engine/view/paint", "engine/view/tears"]
MODEL_TESTS = ["turntable_test", "eye_rhythm_test", "eye_shaking_test", "eye_input_test", "eye_words_test"]  # They need no other sources.
PICTURE_TESTS = ["eye_iris_test", "effects/negative_test", "effects/blood_test", "eye_life_test", "eye_style_test", "effects/turn_test",
                 "effects/afterimage_test", "effects/ring_push_test", "effects/ring_wave_test", "effects/glow_test", "effects/heartbeat_test", "effects/clench_test", "effects/played_test", "effects/moved_test",
                 "effects/effects_test",
                 "eye_screen_test", "eye_rest_test", "eye_change_test", "eye_spin_test", "eye_changes_test"]
# The effects that eye_life_test is written for, as in tools/eyes_preview/CMakeLists.txt: the faults are looked for
# with these.
LIFE_TEST_EFFECTS = "Turn,Afterimage,RingPush,Glow,Negative,Blood"

FEEL, TURNTABLE, RHYTHM, INPUT = "engine/model/feel.h", "engine/model/turntable.h", "engine/model/rhythm.h", "engine/model/eye_input.h"
LIFE, SHAKING, LIDS, BALL = "engine/model/life.h", "engine/model/shaking.h", "engine/view/lids.cpp", "engine/view/eyeball.h"
FIGURE, RASTER, SCREEN, IRIS = (f"engine/view/{name}.cpp" for name in ("eye_figure", "eye_raster", "eye_screen", "iris"))
TURN, AFTERIMAGE, EFFECTS = "effects/turn.h", "effects/afterimage.h", "effects/effects.h"
CLENCH = "effects/clench.h"
GLOW, HALO, HALO_H, SCREEN_H = "effects/glow.h", "engine/view/halo.cpp", "engine/view/halo.h", "engine/view/eye_screen.h"
PLAYED, MOVED, TRACK = "engine/play/played.h", "engine/play/moved.h", "engine/play/track.h"
HEARTBEAT, RING_PUSH, RING_WAVE = "effects/heartbeat.h", "effects/ring_push.h", "effects/ring_wave.h"
ROOM = "engine/model/room.h"
WORDS, HABITS = "engine/model/words.h", "engine/kinds/habits.h"
LISTED = "engine/kinds/listed.h"
HABIT_LIMITS = "engine/kinds/habit_limits.h"
PACK_CHECK, PACK_FIELDS, LONGEST = "engine/pack/check.h", "engine/pack/fields.h", "engine/play/longest.h"
PACK_WRITER = "engine/pack/writer.h"
TOMOE, TAKE_WORDS = "changes/tomoe.h", "take_words.h"
RASTER_H, NIGHT = "engine/view/eye_raster.h", "engine/model/night.h"
NEGATIVE, INVERSION, INVERSION_H, POSE = "effects/negative.h", "engine/view/inversion.cpp", "engine/view/inversion.h", "engine/model/pose.h"
BLOOD, TEARS, TEARS_H = "effects/blood.h", "engine/view/tears.cpp", "engine/view/tears.h"
CHANGES, AWAKENING, ETERNAL = "changes/changes.h", "changes/awakening.h", "changes/eternal.h"
CHANGE, CHANGE_LIMITS = "engine/kinds/change.h", "engine/kinds/change_limits.h"
SURFACE, KINDLE, BLOOM = ([f"-DEYES_CHANGES={own},Rings"] for own in ("Surface,Bloom", "Kindle,Bloom", "Bloom"))
LINE, LINE_H, LIDS_H = "engine/view/lid_line.cpp", "engine/view/lid_line.h", "engine/view/lids.h"
# A fault that the watch as it comes cannot show names another build, and the tests that look for it with that. The paths
# are from styles/ and from packs/.
STEEP = ("EYES_STYLE=../../../../tests/eye_steep", ["eye_style_test"])
KIMETSU_LIDS = ("EYES_STYLE=kimetsu", ["eye_style_test"])
UCHIHA_LIDS = ("EYES_STYLE=uchiha", ["eye_style_test"])
HAWK_LIDS = ("EYES_STYLE=hawk", ["eye_style_test"])
MIRRORED_LIDS = ("EYES_STYLE=cold_right", ["eye_style_test"])
OUTLINE, MIRROR = "engine/kinds/outline.h", "engine/kinds/mirror.h"
LINED = ("EYES_STYLE=../../../../tests/eye_lined", ["eye_lid_line_test", "eye_style_test"])
SKIN, SKIN_H = "engine/view/skin.cpp", "engine/view/skin.h"
SKINNED = ("EYES_STYLE=../../../../tests/eye_skinned", ["eye_skin_test"])
ALL_SKIN = ("EYES_STYLE=../../../../tests/eye_all_skin", ["eye_skin_test"])
TWO_LINED_SKINS = ("EYES_PACK=../../../../tests/packs/drawn", ["eye_skin_test"])
PAINT, PAINT_H = "engine/view/paint.cpp", "engine/view/paint.h"
PAINTED = ("EYES_PACK=../../../../tests/packs/painted", ["eye_paint_test"])
TWO_SKINS = ("EYES_PACK=../../../../tests/packs/two_skins", ["eye_skin_test"])
TWO_LINES = ("EYES_PACK=../../../../tests/packs/two_lines", ["eye_lid_line_test"])
WATCH = "packs/uchiha/pack.h"  # The watch as it comes: its lists.
STYLES = "styles/styles.h"
STYLE_KIND = "engine/kinds/style.h"
# An effect of the tests that takes a number of the pose too far, as the library eyes_beyond has it.
BEYOND = ["-UEYES_EFFECTS", "-DEYES_EFFECTS=Beyond", "-include", "../tests/eye_beyond.h"]
SMALLER = ["-DEYES_PACK=../../../../tests/packs/smaller"]
BEYOND_SIZES = [*BEYOND, "-DEYES_PACK=../../../../tests/packs/three_sizes"]  # The same in a pack whose eyes have sizes.
# The styles of single eyes are looked for in the pack of the tests that has three of them, as in
# tools/eyes_preview/CMakeLists.txt: by eye_styles_test, and then by what it says of the films of the eyes with the
# bright ball, beside a build whose only style is theirs.
STYLES_TEST = "eye_styles_test"
THREE_STYLES = ["-DEYES_PACK=../../../../tests/packs/three_styles", "-DEYES_STYLES_OF_THE_TEST"]
BRIGHT_BALL = ["-DEYES_STYLE=../../../../tests/eye_cold_bright_ball"]
THIRD_EYES = ["films", "2", "3"]
STYLE_FAULTS = {
    "every eye has the style of the pack": (STYLES, "place < Worn_by.of.size() ? Worn_by.of[place] : 0];", "place < Worn_by.of.size() ? 0 : 0];"),
    "the life keeps the style of the last eye": (LIFE, "        if (!(wears(eye) && behaves_as(eye)) && !_ending && feel::Alive && !quiet()) leave();\n        wear(eye);\n", ""),
    "the life leaves its pose with the numbers of the next eye": (LIFE, "        if (!(wears(eye) && behaves_as(eye)) && !_ending && feel::Alive && !quiet()) leave();\n", ""),
    "a life that begins anew has the style of the pack": (LIFE, "        wear(worn);\n", ""),
    "the drawing never puts on the style of the next eye": (SCREEN, "    if ((styles::Beside > 0 || styles::Live) && !_lidded) _iris->wear(_life);\n", ""),
    "the drawing puts on the next style under lids that are seen": (SCREEN, "if ((styles::Beside > 0 || styles::Live) && !_lidded) _iris->wear(_life);", "_iris->wear(_life);"),
    "the lids do not take the style of the iris": (SCREEN, "    lids.wear(iris);\n", ""),
    "lids that put on another style stand as they stood": (LIDS, "        _pose = {-1.0f, 0.0f, 0.0f, 0.0f};  // Whatever stands is of another style.\n", ""),
    "the iris keeps the black line of the last style": (IRIS, "    if (renewed())\n        for (int s = RimStep; s < Steps; ++s) {", "    if (false)\n        for (int s = RimStep; s < Steps; ++s) {"),
    "every eye has the white of the pack": (IRIS, "_outside   = _ringed ? design.middle : white();", "_outside   = _ringed ? design.middle : styles::All[0].white;"),
    "the ball behind the lids is that of the pack": (RASTER, "if (_opening) seen.ball.wear(*_opening);", ""),
    "the ball of the halo is that of the pack": (HALO, "    ball.wear(lids);\n", ""),
    "the lids are told of the ball of the pack": (SCREEN, "    ball.wear(whose);\n", ""),
}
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
    "every second row of the iris is dark": (IRIS, "        gain = light;\n", "        gain = half ? light / 2 : light;\n"),
    "the brother's pattern does not come from the rim": (SCREEN, "backward, own_contours(to)", "backward, 1000"),
    "the own pattern does not land in its place": (FIGURE, "landing(pattern, direction, change.turn).value_or(change.turn)", "change.turn"),
    "a brother's part joins a pattern that is not there": (SCREEN, "_figure->holds((kind.backward ? to : from).contours)", "true"),
    "the own pattern is lost under the brother's part": (RASTER, "(cover >> 3) + kept[i]", "(cover >> 3)"),
    "a tap does not ask for the power": (SCREEN, "    _life.cast(Effects::None, {right, below});", "    (void)right, (void)below;"),
    "the eye stays bright when the app is left": (SCREEN, "_leaving ? -LeaveTime : OpenTime", "OpenTime"),
    "the presses add up the speed of the hand without an end": (FIGURE, "_speed = std::clamp(_speed + _hand_speed, -feel::TopSpeed, feel::TopSpeed);", "_speed += _hand_speed;"),
    "a press brakes a fast eye": (FIGURE, "-feel::TopSpeed, feel::TopSpeed", "-MaxSpeed, MaxSpeed"),
    "a press brakes a fast eye a picture later": (FIGURE, "std::max(MaxSpeed, std::fabs(_speed))", "MaxSpeed"),
    "the pupil of a change begins to swell from nothing": (AWAKENING, ".pupil    = 38.833f", ".pupil    = 0.0f"),
    "the pupil does not cover the gaps": (AWAKENING, ".swell    = 14.0f", ".swell    = 0.0f"),
    "outlines of an eye at rest are kept in a spin": (RASTER, "= !_turning && resting;", "= _kept || (!_turning && resting);"),
    "a tap with a small shake turns the eye": (TURNTABLE, "(_down || _lifted) && !_follows", "_down && !_follows"),
    "a tap counts at once": (TURNTABLE, "_lifted && now - _up_time >= LostMs", "_lifted"),
    "a lost finger cannot be a tap": (TURNTABLE, "            _lifted = false;\n            follow(x, y, now);", "            _lifted = false;\n            _tapped = true;\n            follow(x, y, now);"),
    "a stall counts for the start of the next pictures": (RHYTHM, "std::min(now - _began, Refresh)", "now - _began"),
    "a stall counts for how far a picture falls behind": (RHYTHM, "std::clamp(behind, int32_t(0), int32_t(Refresh))", "behind"),
    "refreshes are cut off instead of rounded": (RHYTHM, "(time < 0 ? time - half : time + half)", "(time + half)"),
    "no time to spare for a picture that falls further behind": (RHYTHM, "LastChance = 600", "LastChance = 100"),
    "nobody asks how far the last picture fell behind": (RHYTHM, "now + LastChance + _behind", "now + LastChance"),
    "no signal of the panel for 36 minutes": (RHYTHM, "if (since > UINT32_MAX - Refresh)", "if (int32_t(since) < 0)"),
    "a scene that is too much work keeps 59": (RHYTHM, "if (_over >= TooMuch) _refreshes = 2;", ""),
    "one picture that is held up is reason enough for 30": (RHYTHM, "std::min(over, Most)", "over"),
    "the pace goes down when a picture is late, and not before": (RHYTHM, "TooMuch = 2 * Most", "TooMuch = 4 * Most"),
    "the pace goes up in the middle of a scene": (RHYTHM, "if (_scene && !scene) calm();", "if (_over == 0) calm();"),
    "the pace stays at 30 when the scene is over": (RHYTHM, "if (_scene && !scene) calm();", ""),
    "a calm eye that is too much work goes to and fro": (RHYTHM, "if (_scene && !scene) calm();", "if (!scene) calm();"),
    "a screen that was dark goes on at 30": (RHYTHM, "        _in_step = false;\n        calm();", "        _in_step = false;"),
    "a picture that is ready early goes out a refresh too soon": (RHYTHM, "        if (const int early = between(_shown, _meant); early > 0) _shown += early * Refresh;\n", ""),
    "a key changes the eye of a dark screen": (INPUT, "if (result.pressed && raw.dark) _waking = true;", ""),
    "the second key of a pair counts on a screen that the first one has woken": (INPUT, "if (!_left.down && !_right.down) _waking = false;", "_waking = false;"),
    "after a dark screen the keys count no more": (INPUT, "        if (!_left.down && !_right.down) _waking = false;\n", ""),
    "a knock counts as a stroke": (SHAKING, "lasts >= feel::StrokeLeast", "true"),
    "a swing in one direction counts as shaking": (SHAKING, "times(now, last) > Against * strong * size", "false"),
    "a finger that pushes the watch counts as shaking": (SHAKING, "in_use ? feel::ShakeWait", "false ? feel::ShakeWait"),
    "the eye lives while it is used": (SCREEN, "_life.update(seconds, rest, _shaken);", "_life.update(seconds, true, _shaken);"),
    "a fight goes to the same point again": (LIFE, "(_point + 1 + next() % (Points - 1)) % Points", "next() % Points"),
    "the eye uses its power while it does so already": (LIFE, "_fight || casting() ||", "_fight ||"),
    "the pattern does not come back to where it lay": (PLAYED, "_last                 = x >= SettleEnd;", "_last                 = x >= SettleEnd - 4.0f;"),
    "the pattern never turns with the clock": (TURN, ".to = {.other_way = 4}, ", ""),
    "the pattern turns a little more than once around": (TURN, "-6.2831853f", "-6.2931853f"),
    "rings that are only rings turn": (TURN, "    .fits   = {.shapes = true},\n", ""),
    "a turn that is cut short stays where it is": (PLAYED, "if (settles(track)) return;  // Also before its first picture: it goes all the way.", "if (settles(track)) return void(_on = false);"),
    "the last step of a value is not in the picture": (PLAYED, "_on = _last = _on && !_last && steps(track) && _before != 0.0f;", "_on = _last = false;"),
    "a value on the other side of rest ends with a jump": (PLAYED, "std::fabs(_value.value) < track.gone", "_value.value < track.gone"),
    "the iris springs open no larger than it was": (CLENCH, ".to = {.times = -0.75f, .like = 0}", ".to = {.times = 0.0f}"),
    "the iris does not quiver": (CLENCH, ".to = {.times = 0.35f, .like = 0}", ".to = {.times = 0.0f}"),
    "the tremble does not get harder": (CLENCH, ".to = {.times = 0.20f, .other_way = 2}", ".to = {.times = 1.00f, .other_way = 2}"),
    "the tremble goes on when the iris springs open": (CLENCH, ".at = {.times = 6.65f, .per = play::Per::Pace}", ".at = {.times = 7.65f, .per = play::Per::Pace}"),
    "the tremble is as fast as a turn": (CLENCH, "play::Mix::Step, 0.034f", "play::Mix::Step, 0.074f"),
    "the clench does not mind the stare that is there": (PLAYED, "out.times - Playing::number(out.less)", "out.times"),
    "the last eyes clench": (CLENCH, "{.shapes = true, .white = 1}", "{.shapes = true}"),
    "the two images never go together again": (AFTERIMAGE, ".at = {.times = 1.0f, .varies = {0.15f, 0.40f}}", ".at = {.times = 1000.0f, .varies = {0.15f, 0.40f}}"),
    "the same effect twice in a row": (EFFECTS, "one(again ? None : last)", "one(None)"),
    "a turn alone in the last eyes": (EFFECTS, "with[i] == None && has(i)", "has(i)"),
    "a turn joins nothing": (TURN, '    .joins = "ring_push",\n', ""),
    "what joins an effect is left out when that one comes": (EFFECTS, "if (with[i] == effect && has(i)) program.add(i, true);", ";"),
    "a glow that is not the whole of it is none": (TRACK, "Channel::Glow).greatest > 0.0f", "Channel::Glow).greatest > 1.0f"),
    "the glow never goes out": (GLOW, ".at = {.times = 1.0f, .varies = {1.0f, 1.9f}}", ".at = {.times = 1000.0f, .varies = {1.0f, 1.9f}}"),
    "a track that is gone is not over": (PLAYED, "            _on = _last = _on && !_last && steps(track) && _before != 0.0f;\n", ""),
    "a cut leaves a track as it is": (PLAYED, "if (_to != 0.0f || _until != Never) _to = 0.0f, _pace = pace(track.cut_pace), _until = Never;", ""),
    "a track takes the pace of its key for that of the eye": (PLAYED, "return key.pace_per == Per::Pace ? key.pace * _eye_pace : key.pace;", "return key.pace * _eye_pace;"),
    "both thumps of a heart are as strong": (HEARTBEAT, ".to = {.times = 0.55f, .like = 0}", ".to = {.times = 1.0f, .like = 0}"),
    "a heart that is cut short sinks back slowly": (HEARTBEAT, "play::Cut::Finish,", "play::Cut::Rest, .cut_pace = 1.0f,"),
    "the rings are pushed out while they draw together": (RING_PUSH, ".follows = true,", ".follows = false,"),
    "the rings stay pushed out": (RING_PUSH, ".pace = 40.0f, .held = 0.15f, .back = play::Character::SettlePace},\n            },\n            .outs     = {{play::Channel::Near", ".pace = 40.0f, .held = 1000.0f, .back = play::Character::SettlePace},\n            },\n            .outs     = {{play::Channel::Near"),
    "an effect for a tag that the pack does not list is for every eye": (WORDS, "    return NoTag;", "    return 0;"),
    "an eye carries what its pack does not list": (WORDS, "return all & ~NoTag;", "return all;"),
    "an eye without a kind is of every kind that the pack does not list": (WORDS, "return kind != NoKind && eye.kind == kind;", "return eye.kind == kind;"),
    "one of the tags that are asked for is enough": (WORDS, "return (eye.tags & tags) == tags;", "return (eye.tags & tags) != 0;"),
    "a kind beyond the table is read from behind it": (HABITS, "powers[kind < characters::Kinds ? kind : characters::Kinds - 1]", "powers[kind & 7]"),
    "a kind beyond the table pays as the first": (HABITS, "powers[kind < characters::Kinds ? kind : characters::Kinds - 1]", "powers[kind < characters::Kinds ? kind : 0]"),
    "any eye pushes its rings out": (RING_PUSH, ".fits   = {.white = 0},", ""),
    "an effect forgets what the stare has done already": (PLAYED, "const float less = number(key.to.less);", "const float less = 0.0f;"),
    "a value that swings past its rest is taken to be there": (PLAYED, "std::fabs(_value.value) < track.gone", "_value.value < track.gone"),
    "a cut does not reach a key that holds at rest": (PLAYED, "if (_to != 0.0f || _until != Never) _to", "if (_to != 0.0f) _to"),
    "a track that is cut short counts on from where it was": (PLAYED, "            _time = std::max(_time, _end);\n", ""),
    "a track that follows begins with the one before it": (PLAYED, "tracks()[i].follows ? playing()[i - 1].last() : 0.0f", "0.0f"),
    "a track that others follow is over before them": (PLAYED, "next < tracks().count && tracks()[next].follows; ++next)", "false; ++next)"),
    "an effect for eyes with shapes is shown by rings": (TRACK, "(!those.shapes || !eye.contours.empty())", "true"),
    "an effect for eyes without a white is shown by all": (TRACK, "eye.white == (those.white > 0)", "eye.white >= (those.white > 0)"),
    "an effect asks for tags, and every eye shows it": (TRACK, " &&\n           has_tags(eye, tags);", ";"),
    "the screen draws no halo": (SCREEN, "    _halo->draw(top, rows, left, width, first);\n", ""),
    "the halo is as bright as the eye": (STYLE_KIND, "HaloNight, 0.42f", "HaloNight, 1.00f"),
    "the halo reaches twice as far": (HALO_H, "PerStep * across / Lids::Sub : 1;", "PerStep * across / Lids::Sub / 2 : 1;"),
    "the halo is as bright over a narrow eye": (HALO, "(open * left >> 8)", "(255 * left >> 8)"),
    "the halo is as bright at a lid far from the iris": (HALO, "* 256 / Reach, 0, 256);", "* 256 / Reach, 256, 256);"),
    "the halo keeps its distance from the iris for eight columns": (HALO, "(other - one) * along / Piece", "0 * (other - one) * along / Piece"),
    "the halo stays where the lids were": (HALO, "if (&lids == _lids && lids.made() == _made && look == _look) return;", "if (&lids == _lids && look == _look) return;"),
    "the halo stays where the iris was": (HALO, "if (&lids == _lids && lids.made() == _made && look == _look) return;", "if (&lids == _lids && lids.made() == _made) return;"),
    "the halo goes on beyond the rim of the round screen": (HALO, "round_from = ScreenSize / 2 - half, round_to = ScreenSize / 2 + half;", "round_from = 0 * half, round_to = ScreenSize;"),
    "the rim of the round screen never falls for the halo": (HALO, "        while (4 * high * high > most) --high;\n", ""),
    "the halo in the night has the colour of the white": (SCREEN, "iris.glowing(), look);", "feel::White, look);"),
    "a flank of the halo ends in the column where it began": (HALO, "(in[1].to > 0 ? in[1] : in[0]).to = int16_t(x);", ""),
    "the second flank of the halo begins anew after every gap": (HALO, "            if (run.to == 0) run.from = int16_t(x);\n", "            run.from = int16_t(x);\n"),
    "the eye glows on in a fight": (LIFE, "        _glow_to = 0.0f;\n", ""),
    "the glare does not glow": (LIFE, "add(Act::Glow, 0.0f, {_habits->glare_glow, 0.0f}, Lid::Calm, characters::number_of<&Habits::glow_in>(*_habits));", ""),
    "it glows by itself all the time": (LIFE, "dice < glows && _since_ember >= _habits->ember_every", "dice < glows"),
    "the iris of an eye that glows is no lighter": (IRIS, "Effects::Dims ? _light * _shine * _shade : _light * _shine;", "Effects::Dims ? _light * _shade : _light;"),
    "the iris of an eye that glows is no whiter": (IRIS, "if (heat > 0 && std::abs(s - HotStep) < HotSteps) {", "if (false) {"),
    "the halo on a white has the steps of the panel's colours": (IRIS, "even           = !_ringed && halo == 0;", "even           = !_ringed;"),
    "a white has no halo": (IRIS, "const int halo     = _ringed ? 0 : _halo;", "const int halo     = 0;"),
    "the halo on a white ends with a step": (IRIS, "const int lit = halo * left * left / (HaloSteps * HaloSteps);", "const int lit = left > 0 ? halo : 0;"),
    "the halo makes a white darker": (STYLE_KIND, "HaloTint, 0.25f", "HaloTint, 1.00f"),
    "rings far from the iris are as light as those in its halo": (IRIS, "const float shine = (1.0f + (_shine - 1.0f) * way * way) *", "const float shine = _shine *"),
    "rings in the halo are no lighter": (IRIS, "const float shine = (1.0f + (_shine - 1.0f) * way * way) *", "const float shine = 1.0f *"),
    "the halo on a white is not asked for": (RASTER, "const float plain_from = std::min(iris.evenFrom(), TablesEnd);", "const float plain_from = Iris::rim_end(pattern_size());"),
    "the rim is asked from where the halo begins": (RASTER, "            rim_from = std::min(rim_from, to);\n", "            rim_from = from;\n"),
    "a key leaves the glow": (LIFE, "pose.split *= part, pose.glow *= part;", "pose.split *= part;"),
    "the glare and the glow add up": (SCREEN_H, "pose.bright * (1.0f - pose.glow)", "pose.bright"),
    "the last eyes are seen twice": (AFTERIMAGE, ".shapes = true, .white = 1", ".shapes = true"),
    "the iris is not narrower where it looks": (BALL, "_cosine = quick_root(1.0f - _sine * _sine);", "_cosine = 1.0f;"),
    "an old look is kept at rest": (RASTER, " || !_kept || moved || plain", " || !_kept || plain"),
    "the shadow of the lid goes on for a row at its edge": (LIDS, "many = std::min(shade_to, until) - y;", "many = std::min(shade_to + 1, until) - y;", STEEP),
    "the lit rows of a column go on for a row at the lower lid": (LIDS, "skip = std::min(zones.clear_to, until) - y;", "skip = std::min(zones.clear_to, until) - y + 1;", STEEP),
    "the lower lid is as steep as the upper one from row to row": (LIDS, "below -= Sub * down", "below -= Sub * up", STEEP),
    "the lower lid does not smile": (LIDS, "lower  = lower.to(o.smile_lower, late);", "", KIMETSU_LIDS),
    "a smile goes through a straight lid": (LIDS, "if (smile < 1.0f && low.closed < 1.0f) {", "if (false) {", KIMETSU_LIDS),
    "a low smile is as flat as a whole one": (LIDS, "CheekRound = 0.45f", "CheekRound = 0.0f", KIMETSU_LIDS),
    "half a worry is half the way": (LIDS, "worry * (5.0f - 2.0f * worry) * (1.0f / 3.0f)", "worry", KIMETSU_LIDS),
    "a low eye has a flat lid in a smile": (OUTLINE, "Bow = 0.24f", "Bow = 0.0f", UCHIHA_LIDS),
    "the upper lid of a low eye comes down with the corners of a smile": (LIDS, "upper  = upper.lower(-sinks * late / (1.0f + upper.pull));", "", HAWK_LIDS),
    "the corners of a low eye sink before its lower lid bends": (LIDS, "ahead = sinks * (late - smile)", "ahead = 0.0f", HAWK_LIDS),
    "shut lids hang in a laugh": (LIDS, "= o.shut.to(o.smile_shut, smile);", "= o.shut;", KIMETSU_LIDS),
    "a bow keeps its own corners while the lids shut": (LIDS, ".moved(meet, low.closed)", "", KIMETSU_LIDS),
    "a smile begins with a jump where the lid is not like its bow": (LIDS, "std::max(cheek->at(u), lid - int(lifts))", "cheek->at(u)", ("EYES_STYLE=tenseigan", ["eye_style_test"])),
    "a bow is as soft where the lids meet": (LIDS, "(1.0f - smile) * open *", "(1.0f - smile) *", KIMETSU_LIDS),
    "a worried eye is angry": (LIDS, "upper.to(o.worried_upper, part)", "upper.to(o.angry_upper, part)", KIMETSU_LIDS),
    "the corners of a worried eye stay where they were": (LIDS, "o     = o.moved(o.worried_corners, part);", "", KIMETSU_LIDS),
    "a smile goes on beyond its whole": (LIDS, "std::min(pose.smile, 1.0f)", "pose.smile", KIMETSU_LIDS),
    "an angry lid covers the pupil": (OUTLINE, "> lowest) part -=", "> 9.0f) part -=", UCHIHA_LIDS),
    "a style cannot give an arc of a laugh of its own": (OUTLINE, "if (o.smile_shut.pull <= 0.0f)", "if (true)", KIMETSU_LIDS),
    "in a mirror an eye is worried at the wrong corner": (MIRROR, "{o.worried_corners.outer, o.worried_corners.inner}", "{o.worried_corners.inner, o.worried_corners.outer}", MIRRORED_LIDS),
    "the line along the lids stays behind when a face moves a corner": (LINE, "row(slopes.inner)", "row(o.inner_y)", LINED),
    "the line along an angry lid has no room to turn at the corner": (OUTLINE, "Room = 0.95f", "Room = 0.10f", LINED),
    "the edge of the shadow does not go on from row to row": (LIDS, ", shaded -= Sub * up)", ")", STEEP),
    "the pixels at an edge have the shadow of the pack before": (LIDS, "(32 - tone) * dark", "8 * dark", KIMETSU_LIDS),
    "the lids cut the resting iris": (LIDS, "way(pose.upper, _style->upper_rest);", "way(pose.upper + 0.2f, _style->upper_rest);"),
    "light between the closed lids": (LIDS, "const int over = int(Over * up.closed * low.closed);", "const int over = -int(Over * up.closed * low.closed);"),
    "an eye fills the room for its edges": (RASTER_H, "return int(12000 * size)", "return 3300"),
    "the table of the fast spin ends inside the pattern": (RASTER_H, "int(Centre * size) + 3", "int(Centre * size) - 3"),
    "a strip with the halo in it counts as night": (SCREEN, " || halo.in(top, rows)) return Ground::None;", ") return Ground::None;"),
    "a strip with the rim of the pattern counts as night": (RASTER_H, "top + rows <= irisFrom() || top >= irisTo()", "top + rows <= irisFrom() + 9 || top >= irisTo()"),
    "the lids of the last picture say what is night": (SCREEN, "    if (!lidded) return raster.dark(top, rows) ? Ground::Night : Ground::None;\n", ""),
    "a strip that was lit is taken for night on the panel": (NIGHT, "_shown[strip]    = ground;", "_shown[strip]    = Ground::Night;"),
    "a block inside the iris takes both colours from one table": (RASTER, "pixel[1] = base1[(first + each) >> NearBits];", "pixel[1] = base0[(first + each) >> NearBits];"),
    "a block inside the iris does not go on from pixel to pixel": (RASTER, "pixel[2] = base0[(first + 2 * each) >> NearBits];", "pixel[2] = base0[first >> NearBits];"),
    "a block near the middle of the iris is asked below zero": (RASTER, "high < NearEnd && low >= Seen::Block", "high < NearEnd"),
    "whole blocks leave the run where it was": (RASTER, "    along = run;\n", ""),
    "a block of the outer iris takes both colours from one table": (RASTER, "pixel[1] = far1[(first + each) >> FarBits];", "pixel[1] = far0[(first + each) >> FarBits];"),
    "the run stays behind after the first pixels of a span": (RASTER, "                run.on();\n                start += Block;", "                start += Block;"),
    "no strip of the night is sent again": (NIGHT, "_again    = _turn;", "_again    = -1;"),
    "a strip that changes the picture does not wait for the reading line": (NIGHT, "if (!there) return Sending::Change;", "if (!there && strip != _again) return Sending::Change;"),
    "the panel is trusted after a pause": (NIGHT, "_shown.fill(Ground::None);", ""),
    "no piece of the iris is ever left as it stands": (IRIS, "if (part && !first && light < UINT16_MAX && lit[piece] == light) return true;", ""),
    "new colours leave the pieces of the iris as they stand": (IRIS, "    _swell   = 0;  // It is in those colours now.\n    ++_shown;\n", "    _swell   = 0;  // It is in those colours now.\n"),
    "a new eye beyond the rim leaves the pieces as they stand": (IRIS, "    const EyeDesign& design = *_design;\n    ++_shown;\n", "    const EyeDesign& design = *_design;\n"),
    "colours that go on spreading leave the pieces as they stand": (IRIS, "const Source source{_shown, _progress,", "const Source source{_shown, 1.0f,"),
    "a pupil that swells leaves the pieces as they stand": (IRIS, "const Source source{_shown, _progress, _swell, _swell_part,", "const Source source{_shown, _progress, 0, 0,"),
    "a white that comes leaves the pieces as they stand": (IRIS, "_swell_part, _whole, _heat};", "_swell_part, 0, _heat};"),
    "a glow that comes leaves the pieces as they stand": (IRIS, "_swell_part, _whole, _heat};", "_swell_part, _whole, 0};"),
    "a piece that stands is written over by the next one": (IRIS, "                far.at  = std::max(far.at, end(s, FarShift, FarCount));\n", ""),
    "a piece that stands near the middle is written over by the next one": (IRIS, "                near.at = std::max(near.at, end(s, NearShift, NearCount));\n", ""),
    "the red part of a piece that stands is written over": (IRIS, "                    core.at = std::max(core.at, end(s, CoreShift, CoreCount));\n", ""),
    "the red part of a piece that stands is forgotten": (IRIS, "if (reached[piece] != 0) reach = reached[piece];", ""),
    "rings beyond the rim that stand are written over": (IRIS, "                    far.at = std::max(far.at, end(s, FarShift, FarCount));\n", ""),
    "the inner part trusts places that the outer part has taken": (IRIS, "const bool taken = !second && _taken[half];", "const bool taken = false;"),
    "the first piece of an outer part alone may stand": (IRIS, "bool taking      = !second && !inner;", "bool taking      = false;"),
    "rings that the night has taken still stand": (IRIS, "        _made[half][1] = {};  // The rings that were there do not stand any more.\n", ""),
    "lids of which only the lower one moves are left as they stand": (LIDS, "stand             = stand && asked == _asked[place];", "stand             = stand && asked.upper == _asked[place].upper;"),
    "lids that move far from the inner corner are left as they stand": (LIDS, "stand             = stand && asked == _asked[place];", "stand             = stand && (place > 8 || asked == _asked[place]);"),
    "lids that get other columns are left as they stand": (LIDS, "bool stand = from == _from && to == _to;", "bool stand = true;"),
    "lids that stand are made anew all the same": (LIDS, "    if (stand) return;\n", ""),
    "the negative has the full light": (INVERSION, "    return (pair >> 1 & 0x6F7B6F7Bu) | (pair << 15 & 0x80008000u);", "    return pair;"),
    "the negative loses a bit of its green": (INVERSION, "(pair << 15 & 0x80008000u)", "(pair << 15 & 0x00000000u)"),
    "the negative goes on beyond its ring": (INVERSION, "const int last    = std::min(int(Middle + outer + 0.5f), left + width);", "const int last    = left + width;"),
    "the picture comes back from the rim": (MOVED, "_from = _leaving ? Zone::burst(_left - _time) : 0.0f;", "_to   = _leaving ? 1.0f - Zone::burst(_left - _time) : _to;"),
    "the edge of a negative goes evenly": (POSE, "return left > 0.0f ? std::exp2(-left / Doubling) : 1.0f;", "return left > 0.0f ? std::max(1.0f - left / (6.0f * Doubling), 0.0f) : 1.0f;"),
    "the negative is at the rim between two pictures": (NEGATIVE, ".out    = 0.10f,", ".out    = 0.108f,"),
    "the negative begins to come back a picture late": (MOVED, "leave(before);", "leave(_time);"),
    "the negative does not say that it closes the power": (NEGATIVE, "    .closes_of = 6,\n", ""),
    "a negative that is cut short stays": (MOVED, "if (_on && !_leaving) leave(_time);", ""),
    "a key leaves the negative where it is": (LIFE, "pose.negative.from += (pose.negative.to - pose.negative.from) * Zone::burst(part * feel::QuickEnd);", ""),
    "what closes the power closes a glow": (EFFECTS, "if (!glows) add(i);", "add(i);"),
    "what closes the power may show it alone": (EFFECTS, "closes(i, eye) == 0 && ", ""),
    "what can close the power closes it every time": (EFFECTS, "if (of == 0 || !has(i) || dice.next() % uint32_t(of) != 0) continue;", "if (of == 0 || !has(i)) continue;"),
    "all that can close the power closes it together": (EFFECTS, "            if (!glows) add(i);\n            break;\n", "            if (!glows) add(i);\n"),
    "the grey night of a negative is sent with every picture": (SCREEN, "return inversion.fills(top, rows) ? Ground::Negative : Ground::None;", "return Ground::None;"),
    "the night under a negative is taken for black": (SCREEN, "    if (plain) return Ground::Night;\n", "    return Ground::Night;\n"),
    "night that the picture comes back into is taken for grey": (INVERSION_H, "return _to >= Rim && nearest(top, rows) >= _from;", "return _to >= Rim;"),
    "grey on the panel is taken for the black of the night": (NIGHT, "ground != Ground::None && _shown[strip] == ground", "ground != Ground::None && _shown[strip] != Ground::None"),
    "a ring is not asked where its edge still lies": (IRIS, "if (std::fabs(d - radius) > like.width / 2 + Reach) return;", "if (std::fabs(d - radius) > like.width / 2 - 0.5f * Reach) return;"),
    "any eye bleeds": (BLOOD, '    .fits      = {.tags = "bleeds"},\n', ""),
    "all of the blood is there at once": (MOVED, "_to = std::min(_to + seconds / moves().out, 1.0f);", "_to = 1.0f;"),
    "the blood never runs off": (BLOOD, ".held   = {0.9f, 2.0f},", ".held   = {1000.0f, 1000.0f},"),
    "blood that is cut short stays": (MOVED, "if (_leaving) _from += seconds / moves().back;", "if (_time > _leave) _from += seconds / moves().back;"),
    "the blood says that it is gone when it begins to run off": (MOVED, "            if (!_leaving) return", "            if (_leaving) return 0.0f;\n            return"),
    "blood that is cut short on its way says that all of it is still to run off": (MOVED, "std::min((_to - _from) / (1.0f / moves().back - 1.0f / moves().out), (1.0f - _from) * moves().back)", "(1.0f - _from) * moves().back"),
    "the blood does not say that it closes the power": (BLOOD, "    .closes_of = 4,\n", ""),
    "a key leaves the blood where it is": (LIFE, "            pose.blood.from += (pose.blood.to - pose.blood.from) * (1.0f - part);\n", ""),
    "the screen draws no blood": (SCREEN, "    _tears->draw(top, rows, left, width, first);\n", ""),
    "an eye that is only its pattern bleeds": (SCREEN, "tears.set(lids, whole ? pose.blood : Flow{});", "tears.set(lids, pose.blood);"),
    "the blood touches the lid": (TEARS_H, "LidLine = 3.0f;", "LidLine = 0.0f;"),
    "the blood is as red as the iris": (STYLE_KIND, "::eyes::Rgb{126, 10, 14}", "::eyes::Rgb{230, 20, 20}"),
    "the blood has a hard edge": (TEARS, "*pixel = _tones.all[part];", "*pixel = _tones.all[Lids::Sub];"),
    "the blood runs on beyond the round screen": (TEARS, "        bottom           = std::min(bottom, Middle * Sub + half);\n", ""),
    "the streaks hang in the air": (TEARS, "bottom = lid(x) + (between ? band_to : 0.0f);", "bottom = lid(x);"),
    "the end of a streak waits above the lid": (TEARS, "shape.tail       = above + (end - above) * ran(blood.from);", "shape.tail       = above - 4.0f * height + (end - above + 4.0f * height) * ran(blood.from);"),
    "the blood stays where the lids were": (TEARS, "if (blood == _blood && &lids == _lids && lids.made() == _made) return;", "if (blood == _blood && &lids == _lids) return;"),
    "a streak that still runs is taken to stand": (TEARS, "if (top < run.whole_from || end > run.whole_to) return -1;", "if (top < run.whole_from) return -1;"),
    "a streak that runs off is taken to stand": (TEARS, "if (top < run.whole_from || end > run.whole_to) return -1;", "if (end > run.whole_to) return -1;"),
    "the blood at the lid is taken to stand": (TEARS, "    if (top < _hung) return -1;\n", ""),
    "a strip with blood in it is taken for night": (SCREEN, "    if (tears.in(top, rows)) {", "    if (false) {"),
    "blood that stands is sent with every picture": (SCREEN, "return plain && streaks >= 0 ? bled(unsigned(streaks)) : Ground::None;", "return Ground::None;"),
    "blood under a negative is taken to stand": (SCREEN, "return plain && streaks >= 0 ? bled(unsigned(streaks)) : Ground::None;", "return streaks >= 0 ? bled(unsigned(streaks)) : Ground::None;"),
    "one streak on the panel is taken for the other": (NIGHT, "Ground(unsigned(Ground::Bled) + streaks - 1)", "Ground::Bled"),
    "the way back to the own pattern goes through the rings": (ETERNAL, "contains(from, to) ? Way::Backward : Way::None", "Way::None"),
    "ripples are taken without a whole eye to push out": (SCREEN, "kind.needs == Needs::Whole ? _figure->formed()", "kind.needs == Needs::Whole ? true"),
    "the change for any two eyes is asked first": (WATCH, "EYES_CHANGES Ripples, Waves, Tomoe, Awakening, Eternal, Rings", "EYES_CHANGES Rings, Ripples, Waves, Tomoe, Awakening, Eternal"),
    "a change that fits does not say what it needs": (CHANGES, "change = turns ? &how : &Unturned[place], way = its, needs = asks;", "change = turns ? &how : &Unturned[place], way = its;"),
    "on the way back the shapes go with a front that runs out": (FIGURE, "_inward            = backward;", "_inward            = false;"),
    "the job of the outer iris begins where the last job ended": (IRIS, "    if (second) far.at = std::max(FarBegin, end(NearSteps - 1, FarShift, FarCount));\n", ""),
    "in a hurry the second job of a half writes a part as well": (IRIS, "if (_hurry && second) {", "if (false) {"),
    "the room lets a wait take up the work that is added": (ROOM, "std::max(later - int32_t(picture.line), int32_t(0)) + more", "std::max(later + more - int32_t(picture.line), int32_t(0))"),
    "the room forgets how far the last picture fell behind": (ROOM, "picture.left - int32_t(Rhythm::LastChance) - _behind", "picture.left - int32_t(Rhythm::LastChance)"),
    "the outlines of a resting eye are kept when its lids come": (RASTER, " || moved || plain != _plain;", " || moved;"),
    "a column that the end of a streak has left first is forgotten": (TEARS, "            made.whole_from =\n", "            if (bottom > top && top < (Middle + reach(x)) * Sub) made.whole_from =\n", STEEP),
    "light between the lids goes on beyond the rim of the round screen": (LIDS, "if constexpr (RimCuts) {", "if constexpr (false) {", STEEP),
    "the line lies over the edge of the eye": (LINE, "line -= std::min(inside((middle - eye.upper)", "line -= 0 * std::min(inside((middle - eye.upper)", LINED),
    "the line goes on beyond the rim of the round screen": (LINE, "std::min({last + down + 1, end, ScreenSize / 2 + rim});", "std::min({last + down + 1, end, ScreenSize});", TWO_LINES),
    "the line of an open eye lies over the edge of the eye": (LINE, "add(pixel, inside(above) - inside(under));", "add(pixel, below ? inside(above) : inside(above) - 0 * inside(under));", LINED),
    "the line of an open eye goes on beyond the rim of the round screen": (LINE, "if (round) y =", "if (false) y =", LINED),
    "two lines that meet are drawn one by one": (LINE, "if (std::max(opens, ends) <= closes && opens <= begins) here.between", "here.between", LINED),
    "the lower line begins a strip too late": (LINE, "if (end > here.between) side(", "if (top > here.between + 8) side(", LINED),
    "the line is full one row too far": (LINE, "wholes = last - soft_end - (first + soft + 1)", "wholes = last - soft_end + 1 - (first + soft + 1)", LINED),
    "the line gets thinner where a lid is steep": (LINE, "return std::min(quick_root(1.0f + slope * slope), MostSteep);", "return std::min(1.0f + 0.0f * slope, MostSteep);", LINED),
    "the line has one width from corner to corner": (LINE, "return middle + ((side < 0.0f ? in : out) - middle) * side * side;", "return middle + 0.0f * (in + out) * side;", LINED),
    "lids that have met still have two lines": (LINE, "const bool met    = here.upper > here.lower;", "const bool met    = false;", LINED),
    "the outer point of the line lies where the lids lead": (LINE, " + drop * unit();", " + 0.0f * drop;", LINED),
    "the line ends a piece of the columns too early": (LINE, "run.to = int16_t(std::min(x + Piece, ScreenSize));", "run.to = int16_t(x);", LINED),
    "the line is all there before the white is": (SCREEN, "lids.light(whole ? pose.white : 0.0f);", "lids.light(whole ? 1.0f : 0.0f);", LINED),
    "a strip with the line in it is taken for night": (SCREEN, " || lids.lineIn(top, rows)", "", LINED),
    "the halo begins at the lid, under the line": (HALO, "lids.outer(", "lids.at(", LINED),
    "the blood hangs from the lid, over the line": (TEARS, "lids.outer(x).lower", "lids.at(x).lower", LINED),
    "the lower line stays as wide in a shut eye": (LINE, "1.0f - (1.0f - style.lower_line_shut) *", "1.0f - 0.0f *", TWO_LINES),
    "the lower line gives way from the rest of the eye on": (LINE, "std::clamp(2.0f * closed - 1.0f, 0.0f, 1.0f)", "std::clamp(closed, 0.0f, 1.0f)", TWO_LINES),
    "the point of the lower line stays as wide in a shut eye": (LINE, "style.upper_line_out, out, slopes", "style.upper_line_out, style.lower_line_out, slopes", TWO_LINES),
    "the lower line gives way in a glare": (LIDS, "LidLine::share(*_style, up.closed)", "LidLine::share(*_style, std::max(up.closed, glare))", TWO_LINES),
    "the edges of the line cross before its point": (LINE, "if (top_bend - bottom_bend > most) {", "if (false && most > 0.0f) {", LINED),
    "lids that stand keep the line of the eye before": (LIDS, "        if constexpr (styles::Lined) _line.forget();\n    }\n    if (pose", "    }\n    if (pose", TWO_LINES),
    "an eye without a line ends where the line of the eye before did": (LINE, "        _places = {};", "", TWO_LINES),
    "the tone of the skin is not in the number of a strip": (SKIN_H, "return Ground(unsigned(ground) + _step * Kinds);", "return Ground(unsigned(ground) + Kinds);", SKINNED),
    "a strip with skin in it is taken for night": (SKIN_H, "return Ground(unsigned(ground) + _step * Kinds);", "return ground;", SKINNED),
    "the tone of the skin changes in every picture": (SKIN, "another && _step > 0 ? 0 : _changed ? _step : wanted;", "another && _step > 0 ? 0 : wanted;", SKINNED),
    "the skin goes in as many tones as it comes": (SKIN, "!styles::has_skin(*_style) || goes ? 0", "!styles::has_skin(*_style) ? 0", SKINNED),
    "a skin takes over the tone of the eye before": (SKIN, "another && _step > 0 ? 0 : _changed ? _step : wanted;", "_changed ? _step : wanted;", TWO_SKINS),
    "the first picture of an eye has the night for its skin": (SKIN, "another && _step > 0 ? 0 :", "another ? 0 :", TWO_SKINS),
    "the skin of the next eye comes in the picture after the last one went": (SKIN, "another && _step > 0 ? 0 : _changed ? _step", "another && _step > 0 ? 0 : _changed && !another ? _step", TWO_SKINS),
    "the skin has the shape of the one before": (SKIN, "if (another || !_shaped) shape();", "if (!_shaped) shape();", TWO_SKINS),
    "the skin lies over the edge of the eye": (SKIN, "taken > 0 ? dimmed(full, uint32_t(Sub - taken) >> 1) : full", "full", SKINNED),
    "the skin lies over an edge that is clear of the others": (SKIN, "sum(*pixel, dimmed(tones[y & 1], part))", "tones[y & 1]", SKINNED),
    "a pixel at an edge has the tone of the skin in the other rows": (SKIN, "dimmed(tones[y & 1], part)", "dimmed(tones[~y & 1], part)", ALL_SKIN),
    "the skin beside an edge has the tones of the other rows": (SKIN, "const uint16_t one = tones[first & 1], other = tones[~first & 1];", "const uint16_t one = tones[~first & 1], other = tones[first & 1];", ALL_SKIN),
    "of an odd number of rows beside an edge the last one has no skin": (SKIN, "if (last > first && ((last - first) & 1)) *pixel = one;", "", ALL_SKIN),
    "a skin that fades is taken for one in a single tone at an edge": (SKIN, " || top < Half - full || end > Half + full) return false;", ") return false;", SKINNED),
    "lids that nearly meet are taken for two edges clear of each other": (SKIN, "if (near.eye_from >= near.eye_to || ", "if (", TWO_LINED_SKINS),
    "the skin below the eye has the edge of the lid above it": (LIDS_H, "return below ? _line.slant(column, true, here.lower, next.lower, lid.down)", "return below ? _line.slant(column, true, here.upper, next.upper, lid.down)", ALL_SKIN),
    "the skin ends at the lid and not at its line": (LINE_H, "if (here.lower <= here.upper) return {from", "if (here.lower <= here.upper + 32000) return {from", SKINNED),
    "a colour that is full runs over into the next one": (SKIN_H, "if (((a ^ b ^ all) & 0x10820) == 0) return", "if (((a ^ b ^ all) & 0x10800) == 0) return", ALL_SKIN),
    "the halo is lost in a skin of one tone": (SKIN, "*pixel = tone[light >> 8], std::swap(tone, next);", "std::swap(tone, next);", ALL_SKIN),
    "the halo beside the lids is lost in a skin that fades": (SKIN, "*pixel = sum(*pixel, tone[light >> 8]), std::swap(tone, next);", "std::swap(tone, next);", SKINNED),
    "the halo beside the lids has the tones of the other rows": (SKIN, "tones[2 * (y & 1) + (x & 1)][Halo::Before]", "tones[2 * (~y & 1) + (x & 1)][Halo::Before]", ALL_SKIN),
    "the halo takes the skin away": (SKIN, "sum(halo._tones[place][i], _tones[place][0])", "halo._tones[place][i]", ALL_SKIN),
    "the halo lies on a skin that was lighter": (SCREEN, ", _skin->over(*_halo);", ";", ALL_SKIN),
    "the halo is laid on the edge of the eye as on its skin": (SKIN, "eye_from = std::clamp(row(middle - soft + 1), y, until);", "eye_from = std::clamp(row(middle + soft), y, until);", ALL_SKIN),
    "the skin is laid over the edge of a lid that comes nearer": (SKIN, "(std::min(one.upper, other.upper) >> 6) - up", "(std::min(one.upper, other.upper) >> 6) + up", SKINNED),
    "the skin stays where the lids stood": (SKIN, "_lids == &lids && _made == lids.made() && !another", "_lids == &lids && !another", SKINNED),
    "a lid that is steep takes no more of the skin than a flat one": (SKIN, "steps[across] = uint16_t((Sub / 2 * Sub + across - 1) / across)", "steps[across] = uint16_t(Sub / 2)", SKINNED),
    "the halo is laid on the edge below the eye as on its skin": (SKIN, "eye_to = std::clamp(row(middle + soft), y, until);", "eye_to = std::clamp(row(middle - soft), y, until);", ALL_SKIN),
    "the halo is laid on the point of the eye as on its skin": (SKIN, "eye_from = std::clamp(here.from, y, until), ", "eye_from = std::clamp(here.to, y, until), ", TWO_LINED_SKINS),
    "the skin does not fade": (SKIN, "square <= from ? 0", "square <= 1 << 30 ? 0", SKINNED),
    "the shade below the eye is as wide as the one above it": (PAINT, "width(s.lower_shade_in, s.lower_shade, s.lower_shade_out, part)", "width(s.upper_shade_in, s.upper_shade, s.upper_shade_out, part)", PAINTED),
    "the shade ends at the outer corner": (PAINT, "beyond(last, 1, outer, s.shade_out)", "beyond(last, 1, outer, 0.0f)", PAINTED),
    "the shade goes on beyond a corner without a reach": (PAINT, "if (reach <= 0.0f || part >= 1.0f) {", "if (part >= 1.0f) {\n                break;\n            }\n            if (reach < 0.0f) {", PAINTED),
    "the shade does not get narrower beyond a corner": (PAINT, "half * quick_root(1.0f - part * part)", "half", PAINTED),
    "the shade lies over the eye": (PAINT, "lay(_shade, _shade_rows, _shaded, &lids,", "lay(_shade, _shade_rows, _shaded, nullptr,", PAINTED),
    "the shade has the colour of the line": (PAINT, "_shaded = tint(_style->lid_shade,", "_shaded = tint(_style->lid_line,", PAINTED),
    "the paint is a step darker than its colour": (PAINT, "(256 * paint + skin - 1) / skin", "256 * paint / skin", PAINTED),
    "the fold cuts off the columns of the shade": (PAINT, "run.to   = std::max(run.to, int16_t(std::min((i + 1) * Piece, ScreenSize)));", "run.to   = int16_t(std::min((i + 1) * Piece, ScreenSize));", PAINTED),
    "the fold lies on the line of the lid": (PAINT, "at.middle()) - s.fold_away * unit;", "at.middle());", PAINTED),
    "the fold goes from corner to corner": (PAINT, "(s.shape.inner_x + s.fold_in) * radius", "s.shape.inner_x * radius", PAINTED),
    "the fold ends as wide as it is in its middle": (PAINT, "(1.0f - square * square) : 0.0f", "1.0f : 0.0f", PAINTED),
    "the paint of a smaller eye is as large as that of the pack": (PAINT, "const float radius = Radius * pattern_size() * (1.0f + lids.larger()), unit = radius * Sub;\n    const float inner", "const float radius = Radius * pattern_size(), unit = radius * Sub;\n    const float inner", PAINTED),
    "the paint stays where the lids stood": (PAINT, "_lids == &lids && _made == lids.made()", "_lids == &lids", PAINTED),
    "there is paint without a skin": (PAINT, "_shown             = skin.step() > 0 && (", "_shown             = skin.step() >= 0 && (", PAINTED),
    "a pixel that the shade has a part of is painted as a whole": (PAINT, "256 - ((256 - part) * has >> 6)", "part + 0 * has", PAINTED),
    "a strip with paint on it is kept while the lids move": (PAINT_H, "Skin::Numbers + 1 + _turn % Turns", "Skin::Numbers + 1", PAINTED),
    "a strip with paint on it is never kept": (PAINT, "if (_shaped && _lids == &lids && _made == lids.made()) return;", "++_turn;\n    if (_shaped && _lids == &lids && _made == lids.made()) return;", PAINTED),
    "a strip with paint on it is kept while its skin comes": (PAINT_H, "night != Ground::Night || skin.step() < Skin::Steps", "night != Ground::Night", PAINTED),
    "a strip with paint on it is kept under a halo": (PAINT_H, "night != Ground::Night || skin.step() < Skin::Steps", "skin.step() < Skin::Steps", PAINTED),
    "the shade is filled where a halo lies on it": (PAINT, "halo ? 0 : skin.full(top, top + rows)", "0 * halo + skin.full(top, top + rows)", PAINTED),
    "the shade is filled where the skin fades": (PAINT, "halo ? 0 : skin.full(top, top + rows)", "halo ? 0 : ScreenSize / 2", PAINTED),
    "the filled shade has the tones of the other rows": (PAINT, "even.tones + 2 * (y & 1);", "even.tones + 2 * (~y & 1);", PAINTED),
    "the filled shade beside an edge has the tones of the other columns": (PAINT, "even.tones[2 * (y & 1) + (x & 1)]", "even.tones[2 * (y & 1) + (~x & 1)]", PAINTED),
    "the edge of the shade is soft the wrong way round": (PAINT, "edge.below ? edge.across : -edge.across;\n    int way", "edge.below ? -edge.across : edge.across;\n    int way", PAINTED),
    "the edge of the shade lies a row too high": (PAINT, "edge.start + way / (2 * Piece)", "edge.start - Sub + way / (2 * Piece)", PAINTED),
    "there is a light seam between the shade and the line": (PAINT, "soft(edge.across), below, true}", "soft(edge.across), below, false}", PAINTED),
    "blood on the skin has a dark edge": (TEARS, "sum(_tones.all[part], dimmed(*pixel, uint32_t(Lids::Sub - part) >> 1))", "_tones.all[part]", SKINNED),
    "every picture is said to be due at once": (RHYTHM, "return _in_step && int32_t(_shown + _refreshes * Refresh - _lead - now) < int32_t(within);", "return _in_step;"),
    "an upright eye goes home like a spring that was held": (TURNTABLE, "feel::UprightEase > 0.0f ? std::min(_swung / feel::UprightEase, 1.0f) : 1.0f", "1.0f"),
    "an upright eye goes to the position nearest to where it is": (TURNTABLE, "_speed * (0.5f * feel::UprightEase + 0.5f / (_damping * stands.pace))", "0.0f"),
    "an upright eye stops aslant before it goes home": (TURNTABLE, "std::fabs(_speed) <= feel::UprightCatch", "_speed == 0.0f"),
    "an upright eye ends only nearly upright": (TURNTABLE, "            return -aside(stands, 0.0f);\n        }", "            return turned;\n        }"),
    "an upright eye swings to and fro": (TURNTABLE, "std::log(feel::UprightBounce)", "std::log(0.4f)"),
    "a finger that stops the way home is a tap": (TURNTABLE, "_speed != 0.0f || _aslant;", "false;"),
    "a finger that comes before the way home begins is a tap": (TURNTABLE, "_speed != 0.0f || _aslant;", "_speed != 0.0f;"),
    "an upright eye that is aslant is said to be quiet": (TURNTABLE, "_speed == 0.0f && !_aslant)", "_speed == 0.0f)"),
    "an upright eye goes home under a finger that was lost": (TURNTABLE, " && _now - _up_time >= LostMs);", ");"),
    "a tap on an upright eye sets it aslant": (TURNTABLE, "aside(stands, turned + _behind)", "aside(stands, turned)"),
    "the pushes of a ring wave do not get weaker": (RING_WAVE, ".times = 0.52f, .like = 0", ".times = 1.00f, .like = 0"),
    "a ring wave brings the ball nearer": (RING_WAVE, "play::Channel::Tight, play::Mix::Add, 1.0f}},\n            .cut      = play::Cut::Rest,\n            .cut_pace = play::Character::SettlePace,\n", "play::Channel::Near, play::Mix::Add, 1.0f}},\n            .cut      = play::Cut::Rest,\n            .cut_pace = play::Character::SettlePace,\n"),
    "a ring wave goes further than the drawing is right": (RING_WAVE, "{.times = -0.17f,", "{.times = -0.26f,"),
    "the rings of a ring wave draw together at once": (RING_WAVE, ".pace = 3.5f}", ".pace = 35.0f}"),
    "no picture is said to be due at once": (RHYTHM, "return _in_step && int32_t(_shown + _refreshes * Refresh - _lead - now) < int32_t(within);", "return false;"),
}
# The sizes of single eyes: eye_sizes_test looks for these in the pack of the tests whose eyes have three sizes, as in
# tools/eyes_preview/CMakeLists.txt.
SIZED = "engine/model/sized.h"
THREE_SIZES = ("EYES_PACK=../../../../tests/packs/three_sizes", ["eye_sizes_test"])
GROWS = "pose.sized = std::min(pose.white * (1.0f / feel::SizeIn), 1.0f);"
TELLS = "if (whole) enlarge(look, styles::larger(lids.style()) * pose.sized);"
FAULTS.update({
    "a single eye may be larger than the pattern": (STYLE_KIND, "if (one.iris_size > pack.iris_size) return SizeOf::Larger;", "", THREE_SIZES),
    "a single eye may be as small as it likes": (STYLE_KIND, "if (one.iris_size < OwnSizeLeast * pack.iris_size - 0.0005f) return SizeOf::Small;", "", THREE_SIZES),
    "a single eye may be half as large as its pack": (STYLE_KIND, "OwnSizeLeast = 0.6f;", "OwnSizeLeast = 0.5f;", THREE_SIZES),
    "a size at the least as it is written is refused": (STYLE_KIND, "OwnSizeLeast * pack.iris_size - 0.0005f)", "OwnSizeLeast * pack.iris_size)", THREE_SIZES),
    "an eye without a white may have a size of its own": (STYLE_KIND, "if (!one.whole_eye) return SizeOf::NoWhite;", "", THREE_SIZES),
    "the style of a pack may be as small as it likes": (STYLE_KIND, "return pack.iris_size >= PackSizeLeast && pack.iris_size", "return pack.iris_size", THREE_SIZES),
    "the style of a pack may be as large as it likes": (STYLE_KIND, " && pack.iris_size <= PackSizeMost;", ";", THREE_SIZES),
    "the table of fields allows a larger iris than the engine draws": (STYLE_KIND, "EYES_AS_WRITTEN, Screen, 0.15f, 0.76f,", "EYES_AS_WRITTEN, Screen, 0.15f, 1.00f,", THREE_SIZES),
    "a build with sizes is taken for one without": (SIZED, "return feel::Alive && style.iris_size", "return false && style.iris_size", THREE_SIZES),
    "an eye is as much larger as it should be smaller": (SIZED, "return (style.iris_size - pack.iris_size) *", "return (pack.iris_size - style.iris_size) *", THREE_SIZES),
    "the iris of every style has the radius of the pattern": (SIZED, "return Radius * pattern_size() * (1.0f + larger(style));", "return Radius * pattern_size();", THREE_SIZES),
    "the screen does not tell the ball the size of its eye": (SCREEN, TELLS, ";", THREE_SIZES),
    "the drawing takes the size from the white and not from the pose": (SCREEN, "styles::larger(lids.style()) * pose.sized", "styles::larger(lids.style()) * std::min(pose.white * (1.0f / feel::SizeIn), 1.0f)", THREE_SIZES),
    "the pattern alone has the size of its style": (SCREEN, TELLS, "enlarge(look, styles::larger(lids.style()));", THREE_SIZES),
    "an eye without lids draws to its size": (SCREEN, "if (whole) enlarge(look,", "enlarge(look,", THREE_SIZES),
    "the life does not say how much of its size an eye has": (LIFE, "        size_with_white(pose);\n", "", THREE_SIZES),
    "an eye has its size with the first bit of its white": (SIZED, GROWS, "pose.sized = pose.white > 0.0f ? 1.0f : 0.0f;", THREE_SIZES),
    "an eye shrinks for as long as its white comes": (SIZED, GROWS, "pose.sized = pose.white;", THREE_SIZES),
    "at a key an eye keeps its size until its white has gone": (LIFE, "            end_size(pose, part);\n", "", THREE_SIZES),
    "at a key an eye has the size of the pattern at once": (SIZED, "pose.sized *= left;", "pose.sized = 0.0f;", THREE_SIZES),
    "a ball takes no size": (BALL, "if constexpr (styles::Sized) _size *= 1.0f + pose.larger;", "", THREE_SIZES),
    "a pressing lid pushes a small ball down as far as a large one": (BALL, "if constexpr (styles::Sized) _drop *= 1.0f + pose.larger;", "", THREE_SIZES),
    "the lids are not told the size of the eye": (SCREEN, "        enlarge(stand, look.larger);\n", "", THREE_SIZES),
    "the lids of a small eye are those of the pattern": (LIDS, "line->grow(1.0f + pose.larger);", "line->grow(1.0f);", THREE_SIZES),
    "the upper lid of a small eye throws the shadow of a large one": (LIDS, "{&upper_line, &lower_line, &shade_line}) line->grow", "{&upper_line, &lower_line}) line->grow", THREE_SIZES),
    "the line along the lids of a small eye is as heavy as the pattern's": (LIDS, "            enlarge(slopes, pose.larger);\n", "", THREE_SIZES),
    "the line of a small eye is made for the corners of the pattern": (LINE, "    o.inner_x *= times, o.inner_y *= times, o.outer_x *= times, o.outer_y *= times;\n", "", THREE_SIZES),
    "the line of a small eye has the widths of the pattern's": (LINE, "&Style::upper_line_in, &Style::upper_line, &Style::upper_line_out, &Style::lower_line_in, &Style::lower_line,\n          &Style::lower_line_out, &Style::tip_in", "&Style::tip_in", THREE_SIZES),
    "the tips of the line of a small eye are as long as the pattern's": (LINE, "&Style::lower_line_out, &Style::tip_in, &Style::tip_out, &Style::tip_out_drop})", "&Style::lower_line_out})", THREE_SIZES),
    "a small eye smiles with the cheek of a large one": (LIDS, "if (cheek) cheek->grow(1.0f + pose.larger), round *= 1.0f + pose.larger, lifts *= 1.0f + pose.larger;", "", THREE_SIZES),
    "the line of a small eye begins in the rows of the pattern's corners": (LINE, "slopes.inner * times", "slopes.inner", THREE_SIZES),
    "the skin lies around the eye of the pattern": (SKIN, "const float radius = styles::iris_radius(*_style);", "const float radius = Radius * pattern_size();", THREE_SIZES),
    "blood runs down in the columns of the pattern's eye": (TEARS_H, "return (StreamsOf[&_lids->style() - styles::All.data()]);", "return (First);", THREE_SIZES),
    "blood counts in radii of the pattern's iris": (TEARS_H, "if constexpr (styles::Sized) return styles::iris_radius(_lids->style());\n", "", THREE_SIZES),
    "the black line around a small eye is thinner": (IRIS, "_line[s - RimStep] = lined(distance(s), _style->rim_line, each);", "_line[s - RimStep] = lined(distance(s), _style->rim_line);", THREE_SIZES),
})
# The tall iris: eye_tall_test looks for these in the pack of the tests whose eyes have three heights, as in
# tools/eyes_preview/CMakeLists.txt. The first ones are for the pair that a pose holds in such a build where its
# number press was (engine/model/sized.h): who reads or writes the press must see the number that it was, and the
# pose of the life and that of a ball say two different things of the height. One is a fault of a style: the test
# of a style finds a tall iris that leaves the round screen, in the watch whose one style is tall.
TALL = ("EYES_PACK=../../../../tests/packs/tall", ["eye_tall_test"])
SKINNED_TALL = ("EYES_STYLE=../../../../tests/eye_skinned_tall", ["eye_style_test"])
HEIGHTENS = "if (whole) heighten(look, styles::taller(lids.style()) * taller_of(pose));"
COMES = "if constexpr (styles::Tall) heighten(pose, std::min(pose.white * (1.0f / feel::SizeIn), 1.0f));"
FAULTS.update({
    "who reads the press of a tall ball reads its height with it": (SIZED, "        return press;\n    }\n    // Who writes how far", "        return press + taller;\n    }\n    // Who writes how far", TALL),
    "a ball that is given its press is as much taller": (SIZED, "constexpr PressedAndTall(float pressed) : press(pressed) {}", "constexpr PressedAndTall(float pressed) : press(pressed), taller(pressed) {}", TALL),
    "who writes the press of a tall ball takes its height away": (SIZED, "        press = pressed;\n        return *this;", "        press = pressed, taller = 0.0f;\n        return *this;", TALL),
    "who writes the press of a tall ball writes its height": (SIZED, "        press = pressed;\n        return *this;", "        taller = pressed;\n        return *this;", TALL),
    "who takes a part of the press takes that part of the height": (SIZED, "        press *= part;\n", "        press *= part, taller *= part;\n", TALL),
    "two balls that differ in their height alone are one pose": (SIZED, "bool operator==(const PressedAndTall&) const = default;", "constexpr bool operator==(const PressedAndTall& other) const { return press == other.press; }", TALL),
    "a ball is as much taller as the life says that it has of its height": (SIZED, "constexpr PressedAndTall(const PressedAndTall<Other>& other) : press(other.press)\n", "constexpr PressedAndTall(const PressedAndTall<Other>& other) : press(other.press), taller(other.taller)\n", TALL),
    "the height of a ball is read from its press": (SIZED, "        return pose.press.taller;", "        return pose.press.press;", TALL),
    "the height of a ball is written into its press": (SIZED, "if constexpr (styles::Tall) pose.press.taller = by;", "if constexpr (styles::Tall) pose.press.press = by;", TALL),
    "a build with a tall iris is taken for one without": (SIZED, "return feel::Alive && style.whole_eye && style.iris_tall != 1.0f;", "return false && style.whole_eye && style.iris_tall != 1.0f;", TALL),
    "the pattern of a style without a whole eye is tall": (SIZED, "return feel::Alive && style.whole_eye && style.iris_tall != 1.0f;", "return feel::Alive && style.iris_tall != 1.0f;", TALL),
    "every eye of a build with a tall iris is as tall": (SIZED, "return has_tall(style) ? style.iris_tall - 1.0f : 0.0f;", "return All[1].iris_tall - 1.0f;", TALL),
    "an iris is as much flatter as its style makes it taller": (SIZED, "return has_tall(style) ? style.iris_tall - 1.0f : 0.0f;", "return has_tall(style) ? 1.0f - style.iris_tall : 0.0f;", TALL),
    "the table of fields allows an iris twice as high as wide": (STYLE_KIND, "EYES_AS_WRITTEN, Times, 1.0f, 1.4f,", "EYES_AS_WRITTEN, Times, 1.0f, 2.0f,", TALL),
    "the life does not say how much of its height an eye has": (SIZED, "    " + COMES + "\n", "", TALL),
    "a tall iris has all of its height with the first bit of its white": (SIZED, COMES, "if constexpr (styles::Tall) heighten(pose, pose.white > 0.0f ? 1.0f : 0.0f);", TALL),
    "the open eye stretches for as long as its white comes": (SIZED, COMES, "if constexpr (styles::Tall) heighten(pose, pose.white);", TALL),
    "at a key a tall iris keeps its height until its white has gone": (SIZED, "    if constexpr (styles::Tall) heighten(pose, taller_of(pose) * left);\n", "", TALL),
    "at a key a tall iris is round at once": (SIZED, "heighten(pose, taller_of(pose) * left);", "heighten(pose, 0.0f);", TALL),
    "what the life says of the height is not held in its bounds": (POSE, "    hold_height(pose);\n", "", TALL),
    "the screen does not tell the ball the height of its iris": (SCREEN, HEIGHTENS, ";", TALL),
    "the pattern alone is tall": (SCREEN, HEIGHTENS, "heighten(look, styles::taller(lids.style()));", TALL),
    "an eye without lids is tall": (SCREEN, "if (whole) heighten(look,", "heighten(look,", TALL),
    "the drawing takes the height from the white and not from the pose": (SCREEN, "styles::taller(lids.style()) * taller_of(pose));", "styles::taller(lids.style()) * std::min(pose.white * (1.0f / feel::SizeIn), 1.0f));", TALL),
    "a ball takes no height": (BALL, "        if constexpr (styles::Tall) _flat *= 1.0f + taller_of(pose);\n", "", TALL),
    "a tall ball is as much wider": (BALL, "if constexpr (styles::Tall) _flat *= 1.0f + taller_of(pose);", "if constexpr (styles::Tall) _flat *= 1.0f + taller_of(pose), _size *= 1.0f + taller_of(pose);", TALL),
    "a tall ball is pushed down by its height": (BALL, "_drop   = pose.press * _style->press_drop;", "_drop   = (pose.press + taller_of(pose)) * _style->press_drop;", TALL),
    "an eye with a tall iris looks further down than the round screen goes": (STYLE_KIND, "fight_down, FightDown, 0.48f,", "fight_down, FightDown, 1.20f,", SKINNED_TALL),
    "a tall ball is taken for the flat round pattern": (BALL, "            return *this == Pose{};\n", "            return x == 0.0f && y == 0.0f && near == 0.0f && tight == 0.0f && float(press) == 0.0f;\n", TALL),
})
# The characters of single eyes in the same way: by eye_characters_test in the pack of the tests that has three of them,
# and then by the films of its eyes with the short temper, beside a build whose only character is theirs.
CHARACTERS, HABITS, CHARACTER_SLOT = "characters/characters.h", "engine/kinds/habits.h", "characters/slot.h"
CHARACTERS_TEST = "eye_characters_test"
THREE_CHARACTERS = ["-DEYES_PACK=../../../../tests/packs/three_characters", "-DEYES_CHARACTERS_OF_THE_TEST"]
SHORT_TEMPER = ["-DEYES_CHARACTER=../../../../tests/eye_curious_short_temper"]
CHARACTER_FAULTS = {
    "every eye has the character of the pack": (CHARACTERS, "place < Worn_by.of.size() ? Worn_by.of[place] : 0;", "place < Worn_by.of.size() ? 0 : 0;"),
    "the life keeps the character of the last eye": (LIFE, "        behave_as(eye);\n", ""),
    "the life does not see that the next eye has another character": (LIFE, "!(wears(eye) && behaves_as(eye))", "!wears(eye)"),
    "a life that begins anew has the character of the pack": (LIFE, "        behave_as(worn);\n", ""),
    "the life glances about with the numbers of the pack": (LIFE, "glances = _habits->glance_of", "glances = characters::All[0].glance_of"),
    "the power costs every eye the same": (LIFE, "        const Power& power = _habits->power(_eye->kind);\n        const bool whole", "        const Power& power = characters::All[0].power(_eye->kind);\n        const bool whole"),
    "an effect is told the character of the pack": (LIFE, "1.0f + _habits->pace_varies), *_habits};", "1.0f + _habits->pace_varies), characters::All[0]};"),
    "the player does not look at the character of the cue": (PLAYED, "            behave_as(cue.habits);\n", ""),
    "the player takes the nearness of the stare from the pack": (PLAYED, "return _habits->stare_near;", "return characters::All[0].stare_near;"),
    "the player takes the tightness of the stare from the pack": (PLAYED, "return _habits->stare_tight;", "return characters::All[0].stare_tight;"),
    "the player takes the pace back from the pack": (PLAYED, "return _habits->settle_pace;", "return characters::All[0].settle_pace;"),
    "two fields of a character have one number": (HABITS, "number(18, uint32_t, away_of", "number(17, uint32_t, away_of"),
    "the table of a character looks for a power at another place": (HABITS, "(kind - 1) * sizeof(Power)", "(kind / 2) * sizeof(Power)"),
    "a character of the pack is out of its range": (HABITS, "StareTight, 0.0f, Part, 0.0f, 0.1f", "StareTight, 0.0f, Part, 0.0f, 0.04f"),
}
# Faults that only a build of its own can show: what is changed, the test that asks for it, and what that build is told,
# as in tools/eyes_preview/CMakeLists.txt. The eyes of a pack of the tests are in the table beside it.
NEVER_STARES = ["-DEYES_CHARACTER=../../../../tests/eye_never_stares"]
STANDING = ["-DEYES_PACK=../../../../tests/packs/standing"]
# Effects of the tests that move the lids and the look, as the library eyes_leaning has them.
GESTURES = ["-DEYES_PACK=../../../../tests/packs/gestures", "-include", "../tests/eye_leaning.h"]
LEANING = ["-UEYES_EFFECTS", "-DEYES_EFFECTS=Glow,NodOff,Measure", "-include", "../tests/eye_leaning.h"]
# Two that take light from the iris, as the library eyes_dims has them.
DIMS = ["-UEYES_EFFECTS", "-DEYES_EFFECTS=Glow,Dusk,Nightfall", "-include", "../tests/eye_dims.h"]
IRIS_H = "engine/view/iris.h"
# And one that moves the faces of the lids, with characters that have them, as the library eyes_faces has it.
FACES = ["-UEYES_EFFECTS", "-DEYES_PACK=../../../../tests/packs/faces", "-DEYES_EFFECTS=Glow,Moods", "-include", "../tests/eye_faces.h"]
SLANTS = ["-UEYES_EFFECTS", "-DEYES_PACK=../../../../tests/packs/slants", "-include", "../tests/eye_faces.h"]
OWN_LISTS = ["-DEYES_PACK=../../../../tests/packs/own_lists"]
MANY_CHARACTERS = ["-DEYES_PACK=../../../../tests/packs/many_characters"]
BARE = ["-UEYES_EFFECTS", "-DEYES_PACK=../../../../tests/packs/bare", "-DEYES_BARE_OF_THE_TEST"]
SHAKEN = ["-DEYES_PACK=../../../../tests/packs/shaken"]
SHAKEN_TEST = "eye_shaken_test"
FINGERS = ["-DEYES_PACK=../../../../tests/packs/fingers"]
FINGER_TEST = "eye_finger_test"
GESTURE_TEST = "eye_gesture_test"
BLINKS = ["-DEYES_PACK=../../../../tests/packs/blinks"]
BLINKS_TEST = "eye_blinks_test"
TAPS = ["-DEYES_PACK=../../../../tests/packs/taps"]
TAP_TEST = "eye_tap_test"
DROOPING = ["-DEYES_CHARACTER=../../../../tests/eye_drooping"]
DROOP_TEST = "eye_droop_test"
LIFT_TEST = "eye_lift_test"
OWN_CHANGES = ["-DEYES_PACK=../../../../tests/packs/own_changes"]
OWN_CHANGE_TEST = "eye_own_change_test"
DRAWN_BACK = [*THREE_CHARACTERS, "-DEYES_BALL_DRAWN_BACK", "-UEYES_EFFECTS", "-DEYES_EFFECTS=Turn,Clench,Strike,Negative",
              "-include", "apps/app_eyes/effects/clench.h", "-include", "apps/app_eyes/effects/strike.h"]
# The measuring firmware in packs whose eyes have several styles, and in a part of one.
PROFILE = "profile.h"
def measured(pack, picked, *part):
    return [f"-DEYES_PACK=../../../../tests/packs/{pack}", f'-DPICKED="{picked}"', f"-I{ROOT}/tests/chip",
            *(f"-DSTOPWATCH_EYES_PROFILE_{end}={eye}" for end, eye in zip(("FROM", "TO"), part))]
SIX_EYES = measured("six_eyes", "three_tomoe*:cold itachi:eye_heavy_lids izuna:eye_bright_ball")
SIX_EYES_PART = measured("six_eyes", "three_tomoe*:cold itachi:eye_heavy_lids izuna:eye_bright_ball", 2, 6)
SKINS_MEASURED = measured("two_skins", "sasuke_eternal*:round itachi:eye_skinned sasuke:eye_all_skin")
STYLES_REST = measured("three_styles", "nagato:eye_bright_ball madara:cold madara_eternal:uchiha", 12, 27)
SKINS_REST = measured("two_skins", "sasuke_eternal*:round nagato:round", 6, 27)
# With all changes that ask for a word, and with the words of the build in an order that makes no sense.
SCRAMBLED = ["-DEYES_CHANGES=Ripples,Tomoe,Awakening,Eternal,Kamui,Snap,Rings", "-DEYES_KINDS=rinnegan, tomoe, eternal, mangekyo",
             "-DEYES_TAGS=kamui, bleeds"]
# Two that move the pupil, and the eyes that have one, as the library eyes_pupils has them.
PUPILS = ["-UEYES_EFFECTS", "-UEYES_CHARACTER", "-DEYES_PACK=../../../../tests/packs/pupils", "-include", "../tests/eye_pupils.h"]
FIGURE_H, PUPIL = "engine/view/eye_figure.h", "engine/view/pupil.h"
# These packs have their eyes in a table of their own.
OWN_TABLES = {"-DEYES_PACK=../../../../tests/packs/standing": "tests/packs/standing/eye_designs.cpp",
              "-DEYES_PACK=../../../../tests/packs/pupils": "tests/packs/pupils/eye_designs.cpp",
              "-DEYES_PACK=../../../../tests/packs/inks": "tests/packs/inks/eye_designs.cpp"}
# The pack of tests/CMakeLists.txt that is broken in every way.
BROKEN_PACK = ["-DEYES_ORDER=itachi,nagato,orochimaru,makima,sasuke,sasuke_eternal", f"-I{ROOT}"]
# An iris that meets its white without a line.
NO_LINE = ["-DEYES_STYLE=plain"]
ELSEWHERE = {
    "an eye that never glows by itself glows in place of a stare": ((LIFE, "_habits->ember_of > 0 && dice < glows", "dice < glows"), "eye_character_test", NEVER_STARES),
    "an eye that never stares does so while it is awake after a fight": ((LIFE, "_habits->stare_of > 0 && dice < stares", "dice < stares"), "eye_character_test", NEVER_STARES),
    "an eye that nobody has said anything about fights": ((LIFE, "if (!my.due) return fight();", "if (!my.due || now == Does::Disturbed) return fight();"), SHAKEN_TEST, SHAKEN),
    "a disturbed eye looks about as in a fight": ((LIFE, "other(feel::SlipFar * (0.5f + 0.5f * _shaken))", "other(0.5f + 0.5f * _shaken)"), SHAKEN_TEST, SHAKEN),
    "an eye that never blinks and is shaken early stays without its white": ((LIFE, " || (characters::Answers && !_awake)", ""), SHAKEN_TEST, SHAKEN),
    "the shaking cuts off the power of an eye that is not moved": ((LIFE, " && !(waits && casting()) && !acts(_gesture, my)) plan();", " && !acts(_gesture, my)) plan();"), SHAKEN_TEST, SHAKEN),
    "a gesture is a use of the power": ((LIFE, "_casting || (_effects.busy() && !gesturing())", "_casting || _effects.busy()"), GESTURE_TEST, GESTURES),
    "the power begins an effect that a gesture still shows": ((LIFE, "        my.on = false;\n        return std::max(hold, _effects.left());", "        my.on = false;\n        return hold;"), GESTURE_TEST, GESTURES),
    "an eye that makes a gesture does not see hard shaking": ((LIFE, "if (gentle && my.hard && now == Does::Gesture) breaks(_gesture, my);", ""), GESTURE_TEST, GESTURES),
    "hard shaking breaks off each gesture of its answer": ((LIFE, "if (gentle && my.hard &&", "if (my.hard &&"), GESTURE_TEST, GESTURES),
    "the gesture of an answer is cut when the shaking begins or ends": ((LIFE, " && !acts(_gesture, my)) plan();", ") plan();"), GESTURE_TEST, GESTURES),
    "the gestures of an answer come without a pause": ((LIFE, "first ? 0.0f : between(feel::AgainFrom, feel::AgainTo)", "0.0f"), GESTURE_TEST, GESTURES),
    "gestures come one after the other": ((LIFE, "!my.on && my.since >= _habits->gesture_every;", "!my.on;"), GESTURE_TEST, GESTURES),
    "a gesture that glows is no heavy scene": ((LIFE, " || lit(_gesture)) return true;", ") return true;"), GESTURE_TEST, GESTURES),
    "each gesture comes as often as the others": ((EFFECTS, "fits(i, eye) ? uint32_t(given.share[i]) : 0u;", "fits(i, eye) && given.share[i] > 0 ? 1u : 0u;"), GESTURE_TEST, GESTURES),
    "a gesture turns a pattern that does not turn": ((EFFECTS, "fits(i, eye) ? uint32_t(given.share[i]) : 0u;", "uint32_t(given.share[i]);"), GESTURE_TEST, GESTURES),
    "a lid that hangs is up at rest": ((LIFE, "return _habits->droop > 0.0f ? rest + (1.0f - rest) * _habits->droop : rest;", "return rest;"), DROOP_TEST, DROOPING),
    "the lid that hangs waits for a blink to sink": ((LIFE, "aim(Lid::Calm, feel::DroopPace);", ";"), DROOP_TEST, DROOPING),
    "a tap does not wake a lid that hangs": ((LIFE, "_alert = std::max(_alert, _habits->alert_time);", ";"), DROOP_TEST, DROOPING),
    "an eye that loses interest lifts the lid that hangs": ((LIFE, "if (_habits->droop > 0.0f && !alert) _upper_to = std::max(_upper_to, hangs(false));", ""), DROOP_TEST, DROOPING),
    "a tap always takes up a lid that hangs": ((LIFE, "lift(at_once ? _habits->lift_at_tap : _habits->lift_at_power);", "lift(1.0f);"), LIFT_TEST, THREE_CHARACTERS),
    "a power that comes by itself lifts the lid as a tap does": ((LIFE, "lift(at_once ? _habits->lift_at_tap : _habits->lift_at_power);", "lift(_habits->lift_at_tap);"), LIFT_TEST, THREE_CHARACTERS),
    "the power leaves the lid where the tap has taken it": ((LIFE, "if (lid == Lid::Strain) lift(_habits->lift_at_power);", ""), LIFT_TEST, THREE_CHARACTERS),
    "a lid that is up sinks at a tap": ((LIFE, "_alert > 0.0f ? std::max(_lifted, part) : part;", "part;"), LIFT_TEST, THREE_CHARACTERS),
    "a fight always takes up a lid that hangs": ((LIFE, "lift(_habits->lift_in_fight);", "lift(1.0f);"), LIFT_TEST, THREE_CHARACTERS),
    "a blow throws open a lid that hangs, whatever the character says": ((LIFE, "lids(Lid::Apart, ", "lids(Lid::Wide, "), LIFT_TEST, THREE_CHARACTERS),
    "a glare takes up a lid that hangs, whatever the character says": ((LIFE, "lifted(_style->upper_rest), _lower_to = _style->lower_rest, _glare_to = 1.0f;", "_style->upper_rest, _lower_to = _style->lower_rest, _glare_to = 1.0f;"), LIFT_TEST, THREE_CHARACTERS),
    "a second effect follows an eye that has only one at a time": ((EFFECTS, "of > 0 && dice.next() % of == 0;", "dice.next() % 4 == 0;"), "effects/effects_test", DROOPING),
    "nobody gets bored": ((LIFE, "glances + bored(_alone);", "glances + _habits->away_of;"), "eye_bored_test", BLINKS),
    "an eye is bored from the start": ((LIFE, "std::min(my.time / _habits->bored_after, 1.0f)", "1.0f"), "eye_bored_test", BLINKS),
    "boredom grows beyond its most": ((LIFE, "std::min(my.time / _habits->bored_after, 1.0f)", "(my.time / _habits->bored_after)"), "eye_bored_test", BLINKS),
    "a tap does not end the boredom": ((LIFE, "        come(_alone);\n        if (!feel::Alive || _fight", "        if (!feel::Alive || _fight"), "eye_bored_test", BLINKS),
    "a finger does not end the boredom": ((LIFE, "if (finger.on) come(_alone);", ""), "eye_bored_test", BLINKS),
    "shaking does not end the boredom": ((LIFE, "if (_shaken >= _habits->fight_from) come(_alone);", ""), "eye_bored_test", BLINKS),
    "the clock of the blinks starts anew with each": ((LIFE, "my.since -= _habits->blink_every;", "my.since = 0.0f;"), BLINKS_TEST, BLINKS),
    "a blink on the beat comes into the power": ((LIFE, "if (!casting() && !_fight && _blink == 0.0f) my.time = 0.0f;", "my.time = 0.0f;"), BLINKS_TEST, BLINKS),
    "an eye that blinks like a clock blinks after a rest too": ((LIFE, "_habits->blink_every == 0.0f && (of >= 100", "(of >= 100"), BLINKS_TEST, BLINKS),
    "a blink opens an eye that never blinks": ((LIFE, "if (characters::Unblinking && !_awake && characters::never_blinks(*_habits)) {", "if (false) {"), BLINKS_TEST, BLINKS),
    "an eye that never blinks is only a pattern under a finger": ((SCREEN, "idle() || lives_on()", "idle()"), BLINKS_TEST, BLINKS),
    "an eye that never blinks keeps its lids in a fast spin": ((SCREEN_H, " && std::fabs(_wheel.speed()) < feel::SeenWhole", ""), BLINKS_TEST, BLINKS),
    "a finger turns every eye whole": ((SCREEN_H, "characters::Unblinking && characters::never_blinks(_life.habits()) && ", ""), BLINKS_TEST, BLINKS),
    "every rest ends in a blink": ((LIFE, "if (!blinks(_habits->blink_of)) break;", ""), BLINKS_TEST, BLINKS),
    "every glare ends in a blink": ((LIFE, "_alert = _habits->alert_time + 4.0f;\n        if (blinks(_habits->blink_ends)) blink();", "_alert = _habits->alert_time + 4.0f;\n        blink();"), BLINKS_TEST, BLINKS),
    "every stare ends in a blink": ((LIFE, "add(Act::Wait, between(0.6f, 1.0f));\n            if (blinks(_habits->blink_ends)) blink();", "add(Act::Wait, between(0.6f, 1.0f));\n            blink();"), BLINKS_TEST, BLINKS),
    "every glow ends in a blink": ((LIFE, "_habits->ember_out_to));\n            if (blinks(_habits->blink_ends)) blink();", "_habits->ember_out_to));\n            blink();"), BLINKS_TEST, BLINKS),
    "the lids of an eye that does not blink stay where they are": ((LIFE, "        lids(Lid::Calm, _habits->settle_pace);\n        return false;", "        return false;"), BLINKS_TEST, BLINKS),
    "a tap lets nobody wait": ((LIFE, "add(Act::Lock, between(_habits->tap_wait_from, _habits->tap_wait_to));", ""), TAP_TEST, TAPS),
    "an eye that lets you wait and turns does not show that it has felt you": ((LIFE, "const bool shows  = counts || waited;", "const bool shows  = counts;"), TAP_TEST, TAPS),
    "the look jumps to you for the power of an eye that takes its time": ((LIFE, "if (_habits->tap_comes > 0.0f)", "if (false)"), TAP_TEST, TAPS),
    "a power begins with a blink as often as before": ((LIFE, "before >= 4 - _habits->aside_before - _habits->blink_before", "before == 2"), TAP_TEST, TAPS),
    "a power begins with a look aside as often as before": ((LIFE, "before >= 4 - _habits->aside_before;", "before == 3;"), TAP_TEST, TAPS),
    "an eye looks at the place of a tap from the wrong side": ((LIFE, "far * y * (y < 0.0f ? _style->look_up", "far * y * (y > 0.0f ? _style->look_up"), TAP_TEST, TAPS),
    "the look does not stay at the place of a tap": ((LIFE, "if (_habits->tap_wait_to == 0.0f) add(Act::Lock, between(0.12f, 0.25f));", ""), TAP_TEST, TAPS),
    "an eye that looks to the place of a tap looks aside after that": ((LIFE, "!signs && !looks_there && before", "!signs && before"), TAP_TEST, TAPS),
    "a tap in the middle takes the look away from you": ((LIFE, "std::hypot(place.x, place.y) < feel::TapMiddle", "false"), TAP_TEST, TAPS),
    "a power ends in a blink that nobody asked for": ((LIFE, "if (last > 0 && (tired || (dice >> 8) % 3 >= 3 - last)) blink();", "if (tired || (dice >> 8) % 3 != 0) blink();"), TAP_TEST, TAPS),
    "tired lids stay down without a blink": ((LIFE, "if (last == 0 && tired) lids(Lid::Calm, _habits->settle_pace);", ""), TAP_TEST, TAPS),
    "an eye that looks past you stays on you after its power": ((LIFE, "if (elsewhere() && !(_look == home())) jump(_look, home());", ""), TAP_TEST, TAPS),
    "an eye that looks past you glances about": ((LIFE, "        if (elsewhere()) {", "        if (false) {"), TAP_TEST, TAPS),
    "a change turns also an eye that does not turn": ((CHANGES, "characters::both_turn(from, to));", "true);"), FINGER_TEST, FINGERS),
    "only the new eye is asked whether a change may turn": ((CHARACTERS, "of(one).turns && of(other).turns", "of(other).turns"), FINGER_TEST, FINGERS),
    "an eye that does not turn goes on with the spin of the last one": ((SCREEN, "if (!turns) _figure->halt();", ""), FINGER_TEST, FINGERS),
    "an eye that names its change gets that of the pack": ((CHANGES, "for (const int8_t place : characters::ways_of(*eye).at) {", "for (const int8_t place : {Places::None}) {"), OWN_CHANGE_TEST, OWN_CHANGES),
    "the greater of two eyes is asked first for its change": ((CHANGES, "upward(from, to) == Way::Backward;\n        for", "upward(from, to) != Way::Backward;\n        for"), OWN_CHANGE_TEST, OWN_CHANGES),
    "of two eyes only one is asked for its change": ((CHANGES, "falls ? &from : &to}", "falls ? &to : &from}"), OWN_CHANGE_TEST, OWN_CHANGES),
    "a change that an eye names has to be meant for its kind": ((CHANGES, "                if (!Kind::can(from, to)) return Way::None;\n            return upward(from, to);", "                if (!Kind::can(from, to)) return Way::None;\n            return Way::None;"), OWN_CHANGE_TEST, OWN_CHANGES),
    "a change that an eye names is not asked whether it can be drawn": ((CHANGES, "if (!Kind::can(from, to)) return Way::None;", "{}"), OWN_CHANGE_TEST, OWN_CHANGES),
    "an eye that does not turn has a change that lives by its turn if it names it": ((CHANGES, "if (!turns && Kind::How.lives_by_its_turn()) return Way::None;", ""), OWN_CHANGE_TEST, OWN_CHANGES),
    "a change that a file names twice takes the place of another": ((LISTED, "again = again || all.at[i] == place;", "{}"), "pack_broken_test", BROKEN_PACK),
    "a finger turns the pattern of every eye": ((TURNTABLE, "_fixed = !may;", "_fixed = false;"), FINGER_TEST, FINGERS),
    "an upright eye that does not turn is aslant under a finger": ((TURNTABLE, "if (!_fixed) _behind += turned;", "_behind += turned;"), FINGER_TEST, FINGERS),
    "a finger puts an eye that does not turn to rest": ((TURNTABLE, "if (_fixed) return _speed == 0.0f && !_aslant;", ""), FINGER_TEST, FINGERS),
    "nobody sees at once that a finger is there": ((LIFE, "shows ? _habits->finger_tight : 0.0f", "0.0f"), FINGER_TEST, FINGERS),
    "an iris that is pushed goes to the finger": ((LIFE, "now == Act::Go && does(On::Finger) == Does::Push", "false"), FINGER_TEST, FINGERS),
    "the look stays where the finger left it": ((LIFE, "if (went) my.goes = false;", "if (went) return;"), FINGER_TEST, FINGERS),
    "a finger moves an eye that does not mind it": ((LIFE, "does(On::Finger) != Does::Nothing;", "true;"), FINGER_TEST, FINGERS),
    "no power comes when the finger has gone": ((LIFE, "if (left && my.hand && does(On::AfterFinger) == Does::Power) cast();", ""), FINGER_TEST, FINGERS),
    "a tap brings the blink for a finger that has gone": ((LIFE, "        my.back = false;\n    }\n    // A finger comes, or goes.", "    }\n    // A finger comes, or goes."), FINGER_TEST, FINGERS),
    "no blink comes when the finger has gone": ((LIFE, "if (does(On::AfterFinger) == Does::Blink) blink();", ""), FINGER_TEST, FINGERS),
    "a second tap ends the power": ((LIFE, "(my.now.hand || !casting())", "true"), FINGER_TEST, FINGERS),
    "the power turns a pattern that does not turn": ((EFFECTS, "(characters::AllTurn || !effect.turns() || characters::of(eye).turns)", "true"), FINGER_TEST, FINGERS),
    "a finger cuts off the blink behind which a sign goes": ((LIFE, "characters::Signs && (my.sign != Sign::None || my.out != Answering::Out::No || changing(my))", "false"), SHAKEN_TEST, SHAKEN),
    "it ends as after weak shaking however hard it was": ((LIFE, "my.hard && hard != Does::AsLight ? hard : does(On::AfterShakeLight)", "does(On::AfterShakeLight)"), SHAKEN_TEST, SHAKEN),
    "the end of hard shaking comes after weak shaking too": ((LIFE, "my.hard && hard != Does::AsLight ? hard", "hard != Does::AsLight ? hard"), SHAKEN_TEST, SHAKEN),
    "the answer to hard shaking is what a tap mostly shows": ((LIFE, "                _wish = answer;\n                return power(false);", "                return power(false);"), SHAKEN_TEST, SHAKEN),
    "it answers to the shaking though it has only just used its power": ((LIFE, " || _since_cast < _habits->cast_again) return false;\n        if (_awake)", ") return false;\n        if (_awake)"), SHAKEN_TEST, SHAKEN),
    "the answer to the shaking outlives a key": ((LIFE, "if (!_asked) _wish = Effects::None;", ""), SHAKEN_TEST, SHAKEN),
    "the answer to the shaking comes when a finger has gone": ((LIFE, "answer = std::exchange(_wish, Effects::None);", "answer = _wish;"), SHAKEN_TEST, SHAKEN),
    "the lids do not spring open": ((LIFE, "_habits->spring_open > 0.0f && my.hard", "false && my.hard"), SHAKEN_TEST, SHAKEN),
    "the lids spring open again and again": ((LIFE, "my.sprung = _seen = true;", "_seen = true;"), SHAKEN_TEST, SHAKEN),
    "the lids spring open in the first shaking only": ((LIFE, "if (!was) my.sprung = my.breaks = false, my.drawn", "if (!was) my.breaks = false, my.drawn"), SHAKEN_TEST, SHAKEN),
    "the lids spring open when it is shaken weakly": ((LIFE, "_habits->spring_open > 0.0f && my.hard", "_habits->spring_open > 0.0f"), SHAKEN_TEST, SHAKEN),
    "a weak blow draws the pattern in": ((LIFE, "_habits->blow_tight != 0.0f && my.hard", "_habits->blow_tight != 0.0f"), SHAKEN_TEST, SHAKEN),
    "nothing of a blow stays": ((LIFE, "my.drawn + blow * _habits->blow_gathers", "0.0f"), SHAKEN_TEST, SHAKEN),
    "the pattern stays drawn in when the shaking is over": ((LIFE, "if (_habits->blow_tight != 0.0f) add(Act::See, 0.0f);", ""), SHAKEN_TEST, SHAKEN),
    "what the blows have gathered hides the next one": ((LIFE, "TightBounds.greatest - std::fabs(blow);", "TightBounds.greatest;"), SHAKEN_TEST, SHAKEN),
    "an answer follows the strength of each stroke": ((LIFE, "my.hard           = !gentle || my.worn >=", "my.hard           = _shaken >="), SHAKEN_TEST, SHAKEN),
    "a hard shaking that becomes weak is a weak one": ((LIFE, "= !gentle || my.worn", "= my.worn"), SHAKEN_TEST, SHAKEN),
    "a shut eye opens as soon as the shaking ends": ((LIFE, "add(Act::Held, feel::ShutOn, {1.0f, 0.0f});", ""), SHAKEN_TEST, SHAKEN),
    "a tap is taken behind lids that the shaking has shut": ((LIFE, " || hides(_answering)", ""), SHAKEN_TEST, SHAKEN),
    "an eye that was rocked does not sleep": ((LIFE, "blink_for(feel::SleepIn, between(_habits->after_from, _habits->after_to), feel::SleepOut);", "blink();"), SHAKEN_TEST, SHAKEN),
    "a fight goes no further than the look of the calm eye": ((LIFE, "between(0.85f, 1.0f) * reach()", "between(0.85f, 1.0f)"), SHAKEN_TEST, SHAKEN),
    "a wide fight takes the iris off the screen": ((LIFE, "return std::min(_habits->fight_reach, room / widest);", "return _habits->fight_reach;"), SHAKEN_TEST, SHAKEN),
    "the lids do not answer a blow": ((LIFE, "const float shut  = _habits->fight_lids * hard;", "const float shut  = 0.0f;"), SHAKEN_TEST, SHAKEN),
    "the ball stays near after a blow": ((LIFE, "                add(Act::See, 0.0f, {0.0f, 0.0f}, Lid::Calm, _habits->snap_pace);\n", ""), SHAKEN_TEST, SHAKEN),
    "a fight never comes back to the middle": ((LIFE, "_habits->fight_home > 0 && off", "false && off"), SHAKEN_TEST, SHAKEN),
    "every answer ends with a glare": ((LIFE, "switch (after(_answering)) {", "switch (Does::Glare) {"), SHAKEN_TEST, SHAKEN),
    "a sign comes before the lids are shut": ((LIFE, "add(Act::Shut, _habits->lid_shut, {1.0f, 0.0f});\n        add(Act::Wake, 0.0f, {}, lid,", "add(Act::Wake, 0.0f, {}, lid,"), SHAKEN_TEST, SHAKEN),
    "the X has the last turn of the spiral": ((LIFE, "            my.turn   = 0.0f;  // The last bit of its turn was that of the sign before.\n", ""), SHAKEN_TEST, SHAKEN),
    "an eye is knocked out again and again": ((FEEL, "KnockAgain = 3.0f;", "KnockAgain = 0.0f;"), SHAKEN_TEST, SHAKEN),
    "an eye is knocked out before it has fought": ((LIFE, "my.held >= feel::KnockLeast && ", ""), SHAKEN_TEST, SHAKEN),
    "the dizziness ends with the shaking": ((LIFE, "my.now == Does::Dizzy && my.worn > feel::DazeOut);\n        if (my.on)", "false);\n        if (my.on)"), SHAKEN_TEST, SHAKEN),
    "a dizzy look goes only to and fro": ((FEEL, "SwimHigh   = 0.60f;", "SwimHigh   = 0.0f;"), SHAKEN_TEST, SHAKEN),
    "the power is seen in the spiral": ((LIFE, "const bool signs = characters::Signs && sign() != Sign::None;", "const bool signs = false;"), SHAKEN_TEST, SHAKEN),
    "the dizziness goes on behind the power": ((LIFE, "            if (my.now == Does::Dizzy) my.worn = std::min(my.worn, feel::DazeOut);\n", ""), SHAKEN_TEST, SHAKEN),
    "the end of the dizziness cuts the power short": ((LIFE, " || (my.now == Does::Dizzy && my.over);", ";"), SHAKEN_TEST, SHAKEN),
    "a tap cuts the blink that changes a sign": ((LIFE, " && !changing(_answering)", ""), SHAKEN_TEST, SHAKEN),
    "an eye that was knocked out fights against nothing": ((LIFE, "my.on = false, my.over = true;\n            }", ";\n            }"), SHAKEN_TEST, SHAKEN),
    "the pattern comes back as it is drawn and not as it stood": ((SCREEN, "now == Sign::None ? shown.hand : 0.0f", "0.0f"), SHAKEN_TEST, SHAKEN),
    "a finger makes the pattern jump into the place of the sign": ((SCREEN, "    if (rest) {\n        _figure->put", "    if (true) {\n        _figure->put"), SHAKEN_TEST, SHAKEN),
    "the white eye with the dot has the line around the iris": ((IRIS, "const bool bare = _bare.on && whole > 0;", "const bool bare = false;"), SHAKEN_TEST, SHAKEN),
    "a blink that the shaking comes into opens at once": ((LIFE, "my.due && _count > 0 && !blinks && !moves", "my.due && _count > 0"), SHAKEN_TEST, SHAKEN),
    "the way back pulls at a pattern that the power turns": ((SCREEN, "_life.casting() || _life.gesturing() || covered(_shown) ? 0 : eye.upright", "eye.upright"), "eye_upright_test", STANDING),
    "an eye swings back upright at the pace of the pack": ((SCREEN, "_life.habits().upright_pace", "characters::All[0].upright_pace"), "eye_upright_test", STANDING),
    "the black line around an iris under heavy lids is that of the pack": ((IRIS, "lined(distance(s), _style->rim_line)", "lined(distance(s), styles::All[0].rim_line)"), "eye_styles_test", SIX_EYES),
    "a dark ball in a light skin has the white of the pack": ((IRIS, "design.middle : white();", "design.middle : styles::All[0].white;"), "eye_styles_test", SIX_EYES),
    "the styles of a pack are not looked at when its eyes are measured": ((PROFILE, "if (count > MostEyes) _eye_count = one_of_each(ProfilePart::First, count, _eyes);", ";"), "eye_profile_test", SKINS_MEASURED),
    "an eye of the watch as it comes is not measured before others of its style": ((PROFILE, "eye >= first && eye < first + count)", "false)"), "eye_profile_test", STYLES_REST),
    "two eyes of one style are measured": ((PROFILE, "if (!std::exchange(has[style_of(eye)], true)) eyes", "eyes"), "eye_profile_test", SKINS_MEASURED),
    "of each style the first eye is measured, and not the heaviest": ((PROFILE, "heaviest < 0 || outlines > most", "heaviest < 0"), "eye_profile_test", SIX_EYES),
    "of two eyes that are as heavy the last is measured": ((PROFILE, "outlines > most", "outlines >= most"), "eye_profile_test", SIX_EYES),
    "an outline that is repeated counts once": ((PROFILE, "outlines += contour.repeat;", "++outlines;"), "eye_profile_test", SIX_EYES),
    "the log names the style of another eye": ((PROFILE, "style_named(style_of(_eyes[i]))", "style_named(style_of(i))"), "eye_profile_test", SIX_EYES),
    "a part measures eyes that are not in it": ((PROFILE, "one_of_each(ProfilePart::First, count, _eyes)", "one_of_each(0, count, _eyes)"), "eye_profile_test", STYLES_REST),
    "a part does not know the first eye of a run of the whole pack": ((PROFILE, "one_of_each(0, int(designs().size()), eyes) > 0) return eyes[0];", "false) return eyes[0];"), "eye_profile_test", SIX_EYES_PART),
    "the keys count a picture at 30 as late": ((PROFILE, "late += came_late(f);", "late += f.gap > period * 1.3f;"), "eye_profile_test", SIX_EYES),
    "the keys print pictures at 30 that are in time": ((PROFILE, "!came_late(_frames[i])", "_frames[i].gap <= period * 1.3f"), "eye_profile_test", SIX_EYES),
    "a picture at 30 that takes three refreshes is not late": ((PROFILE, "(frame.shown.rhythm + 0.3f)", "(2 * frame.shown.rhythm - 0.7f)"), "eye_profile_test", SIX_EYES),
    "a part whose eyes have one style is measured in one eye": ((PROFILE, "return found > 1 ? found : 0;", "return found;"), "eye_profile_test", SKINS_REST),
    "the watch as it comes takes a number from nobody": (("characters/uchiha.h", "inline constexpr float HoldFrom ", "inline constexpr float Holds "), CHARACTERS_TEST, []),
    "nobody stares": ((HABITS, "StareOf, 0, Hundred", "StareOf, 8, Hundred"), CHARACTERS_TEST, []),
    "the iris lights up when the lids narrow, whoever it is": ((LIFE, "_habits->glare_light * pose.glare", "0.3f * pose.glare"), "eye_characters_test", BARE),
    "nobody has every effect": (("engine/kinds/events.h", "None[] = {{NoEffect}}", "None[] = {{EveryEffect}}"), CHARACTERS_TEST, []),
    "a character may write an event twice": (("engine/kinds/events.h", "if (rows[other].on == rows[i].on) return false;", ";"), "eye_events_test", []),
    "a glare may have effects of its own": (("engine/kinds/events.h", "if (!shows && !rows[i].list().empty()) return false;", ""), "eye_events_test", []),
    "an eye may fall asleep at a tap": (("engine/kinds/events.h", "if (!possible(rows[i].on, rows[i].does)) return false;", ""), "eye_events_test", []),
    "gestures without a list have none in the file": (("engine/kinds/events.h", "if (all[i].effects.empty() && row.does == Does::Gesture) all[i].effects = gestures();", ""), "eye_events_test", []),
    "a gesture that no eye can make while it is shaken is not refused": ((HABITS, "if (list[i].effect != gestures[i].effect || list[i].share != gestures[i].share) return false;", ";"), "eye_events_test", []),
    "an eye loses the answers of its pack": (("characters/slot.h", "pack::To.with(Events)", "Nobody.with(Events)"), SHAKEN_TEST, SHAKEN),
    "a pack without a character has that of the watch as it comes": (("packs/left_out.h", "EYES_CHARACTER plain", "EYES_CHARACTER uchiha"), CHARACTERS_TEST, BARE),
    "a pack without a style has that of the watch as it comes": (("packs/left_out.h", "EYES_STYLE plain", "EYES_STYLE uchiha"), CHARACTERS_TEST, BARE),
    "a pack without effects has one": (("packs/left_out.h", "#define EYES_EFFECTS\n", "#define EYES_EFFECTS Glow\n"), CHARACTERS_TEST, BARE),
    "an eye has the list of effects of the pack": ((CHARACTERS, "Share[Beside > 0 ? place_of(eye) : 0]", "Share[0]"), "eye_lists_test", OWN_LISTS),
    "an eye shows what is not on its list": ((EFFECTS, "characters::shares_of(eye).share[which] > 0 && ", ""), "eye_lists_test", OWN_LISTS),
    "all effects of a list come equally often": ((EFFECTS, "shares += given.share[i];", "shares += 1;"), "eye_lists_test", OWN_LISTS),
    "what an eye mostly shows never comes twice running": ((EFFECTS, "one(again ? None : last)", "one(last)"), "eye_lists_test", OWN_LISTS),
    "nobody asks the list how often an effect closes the power": ((EFFECTS, "own != 0 && of != 0 ? of : own", "own"), "eye_lists_test", OWN_LISTS),
    "an ending needs something before it": ((EFFECTS, "        // What closes it: the first", "        if (first == None) return program;\n        // What closes it: the first"), "eye_lists_test", OWN_LISTS),
    "the last of 32 characters is never read": ((CHARACTERS, '#define EYES_SLOT 32\n#include "slot.h"\n', ""), "eye_many_characters_test", MANY_CHARACTERS),
    "a build has room for sixteen effects and no more": ((LISTED, "Built > 0 ? Built : 1;", "Built > 16 ? 16 : Built > 0 ? Built : 1;"), "eye_lists_test", OWN_LISTS),
    "a list may name an effect twice": ((LISTED, "if (list[other].effect == one.effect) return false;", ";"), "eye_lists_test", OWN_LISTS),
    "a blink comes on top of a lid that an effect lowers": ((POSE, "leans > blink ? leans : blink", "leans > 0.0f ? leans + blink : blink"), "eye_leaning_test", LEANING),
    "an effect opens a lid wider than this eye can": ((POSE, "(stands - wide) * leans", "stands * leans"), "eye_leaning_test", LEANING),
    "the lids stay where they are when an effect moves the look": ((LIFE, "_follow.go(look().y", "_follow.go(_look.y + _tiny.y"), "eye_leaning_test", LEANING),
    "an effect takes the look further than this eye looks": ((LIFE, "return std::clamp(to, std::min(from, -before), std::max(from, after));", "return to;"), "eye_leaning_test", LEANING),
    "nobody asks the effects for the lids": ((LIFE, "if constexpr (Effects::Leans) _lean = _effects.lean();", ""), "eye_leaning_test", LEANING),
    "a fight leaves the lids level": ((LIFE, "my.held = _fight ? _habits->fight_slant", "my.held = _fight ? _habits->rest_slant"), "eye_slant_test", SLANTS),
    "a dizzy eye has the lids of a fight": ((LIFE, ": _habits->shaken_slant;", ": _habits->fight_slant;"), "eye_slant_test", SLANTS),
    "the anger of a fight ends before the glare": ((LIFE, "my.ends = my.on;", "my.on = false;"), "eye_slant_test", SLANTS),
    "the anger of a fight stays when the eye has answered": ((LIFE, "my.on = my.ends = false;", "my.ends = false;"), "eye_slant_test", SLANTS),
    "a short stroke of the hand leaves lids that slant": ((LIFE, "my.on = false;  // It was over before the eye began to answer.", ";"), "eye_slant_test", SLANTS),
    "the lids are never angry at rest": ((LIFE, "my.on ? my.held : _habits->rest_slant;", "my.on ? my.held : 0.0f;"), "eye_slant_test", SLANTS),
    "an effect adds its anger to that of the eye": ((LIFE, "_lean.slant + slants(_slant) * (1.0f - std::fabs(_lean.slant))", "_lean.slant + slants(_slant)"), "eye_slant_test", SLANTS),
    "the slant of the lids stays under a finger": ((LIFE, " pose.slant *= held;", " pose.slant *= 1.0f;"), "eye_slant_test", SLANTS),
    "no eye smiles at rest": ((LIFE, "_awake && !busy ? _habits->rest_smile : 0.0f;", "0.0f;"), "eye_slant_test", SLANTS),
    "a pattern without lids smiles": ((LIFE, "_awake && !busy ? _habits->rest_smile", "!busy ? _habits->rest_smile"), "eye_slant_test", SLANTS),
    "an eye smiles while it fights": ((LIFE, "busy   = my.on || casting();", "busy   = casting();"), "eye_slant_test", SLANTS),
    "an eye goes on smiling while it shows its power": ((LIFE, "busy   = my.on || casting();", "busy   = my.on;"), "eye_slant_test", SLANTS),
    "the smile of an effect is added to that of the eye": ((LIFE, "smiles(_slant) * (1.0f - _lean.smile)", "smiles(_slant)"), "eye_slant_test", SLANTS),
    "an angry effect leaves the smile of the eye": ((LIFE, " * (1.0f - _lean.smile) * (1.0f - std::fabs(_lean.slant));", " * (1.0f - _lean.smile);"), "eye_slant_test", SLANTS),
    "the smile of an eye is seen to come after its first blink": ((LIFE, "if (!casting()) my.smile.set(_habits->rest_smile);", ";"), "eye_slant_test", SLANTS),
    "a gesture after a fight is shown with the anger of the fight": ((LIFE, "ending(_slant, false);  // A face", "ending(_slant, true);  // A face"), "eye_slant_test", SLANTS),
    "a blink ends the fight in place of the gesture": ((LIFE, "if (!gesture(_gesture)) blink();", "blink();"), "eye_slant_test", SLANTS),
    "an effect takes no light from the iris": ((IRIS, "? _light * _shine * _shade : _light * _shine;", "? _light * _shine : _light * _shine;"), "eye_dims_test", DIMS),
    "rings that go on beyond the iris keep their light": ((IRIS, " * (Effects::Dims ? _shade : 1.0f)", ""), "eye_dims_test", DIMS),
    "the dark leaves the red inside a black shape": ((IRIS, "Effects::Dims && s < night ? darkened(s, this->core(s)) : this->core(s)", "this->core(s)"), "eye_dims_test", DIMS),
    "the dark stays in the tables of the iris": ((IRIS_H, "if (night != _night) _made = {};", ""), "eye_dims_test", DIMS),
    "the dark stops in the middle of rings that go on": ((IRIS_H, "if (_ringed) dim = std::max(dim, std::min(dark, DimMost)), dark = 0.0f;", ""), "eye_dims_test", DIMS),
    "the dark goes in one picture when a finger comes": ((LIFE, "if constexpr (Effects::Dims) pose.dim *= part, pose.dark *= part;", ""), "eye_dims_test", DIMS),
    "nothing is left of an iris that gets darker": ((POSE, "pose.dim   = DimBounds.hold(pose.dim);", ""), "eye_dims_test", DIMS),
    "a lying pupil gets narrow from its ends": ((PUPIL, "(right - left > bottom - top ? quarter : 0.0f)", "0.0f"), "eye_pupils_test", PUPILS),
    "a pupil gets narrow in the frame of its outline": ((PUPIL, " : 0.0f) - contour.angle};", " : 0.0f)};"), "eye_pupils_test", PUPILS),
    "a pupil opens inside out": ((PUPIL, "left_of ? -side : side", "left_of ? side : -side"), "eye_pupils_test", PUPILS),
    "the points of an open pupil lie as those of the drawing do": ((PUPIL, "half_sine(left_of ? k * each - 0.5f : 0.5f - (k - first) * back)", "at.y / half"), "eye_pupils_test", PUPILS),
    "a fast turn draws the pupil as it is at rest": ((FIGURE, "return pupil.moves ? pupil.at(k, drawn) : drawn(k);", "return drawn(k);"), "eye_pupils_test", PUPILS),
    "the next eye has the pupil of the last one": ((FIGURE, "                mark(shape.to, *place.contour);\n                lead", "                lead"), "eye_pupils_test", PUPILS),
    "a pupil that comes with a change does not know what it is": ((FIGURE, "        mark(shape.to, *place.contour);\n        take", "        take"), "eye_pupils_test", PUPILS),
    "a second key forgets how much of a shape is the pupil": ((PUPIL, "from.share += (to.share - from.share) * part;", ""), "eye_pupils_test", PUPILS),
    "a second key forgets which way the pupil gets narrow": ((PUPIL, "from.across += (to.across - from.across) * part;", ""), "eye_pupils_test", PUPILS),
    "a pupil that moves is drawn as it was kept": ((FIGURE_H, " && !in_motion(*this);", ";"), "eye_pupils_test", PUPILS),
    "an eye without a pupil has no rest while one would move": ((FIGURE_H, "return shape.from.share > 0.0f || shape.to.share > 0.0f;", "return true || shape.bare;"), "eye_pupils_test", PUPILS),
    "an eye without a pupil shows an effect that nobody sees": ((PLAYED, " && (!OnlyOnShapes || play::has_one_of(Described, eye));", ";"), "eye_pupils_test", PUPILS),
    "two effects turn a pupil inside out": ((POSE, "pose.pupil = PupilBounds.hold(pose.pupil);", ""), "eye_pupils_test", PUPILS),
    "an iris without a line ends black before its white": ((IRIS, "if (s >= RimStep && meets && _line", "if (false && _line"), "eye_style_test", NO_LINE),
    "the white begins a pixel too late where no line is": ((IRIS, "if (!_ringed && has_no_line(*_style)) part = 1.0f;", ""), "eye_style_test", NO_LINE),
    "a smile of an effect does not reach the lids": ((LIFE, "const float smile  = _lean.smile +", "const float smile  = 0.0f +"), "eye_faces_test", FACES),
    "every eye smiles all of the way": ((LIFE, "(_habits->smile_most + (", "(1.0f + ("), "eye_faces_test", FACES),
    "an eye with shut lids smiles as far as with open ones": ((LIFE, "(_habits->laugh_most - _habits->smile_most) * laughs", "0.0f"), "eye_faces_test", FACES),
    "an eye laughs as soon as it smiles": ((LIFE, "const float laughs = shut * shut * (3.0f - 2.0f * shut);", "const float laughs = 1.0f;"), "eye_faces_test", FACES),
    "an eye worries as far as it gets angry": ((LIFE, "slant < 0.0f ? _habits->worry_most : _habits->anger_most", "_habits->anger_most"), "eye_faces_test", FACES),
    "a smile goes below none": ((POSE, "SmileBounds.hold(lean.smile)", "lean.smile"), "eye_faces_test", FACES),
    "a face stays when a finger comes": ((LIFE, "            if constexpr (Effects::Leans || characters::Slants) pose.smile *= held;\n", ""), "eye_faces_test", FACES),
    "a face is gone at once when a finger comes": ((LIFE, "pose.smile *= held;", "pose.smile = 0.0f;"), "eye_faces_test", FACES),
    "nobody has no face": ((HABITS, "SmileMost, 0.0f, Part", "SmileMost, 0.3f, Part"), "eye_faces_test", FACES),
    "an effect may smile further than wholly": ((TRACK, "        case Channel::Smile:\n            return {0.0f, 1.0f};", "        case Channel::Smile:\n            return {0.0f, 1.5f};"), "effects/reach_test", []),
    "an effect takes the stare off the larger of two": ((TRACK, "(out.mix != Mix::Add || out.less != stare_on(out.channel))", "(out.less != stare_on(out.channel))"), "effects/played_test", []),
    "an effect takes the stare off another number of the pose": ((TRACK, "(out.mix != Mix::Add || out.less != stare_on(out.channel))", "(out.mix != Mix::Add)"), "effects/played_test", []),
    "the stare is taken off a value that two numbers get": ((TRACK, "track.outs.count != 1 || out.mix != Mix::Add ||", "out.mix != Mix::Add ||"), "effects/played_test", []),
    "the stare is taken off a value of which the pose gets a part": ((TRACK, "out.times != 1.0f || ", ""), "effects/played_test", []),
    "the stare is taken off a value and off its part": ((TRACK, " || out.less != Character::None)\n                return", ")\n                return"), "effects/played_test", []),
    "the stare is taken off the value of another number": ((TRACK, "if (key.to.less != stare_on(out.channel)) return", "if (false) return"), "effects/played_test", []),
    "a track that settles says that it is over sooner": ((TRACK, " || track.after.left != SettleEnd)", ")"), "effects/played_test", []),
    "a track that settles counts its end in seconds": ((TRACK, "track.after.per != Per::Key || track.after.left", "track.after.left"), "effects/played_test", []),
    "a place gets the steps of a value": ((TRACK, "if ((out.channel == Channel::Turn) != (out.mix == Mix::Step))", "if (out.channel == Channel::Turn && out.mix != Mix::Step)"), "effects/played_test", []),
    "a description that is broken does not say in which track": ((TRACK, "return {rule, i};", "return {rule};"), "effects/played_test", []),
    "a pattern is drawn together further than the drawing is right": ((TRACK, "return {-0.2f, 0.2f};", "return {-0.2f, 0.3f};"), "effects/reach_test", []),
    "an effect may go as far as it likes": ((TRACK, "if (far.least < most.least || far.greatest > most.greatest)", "if (far.least < most.least)"), "effects/reach_test", []),
    "two tracks are held to a limit each for itself": ((TRACK, "all   = {all.least + value.least, all.greatest + value.greatest};", "all   = {all.least < value.least ? all.least : value.least, all.greatest > value.greatest ? all.greatest : value.greatest};"), "effects/reach_test", []),
    "two lights of which the larger counts are added up": ((TRACK, "most            = far > most ? far : most;", "most += far;"), "effects/reach_test", []),
    "what lies below the larger of the two counts": ((TRACK, "out.channel == channel && out.mix != Mix::Most", "out.channel == channel"), "effects/reach_test", []),
    "nobody counts the other side that the dice may take": ((TRACK, "if (to.other_way > 0) {\n                const float far", "if (false) {\n                const float far"), "effects/reach_test", []),
    "a tremble is a little more than it was": ((TRACK, "Tremble = 0.1f;", "Tremble = 0.12f;"), "effects/reach_test", []),
    "the lids come back before the eye stands upright": ((TURNTABLE, "(!_down && _speed == 0.0f && !_aslant)", "(!_down && (_swings || _speed == 0.0f))"), "eye_upright_test", STANDING),
    "the ball comes nearer than it can be drawn": ((POSE, "NearBounds{-0.5f, 0.5f}", "NearBounds{-0.5f, 0.6f}"), "eye_bounds_test", BEYOND),
    "the ball goes further away than it can be drawn": ((POSE, "NearBounds{-0.5f, 0.5f}", "NearBounds{-0.6f, 0.5f}"), "eye_bounds_test", BEYOND),
    "two effects can make the ball nothing": ((POSE, "NearBounds{-0.5f, 0.5f}", "NearBounds{-1.0f, 0.5f}"), "eye_bounds_test", BEYOND),
    "the pattern is drawn together further than it can be drawn": ((POSE, "TightBounds{-0.2f, 0.2f}", "TightBounds{-0.2f, 0.3f}"), "eye_bounds_test", BEYOND),
    "the pattern widens further than it can be drawn": ((POSE, "TightBounds{-0.2f, 0.2f}", "TightBounds{-0.3f, 0.2f}"), "eye_bounds_test", BEYOND),
    "an eye smiles more than wholly": ((POSE, "SmileBounds{0.0f, 1.0f}", "SmileBounds{0.0f, 1.1f}"), "eye_bounds_test", BEYOND),
    "an eye worries more than wholly": ((POSE, "SlantBounds{-1.0f, 1.0f}", "SlantBounds{-1.1f, 1.0f}"), "eye_bounds_test", BEYOND),
    "the eye glows more than wholly": ((POSE, "GlowBounds{0.0f, 1.0f}", "GlowBounds{0.0f, 1.1f}"), "eye_bounds_test", BEYOND),
    "the eye glows less than not at all": ((POSE, "GlowBounds{0.0f, 1.0f}", "GlowBounds{-0.1f, 1.0f}"), "eye_bounds_test", BEYOND),
    "a pattern is split further than the bound": ((POSE, "SplitBounds{0.0f, 1.0f}", "SplitBounds{0.0f, 1.1f}"), "eye_bounds_test", BEYOND),
    "a pattern is split less than not at all": ((POSE, "SplitBounds{0.0f, 1.0f}", "SplitBounds{-0.1f, 1.0f}"), "eye_bounds_test", BEYOND),
    "the screen draws the pose as the life gives it": ((SCREEN, "held(_life.pose())", "_life.pose()"), "eye_bounds_test", BEYOND),
    "between a fight and its glare the pace goes up": ((LIFE, "return step.act == Act::Glow;", "return false;"), "eye_pace_test", []),
    "the pace goes up while the last jump of a fight is on its way": ((LIFE, "_asked || _fight || _won || _glow", "_asked || _fight || _glow"), "eye_pace_test", []),
    "the pace goes up before the light is out": ((LIFE, "_won || _glow.value > 0.0f || lit(_gesture)) return true;", "_won || lit(_gesture)) return true;"), "eye_pace_test", []),
    "nothing but what is heavy is a scene": ((SCREEN_H, "return !idle() || _life.heavy();", "return _life.heavy();"), "eye_pace_test", []),
    "an eye that lights up or fights is as good as calm": ((SCREEN_H, "return !idle() || _life.heavy();", "return !idle();"), "eye_pace_test", []),
    "an effect keeps the numbers of the build when a pack is taken": ((EFFECTS, "if constexpr (requires { Kind::Words; }) Kind::take_words(lists);", ""), "eye_taken_test", SCRAMBLED),
    "a change keeps the numbers of the build when a pack is taken": ((CHANGES, "_numbers[i] = asked_in(lists, Words[i]);", ";"), "eye_taken_test", SCRAMBLED),
    "nobody is told the words of the pack that is taken": ((TAKE_WORDS, "    taken::lists = lists;\n", ""), "eye_taken_test", SCRAMBLED),
    "the word of an effect is misspelt": ((BLOOD, '"bleeds"', '"bleds"'), "eye_pack_test", []),
    "the word of a change is misspelt": ((TOMOE, '.kind = "tomoe"', '.kind = "tomo"'), "eye_pack_test", []),
    "a change asks for the number of the build": ((TOMOE, "is_kind(from, asked.kind)", 'is_kind(from, kind_of("wild"))'), "folders_test", []),
    "a new channel takes the number of another one": ((TRACK, "    Split = 0,", "    Wide  = 0,\n    Split = 5,"), "effects/vocabulary_test", []),
    "two words of a description change places": ((TRACK, "    Rest   = 0,  // Its value goes to rest at once, at the pace `cut_pace`.\n    Finish = 1,", "    Finish = 0,\n    Rest   = 1,"), "effects/vocabulary_test", []),
    "a new motion is not in the list of the numbers": ((TRACK, "    Flow = 2,", "    Wave = 3,\n    Flow = 2,"), "effects/vocabulary_test", []),
    "a ball that is drawn back goes on after a key": ((LIFE, "pose.near *= part,", "pose.near *= pose.near < 0.0f ? 2.0f - part : part,"), CHARACTERS_TEST, DRAWN_BACK),
    "a shape that is to come out where it stands comes from the middle": ((FIGURE, "shape.hole || new_stay ? place.radius", "shape.hole ? place.radius"), "changes/surface_test", SURFACE),
    "a shape that is to sink where it stands goes to the middle": ((FIGURE, "shape.hole || old_stay ? shape.from.radius", "shape.hole ? shape.from.radius"), "changes/surface_test", SURFACE),
    "shapes turn into each other in a change in which each stays in its place": ((FIGURE, "apart && !same", "false"), "changes/surface_test", SURFACE),
    "the light comes back at one blow after a key in the dark": ((SCREEN, "std::max(dark, _dark - seconds / feel::DarkTime)", "dark"), "changes/kindle_test", KINDLE),
    "what is left of a spin holds up a change without a turn": ((FIGURE, "_change.turn <= 0.0f || _angle", "_angle"), "changes/bloom_test", BLOOM),
    "the old shapes turn into the new ones where they are to sink": ((FIGURE, "= change.in_place || sinks;", "= change.in_place;"), "changes/bloom_test", BLOOM),
    "the old shapes that are to sink go into the middle": ((FIGURE, "(sinks && !backward), new", "false, new"), "changes/bloom_test", BLOOM),
    "the shapes that are to come out where they stand come from the middle on the way back": ((FIGURE, "(sinks && backward);\n    const bool apart", "false;\n    const bool apart"), "changes/bloom_test", BLOOM),
    "eyes that do not turn get a change that lives by its turn": ((CHANGES, "|| (!turns && how.lives_by_its_turn())", ""), "eye_changes_test", KINDLE),
    "eyes that do not turn get a change with its turn": ((CHANGES, "turns ? &how : &Unturned[place]", "&how"), "eye_changes_test", []),
    "eyes that do not turn fall back on the rings": ((CHANGES, "return Falls ? Pupil : Unturned[Count - 1];", "return Unturned[Count - 1];"), "eye_changes_test", KINDLE),
    "a change that makes the eye dark leaves it light": ((SCREEN, "light *= 1.0f - _dark;", ""), "changes/kindle_test", KINDLE),
    "the dark of a change does not lie in a mirror on the way back": ((CHANGE, "        back.darkened = darkened.mirrored();\n", ""), "eye_changes_test", KINDLE),
    "the piece in which shapes sink does not lie in a mirror on the way back": ((CHANGE, "        back.sink     = sink.mirrored();\n", ""), "eye_changes_test", BLOOM),
    "a column beyond the rim gives its rows to those beside it": ((LIDS, "if (bottom < top) continue;", "bottom = std::max(top, bottom);"), "eye_round_test", SMALLER),
    "an eye is drawn larger than the pattern of its pack": ((POSE, "SizedBounds{0.0f, 1.0f}", "SizedBounds{-0.6f, 1.0f}"), "eye_bounds_test", BEYOND_SIZES),
    "an eye is drawn smaller than its style says": ((POSE, "SizedBounds{0.0f, 1.0f}", "SizedBounds{0.0f, 1.6f}"), "eye_bounds_test", BEYOND_SIZES),
    "how much of its size an eye has is not held": ((POSE, "    hold_size(pose);\n", ""), "eye_bounds_test", BEYOND_SIZES),
    "a stare may draw the pattern together as far as it can be drawn": ((HABITS, "StareTight, 0.0f, Part, 0.0f, 0.1f", "StareTight, 0.0f, Part, 0.0f, 0.2f"), "eye_characters_test", []),
}
# The ways through the drawing of the outlines, each with its own fault: tests/eye_outlines_test.cpp goes all of them.
ELSEWHERE.update({name: ((RASTER, old, new), "eye_outlines_test", []) for name, old, new in (
    ("the outline of a hole fills it", "int sign = _hole[k / PointsEach] ? -1 : 0;", "int sign = 0;"),
    ("an edge that goes up counts as one that goes down", "std::swap(a, b), sign = ~sign;", "std::swap(a, b);"),
    ("an edge in one pixel forgets the pixel behind it", "    cell[1] += right;\n    touched += x >> 5;", "    touched += x >> 5;"),
    ("the mark behind the last pixel of a word is lost", "    if ((x & 31) == 31) [[unlikely]]\n        touched[1] |= 0x80000000u;\n", ""),
    ("an edge in two pixels has its marks in one word only", "        if (bit >= 30) [[unlikely]]\n            touched[1] |= 0xE0000000u << (32 - bit);\n", ""),
    ("an edge through many pixels has its marks in one word only", "        while ((bits -= 32) > 0) [[unlikely]]\n            *++touched |= bits < 32 ? ~(~0u >> bits) : ~0u;\n", ""),
    ("an edge through many pixels ends a pixel too soon", "int bits = bit + more + 2;", "int bits = bit + more + 1;"),
    ("an edge through many pixels loses what a pixel gives to the next", "*cover++ += right + each;", "*cover++ += each;"),
    ("an edge that leaves the screen at one end is drawn as one on it", "unsigned(x0) > unsigned(Right) || unsigned(x1) > unsigned(Right)", "unsigned(x0) > unsigned(Right)"),
    ("an edge that comes from the band above begins at its own end", "slope * (from - upper);", "0;"),
    ("a shape begins before the lid ends", "x = std::max(at, from);", "x = at;"),
    ("an edge in the red middle is black", "int from = laid.first, to = laid.red_from;", "int from = laid.first, to = laid.end;"),
    ("a shape ends where the red middle begins", "                if (cover > 0) layAny(line, x, at, cover, laid, iris);\n                if (at == EndMark)", "                if (at == EndMark)"),
    ("the red middle has the colours of the first block of the row", "block != laid.block)", "laid.block < 0)"),
    ("a row that is covered in part is lit between two edges", "            } else if (cover > 0 && at > x) [[unlikely]] {\n                layAny(line, x, at, cover, laid, iris);\n            }", "            }"),
    ("an edge keeps its cover for the next strip", "                *change = 0;\n", ""),
    ("an edge under a lid keeps its cover for the next strip", "                        sums[at] = 0;\n", ""),
    ("a pixel that is all covered keeps its light", "                    *pixel = black;\n", ""),
    ("a row under a shape counts from its own first pixel", "std::max({start - laid.after, laid.first", "std::max({start, laid.first"),
    ("a row under a shape is a block behind", "if ((in_at - inside.from) / Seen::Block != block) run.on();", ""),
    ("two copies are as dark as one is", "(_copies == 2 ? 1 : 0)", "0"),
    ("a pattern that is seen twice has only the room of a blur", "if (!sort(_copies * _count, room)) {", "if (!sort(_copies * _count, MostTwice)) {"),
    ("two copies without room are not tried with half of their edges", "            thin();\n", ""),
    ("half of the edges are left out, but not those between two points", "points[k] = points[k + 1];", "points[k] = points[k ^ 2];"),
    ("a second image that is left out is told once and not again", "_alone = parted && !twice;", "_alone = false;"),
    ("a second image is left out and nobody is told", "_single = _drawn, _alone = true;", "_single = _drawn;"),
    ("a pattern without any room is left out and nobody is told", "_full = !sort(_count, room);", "sort(_count, room), _full = false;"),
)})
# The tables in the fast memory: a build with the largest ones that a pack can have, and the watch as it comes.
MEMORY, SCREEN_H = "engine/view/fast_memory.h", "engine/view/eye_screen.h"
CROWDED = ["-DEYES_STYLE=../../../../tests/eye_crowded", "-DFIGURE_IN_FAST=false"]
ELSEWHERE.update({name: ((file, old, new), "eye_tables_test", flags) for name, file, old, new, flags in (
    ("the figure stays in the fast memory although it is crowded", SCREEN_H, "if (taken > MostTaken) sizes[FigureTable] = 0;", "", CROWDED),
    ("the figure is asked for in the fast memory although it should not be", SCREEN_H, "_figure_in_fast ? make_fast<EyeFigure>() : make_slow<EyeFigure>()", "make_fast<EyeFigure>()", CROWDED),
    ("the log asks where the figure lies although it should be outside", SCREEN_H, "if (_figure_in_fast) each(", "each(", CROWDED),
    ("the figure of the watch as it comes lies in the slow memory", SCREEN_H, "= 144 * 1024;", "= 128 * 1024;", ["-DFIGURE_IN_FAST=true"]),
    ("a table takes only its own bytes", MEMORY, "return (whole + step - 1) / step * step + 4;", "return whole + 4;", ["-DFIGURE_IN_FAST=true"]),
)})
# Faults in what the engine may know of the content: tests/folders_test.py finds these, and nothing is compiled. The first
# ones are one more #include each.
ONCE = "#pragma once\n"
ELSEWHERE.update({name: ((file, ONCE, f"{ONCE}#include {what}\n"), "folders_test", []) for name, file, what in (
    ("the engine includes an effect by itself", PLAYED, '"../../effects/glow.h"'),
    ("the engine includes the list of the changes, and not through the door", HALO_H, '"../../changes/changes.h"'),
    ("the engine names a style at the door", PLAYED, "EYES_FILE(../../styles, uchiha)"),
    ("the engine includes a pack", NIGHT, '"../../packs/uchiha/pack.h"'),
    ("the engine includes FreeRTOS", NIGHT, "<freertos/FreeRTOS.h>"),
    ("the engine includes the display of the watch", HALO_H, "<hal/direct_display.h>"))})
ELSEWHERE.update({
    "the engine names an eye": ((IRIS, "!design.white && ", 'std::string_view(design.name) != "宇智波斑" && !design.white && '), "folders_test", []),
    "the engine asks for a kind of eye by its word": ((SCREEN, "tears.set(lids, whole ? pose.blood : Flow{});", "tears.set(lids, whole ? pose.blood : Flow{});\n    if (is_kind(eye, kind_of(\"eternal\"))) return;"), "folders_test", []),
    "a comment of the engine speaks of one series": ((IRIS, "// An eye without a white is", "// A Rinnegan is"), "folders_test", []),
    "a comment of the engine has a word that is not Latin": ((IRIS, "// An eye without a white is", "// 轮回眼 is"), "folders_test", []),
    "the measuring firmware chooses an eye by itself": (("profile.h", "place_in(Says.order, name_in(Says.measured, 0))", 'place_in(Says.order, "nagato")'), "folders_test", []),
    "an effect asks for an eye by its name": ((BLOOD, '"bleeds"', '"itachi"'), "folders_test", []),
})

# The effects in the file of a pack.
ELSEWHERE.update({name: ((file, old, new), test, BROKEN_PACK) for name, file, old, new, test in (
    ("a file has an effect that nobody can play", PACK_CHECK, "if (const play::Broken broken = play::broken(one)) return wrong(Wrong::Rule, broken.rule);", "", "pack_broken_test"),
    ("a file has an effect that lasts for an hour", PACK_CHECK, "if (!(play::longest(one) <= MostSeconds))", "if (false)", "pack_broken_test"),
    ("an effect of a file lasts for an hour in a slow eye", PACK_CHECK, "play::longest(one, slowest())", "play::longest(one)", "pack_broken_test"),
    ("nobody asks whether the numbers of a character go together", PACK_FIELDS, "return broken(static_cast<const Character*>(value)->habits);", "return static_cast<const char*>(value ? nullptr : \"\");", "pack_broken_test"),
    ("an eye of a file rests for no time", HABIT_LIMITS, "if (std::min(habits.hold_from, habits.hold_to) < LeastHold)", "if (false)", "pack_broken_test"),
    ("a lid that smiles is pulled by nothing", PACK_FIELDS, "shape.shut, shape.smile_lower, shape.smile_shut,", "shape.shut,", "pack_broken_test"),
    ("a lid that worries is pulled by nothing", PACK_FIELDS, "shape.worried_upper, shape.angry_upper}", "shape.angry_upper}", "pack_broken_test"),
    ("an eye has more edges than there is room for", PACK_CHECK, "if (of.edges && (edges += of.edges(now, *_sizes))", "if (of.edges && (edges = 0.0f)", "pack_broken_test"),
    ("nobody counts how often a shape with many edges is repeated", PACK_FIELDS, "return float(contour.repeat) * (float(PointsEach)", "return (float(PointsEach)", "pack_broken_test"),
    ("the edges of a shape count only as it is drawn, and not as it may stand", PACK_FIELDS, "most = std::max(most, along)", "most = along", "pack_broken_test"),
    ("nobody counts that a slow eye goes back slowly", LONGEST, "key.pace_per == Per::Pace ? key.pace * eye_pace : key.pace", "key.pace", "effects/longest_test"),
    ("nobody counts that a slow eye waits longer", LONGEST, "time.per == Per::Pace ? length / eye_pace : length", "length", "effects/longest_test"),
    ("two effects of a file have one name", PACK_CHECK, "if (of_name(name_of(all[i])) != all.begin() + long(i))", "if (false)", "pack_broken_test"),
    ("two effects of a file wait for each other", PACK_CHECK, "if ((on && on[0] != 0) || closes_of(*other) > 0)", "if (closes_of(*other) > 0)", "pack_broken_test"),
    ("nobody sees that a file has effects of its own", PACK_CHECK, "_has_effects |= kind == EffectsKind;", "", "pack_broken_test"),
    ("a file has effects and does not say which words they need", PACK_CHECK, "if (number(_at, 4) == 0)", "if (false)", "pack_broken_test"),
    ("an effect of a file forgets which eyes it is for", PACK_FIELDS, "own.tags         = tags;", "", "eye_bytes_test"),
    ("a file of version 1 is refused", PACK_CHECK, "number(4, 2) < FirstMajor", "number(4, 2) < Major", "pack_broken_test"),
    ("nobody puts the events of a file into the character", PACK_CHECK, "if (_room && table.settle) table.settle(to);", "", "pack_broken_test"),
    ("an event of a file has any answer", HABIT_LIMITS, "if (!possible(On(i), habits.does[std::size_t(i)])) return", "if (false) return", "pack_broken_test"),
    ("a glare of a file has effects of its own", PACK_FIELDS, "if (!one.effects.empty() && !gesture && one.does != Does::Power)", "if (false)", "pack_broken_test"),
    ("a gesture of a file closes the power", PACK_FIELDS, "each.effect == EveryEffect || each.closes_of > 0", "each.effect == EveryEffect", "pack_broken_test"),
    ("an event stands twice in a file", PACK_FIELDS, "static_cast<const Row*>(before)->on < static_cast", "static_cast<const Row*>(before)->on <= static_cast", "pack_broken_test"),
    ("an eye of a file is knocked out without a sign", HABIT_LIMITS, "if (habits[On::ShakeHard] == Does::KnockedOut && habits.knock_out == Sign::None)", "if (false)", "pack_broken_test"),
    ("an old file has two answers in each other's place", PACK_FIELDS, "{Does::Blink, Does::Glare,", "{Does::Glare, Does::Blink,", "pack_broken_test"),
    ("an old file has a power that shows nothing", PACK_FIELDS, "effects.empty() || effects[0].effect == NoEffect", "true", "pack_broken_test"),
    ("an old file that is written again shows every power after shaking", PACK_WRITER, "all_same ? one.effects : one.effects.first(1)", "one.effects", "pack_broken_test"),
    ("the writer writes the fields of version 1 too", PACK_WRITER, "return !one.before;", "return true;", "pack_broken_test"),
    ("the head of every pack asks for the newest words", PACK_WRITER, "effects ? vocabulary : 0", "effects ? play::Vocabulary : 0", "eye_bytes_test"),
    ("an effect of a file forgets with which one it goes", PACK_FIELDS, "own.effect.joins = joins[0] ? joins : nullptr;", "", "eye_bytes_test"),
    ("nobody counts how far a value swings", LONGEST, "fast += fast_pace * way / E;", "", "effects/longest_test"),
    ("nobody counts how long a key is held", LONGEST, "last + held + std::max", "last + std::max", "effects/longest_test"),
)})

# The changes in the file of a pack.
ELSEWHERE.update({name: ((file, old, new), test, BROKEN_PACK) for name, file, old, new, test in (
    ("a file has a change that the drawing cannot use", PACK_FIELDS, "if (const char* const wrong = limits::wrong(one.how)) return wrong;", "", "pack_broken_test"),
    ("a file has a change that takes a minute", PACK_FIELDS, "limits::too_long(one.how)", "false", "pack_broken_test"),
    ("a change of a file is called none", PACK_FIELDS, "if (one.name == NoChange)", "if (false)", "pack_broken_test"),
    ("two changes of a file have one name", PACK_CHECK, "if (of_name(own.changes[i].name) != own.changes.begin() + long(i))", "if (false)", "pack_broken_test"),
    ("the change for all is one that the file does not have", PACK_CHECK, "if (common == own.changes.end())", "if (false)", "pack_broken_test"),
    ("the change for all is one that not every two eyes can have", PACK_CHECK, "return needs_of(common->how) == Needs::Nothing ||", "return true ||", "pack_broken_test"),
    ("a change with guests does not say that it needs an eye", "engine/kinds/own_change.h", "change.guests.to > change.guests.from ? Needs::Own", "false ? Needs::Own", "eye_bytes_test"),
)})

PUPILS_BYTES = [*PUPILS, f"-I{ROOT}", '-DEYES_TABLE="tests/packs/pupils/eye_designs.cpp"']
ELSEWHERE.update({
    "the head of a pack does not say that it needs a new word": ((PACK_WRITER, "vocabulary = std::max(vocabulary, words_of(field, bits));", ""), "eye_bytes_test", PUPILS_BYTES),
    "a file forgets which shape is the pupil": ((PACK_FIELDS, "0.0f, 0.0f, 1.0f, offsetof(Contour, pupil)", "0.0f, 0.0f, 1.0f, offsetof(Contour, hole)"), "eye_bytes_test", PUPILS_BYTES),
})

# The compiler watches the memory.
ELSEWHERE["somebody works with an effect of a file before it is refused"] = (
    (PACK_FIELDS, "if (!play::broken(own.effect)) own.glows", "own.glows"), "pack_broken_test",
    [*BROKEN_PACK, "-fsanitize=address,undefined", "-fno-sanitize-recover=undefined"])

# And in a build that is given its file while it runs.
OWN, OWN_FILE = "engine/play/own.h", ["-DEYES_STYLES_LIVE", "-DEYES_CHARACTERS_LIVE", "-fsanitize=address,undefined", "-fno-sanitize-recover=undefined"]
ELSEWHERE.update({name: ((file, old, new), "own_effects_test", OWN_FILE) for name, file, old, new in (
    ("the build has a name before the file does", OWN, "return place >= 0 ? First + place : place_in(Built, name);", "return place_in(Built, name) >= 0 ? place_in(Built, name) : place >= 0 ? First + place : -1;"),
    ("a name that only the build has is that of nobody", OWN, "First + place : place_in(Built, name)", "First + place : -1"),
    ("every effect of a file is every effect of the build", OWN, "(list, First, int(own.effects.size()),", "(list, 0, First,"),
    ("the signature of an eye is that of the build", LISTED, "all.first = signature_by(list, place);", "all.first = signature_in(list, EYES_TEXT(EYES_EFFECTS));"),
    ("an effect of a file takes the player of one that was just planned", OWN, "over : one.asked < other.asked", "over : one.asked > other.asked"),
    ("an effect of a file takes the player of one that runs", OWN, "return over != other.effect().over() ? over : one", "return one"),
    ("a row of a small ball that has no room for its numbers has no shapes", RASTER, "return std::min({part_of(Start, flat, grow(at)),", "return 1.0f + 0.0f * std::min({part_of(Start, flat, grow(at)),"),
    ("the end of a row is not asked whether its numbers have room", RASTER, "part_of(End, 0.0f, bend(end))", "1.0f"),
    ("a small ball turns as far as any", BALL, "_sine              = std::min(_sine, quick_root(std::max(1.0f - narrow * narrow, 0.0f)));", ""),
    ("the effects of a file are seen in the order in which they were planned", OWN, "std::sort(_order.begin(), _order.end(),", "std::sort(_order.begin(), _order.begin(),"),
    ("an effect of a file takes no light from the iris", EFFECTS, "bool Dims = characters::Live || ", "bool Dims = "),
    ("an effect of a file does not move the pupil", EFFECTS, "bool Widens = characters::Live || ", "bool Widens = "),
    ("the effects of the last file stay", TAKE_WORDS, ": play::OwnEffects{};", ": play::taken::own;"),
    ("an effect of a file does not ask for its tags", EFFECTS, "play::fits(own()->effect, eye, own()->tags)", "play::fits(own()->effect, eye, 0)"),
    ("the file and the build have an effect by one name, and a film gets that of the build", EFFECTS, "return its != None ? its : i;", "return i;"),
)})
OWN_CHANGE, CHANGES_H, SCREEN_CPP = "engine/kinds/own_change.h", "changes/changes.h", "engine/view/eye_screen.cpp"
ELSEWHERE.update({name: ((file, old, new), "own_changes_test", OWN_FILE) for name, file, old, new in (
    ("the build has a change by a name before the file does", OWN_CHANGE, "return place >= 0 ? names_in(Built) + place : place_in(Built, name);", "return place_in(Built, name) >= 0 ? place_in(Built, name) : place >= 0 ? names_in(Built) + place : -1;"),
    ("a file that says nothing of changes has those of the build", CHANGES_H, "if (given_changes().given) return given::pick(", "if (given_changes().common >= 0) return given::pick("),
    ("a change of a file goes to eyes that do not name it", CHANGES_H, "one.asked ? built(one) : -1", "built(one)"),
    ("shapes of a file join a pattern that is not there", CHANGES_H, "if (needs_of(one.how) != Needs::Own) return upward(from, to);", "return upward(from, to);"),
    ("a blur of a file stands in an eye that does not turn", CHANGES_H, "(!turns && all.changes[std::size_t(all.common)].how.lives_by_its_turn())", "false"),
    ("a change of a file takes no light from the iris", CHANGES_H, "Darkens = characters::Live ||", "Darkens ="),
    ("the changes of the last file stay", TAKE_WORDS, "taken::changes = {};", ""),
)})

# What the numbers of a change may be, and how long it takes.
ELSEWHERE.update({name: ((file, old, new), "eye_changes_test", []) for name, file, old, new in (
    ("a change of the build turns ten times around", AWAKENING, "380.0f * feel::Degree", "3800.0f * feel::Degree"),
    ("a change may be too stiff for the steps of its spring", CHANGE_LIMITS, "FastestPace = 25.0f", "FastestPace = 1000.0f"),
    ("a change may have a number that is none", CHANGE_LIMITS, "return number >= least && number <= most;", "return !(number < least || number > most);"),
    ("a change may go on after the end of the way", CHANGE_LIMITS, "if (!(change.formed() <= 1.0f))", "if (false)"),
    ("a shape may be told to do two things", CHANGE_LIMITS, "int(change.sinks()) > 1", "int(change.sinks()) > 2"),
    ("a change takes as long with a bounce as without", CHANGE_LIMITS, "damping(change.bounce)", "damping(0.0f)"),
    ("a change may take ten seconds", CHANGE_LIMITS, "LongestChange = 4.0f", "LongestChange = 10.0f"),
)})

# The light of an eye and what it sheds: each number of its style and its character is that of the eye, not of the pack.
LIGHT = ["-DEYES_PACK=../../../../tests/packs/light"]
ELSEWHERE.update({name: ((file, old, new), "eye_light_test", LIGHT) for name, file, old, new in (
    ("every eye breathes as fast as the pack", SCREEN, "styles::number_of<&Style::breath_time>(_life.style())", "styles::All[0].breath_time"),
    ("the light of every eye breathes as deep", IRIS, "styles::number_of<&Style::breath_deep>(*_style)", "styles::All[0].breath_deep"),
    ("the rim of every eye breathes as late", IRIS, "styles::number_of<&Style::breath_lag>(*_style)", "styles::All[0].breath_lag"),
    ("every iris is as light when it glows", IRIS_H, "styles::number_of<&Style::glow_light>(*_style)", "styles::All[0].glow_light"),
    ("every iris is as white when it glows", IRIS_H, "styles::number_of<&Style::glow_heat>(*_style)", "styles::All[0].glow_heat"),
    ("the light of every glow is as white", IRIS, "styles::number_of<&Style::glow_heat>(*_style)", "styles::All[0].glow_heat"),
    ("every white has as much of a halo", IRIS_H, "styles::number_of<&Style::halo_light>(*_style)", "styles::All[0].halo_light"),
    ("the halo on a white reaches as far in every eye", IRIS_H, "styles::number_of<&Style::halo_reach>(style)", "styles::All[0].halo_reach"),
    ("the halo in the night reaches as far in every eye", HALO, "styles::number_of<&Style::halo_reach>(lids.style())", "styles::All[0].halo_reach"),
    ("the night has as much of a halo in every eye", HALO, "styles::number_of<&Style::halo_night>(lids.style())", "styles::All[0].halo_night"),
    ("an eye keeps the halo in the night of the last eye", HALO, "part != _part || !(_night == night)", "part != _part"),
    ("every eye sheds blood", TEARS, "_tones.set(lids.style().blood_colour);", "_tones.set(styles::All[0].blood_colour);"),
    ("every eye bleeds in the streaks of the pack", TEARS_H, "return (StreamsOf[&_lids->style() - styles::All.data()]);", "return (First);"),
    ("a single streak stands at the left", TEARS_H, "/ float(style.blood_streaks - 1) : 1.0f;", "/ float(style.blood_streaks - 1) : 0.0f;"),
    ("all streaks run at the same time", TEARS_H, "between(0.30f, 0.14f)", "between(0.14f, 0.14f)"),
    ("the glow of every eye comes as fast", LIFE, "characters::number_of<&Habits::glow_in>(*_habits)", "characters::All[0].glow_in"),
    ("the glow of every eye goes as fast", LIFE, "characters::number_of<&Habits::glow_out>(*_habits)", "characters::All[0].glow_out"),
)})
# An opening without corners: its lids, the line that goes round its ends, and the shade there.
ROUND_PEN = "engine/view/round_pen.h"
ROUND_ENDS = ["-DEYES_PACK=../../../../tests/packs/round_ends"]
ELSEWHERE.update({name: ((file, old, new), "eye_round_ends_test", ROUND_ENDS) for name, file, old, new in (
    ("every round opening is as round", LIDS, "1.0f + _style->round * (inverse_root(room) - 1.0f)", "inverse_root(room)"),
    ("a round opening is measured from its upper lid", LIDS, "middle = (top + bottom) / 2;", "middle = top;"),
    ("the shadow ends at another place than a round lid", LIDS, "std::max(away(shade_line.at(u)) + over, lid)", "shade_line.at(u) + over"),
    ("a round end is asked at every fourth column only", LIDS, "ask(_from, round_from()), ask(round_to(), _to);", ""),
    ("round lids that move a little stand as they were at their ends", LIDS, "stand  = stand && now.upper == column.upper", "stand  = stand || now.upper == column.upper"),
    ("an eye with corners keeps the round ends of the last eye", LINE, "if constexpr (styles::Rounded) _round.its.from = 0, _round.its.to = ScreenSize;", ""),
    ("the line around a small round opening is that of the pattern", LINE, "iris_radius() * (1.0f + lids.larger()), low", "iris_radius(), low"),
    ("at a round end the line of the lower lid is not asked", LINE, "std::max(style.upper_line_in * radius, style.lower_line_in * low)", "style.upper_line_in * radius"),
    ("the line around a round opening keeps the lower one in a blink", LINE, "low = radius * share;", "low = radius;"),
    ("a round pen paints straight up and down", ROUND_PEN, "return {-down * by, right * by};", "return {0.0f, away};"),
    ("a round pen goes straight to the lid from the end", ROUND_PEN, "for (int turn = 1; turn <= Turns; ++turn)", "for (int turn = Turns; turn <= Turns; ++turn)"),
    ("a round pen does not go over to the width at the end", ROUND_PEN, "(ends[side >= 0.0f] - near) * left * left", "0.0f * left"),
    ("the shade of a round opening ends as that of one with corners", PAINT, "if (styles::is_round(s)) {", "if (false) {"),
    ("the shade beyond a round end begins at the line", PAINT, "s.shade_out * radius - (ends[1].x - outer)", "s.shade_out * radius"),
)})
# And what a file may say of them.
ELSEWHERE.update({name: ((file, old, new), "pack_broken_test", BROKEN_PACK) for name, file, old, new in (
    ("a file has a halo that goes on beyond the tables", PACK_FIELDS, "if (!styles::halo_fits(sizes.iris, one))", "if (false)"),
    ("a file has streaks of blood that touch each other", PACK_FIELDS, "if (!styles::blood_fits(one))", "if (false)"),
    ("the streaks of blood are counted from one to the next but one", STYLE_KIND, "/ float(one.blood_streaks - 1);", "/ float(one.blood_streaks);"),
    ("a file has a round opening whose line has tips", PACK_FIELDS, "if (!styles::ends_fit(one))", "if (false)"),
    ("only the tip at the left is asked", STYLE_KIND, "(style.tip_in == 0.0f && style.tip_out == 0.0f && style.tip_out_drop == 0.0f)", "(style.tip_in == 0.0f)"),
)})

# Shapes in a colour. Their eyes stand in a table of their own.
INKS = ["-UEYES_EFFECTS", "-DEYES_PACK=../../../../tests/packs/inks", "-include", "../tests/eye_inks.h"]
ELSEWHERE.update({name: ((file, old, new), "eye_inks_test", INKS) for name, file, old, new in (
    ("an ink covers all of what lies below", RASTER, "std::clamp(cover, 0, 32) * tint.part >> 5", "std::clamp(cover, 0, 32)"),
    ("the edges of an ink are those of the black shapes too", RASTER, "if (_layer[c] != layer) continue;", "if (layer > 0 && _layer[c] != layer) continue;"),
    ("a hole in an ink is filled", FIGURE, "shape.hole         = place.contour->hole;", "shape.hole         = place.contour->hole && place.contour->ink == 0;"),
    ("the light of the app is not that of the inks", SCREEN, "    float light = _light;\n    if constexpr", "    float light = 1.0f;\n    if constexpr"),
    ("an ink stays light in an iris that gets dark", RASTER, "light * (1.0f - dim) * (1.0f - night)", "light * (1.0f - dim)"),
    ("an ink stays light in an iris that is dimmed", RASTER, "light * (1.0f - dim) * (1.0f - night)", "light * (1.0f - night)"),
    ("an ink gets dark before the dark has come to it", RASTER, "- figure.reach(ink)) *", ") *"),
    ("the ink of the new eye is there at once", FIGURE, "came + 1), 0.0f, 1.0f, ", "came + 1), 1.0f, 1.0f, "),
    ("the ink of the old eye stays to the end", FIGURE, "(*_inks)[_ink_count].to = 0.0f;", "(*_inks)[_ink_count].to = 1.0f;"),
    ("the shapes of the new eye have the inks of the old one", FIGURE, "? new_at[place.contour->ink] : 0;", "? place.contour->ink : 0;"),
    ("an ink that has gone keeps its place", FIGURE, "(*_inks)[i].from > 0.0f && fainter(i) < MostInks", "fainter(i) < MostInks"),
    ("after quick keys there are more inks than there is room for", FIGURE, "(*_inks)[i].from > 0.0f && fainter(i) < MostInks", "(*_inks)[i].from > 0.0f"),
    ("the shapes of an ink that is gone stay", FIGURE, "if (_shapes[i].ink > 0 && now == 0) continue;", ""),
    ("an ink is looked for in the table of a fast turn", RASTER, "(!_next_opening || _next_opening->wide()) && figure.inks() == 0", "(!_next_opening || _next_opening->wide())"),
    ("a light turns with the pattern", FIGURE, "    if (!shape.still) turned = turned", "    turned = turned"),
    ("a light begins a change where the pattern has turned to", FIGURE, "        if (!_shapes[i].still) _shapes[i].from.angle +=", "        _shapes[i].from.angle +="),
    ("a light of the new eye turns", FIGURE, "        shape.still = place.still;\n", "        shape.still = false;\n"),
    ("a light of an eye that is there at once turns", FIGURE_H, "shape.still = still;", "shape.still = false;"),
    ("a light that both eyes have fades and comes anew", FIGURE, "if (!same_lights(design, ink, were[old - 1].ink, old, olds)) continue;", "continue;"),
    ("a light of another colour is the same light", FIGURE, "!same(one.colour, other.colour)", "false"),
    ("a light that lights up in another way is the same light", FIGURE, "!same(one.lit, other.lit)", "false"),
    ("a light that stays lies below the new inks", FIGURE, "all_up_to(old - 1, ink - 1);", "all_up_to(old - 1, came);"),
    ("the light that stays is there twice", FIGURE, "taken[j] = int8_t(n), news[n++].old = int8_t(j);", "taken[j] = int8_t(n), ++n;"),
    ("what is lit gets dark with the iris", RASTER, "float(bright) * light - from", "float(bright) * shine - from"),
    ("an ink keeps its strength when it is lit", RASTER, "said.strength + way * (said.lit_strength - said.strength)", "said.strength"),
    ("every ink lights up with the first", RASTER, "lit[figure.number(ink) - 1]", "lit[0]"),
    ("an effect knows an ink by its place on the screen", FIGURE, "1.0f, came + 1};", "1.0f, _ink_count + 1};"),
    ("a light that stays has its old number", FIGURE, "                (*_inks)[_ink_count].number = ink;\n", ""),
    ("the last of a wave begins with the first", RASTER, "way - later * float(figure.order(shape))", "way - 0.0f * float(figure.order(shape))"),
    ("the shapes of a wave are as far as the first", RASTER, "until != last && _waves->step[shape(until)] == step", "until != last"),
    ("a hole is not laid with its shape in a wave", RASTER, "return one != other ? one < other : a < b;", "return a < b;"),
    ("an effect on an ink is for every eye", TRACK, "ink <= int(eye.inks.size())", "true"),
    ("two effects light an ink further than it goes", POSE, "InkBounds{0.0f, 1.0f}", "InkBounds{0.0f, 2.0f}"),
    ("an ink goes out in one picture when a finger comes", LIFE, "            pose.ink1 *= part, pose.ink2 *= part, pose.ink3 *= part, pose.ink4 *= part;\n", ""),
)})
ELSEWHERE.update({name: ((file, old, new), "pack_broken_test", BROKEN_PACK) for name, file, old, new in (
    ("a file has a shape with an ink that its eye does not have", PACK_CHECK, "if (contour.ink > design->inks.size())", "if (false)"),
    ("a file has a light without an ink", PACK_CHECK, "if (contour.ink == 0 || contour.ink > design->inks.size() || contour.pupil)", "if (contour.ink > design->inks.size() || contour.pupil)"),
    ("a file has a light that is the pupil", PACK_CHECK, "contour.ink > design->inks.size() || contour.pupil)", "contour.ink > design->inks.size())"),
    ("a file has an eye with too many shapes with its lights", PACK_CHECK, "if (shapes > MostShapes)", "if (false)"),
    ("the edges of the lights are not counted", PACK_CHECK, "            if (edges > edges_for(iris_for_edges(*_sizes)))\n", "            if (false)\n"),
)})

# In a build that is given its styles while it runs, and with them the size of the pattern.
# The compiler watches the memory: the tables are only as long as the size asks for.
LIVE = ["-DEYES_STYLES_LIVE", "-fsanitize=address"]
ELSEWHERE.update({name: ((file, old, new), "eye_given_size_test", LIVE) for name, file, old, new in (
    ("the pattern of a pack that is given has the size of the build", SIZED, "return feel::Alive ? styles::of_pack().iris_size : 1.0f;", "return feel::Size;"),
    ("a large pack that is given has the room of the build", SIZED, "AnySize ? styles::PackSizeMost : feel::Size", "feel::Size"),
    ("a small pack that is given has the room of the build", SIZED, "AnySize ? styles::PackSizeLeast : feel::Size", "feel::Size"),
    ("the edges of a pack that is given have the room of the build", RASTER_H, "return int(12000 * size)", "return int(12000 * feel::Size)"),
    ("the table of the fast spin has the room of the build", RASTER_H, "int(Centre * size) + 3", "int(Centre * feel::Size) + 3"),
    ("the memory of the edges ends too soon", RASTER_H, "offsetof(Outlines, edges) + links_at", "offsetof(Outlines, cover) + links_at"),
    ("the places of the fast spin end too soon", RASTER_H, "(reach_at(size) + 1) * (reach_at(size) + 2) / 2", "(reach_at(size) + 1) * reach_at(size) / 2"),
    ("the figure of a pack that is given lies where that of the build does", SCREEN_H, "tables_at(pattern_size())[FigureTable] > 0", "FigureInFast"),
    ("the shades of the fast spin end too soon", RASTER_H, "distances_at(size) * sizeof(Shades::value_type)", "rings_at(size) * sizeof(Shades::value_type)"),
    ("a table asks no ring that the table before it has passed", IRIS, "        passed = 0;\n", ""),
    ("a ring is passed before its end", IRIS, "design.rings[at].width / 2 + Reach) ++at;", "0.0f) ++at;"),
)})


class Refused(Exception):
    """The compiler does not take the copy, because something that it holds true is not."""


def compiled(command):
    """A static_assert is a test too. Whatever else the compiler does not take is a fault that is written wrongly."""
    done = subprocess.run(command, capture_output=True, text=True)
    if done.returncode == 0:
        return
    if "static assertion failed" in done.stderr or "static_assert failed" in done.stderr:
        raise Refused
    sys.exit(done.stderr)


def attempt(name):
    elsewhere = ELSEWHERE.get(name)
    file, old, new, *build = elsewhere[0] if elsewhere else {**FAULTS, **STYLE_FAULTS, **CHARACTER_FAULTS}[name]
    copy = OUT / "".join(c if c.isalnum() else "_" for c in name)
    app = copy / "main/apps/app_eyes"
    shutil.rmtree(copy, ignore_errors=True)
    shutil.copytree(ROOT / "main/apps/app_eyes", app)
    shutil.copytree(ROOT / "tests", copy / "tests")
    text = (app / file).read_text()
    if text.count(old) < 1:
        return name, "CANNOT BE MADE: the code has changed"
    (app / file).write_text(text.replace(old, new))

    # The tests of the engine ask for an eye of a kind and not for somebody: so all eyes have one character, as in
    # tools/eyes_preview/CMakeLists.txt.
    flags = ["-std=c++20", "-O2", "-w", f"-DEYES_EFFECTS={LIFE_TEST_EFFECTS}", "-DEYES_CHARACTER=uchiha",
             f"-I{copy}/main", f"-I{app}/packs", f"-I{ROOT}/main",
             *(f"-D{given}" for given, _ in build), *(elsewhere[2] if elsewhere else [])]

    def found(test, objects):
        program = f"{copy}/{Path(test).name}"
        says = [f"{app}/pack_says.cpp"] if test == "eye_profile_test" else []
        compiled(["c++", *flags, f"{copy}/tests/{test}.cpp", *says, *objects, "-o", program])
        log = [f"{program}.log"] if test == "eye_profile_test" else []
        return subprocess.run([program, *log], capture_output=True).returncode != 0

    def search():
        if elsewhere and elsewhere[1] == "folders_test":
            look = subprocess.run([sys.executable, copy / "tests/folders_test.py"], capture_output=True)
            return "found by folders_test" if look.returncode else "NOT FOUND"
        for test in MODEL_TESTS if file in (TURNTABLE, RHYTHM, SHAKING, INPUT, ROOM, WORDS, HABITS) and not elsewhere else []:
            if found(test, []):
                return f"found by {test}"
        objects = []
        for source in SOURCES:
            objects.append(f"{copy}/{Path(source).name}.o")
            code = [f"{app}/{source}.cpp"]
            own = [OWN_TABLES[flag] for flag in (elsewhere[2] if elsewhere else []) if flag in OWN_TABLES]
            if own and source == "packs/eye_designs":
                code = [f"{copy}/{own[0]}"]
            compiled(["c++", *flags, "-c", *code, "-o", objects[-1]])
        for test in [elsewhere[1]] if elsewhere else build[0][1] if build else PICTURE_TESTS:
            if found(test, objects):
                return f"found by {test}"
        return "NOT FOUND"

    def built(extra, name, *tests):
        objects, programs = [], []
        for source in SOURCES:
            objects.append(f"{copy}/{name}_{Path(source).name}.o")
            compiled(["c++", *flags, *extra, "-c", f"{app}/{source}.cpp", "-o", objects[-1]])
        for test in tests:
            programs.append(f"{copy}/{name}_{test}")
            compiled(["c++", *flags, *extra, f"{copy}/tests/{test}.cpp", *objects, "-o", programs[-1]])
        return programs

    # In a pack whose eyes have three of something: by a test of its own, and then by the films of the eyes at the places
    # 2, 5, 8 and so on, beside a build that has only what these have.
    def search_single(test, three, only, alike):
        own, *more = built(three, "three", *dict.fromkeys([test, STYLES_TEST]))
        if subprocess.run([own], capture_output=True).returncode != 0:
            return f"found by {test}"
        programs = [[own, *more][-1], *built(only, "only", STYLES_TEST)]
        films = [subprocess.run([program, *THIRD_EYES], capture_output=True) for program in programs]
        if any(film.returncode != 0 or not film.stdout for film in films) or films[0].stdout != films[1].stdout:
            return f"found by {alike}"
        return "NOT FOUND"

    try:
        if name in STYLE_FAULTS:
            result = search_single(STYLES_TEST, THREE_STYLES, BRIGHT_BALL, "eye_styles_alike_bright_ball")
        elif name in CHARACTER_FAULTS:
            result = search_single(CHARACTERS_TEST, THREE_CHARACTERS, SHORT_TEMPER, "eye_characters_alike_short_temper")
        else:
            result = search()
    except Refused:
        result = "found by the compiler"
    shutil.rmtree(copy)
    return name, result


names = sys.argv[1:] or [*FAULTS, *STYLE_FAULTS, *CHARACTER_FAULTS, *ELSEWHERE]
missed = 0
with ThreadPoolExecutor(3) as pool:
    for name, result in pool.map(attempt, names):
        missed += not result.startswith("found")
        print(f"{name}: {result}", flush=True)
print(f"{len(names)} faults, {missed} not found")
sys.exit(missed > 0)
