// What the editor says of how an eye stands is what the eye does: a finger turns it a little and goes, and it
// swings back upright, or stays aslant if it is free. If its pattern may not turn, neither a finger nor its power turns
// it, and it has all else of its character. With a character that does not let a pattern turn, none does.
//
//   node tools/eyes_web/test/stands_upright.mjs <folder of the page>
import { createHash } from "node:crypto";
import { readdirSync } from "node:fs";
import { createRequire } from "node:module";
import { basename, join, resolve } from "node:path";

const page = resolve(process.argv[2]), require = createRequire(import.meta.url), Own = require(join(page, "own.js"));
const Refresh = 0.016822, Seed = 2463534242, Turn = 24;  // Degrees.
let faults = 0;
const wrong = (what) => { console.log(what); ++faults; };
const need = (kept, what) => { if (!kept) wrong(what); };

const packs = readdirSync(page).filter((file) => /^pack_\w+\.js$/.test(file)).map((file) => basename(file, ".js").slice(5));
for (const pack of packs) {
  const engine = await require(join(page, `pack_${pack}.js`))();
  const size = engine._eye_size(), middle = size / 2;
  // A bar with the character of an eye of the pack: of one that turns, if there is one.
  const all = engine.UTF8ToString(engine._pack_order()).split(/, */).map((eye) => ({ pack, eye }));
  const character = all.find((one) => Own.told(engine, one).numbers.turns) ?? all[0], like = Own.told(engine, character);
  Own.take(engine, character, Own.packed(engine, character));
  const bar = (more) => ({ ...Own.from(engine, "sennin", "a lying bar"), kind: Own.from(engine, character.eye, "").kind, character, ...more });
  const make = (more) => {
    const eye = bar(more);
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
  // How the bar lies, in degrees from the horizontal. The eye may look aside, as far as a finger, so the bar is looked for
  // in the whole picture: it is the largest dark piece that has its own middle in it, as the line around the iris has not,
  // and that does not reach the edge of the picture, as the dark around the eye does.
  const lies = () => {
    const from = engine._eye_picture() >> 1, pixels = new Uint16Array(engine.HEAPU8.buffer, from * 2, size * size);
    const done = new Uint8Array(size * size);
    let most = 0, angle = NaN;
    for (let start = 0; start < pixels.length; ++start) {
      if (pixels[start] !== 0 || done[start]) continue;
      const piece = [start];
      let edge = false, x1 = 0, y1 = 0, xx = 0, yy = 0, xy = 0;
      done[start] = 1;
      for (const at of piece) {
        const x = at % size, y = Math.floor(at / size);
        x1 += x, y1 += y, xx += x * x, yy += y * y, xy += x * y;
        if (x === 0 || y === 0 || x === size - 1 || y === size - 1) { edge = true; continue; }
        for (const next of [at - 1, at + 1, at - size, at + size]) if (pixels[next] === 0 && !done[next]) done[next] = 1, piece.push(next);
      }
      const n = piece.length, inside = pixels[Math.round(y1 / n) * size + Math.round(x1 / n)] === 0;
      if (edge || !inside || n <= most) continue;
      most = n, angle = Math.atan2(2 * (xy - x1 * y1 / n), xx - x1 * x1 / n - yy + y1 * y1 / n) * 90 / Math.PI;
    }
    return angle;
  };
  const turned = (more) => {
    engine._eye_open(make(more), Seed), now = 0;
    run(2);
    const before = lies();
    const round = (time) => {
      const angle = Math.min(time / 0.6, 1) * Turn * Math.PI / 180, far = middle * 0.7;
      return [Math.round(middle + far * Math.cos(angle)), Math.round(middle + far * Math.sin(angle))];
    };
    run(1.2, round);
    for (let waited = 0; Number.isNaN(lies()) && waited < 15; ++waited) run(0.3, () => round(1));  // It may shut just then.
    const held = lies();
    run(2.5);
    // An eye that looks far aside just then has its bar in the shade of its lid: wait until it is seen again.
    for (let waited = 0; Number.isNaN(lies()) && waited < 15; ++waited) run(1);
    return [before, held, lies()].map((angle) => Math.round(angle));
  };
  // The angles before, under the finger and after it.
  const turns = !!like.numbers.turns;
  if (!turns) {
    const angles = turned({ upright: 0 });
    // A ball that looks aside shows its bar aslant by a degree or two. A finger that turned it would turn it by all of Turn.
    if (!angles.every((angle) => Math.abs(angle) <= 3))
      wrong(`${pack}: no pattern turns there, and the bar lies at ${angles.join(", ")} degrees before, under and after a finger`);
  }
  for (const [upright, ends] of turns ? [[0, Turn], [2, 0], [12, 30]] : []) {
    const angles = turned({ upright });
    if (!angles.every((angle, i) => Math.abs(angle - [0, Turn, ends][i]) <= 1))
      wrong(`${pack}: with upright=${upright} the bar lies at ${angles.join(", ")} degrees, and not at 0, ${Turn}, ${ends}`);
  }
  need(turns === (engine._eye_on_finger() === 0), `${pack}: an eye that is made there ${turns ? "turns" : "does not turn"}, and the page says otherwise`);
  // An eye of which the page says more than that it does not look at the finger is seen to answer it.
  for (let eye = 0; eye < engine._eye_count(); ++eye) {
    const lives = (finger) => {
      const all = createHash("sha256");
      engine._eye_open(eye, Seed), now = 0, run(3);
      run(1, (time) => finger ? [middle + 60 + 90 * time, middle + 40 - 90 * time] : null);
      return all.update(engine.HEAPU8.subarray(engine._eye_picture(), engine._eye_picture() + 2 * size * size)).digest("hex");
    };
    const answers = lives(true) !== lives(false);
    need(engine._eye_on_finger() === 3 || answers, `${pack}: ${engine.UTF8ToString(engine._eye_name(eye))} does not answer a finger, and the page says that it does`);
  }
  if (turns) {
    const angles = turned({ upright: 0, turns: false });
    if (!angles.every((angle) => Math.abs(angle) <= 3)) wrong(`${pack}: it may not turn, and lies at ${angles.join(", ")} degrees before, under and after a finger`);
    need(engine._eye_on_finger() !== 0 && engine._eye_could_turn() === 1, `${pack}: it may not turn, and the page says otherwise`);
  }
  const powers = (turns) => Own.powers(engine, make({ turns }));
  const free = powers(true), still = powers(false);
  // Its files say it: a character of its own, which the pack names, or nothing if there is nothing to say.
  for (const may of [true, false]) {
    const eye = bar({ turns: may }), file = Own.character(engine, eye, "a_bar", like), text = Own.pack(engine, eye, "a_bar", like), names = text.includes("\n#define EYES_CHARACTER a_bar\n");
    // What a character does not say is as in plain.h, where nothing turns.
    need(!!file === (turns && !may) && names === !!file && !file.includes("Turns"), `${pack}: with turns=${may} its character is "${file}", and the pack ${names ? "names" : "does not name"} it`);
    need(names || text.includes(`\n#define EYES_CHARACTER ${like.base}\n`) && text.includes(`\n#define EYES_CHARACTERS (${like.file}, a_bar)\n`) === (like.file !== like.base), `${pack}: the pack does not name the character ${like.file}`);
    need(!Own.pattern(engine, eye, "a_bar").includes("turns"), "the drawing says whether it turns");
    // And the kinds and the tags that its drawing may name: a pack that does not list them has other ones.
    const listed = (word) => (text.match(new RegExp(`^#define ${word} (.+)$`, "m"))?.[1] ?? "").split(", ").filter(Boolean);
    need(`${listed("EYES_KINDS")}` === `${Own.kinds(engine)}` && `${listed("EYES_TAGS")}` === `${Own.tags(engine)}`,
         `${pack}: a pack of the editor lists the kinds ${listed("EYES_KINDS")} and the tags ${listed("EYES_TAGS")}`);
  }
  if (still.includes("Turn") || still.some((power) => !free.includes(power))) wrong(`${pack}: it may not turn, and has ${still}`);
}
// The file of an eye from before there were these lines: it is free.
const engine = await require(join(page, `pack_${packs[0]}.js`))();
const { upright, turns, ...old } = JSON.parse(Own.save(Own.from(engine, "sennin", "old")));
const read = Own.read(engine, JSON.stringify(old));
if (upright !== 2 || turns !== true) wrong("sennin does not stand as its drawing says");
if (read.upright !== 0 || read.turns !== true) wrong("an old file is not read as an eye that is free");
for (const bad of [{ upright: 13 }, { upright: 1.5 }, { turns: 1 }]) {
  let refused = false;
  try { Own.read(engine, JSON.stringify({ ...old, ...bad })); } catch { refused = true; }
  if (!refused) wrong(`a file with ${JSON.stringify(bad)} is taken`);
}
if (!faults) console.log(`${packs.length} packs: an eye swings back upright as the editor says, or stays where the finger leaves it`);
process.exit(faults ? 1 : 0);
