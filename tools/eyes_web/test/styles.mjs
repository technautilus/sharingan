// The style of an eye can change while the page runs, which no build for the watch can. So what is seen must be shown to
// be what the ordinary build draws, and what the editor writes to be what is seen.
//
//   node tools/eyes_web/test/styles.mjs write <folder of the page> <folder for the packs>
//   node tools/eyes_web/test/styles.mjs compare <folder of the page> <folder of the build without Emscripten>
//
// write: in every pack an eye gets a style in which every number of the table is another one, if the build takes it. The
// editor writes that style as a file, and a pack is made that names it. Between the two calls CMake builds these packs
// (-DEYES_WEB_WRITTEN=<folder for the packs>).
//
// compare: every picture of the scene, of programs that this computer has compiled:
//   - every pack with styles that can change (scene_<pack>), and without (plain_<pack>);
//   - the eye with its style and its character given while the program runs, and the pack that names the written files
//     (written_<pack>).
// And in the module of the page: that eye once more, and the file of a pack that the page has written of it.
import { spawn } from "node:child_process";
import { createHash } from "node:crypto";
import { mkdirSync, readdirSync, rmSync, writeFileSync } from "node:fs";
import { createRequire } from "node:module";
import { basename, dirname, join, relative, resolve } from "node:path";
import { fileURLToPath } from "node:url";
import { lines, scene } from "./scene.mjs";

const app = resolve(dirname(fileURLToPath(import.meta.url)), "../../../main/apps/app_eyes"), require = createRequire(import.meta.url);
const [what, ...folders] = process.argv.slice(2), [page, folder] = folders.map((one) => resolve(one));
const Own = global.Own = require(join(page, "own.js")), PackFile = require(join(page, "packfile.js")), Name = "written_eye", Seed = 2463534242;
const packs = readdirSync(page).filter((file) => /^pack_\w+\.js$/.test(file)).map((file) => basename(file, ".js").slice(5));

let faults = 0;
const need = (kept, words) => { if (!kept) console.log(words), ++faults; };

// The first eye of a pack in another style: every number goes a part of the way to the middle of its range, and a colour to
// a grey. What the build would refuse stays as it was. Every other pack changes what is on or off as well.
// The pack with the smallest iris gets one that is too large for it: then the pack of the eye has the style of the eye.
function dressed(engine, odd) {
  const { fields, none, pack } = Own.table(engine), eye = Own.from(engine, engine.UTF8ToString(engine._eye_name(0)), "Written", 0);
  // Its lengths are those of the drawing, which has 150 units from the middle to the rim, and not rounded as in a saved eye.
  const exact = (value) => Own.round(value * 150, 2) / 150;
  eye.pupil = exact(eye.pupil), eye.core = eye.core.map(exact);
  eye.rings = eye.rings.map(([radius, width, strength]) => [exact(radius), exact(width), strength]);
  if (pack.iris_size === Math.min(...sizes)) {
    Own.restyle(engine, eye, [...Object.entries(none), ["iris_size", 0.44], ["white", "#c0ccc8"], ["shadow_deep", 0.15]]);
    need(!Own.fits(engine, eye) && Own.wrong(engine, eye) && !Own.wrong(engine, eye, true, true), "an iris that is too large fits, or cannot have a pack of its own");
    return { eye, kept: 0, of: fields.length };
  }
  let kept = 0;
  for (const { name, type, least, greatest, pull } of fields) {
    if (type === "flag" && !odd) { ++kept; continue; }
    const now = Own.whole(engine, eye)[name], mean = (least + greatest) / 2;
    const on = (value, middle, part) => Own.round(value + (middle - value) * part, 4);
    const other = (part) => type === "flag" ? !now : type === "colour" ? Own.ofPanel(now === "#000000" ? "#a07860" : "#b0a898") :
      type === "number" ? on(now, mean, part) : type === "count" ? Math.max(now - 1, least) : type === "point" ? now.map((value) => on(value, 0, part)) :
      [on(now[0], 0, part), on(now[1], 0, part), on(now[2], (pull[0] + pull[1]) / 2, part / 3)];
    const before = eye.style;
    let taken = false;
    for (const part of [0.15, 0.05, 0.02]) {
      Own.restyle(engine, eye, [[name, other(part)]]);
      if ((taken = !Own.wrong(engine, eye))) break;
      eye.style = before;
    }
    kept += !taken;
  }
  // An iris that is clearly smaller than that of the pack.
  Own.restyle(engine, eye, [["whole_eye", true], ["iris_size", Own.round(Own.table(engine).pack.iris_size * (odd ? 0.65 : 0.8), 3)]]);
  need(!Own.wrong(engine, eye), `a smaller iris is refused: ${Own.wrong(engine, eye)}`);
  // And that is higher than wide, as much as an iris can be.
  Own.restyle(engine, eye, [["iris_tall", 1.4]]);
  need(!Own.wrong(engine, eye), `a tall iris is refused: ${Own.wrong(engine, eye)}`);
  // A skin that is seen: up to the rim, or fading before it.
  Own.restyle(engine, eye, [["skin_full", odd ? 1.5 : 8], ["skin_end", odd ? 2.2 : 8]]);
  need(!Own.wrong(engine, eye), `a skin is refused: ${Own.wrong(engine, eye)}`);
  return { eye, kept, of: fields.length };
}
// And it comes and goes in another way than its pack has it: one that every two eyes can have, as a watch with one eye asks.
function moved(engine, eye, i) {
  const all = Own.changes(engine).filter(({ every }) => every);
  eye.change = { like: all[i % all.length].name };
  return eye;
}

