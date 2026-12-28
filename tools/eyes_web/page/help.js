// The way out of what the rules of a style refuse (tests/eye_style_rules.h). A part of the eye that somebody moves takes along
// what stands in its way, and stops where nothing helps. The rules are asked of the engine each time: here is only what to try.
"use strict";

function makeHelp(Own) {
  // The middle of a lid in the style, and the same lid with its middle elsewhere or with another pull.
  const middle = (style, name) => {
    const [x, y, pull] = style[name], ends = [style.inner, style.outer];
    return [0, 1].map((i) => (ends[0][i] + ends[1][i] + 2 * pull * [x, y][i]) / (2 + 2 * pull));
  };
  const through = (style, to, pull) =>
    [...[0, 1].map((i) => Own.round(((2 + 2 * pull) * to[i] - style.inner[i] - style.outer[i]) / (2 * pull), 3)), pull];
  const lid = (name, by) => (style, i) => {
    if (i > 16) return null;
    const [x, y] = middle(style, name);
    return { [name]: through(style, [x, y + by * i], style[name][2]) };
  };
  // A lid with the pull of another one: its middle stays.
  const pulled = (name, like) => (style, i) => i > 1 ? null : { [name]: through(style, middle(style, name), style[like][2]) };
  const less = (name, by, least = 0) => (style, i) => {
    const now = style[name] - by * i;
    return now + by <= least ? null : { [name]: Own.round(Math.max(now, least), 3) };
  };
  const once = (change) => (style, i, pack) => i > 1 ? null : change(style, pack);
  const darker = (one, other) => "#" + [1, 3, 5].map((i) => [one, other].map((colour) => colour.slice(i, i + 2)).sort()[0]).join("");

  // For each rule, by the words with which its sentence begins: what to try, [the numbers that move, how they stand after so
  // many steps, or null if there are no more]. What moves less of the eye stands first. A number that is held does not move.
  const one = (name, way) => [[name], way];
  const Ways = [
    ["both corners of Shape", [[["inner", "outer"], ({ inner, outer }, i) =>
      Object.fromEntries(Object.entries({ inner, outer }).map(([name, at]) => [name, at.map((value) => Own.round(value * (1 - 0.02 * i), 3))]))]]],
    ["wide open, the upper lid", [one("wide_upper", lid("wide_upper", -0.1))]],
    ["wide open, the shadow", [one("shadow_deep", less("shadow_deep", 0.04)), one("wide_upper", lid("wide_upper", -0.1))]],
    ["wide open, the lower lid", [one("wide_lower", lid("wide_lower", 0.1))]],
    ["the middle of the pupil is seen between the lids at rest", [one("rest_upper", lid("rest_upper", -0.1)), one("rest_lower", lid("rest_lower", 0.1))]],
    ["the middle of the pupil is seen between the lids alert", [one("upper_alert", less("upper_alert", 0.05)), one("lower_alert", less("lower_alert", 0.05))]],
    ["the middle of the pupil is seen between the lids bored", [one("upper_bored", less("upper_bored", 0.05)), one("lower_bored", less("lower_bored", 0.05))]],
    ["the middle of the pupil is seen between the lids in the glare", [one("glare_upper", lid("glare_upper", -0.1)), one("glare_lower", lid("glare_lower", 0.1))]],
    ["a lid that closes goes one way only", [one("shut", pulled("shut", "rest_upper")), one("rest_upper", pulled("rest_upper", "shut")),
      one("wide_upper", pulled("wide_upper", "rest_upper")), one("shut", lid("shut", 0.15)), one("shut", lid("shut", -0.15)), one("rest_upper", lid("rest_upper", -0.1))]],
    ["shut, no light is left", [one("shut", pulled("shut", "rest_upper"))]],
    ["the iris stays on the screen", [one("look_wide", less("look_wide", 0.04)), one("iris_size", less("iris_size", 0.01, 0.15))]],
    ["the tall iris stays", [one("iris_tall", less("iris_tall", 0.02, 1)), one("fight_up", less("fight_up", 0.05)), one("fight_down", less("fight_down", 0.05))]],
    ["the skin ends beyond", [one("skin_end", once(({ skin_full }) => ({ skin_end: skin_full }))), one("skin_full", once(({ skin_end }) => ({ skin_full: skin_end })))]],
    ["LidShade has no more", [one("lid_shade", once(({ lid_shade, skin }) => ({ lid_shade: darker(lid_shade, skin) })))]],
    ["the fold has the colour", [one("lid_line", once(({ lid_line, skin }) => ({ lid_line: darker(lid_line, skin) })))]],
    ["without WholeEye", [one("whole_eye", once(() => ({ whole_eye: true }))), one("iris_size", once((_, pack) => ({ iris_size: pack })))]],
    ["HaloReach is", [one("halo_reach", less("halo_reach", 0.04, 0.05))]],
    ["two streaks of blood", [[["blood_left_wide", "blood_right_wide"], ({ blood_left_wide: left, blood_right_wide: right }, i) =>
      i > 32 ? null : { blood_left_wide: Own.round(Math.max(left - 0.03 * i, 0.05), 3), blood_right_wide: Own.round(Math.max(right - 0.03 * i, 0.05), 3) }],
      one("blood_streaks", less("blood_streaks", 1, 1))]],
    // Round ends have no tips. Who gives the line a tip wants corners.
    ["with Round", [[["tip_in", "tip_out", "tip_out_drop"], once(() => ({ tip_in: 0, tip_out: 0, tip_out_drop: 0 }))], one("round", once(() => ({ round: 0 })))]],
    ["IrisSize is", [one("iris_size", once(({ iris_size }, pack) => ({ iris_size: Math.min(Math.max(iris_size, Own.round(pack * 0.6 + 0.0005, 3)), pack) })))]],
  ];
  const Steps = [1, 2, 4, 8, 16, 32], MostRules = 8;  // So many steps of one number, and so many rules one after the other.
  const ruleOf = (says) => Ways.find(([words]) => says.startsWith(words));

  // Moves other numbers than the held ones until no rule is broken. Returns their names, or null: then the eye is as before.
  function follow(engine, eye, held = [], says = Own.wrong(engine, eye)) {
    const before = eye.style, pack = Own.table(engine).pack.iris_size, moved = new Set();
    for (let rule = 0; says; ++rule) {
      const now = eye.style, rest = ruleOf(says);
      // What the build says after so many steps, if this rule is kept then: otherwise null.
      const kept = (way, i) => {
        const change = way(now, i, pack);
        if (!change) return null;
        eye.style = now, Own.restyle(engine, eye, Object.entries(change));
        const then = Own.wrong(engine, eye);
        return !then || ruleOf(then) !== rest ? { says: then, style: eye.style } : null;
      };
      let next = null;
      for (const [names, way] of rule < MostRules && rest ? rest[1] : []) {
        if (names.some((name) => held.includes(name))) continue;
        let last = 0, i = Steps.find((many) => (next = kept(way, many)) || (last = many, false));
        // No more steps than it needs.
        while (next && i - last > 1) {
          const middle = (i + last) >> 1, fewer = kept(way, middle);
          if (fewer) next = fewer, i = middle;
          else last = middle;
        }
        if (next) { names.forEach((name) => moved.add(name)); break; }
      }
      if (!next) return eye.style = before, null;
      ({ says, style: eye.style } = next);
    }
    return [...moved];
  }

  // One number on its way to another value, and what has to go with it: as far as the rules let it. `from` is the style from
  // which the hand began, and `at` gives the value at a part of the way. Returns { moved, says }: what went with it, and
  // why it went no further, or "". If nothing helps even where it began, `moved` is null and the eye is as it was.
  const Halves = 7;
  function towards(engine, eye, name, at, from = eye.style) {
    const attempt = (part) => {
      eye.style = from, Own.restyle(engine, eye, [[name, at(part)]]);
      const says = Own.wrong(engine, eye), moved = says ? follow(engine, eye, [name], says) : [];
      return { moved, says };
    };
    let best = attempt(1);
    if (best.moved) return { moved: best.moved, says: "" };
    const { says } = best;
    if (!attempt(0).moved) return eye.style = from, { moved: null, says };
    let good = 0, bad = 1, style = from;
    best = { moved: [] };
    for (let i = 0; i < Halves; ++i) {
      const part = (good + bad) / 2, one = attempt(part);
      if (one.moved) good = part, best = one, style = eye.style;
      else bad = part;
    }
    eye.style = style;
    return { moved: best.moved, says };
  }

  return { follow, towards, middle, through, known: (says) => !!ruleOf(says) };
}
if (typeof module === "object") module.exports = makeHelp;
