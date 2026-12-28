// What the editor writes for a pull request is the eye that it shows: the drawing tool of the repository reads the pattern
// file, and gets the outlines, the colours and the rings that the engine has in the page.
//
//   node tools/eyes_web/test/written_files.mjs <folder of the page> <python with tools/eyes/requirements.txt>
//
// Two eyes are made from every drawing of the repository: one as it is, and one with its shapes moved and turned.
import { execFileSync } from "node:child_process";
import { cpSync, mkdtempSync, readdirSync, rmSync, writeFileSync } from "node:fs";
import { createRequire } from "node:module";
import { tmpdir } from "node:os";
import { dirname, join, resolve } from "node:path";
import { fileURLToPath } from "node:url";

const here = dirname(fileURLToPath(import.meta.url)), require = createRequire(import.meta.url);
const [page, python] = [resolve(process.argv[2]), process.argv[3]];
// Any pack will do: the shelf is the same in all.
const [pack] = readdirSync(page).filter((file) => /^pack_\w+\.js$/.test(file)).sort().reverse();
const engine = await require(join(page, pack))(), Own = require(join(page, "own.js"));

const Unit = 64;       // Steps of a stored point in a pixel.
const MostSteps = 3;   // That a point may lie beside its place: both sides round it.
const Pixels = engine._eye_size() / 2;  // The radius of the iris, as the engine stores its eyes.

// How far the points of one outline lie beside another one, at most.
const beside = (points, outline) => Math.max(...points.map(([x, y]) => Math.min(...outline.map(([ax, ay], k) => {
  const [bx, by] = outline[(k + 1) % outline.length], [u, v] = [bx - ax, by - ay];
  const part = Math.min(Math.max(((x - ax) * u + (y - ay) * v) / (u * u + v * v || 1), 0), 1);
  return Math.hypot(x - ax - part * u, y - ay - part * v);
}))));

const folder = mkdtempSync(join(tmpdir(), "eyes-"));
let faults = 0;
const pupils = [0, 0];  // Eyes with a shape that is the pupil, and with a hole that is it.
const wrong = (file, what) => { console.log(`${file}: ${what}`); ++faults; };
try {
  cpSync(resolve(here, "../../eyes"), folder, { recursive: true });
  const eyes = {};
  for (const drawing of Own.shelf(engine)) {
    const same = Own.from(engine, drawing, `Same "${drawing}"\n\\ 眼`), moved = Own.from(engine, drawing, `Moved ${drawing}`);
    moved.shapes.forEach((shape, i) => { shape.out = i % 2 ? 0.07 : -0.12, shape.turn = 25 + 10 * i; });
    moved.rings.push([0.61, 0.03, 0.5]);
    const opens = moved.shapes.find((shape) => Own.canOpen(engine, shape));
    if (opens) opens.pupil = true, ++pupils[Own.outlines(engine, opens) - 1];
    Object.assign(moved, { upright: (same.upright + 3) % (Own.MostUpright + 1), turns: !same.turns });
    if (moved.colours.every(([at]) => at !== 0.2)) moved.colours.push([0.2, "#123456"]), moved.colours.sort((a, b) => a[0] - b[0]);
    for (const [file, eye] of [[`a_${drawing}`.slice(0, 31), same], [`b_${drawing}`.slice(0, 31), moved]]) {
      Own.give(engine, eye);
      const place = engine._own_place(), at = engine._own_outlines(place) >> 2, outlines = [];
      for (let i = 0, from = at + 1; i < engine.HEAPF32[at]; ++i, from += 133)
        outlines.push(Array.from(engine.HEAPF32.subarray(from, from + 133)));
      const stands = engine._own_stands(place);
      // What was saved is read again as the same eye.
      if (Own.save(Own.read(engine, Own.save(eye))) !== Own.save(eye)) wrong(file, "another eye after saving and opening it");
      if (Own.badFile(engine, file)) wrong(file, `not taken as the name of a file: ${Own.badFile(engine, file)}`);
      writeFileSync(join(folder, "patterns", `${file}.py`), Own.pattern(engine, eye, file));
      eyes[file] = { eye, outlines, stands };
    }
  }
  const read = JSON.parse(execFileSync(python, [join(here, "read_patterns.py"), folder, ...Object.keys(eyes)],
                                       { maxBuffer: 1 << 28 }));
  let most = 0;
  for (const [file, { eye, outlines, stands }] of Object.entries(eyes)) {
    const baked = read[file];
    if (baked.outlines.length !== outlines.length) { wrong(file, "another number of outlines"); continue; }
    outlines.forEach(([radius, angle, times, hole, pupil, ...points], i) => {
      const [its_radius, its_angle, its_times, its_hole, its_pupil, ...its_points] = baked.outlines[i];
      if (times !== its_times || hole !== its_hole) wrong(file, `outline ${i} goes around another number of times`);
      if (pupil !== its_pupil) wrong(file, `outline ${i} is the pupil in only one of the two`);
      // On the screen, as each outline has a frame of its own. The tool may put a point elsewhere on a straight edge: so
      // what counts is how far the points of each lie from the other outline.
      const on = (radius, angle, points) => Array.from({ length: 64 }, (_, k) => {
        const x = radius + points[2 * k] / Unit, y = points[2 * k + 1] / Unit;
        return [x * Math.cos(angle) - y * Math.sin(angle), x * Math.sin(angle) + y * Math.cos(angle)];
      });
      const mine = on(radius, angle, points), its = on(its_radius, its_angle, its_points);
      const far = Math.max(beside(mine, its), beside(its, mine)) * Unit;
      most = Math.max(most, far);
      if (far > MostSteps) wrong(file, `a point of outline ${i} lies ${(far / Unit).toFixed(2)} pixels beside its place`);
    });
    const rgb = (colour) => [1, 3, 5].map((k) => parseInt(colour.slice(k, k + 2), 16));
    const near = (a, b, by) => a.length === b.length && a.every((value, k) => Math.abs(value - b[k]) <= by);
    if (!near(eye.colours.flatMap(([at, colour]) => [at, ...rgb(colour)]), baked.colours.flat(2), 1e-4)) wrong(file, "other colours");
    if (JSON.stringify([eye.kind, eye.white, ...eye.tags]) !== JSON.stringify(baked.words)) wrong(file, `it is ${baked.words}`);
    if (stands !== baked.stands) wrong(file, `it stands as ${baked.stands}, and not as ${stands}`);
    // A drawing has them from the inner one to the outer one.
    const rings = [...eye.rings].sort((one, other) => one[0] - other[0]);
    if (!near(rings.flat(), baked.rings.flat(), 0.006)) wrong(file, "other rings");
    if (!near([eye.pupil, ...eye.core].map((value) => value * Pixels), baked.round, 0.05)) wrong(file, "another pupil or core");
  }
  if (!pupils[0]) wrong("all", "no eye has a shape that is the pupil");
  console.log(`${Object.keys(eyes).length} eyes written by the editor and read by the drawing tool: no point further than ` +
              `${(most / Unit).toFixed(3)} pixels beside its place. ${pupils.join(" and ")} have a shape or a hole that is the pupil`);
} finally {
  rmSync(folder, { recursive: true });
}
process.exit(faults ? 1 : 0);