// And it has the character of an eye of another pack, or is nobody. Every third one does not turn: then the editor writes a
// file for it. Returns what the page knows of the character.
const homes = {};  // A module of each pack, for its characters.
function behaving(engine, eye, i) {
  if (i === 0) return null;
  // Not with Clench: in a compiled pack a small or tall iris loses its shapes in it, issue 171.
  const all = [...packs.slice(i + 1), ...packs.slice(0, i + 1)].map((pack) => homes[pack].UTF8ToString(homes[pack]._pack_order()).split(/, */)
    .map((one) => ({ pack, eye: one })).filter((one) => !Own.told(homes[pack], one).effects.some(({ effect }) => effect === "Clench"))).find((some) => some.length);
  eye.character = all[i % all.length], eye.turns = i % 3 !== 2;
  const from = homes[eye.character.pack];
  need(Own.take(engine, eye.character, Own.packed(from, eye.character)), `the character ${eye.character.pack}/${eye.character.eye} is not taken`);
  return Own.told(from, eye.character);
}

// ---------------------------------------------------- Written --------------------------------------------------------

const engineOf = (pack) => require(join(page, `pack_${pack}.js`))();

async function write(pack, i) {
  const engine = await engineOf(pack), { eye, kept, of } = dressed(engine, i % 2);
  moved(engine, eye, i);
  const like = behaving(engine, eye, i);
  need(kept <= of / 3, `${pack}: the build would refuse most of the numbers: ${kept} of ${of}`);
  need(Own.save(Own.read(engine, Own.save(eye))) === Own.save(eye), `${pack}: another eye after saving and opening it`);
  const style = Own.style(engine, eye, Name), text = Own.pack(engine, eye, Name, like), line = text.match(/^#define EYES_STYLES .*$/m)?.[0];
  const change = text.match(/^#define EYES_CHANGES .*$/m)?.[0], character = Own.character(engine, eye, Name, like);
  need(change?.split(" ").at(-1) === eye.change.like, `${pack}: the pack does not name the change ${eye.change.like}: ${change}`);
  const alone = !Own.fits(engine, eye);
  need(style && (alone ? !line && text.includes(`\n#define EYES_STYLE ${Name}\n`) : line === `#define EYES_STYLES (${Name}, ${Name})`), `${pack}: the pack does not name the style: ${line}`);
  // The eye itself is a drawing of the pack: what the drawing tool makes of a new one is looked at in written_files.mjs.
  const to = join(folder, pack), file = engine.UTF8ToString(engine._eye_name(0)), from = (at) => relative(at, to).replaceAll("\\", "/");
  rmSync(to, { recursive: true, force: true });
  mkdirSync(to, { recursive: true });
  const here = (text) => text.replace(/"\.\.\//g, `"${relative(to, app).replaceAll("\\", "/")}/`);
  writeFileSync(join(to, `${Name}.h`), here(style));
  // Its character: the lines of the pack, and the file, if it has one.
  if (character) writeFileSync(join(to, "character.h"), here(character));
  const behaves = text.match(/^#define EYES_(CHARACTERS?|EFFECTS) .*$/gm).map((one) => one.includes("CHARACTERS") ? one.replace(Name, file) : one.replace(` ${Name}`, ` ${from(join(app, "characters"))}/character`));
  writeFileSync(join(to, "pack.h"), `#include "${relative(to, join(app, "packs", pack)).replaceAll("\\", "/")}/pack.h"
#undef EYES_ORDER
#undef EYES_FIRST
#undef EYES_MEASURED
#undef EYES_CHARACTER
#undef EYES_CHARACTERS
#undef EYES_EFFECTS
#undef EYES_STYLES
${alone ? "#undef EYES_STYLE" : ""}
#undef EYES_CHANGES
${change}
${behaves.join("\n")}
#define EYES_ORDER ${file}
${alone ? `#define EYES_STYLE ${from(join(app, "styles"))}/${Name}` : line?.replace(`(${Name}, ${Name})`, `(${from(join(app, "styles"))}/${Name}, ${file})`)}
`);
  return `${pack}: ${of - kept} of ${of}`;
}

// What the page says no to, in the words of the build.
async function refusals() {
  const engine = await engineOf(packs[0]), eye = () => Own.from(engine, engine.UTF8ToString(engine._eye_name(0)), "Refused", 0);
  const says = (numbers, words) => {
    const one = eye();
    Own.restyle(engine, one, numbers);
    const said = Own.wrong(engine, one);
    need(said.includes(words), `${JSON.stringify(numbers)} gives: ${said || "nothing"}`);
    return said;
  };
  const wrongWith = (numbers) => {
    const one = eye();
    Own.restyle(engine, one, numbers);
    return Own.wrong(engine, one);
  };
  need(Own.wrong(engine, eye()) === "", "the style of a pack is refused");
  need(Own.style(engine, eye(), Name) === "" && !Own.pack(engine, eye(), Name).includes("EYES_STYLES"), "a style that says nothing has a file");
  const size = Own.table(engine).pack.iris_size;
  need(!wrongWith([["iris_size", Own.round(size * 0.6, 3)]]), "an iris of 0.6 of that of the pack is refused");
  says([["iris_size", size * 1.05]], "A single eye can be smaller than its pack, not larger.");
  says([["iris_size", size * 0.55]], "A single eye can be as small as");
  says([["iris_size", size * 0.8], ["whole_eye", false]], "without WholeEye an eye cannot have an IrisSize of its own.");
  says([["white", "#010203"]], "White is a colour that the panel has");
  says([["shadow_deep", 1.5]], "a number of the style is outside its range: shadow_deep (field 21) is 1.5, and may be 0 to 1.");
  says([["inner", [-3, 0]]], "both corners of Shape lie on the round screen");
  says([["skin_full", 8], ["skin_end", 1]], "SkinEnd is no less than SkinFull");
  says([["wide_upper", [0, -0.5, 1]]], "wide open, the upper lid stands clear of the iris");
  // An eye that comes from another pack may ask for what this one has no room for: it is drawn at a size that there is.
  const arc = Own.table(engine).fields.find(({ name }) => name === "rest_upper").number, drawn = (numbers) => {
    const one = eye();
    Own.restyle(engine, one, numbers), Own.give(engine, one);
    const at = engine._own_posed(arc);
    return createHash("sha1").update(engine.HEAPU8.subarray(at, at + 466 * 466 * 4)).digest("hex");
  };
  const whole = drawn([]), least = drawn([["iris_size", size * 0.6]]);
  need(whole !== least, "a smaller iris is not seen on the picture with the points");
  need(drawn([["iris_size", size * 1.3]]) === whole, "an iris that is too large for the pack is drawn so");
  need(drawn([["iris_size", size * 0.4]]) === least, "an iris that is too small is drawn so");
  // Its change: one that every two eyes can have goes into the pack, and of other numbers it only says which they are.
  const lineWith = (change) => Own.pack(engine, { ...eye(), change }, Name).match(/(?:^\/\/.*\n)*^#define EYES_CHANGES .*$/m)[0];
  const usual = Own.changes(engine).find(({ name }) => name === "Kindle");
  need(lineWith(null).endsWith("EYES_CHANGES Dilate") && lineWith({ like: "Kindle" }).endsWith("EYES_CHANGES Kindle"), "the pack has another change than the eye");
  need(lineWith({ like: "Kindle", turn: 90, dark: 0.5 }).includes("turn 90 degrees, dark 0.5."), `the pack does not say the numbers: ${lineWith({ like: "Kindle", turn: 90, dark: 0.5 })}`);
  need(lineWith({ like: "Ripples" }).endsWith("EYES_CHANGES Dilate") && lineWith({ like: "Ripples" }).includes("comes and goes with Ripples"), "a watch of one eye gets a change that needs another one");
  const own = { ...eye(), change: { like: "Kindle" } }, said = (number, value) => Own.move(engine, own, number, value);
  need(!said("pace", 9) && own.change.pace === 9 && Own.moves(engine, own).pace === 9 && Own.moves(engine, own).dark === usual.dark, "a number of its change is not taken");
  const longer = [4, 9].map((pace) => (said("pace", pace), Own.lasts(engine, own)));
  need(longer[0] > longer[1] && longer[1] > 0.3 && longer[0] <= 4, `a change with a pace of 4 and of 9 lasts ${longer} seconds`);
  need(!said("pace", usual.pace) && !("pace" in own.change), "a number that is the usual one is said all the same");
  need(said("pace", 1) === "a change is at rest after 4 seconds at most" && !("pace" in own.change), "a change that takes too long is taken");
  need(said("pace", 40).startsWith("its pace must be"), "a pace of 40 is taken");
  const file = JSON.parse(Own.save({ ...eye(), change: { like: "Dilate", turn: 45, flare: 0.5 } }));
  need(Own.save(Own.read(engine, JSON.stringify(file))) === Own.save({ ...eye(), change: file.change }), "the change of an eye is another one after saving and opening it");
  need(Own.read(engine, JSON.stringify({ ...file, change: undefined })).change === null, "a file from before there were changes in it has one");
  const strange = (change, words) => {
    try {
      Own.read(engine, JSON.stringify({ ...file, change }));
      need(false, `taken: ${JSON.stringify(change)}`);
    } catch (error) { need(error.message.includes(words), `${JSON.stringify(change)} gives: ${error.message}`); }
  };
  strange({}, "noChange"), strange("Kindle", "noChange"), strange({ like: "Mine" }, "noChange"), strange({ like: "constructor" }, "noChange");
  strange({ like: "Kindle", pace: "9" }, "changeValue"), strange({ like: "Kindle", dark: -1 }, "changeValue"), strange({ like: "Kindle", dark: null }, "changeValue");
  strange({ like: "Kindle", dark: 1.5 }, "dark must be"), strange({ like: "Kindle", pace: 1 }, "after 4 seconds");
  const refused = (style, words) => {
    try {
      Own.read(engine, JSON.stringify({ ...file, style }));
      need(false, `taken: ${JSON.stringify(style)}`);
    } catch (error) { need(error.message.includes(words), `${JSON.stringify(style)} gives: ${error.message}`); }
  };
  refused({ shadow_deep: 1.5 }, "outside its range");
  refused({ shadow_deep: "1" }, "styleValue");
  refused({ white: "white" }, "styleValue");
  refused({ inner: [-2, 0.3] }, "outlineWhole");
  refused({ eyelashes: 3 }, "styleUnknown");
  refused([], "noStyle");
}

// ---------------------------------------------------- Compared -------------------------------------------------------

const Bytes = 466 * 466 * 2;
// One number for each picture that a program draws.
function pictures(program, calls) {
  return new Promise((done, failed) => {
    const child = spawn(join(folder, program), { stdio: ["pipe", "pipe", "inherit"] }), all = [];
    let hash = createHash("sha1"), room = Bytes;
    child.on("error", failed);
    child.stdout.on("data", (data) => {
      while (data.length) {
        const part = data.subarray(0, room);
        hash.update(part), room -= part.length, data = data.subarray(part.length);
        if (!room) all.push(hash.digest("hex")), hash = createHash("sha1"), room = Bytes;
      }
    });
    child.on("close", (code) => code ? failed(new Error(`${program} failed`)) : done(all));
    child.stdin.end(lines(calls));
  });
}
function compare(name, one, other) {
  const others = one.filter((hash, i) => hash !== other[i]).length + Math.abs(one.length - other.length);
  need(one.length > 1000 && !others, `${name}: ${others} of ${one.length} pictures are not the same`);
  need(new Set(one).size > one.length / 4, `${name}: the eye hardly moves in these pictures`);
  return one.length;
}
// The same in a module of the page.
function here(engine, calls) {
  const all = [];
  for (const [name, ...values] of calls) {
    engine[`_${name}`](...values);
    if (name !== "eye_draw") continue;
    const at = engine._eye_picture();
    all.push(createHash("sha1").update(engine.HEAPU8.subarray(at, at + Bytes)).digest("hex"));
  }
  return all;
}
async function look(pack, i) {
  const engine = await engineOf(pack), count = engine._eye_count(), calls = scene(count);
  compare(`${pack} with styles that can change, and without`, await pictures(`scene_${pack}`, calls), await pictures(`plain_${pack}`, calls));

  // The eye twice, as the first picture turns in from the one before it: on a watch that has it alone, from itself.
  const made = [], eye = moved(engine, dressed(engine, i % 2).eye, i);
  const told = new Proxy(engine, { get: (its, name) => typeof name === "string" && /^_own_(begin|colour|shape|ring|stand|style|change|behave|character)$/.test(name) ?
    (...values) => (made.push([name.slice(1), ...values]), its[name](...values)) : its[name] });
  // Its character comes first, for both.
  if (behaving(told, eye, i)) made.push(["guest_take", ...Own.packed(homes[eye.character.pack], eye.character)]);
  for (let k = 0; k < 2; ++k) Own.give(told, eye), made.push(["own_place"]);
  const at = count + 1, live = scene(1, [...made, ["eye_open", at, Seed]], (step) => step ? ["eye_go", at, step] : ["eye_step", 0]);
  const { file, bytes } = PackFile.write(told, [eye], { title: "Written" }, 0, { licence: "", drawings: {} }), alive = here(engine, live.filter(([name]) => name !== "guest_take"));
  need(!file.fault, `${pack}: the file of the pack is refused: ${JSON.stringify(file.fault)}`);
  const alone = !Own.fits(engine, eye);
  PackFile.read(engine, bytes), engine._file_show();
  // Where its iris has no room it is drawn smaller: only the files have it as it is.
  if (alone) return compare(`${pack} with an iris that is too large for it, as a pack file and as the files`, here(engine, scene(1)), await pictures(`written_${pack}`, scene(1)));
  compare(`${pack} with a style that is given, and with the pack file of it`, alive, here(engine, scene(1)));
  return compare(`${pack} with a style and a character that are given, and with the files of them`,
                 await pictures(`scene_${pack}`, live), await pictures(`written_${pack}`, scene(1)));
}

for (const pack of packs) homes[pack] = await engineOf(pack);
const sizes = packs.map((pack) => Own.table(homes[pack]).pack.iris_size);
if (what === "write") {
  const written = [];
  for (const [i, pack] of packs.entries()) written.push(await write(pack, i));
  await refusals();
  if (!faults) console.log(`A style is written for each pack, with so many numbers that are not those of the pack: ${written.join(", ")}`);
} else {
  const left = [...packs.entries()], counted = [];
  await Promise.all([0, 1, 2].map(async () => { while (left.length) { const [i, pack] = left.shift(); counted.push(await look(pack, i)); } }));
  if (!faults) console.log(`${packs.length} packs: styles that can change draw what the ordinary build draws, and the files of the editor ` +
                           `and its pack files what the page shows, in each of ${counted[0]} pictures`);
}
process.exit(faults ? 1 : 0);
