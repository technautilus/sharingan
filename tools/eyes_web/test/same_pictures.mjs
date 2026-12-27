// The page shows what the tests look at: the same scene, played by the page's own module and by the engine as this
// computer compiles it, gives the same pictures.
//
// Nearly: a sine or a root of the library of one system can differ from that of another in its last bit, and then a few
// pixels at an edge get the next colour now and then. On a Mac it was so in 2 to 19 of 1599 pictures of some packs, in no
// more than 5 pixels of 217,156, and never in most of them. If one side works out a multiplication and an addition in one step
// (see eyes_engine_options), it is so in 172 pictures of 1599 or more: that is too much.
//
//   node tools/eyes_web/test/same_pictures.mjs <folder of the page> <folder of the build without Emscripten>
//
// The scene is a list of calls of ../eye_api.h: the eye opens, comes to life, uses its power, is turned, changes and
// fights. Every pack plays it, in half a minute of its life.
import { spawn } from "node:child_process";
import { readdirSync } from "node:fs";
import { createRequire } from "node:module";
import { basename, join, resolve } from "node:path";

const Refresh = 0.016822;  // Seconds: one picture of the panel.
const MostPictures = 0.03, MostPixels = 20;  // May differ: this part of the pictures, and in each so many pixels.
const [page, native] = process.argv.slice(2).map((folder) => resolve(folder));

function scene(eyes) {
  const calls = [];
  let now = 0;
  const run = (seconds, finger = () => [0, 0, 0]) => {
    for (let time = 0; time < seconds; time += Refresh) {
      calls.push(["eye_touch", ...finger(time), now += 17], ["eye_draw", Refresh]);
    }
  };
  const tap = () => (run(Refresh, () => [1, 233, 233]), run(Refresh));
  calls.push(["eye_open", 0, 2463534242]);
  run(7);
  for (let i = 0; i < 3; ++i) tap(), run(2.5);
  run(0.3, (time) => [1, Math.round(110 + 700 * time), 200]);
  run(2);
  for (const eye of [1, 1, -1, eyes >> 1]) calls.push(["eye_step", eye]), run(1.1);
  calls.push(["eye_shake", 2]), run(1.5), calls.push(["eye_shake", 0]), run(4);
  return calls;
}

async function play(pack) {
  const module = await createRequire(import.meta.url)(join(page, `pack_${pack}.js`))();
  const calls = scene(module._eye_count());
  const program = spawn(join(native, `scene_${pack}`), { stdio: ["pipe", "pipe", "inherit"] });
  const ended = new Promise((done) => program.on("close", done));
  program.stdin.end(calls.map(([name, ...values]) => [name, values.length, ...values].join(" ")).join("\n") + "\n");

  const bytes = module._eye_size() ** 2 * 2;
  const pieces = [];
  let waiting = 0;
  const reader = program.stdout[Symbol.asyncIterator]();
  const picture = async () => {
    while (waiting < bytes) {
      const { value, done } = await reader.next();
      if (done) throw new Error(`scene_${pack} ended too early`);
      pieces.push(value), waiting += value.length;
    }
    const all = Buffer.concat(pieces.splice(0));
    pieces.push(all.subarray(bytes)), waiting -= bytes;
    return all.subarray(0, bytes);
  };

  let pictures = 0, others = 0, most = 0, first = -1, key = false;
  for (const [name, ...values] of calls) {
    module[`_${name}`](...values);
    if (name === "eye_step") key = values[0] !== 0;
    if (name !== "eye_draw") continue;
    // Both sides have the same eye_api.cpp, so what it leaves out is missing in both.
    if (key && module._eye_formed()) throw new Error(`${pack}: a key did not start a change`);
    key = false;
    const here = await picture(), at = module._eye_picture(), there = module.HEAPU8.subarray(at, at + bytes);
    ++pictures;
    if (here.equals(there)) continue;
    let pixels = 0;
    for (let i = 0; i < bytes; i += 2) pixels += here[i] !== there[i] || here[i + 1] !== there[i + 1];
    ++others, most = Math.max(most, pixels);
    if (first < 0) first = pictures;
  }
  if (await ended !== 0) throw new Error(`scene_${pack} failed`);
  console.log(`${pack}: ${pictures} pictures, ` + (others ? `${others} are not the same, from picture ${first} on, ` +
      `in up to ${most} pixels` : "all the same"));
  return others <= MostPictures * pictures && most <= MostPixels;
}

const packs = readdirSync(page).filter((file) => /^pack_\w+\.js$/.test(file)).map((file) => basename(file, ".js").slice(5));
if (!packs.length) throw new Error(`no pack in ${page}`);
const same = await Promise.all(packs.map(play));
if (!same.every(Boolean)) {
  console.log("The page does not show what the tests look at.");
  process.exit(1);
}
