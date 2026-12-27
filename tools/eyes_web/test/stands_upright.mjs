// What the editor says of how an eye stands is what the eye does: a finger turns it a little and goes, and it
// swings back upright, or stays aslant if it is free. And its power turns it only if it may. In a pack whose character
// does not let a pattern turn, a finger never does.
//
//   node tools/eyes_web/test/stands_upright.mjs <folder of the page>
import { readdirSync } from "node:fs";
import { createRequire } from "node:module";
import { basename, join, resolve } from "node:path";

const page = resolve(process.argv[2]), require = createRequire(import.meta.url), Own = require(join(page, "own.js"));
const Refresh = 0.016822, Seed = 2463534242, Turn = 24;  // Degrees.
let faults = 0;
const wrong = (what) => { console.log(what); ++faults; };

const packs = readdirSync(page).filter((file) => /^pack_\w+\.js$/.test(file)).map((file) => basename(file, ".js").slice(5));
for (const pack of packs) {
  const engine = await require(join(page, `pack_${pack}.js`))();
  const size = engine._eye_size(), middle = size / 2;
  const make = (more) => {
    const eye = { ...Own.from(engine, "sennin", "a lying bar"), ...more };
    // As it comes out of its file.
    Own.give(engine, Own.read(engine, Own.save(eye)));
    return engine._own_place();
  };
  let now = 0;
  const run = (seconds, finger = () => null) => {
    for (let time = 0; time < seconds; time += Refresh) {
      const at = finger(time);
      engine._eye_touch(at ? 1 : 0, ...(at ?? [0, 0]), now += 17);
      engine._eye_draw(Refresh);
    }
  };
  // How the bar lies, in degrees from the horizontal. An eye may look aside, and one that does not turn looks at the
  // finger: so the bar is not always in the middle. It is the dark that hangs together and is nearest to the middle, or,
  // when its size is known, the one of about this size: the line around the iris and the lids are dark too.
  const bar = (many) => {
    const from = engine._eye_picture() >> 1, pixels = new Uint16Array(engine.HEAPU8.buffer, from * 2, size * size);
    const seen = new Uint8Array(size * size);
    let best = null, off = Infinity;
    for (let start = 0; start < pixels.length; ++start) {
      if (pixels[start] !== 0 || seen[start]) continue;
      const part = [start];
      seen[start] = 1;
      let x1 = 0, y1 = 0, xx = 0, yy = 0, xy = 0, near = Infinity;
      for (const at of part) {
        const column = at % size, x = column - middle, y = Math.floor(at / size) - middle;
        x1 += x, y1 += y, xx += x * x, yy += y * y, xy += x * y, near = Math.min(near, x * x + y * y);
        for (const [next, is] of [[at - 1, column > 0], [at + 1, column < size - 1], [at - size, true], [at + size, true]])
          if (is && pixels[next] === 0 && !seen[next]) seen[next] = 1, part.push(next);
      }
      const n = part.length, its = many ? Math.abs(n - many) : near;
      if (its < off)
        off = its, best = { n, angle: Math.atan2(2 * (xy - x1 * y1 / n), xx - x1 * x1 / n - yy + y1 * y1 / n) * 90 / Math.PI };
    }
    return best ?? { n: 0, angle: NaN };
  };
  const turned = (more) => {
    engine._eye_open(make(more), Seed), now = 0;
    run(2);
    const { n, angle: before } = bar();
    const round = (time) => {
      const angle = Math.min(time / 0.6, 1) * Turn * Math.PI / 180, far = middle * 0.7;
      return [Math.round(middle + far * Math.cos(angle)), Math.round(middle + far * Math.sin(angle))];
    };
    run(1.2, round);
    const held = bar(n).angle;
    run(2.5);
    return [before, held, bar(n).angle].map((angle) => Math.round(angle));
  };
  // The angles before, under the finger and after it.
  const turns = engine._pack_turns() === 1;
  if (!turns) {
    const angles = turned({ upright: 0 });
    // The bar on a ball that looks aside is seen a little aslant.
    if (!angles.every((angle, i) => Math.abs(angle) <= [1, 3, 1][i]))
      wrong(`${pack}: no pattern turns there, and the bar lies at ${angles.join(", ")} degrees before, under and after a finger`);
  }
  for (const [upright, ends] of turns ? [[0, Turn], [2, 0], [12, 30]] : []) {
    const angles = turned({ upright });
    if (!angles.every((angle, i) => Math.abs(angle - [0, Turn, ends][i]) <= 1))
      wrong(`${pack}: with upright=${upright} the bar lies at ${angles.join(", ")} degrees, and not at 0, ${Turn}, ${ends}`);
  }
  const powers = (turns) => Own.powers(engine, make({ turns }));
  const free = powers(true), still = powers(false);
  if (still.includes("Turn") || still.some((power) => !free.includes(power))) wrong(`${pack}: it may not turn, and has ${still}`);
}
// The file of an eye from before there were these lines: it is free.
const engine = await require(join(page, `pack_${packs[0]}.js`))();
const { upright, turns, ...old } = JSON.parse(Own.save(Own.from(engine, "sennin", "old")));
const read = Own.read(engine, JSON.stringify(old));
if (upright !== 2 || turns !== false) wrong("sennin does not stand as its drawing says");
if (read.upright !== 0 || read.turns !== true) wrong("an old file is not read as an eye that is free");
for (const bad of [{ upright: 13 }, { upright: 1.5 }, { turns: 1 }]) {
  let refused = false;
  try { Own.read(engine, JSON.stringify({ ...old, ...bad })); } catch { refused = true; }
  if (!refused) wrong(`a file with ${JSON.stringify(bad)} is taken`);
}
if (!faults) console.log(`${packs.length} packs: an eye swings back upright as the editor says, or stays where the finger leaves it`);
process.exit(faults ? 1 : 0);
