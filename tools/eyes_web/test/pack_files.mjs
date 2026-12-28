// The file of a pack in the page: the good ones are read, shown, changed and written, and a broken one is refused in
// every language.
//
//   node tools/eyes_web/test/pack_files.mjs <folder of the page>
//
// A file that a visitor opens may come from anybody. Here the good files get random bytes and lose their ends, as they
// are and with a checksum that is right again. Each has to be refused, or to be a pack that the writer writes back byte
// for byte. Behind a file lie zeros, then ones, then what was cut off, and it must not matter: nothing beyond its end is read.
import { createHash } from "node:crypto";
import { readFileSync } from "node:fs";
import { createRequire } from "node:module";
import { dirname, join, resolve } from "node:path";
import { fileURLToPath } from "node:url";
import { crc32 } from "node:zlib";
import { scene } from "./scene.mjs";
import { openPage } from "./small_browser.mjs";

const page = resolve(process.argv[2]), require = createRequire(import.meta.url);
const root = resolve(dirname(fileURLToPath(import.meta.url)), "../../..");
const { WORDS, NAMES, PACKS, CREDITS, CALLED } = new Function(`${readFileSync(join(page, "words.js"), "utf8")}
  ${readFileSync(join(page, "packs.js"), "utf8")} return { WORDS, NAMES, PACKS, CREDITS, CALLED };`)();
const PackFile = require(join(page, "packfile.js")), languages = Object.keys(WORDS);
global.Own = require(join(page, "own.js"));
let faults = 0;
const need = (kept, what) => { if (!kept && ++faults < 40) console.log(what); };
const engines = {};
for (const pack of PACKS) engines[pack] = await require(join(page, `pack_${pack}.js`))();
const good = Object.fromEntries(PACKS.map((pack) => [pack, new Uint8Array(readFileSync(join(root, `main/apps/app_eyes/packs/${pack}/pack.bin`)))]));

// ------------------------------------------------- The good files ------------------------------------------------

for (const pack of PACKS) {
  const engine = engines[pack], file = PackFile.read(engine, good[pack]);
  need(!file.fault && !file.style, `${pack}/pack.bin is refused: ${JSON.stringify(file.fault ?? file.style)}`);
  if (file.fault) continue;
  need(engine._file_again(), `${pack}/pack.bin is not the same when it is written again`);
  need(file.eyes.length === engine._eye_count() && file.eyes.every(({ id }, i) => id === engine.UTF8ToString(engine._eye_name(i))),
       `${pack}/pack.bin has other eyes than the build`);
  need(Math.fround(file.iris) === Math.fround(engine._eye_iris()) && Math.fround(NAMES[pack].iris) === Math.fround(file.iris) &&
       NAMES[pack].kinds === file.kinds && NAMES[pack].tags === file.tags, `words.js has another iris or other words for ${pack}`);
  need(PackFile.home(NAMES, pack, file) === pack, `${pack}/pack.bin is not shown in its own pack`);
  const alike = (name) => NAMES[name].kinds === file.kinds && NAMES[name].tags === file.tags;
  for (const now of PACKS) {
    const home = PackFile.home(NAMES, now, file), size = PackFile.home(NAMES, now, { ...file, iris: 0.7 });
    need(alike(home) && NAMES[home].iris === NAMES[pack].iris, `${pack}/pack.bin goes from ${now} to ${home}`);
    need(alike(now) ? size === now : alike(size), `an iris that no pack has, with the words of ${pack}, goes from ${now} to ${size}`);
    need(PackFile.home(NAMES, now, { ...file, kinds: "unheard-of" }) === now, `with words that no pack has ${pack}/pack.bin leaves ${now}`);
  }
}

// Shown in its own pack a file gives every picture of the build; its look and its character come from the file.
const played = (engine) => {
  const all = createHash("sha256");
  for (const [name, ...values] of scene(engine._eye_count())) {
    engine[`_${name}`](...values);
    if (name === "eye_draw") all.update(engine.HEAPU8.subarray(engine._eye_picture(), engine._eye_picture() + 2 * engine._eye_size() ** 2));
  }
  return all.digest("hex");
};
const shownAs = (engine, bytes) => (PackFile.read(engine, bytes), engine._file_show(), played(engine));
// Where a field of the first look (record 6) or character (record 7) of a file begins, by the rules of FORMAT.md. In a
// record that is no list `before` is 4.
function placeOf(bytes, record, field, before = 4 + 4 + 4 + 4) {
  const view = new DataView(bytes.buffer, bytes.byteOffset), sizes = [0, 1, 2, 2, 4, 4, 4];
  let at = 24;
  while (view.getUint16(at, true) !== record) at += 8 + view.getUint32(at + 4, true);
  for (at += 8 + before; view.getUint16(at, true) !== field;) {
    if (!sizes[bytes[at + 2]]) throw new Error(`record ${record} has no field ${field}`);
    at += 4 + Math.ceil(sizes[bytes[at + 2]] * bytes[at + 3] / 4) * 4;
  }
  return at + 4;
}
// Where the values of a field begin, by a path of fields and places in their lists: record 8, [2, i, 1] is the name of effect i.
// Without such a field it is null.
function fieldAt(bytes, record, path) {
  const view = new DataView(bytes.buffer, bytes.byteOffset), sizes = [0, 1, 2, 2, 4, 4, 4], units = (at) => 4 * view.getUint16(at + 2, true);
  let at = 24;
  while (view.getUint16(at, true) !== record) at += 8 + Math.ceil(view.getUint32(at + 4, true) / 4) * 4;
  at += 8;
  for (let i = 0; i < path.length; i += 2) {
    const end = at + units(at);
    let field = at + 4;
    while (field < end && view.getUint16(field, true) !== path[i]) {
      const type = bytes[field + 2], many = view.getUint32(field + 4, true);
      if (type === 8) { field += 8; for (let k = 0; k < many; ++k) field += units(field); }
      else field += type === 7 || type === 9 ? 8 + Math.ceil(many * (type === 9 ? 2 : 1) / 4) * 4 : 4 + Math.ceil(sizes[type] * bytes[field + 3] / 4) * 4;
    }
    if (field >= end) return null;
    if (i + 1 === path.length) return field + 4;
    if (path[i + 1] >= view.getUint32(field + 4, true)) return null;
    for (at = field + 8; path[i + 1]--;) at += units(at);
  }
}
for (const pack of PACKS) {
  const engine = engines[pack], built = played(engine), shown = shownAs(engine, good[pack]);
  need(shown === built, `${pack}/pack.bin shows other pictures than the build`);
  need(shownAs(engine, good[pack]) === shown, `${pack}/pack.bin shows other pictures the second time`);
  engine._file_hide();
  need(played(engine) === built, `${pack}: the pack is another one after a file was shown`);
}
// Whatever pack shows a file, its eyes have the size of the file. How an eye opens is a change of the pack: so the pictures
// are compared where the packs have the same changes.
const changesOf = (pack) => readFileSync(join(root, `main/apps/app_eyes/packs/${pack}/pack.h`), "utf8").match(/^#define EYES_CHANGES +(.*)$/m)[1];
let sizes = 0;
const stills = (engine) => Array.from({ length: engine._eye_count() }, (_, eye) => {
  const at = engine._eye_still(eye);
  return createHash("sha256").update(engine.HEAPU8.subarray(at, at + 4 * engine._eye_size() ** 2)).digest("hex");
}).join();
for (const pack of PACKS) {
  PackFile.read(engines[pack], good[pack]), engines[pack]._file_show();
  const own = stills(engines[pack]), size = engines[pack]._eye_iris();
  engines[pack]._file_hide();
  for (const other of PACKS) {
    const engine = engines[other];
    PackFile.read(engine, good[pack]), engine._file_show();
    need(engine._eye_iris() === size, `${pack}/pack.bin has an iris of ${engine._eye_iris()} in ${other}, and not ${size}`);
    if (changesOf(other) === changesOf(pack)) {
      need(stills(engine) === own, `the eyes of ${pack}/pack.bin look otherwise in ${other}`);
      sizes += NAMES[other].iris !== NAMES[pack].iris;
    }
    engine._file_hide();
    need(engine._eye_iris() === Math.fround(NAMES[other].iris), `${other} keeps the iris of ${pack}/pack.bin`);
  }
}
need(PACKS.length < 12 || sizes > 0, "no file is compared in a pack with another iris");
// Its powers are its own, too. In a pack with the same changes and with other powers a file lives as in its own pack.
const lineOf = (pack, name) => readFileSync(join(root, `main/apps/app_eyes/packs/${pack}/pack.h`), "utf8").match(new RegExp(`^#define ${name} +(.*)$`, "m"))?.[1].trim();
let strange = 0;
for (const pack of PACKS) {
  const file = PackFile.read(engines[pack], good[pack]), powers = lineOf(pack, "EYES_EFFECTS").split(/, */);
  need(file.effects === powers.length, `${pack}/pack.bin has ${file.effects} effects, and its pack ${powers.length}`);
  const alike = PACKS.filter((other) => changesOf(other) === changesOf(pack) && lineOf(other, "EYES_EFFECTS") !== lineOf(pack, "EYES_EFFECTS"));
  if (!alike.length) continue;
  const other = alike[(alike.findIndex((name) => name > pack) + alike.length) % alike.length], engine = engines[other], built = played(engine);
  need(shownAs(engine, good[pack]) === played(engines[pack]), `${pack}/pack.bin does not live in ${other} as in its own pack`);
  engine._file_hide(), ++strange;
  need(played(engine) === built, `${other} keeps the powers of ${pack}/pack.bin`);
}
need(PACKS.length < 12 || strange >= 5, `only ${strange} files are seen in a pack with other powers`);
{
  // Powers that come a tenth slower are another life; and a file from before there were powers in it has those of its pack.
  const pack = PACKS[0], engine = engines[pack], slower = good[pack].slice(), view = new DataView(slower.buffer);
  let numbers = 0;
  for (let i = 0; i < 32; ++i) for (let track = 0; track < 4; ++track) for (let key = 0; key < 8; ++key) {
    const at = fieldAt(slower, 8, [2, i, 7, track, 1, key, 9]);
    if (at) view.setFloat32(at, view.getFloat32(at, true) * 0.9, true), ++numbers;
  }
  const file = PackFile.read(engine, seal(slower)), built = played(engine);
  need(numbers > 0 && !file.fault, `with ${numbers} slower paces ${pack}/pack.bin is refused: ${JSON.stringify(file.fault)}`);
  need(shownAs(engine, slower) !== built, `a power that comes slower looks as before in ${pack}`);
  let at = 24;
  while (new DataView(good[pack].buffer).getUint16(at, true) !== 8) at += 8 + new DataView(good[pack].buffer).getUint32(at + 4, true);
  const after = at + 8 + new DataView(good[pack].buffer).getUint32(at + 4, true);
  const old = new Uint8Array([...good[pack].subarray(0, at), ...good[pack].subarray(after)]), head = new DataView(old.buffer);
  head.setUint32(16, 0, true), head.setUint32(20, head.getUint32(20, true) - 1, true);  // No words of a description, and a record less.
  const said = PackFile.read(engine, seal(old));
  need(!said.fault && said.effects === null, `${pack}/pack.bin without its effects says ${JSON.stringify(said.fault ?? said.effects)}`);
  need(shownAs(engine, old) === built, `an older file has other powers than ${pack}`);
  engine._file_hide();
}
for (const [record, field, factor] of [[6, 23, 0.5], [7, 21, 3]]) {  // The light in the shadow, and how long a lid is shut.
  const pack = PACKS[0], other = good[pack].slice(), view = new DataView(other.buffer), at = placeOf(other, record, field);
  view.setFloat32(at, view.getFloat32(at, true) * factor, true), seal(other);
  const file = PackFile.read(engines[pack], other);
  need(!file.fault, `record ${record} with another number is refused: ${JSON.stringify(file.fault)}`);
  need(shownAs(engines[pack], other) !== shownAs(engines[pack], good[pack]), `a number of record ${record} changes nothing in the pictures`);
  engines[pack]._file_hide();
}

// ------------------------------------------------- The broken files ----------------------------------------------

// Every reason of the engine has its words: those of its list, and those that are not in one of its tables.
const reasons = new Set(JSON.parse(engines[PACKS[0]].UTF8ToString(engines[PACKS[0]]._file_reasons())));
need(reasons.size > 25, `the engine gives only ${reasons.size} reasons`);
for (const file of ["kinds/change_limits.h", "kinds/habit_limits.h", "pack/check.h", "pack/fields.h", "play/track.h"]) {
  const code = readFileSync(join(root, "main/apps/app_eyes/engine", file), "utf8").replace(/^\s*(\/\/|\*).*$/gm, "");
  for (const [, texts] of code.matchAll(/(?:\brule\s*=|\breturn\s*\{?|\?|\bnullptr\s*:|Wrong::\w+,)\s*((?:"(?:[^"\\]|\\.)*"\s*)+)/g))
    reasons.add([...texts.matchAll(/"((?:[^"\\]|\\.)*)"/g)].map(([, text]) => JSON.parse(`"${text}"`)).join(""));
}
need(reasons.size > 30, `the check has only ${reasons.size} reasons`);
for (const language of languages) {
  for (const reason of reasons) need(WORDS[language].reasons[reason], `${language}.js has no words for "${reason}"`);
  for (const reason in WORDS[language].reasons) need(reasons.has(reason), `${language}.js: the engine never says "${reason}"`);
}

// The dice of tests/pack_broken_test.cpp.
let state = 20261227;
const dice = (below) => {
  state ^= state << 13, state ^= state >>> 17, state ^= state << 5;
  return (state >>> 0) % below;
};
function seal(bytes) {
  if (bytes.length < 24) return bytes;
  const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.length);
  view.setUint32(8, bytes.length, true), view.setUint32(12, crc32(bytes.subarray(24)), true);
  return bytes;
}
const heard = new Map();
let sound = 0, tried = 0;
// Whether the page takes a file, whatever lies behind it.
function takes(pack, bytes, what) {
  const engine = engines[pack], lost = good[pack].subarray(bytes.length), said = [[0x00, []], [0xff, []], [0x00, lost]].map(([behind, more]) => {
    const at = engine._file_room(bytes.length + 65536);
    engine.HEAPU8.fill(behind, at, at + bytes.length + 65536);
    engine.HEAPU8.set(bytes, at), engine.HEAPU8.set(more, at + bytes.length);
    return engine.UTF8ToString(engine._file_open(bytes.length));
  });
  ++tried;
  need(said.every((one) => one === said[0]), `${pack}, ${what}: what lies behind the file is read`);
  let file;
  try { file = JSON.parse(said[0]); } catch { return need(false, `${pack}, ${what}: the page cannot read "${said[0].slice(0, 200)}"`); }
  if (file.fault) {
    const { reason, at } = file.fault;
    heard.set(reason, (heard.get(reason) ?? 0) + 1);
    need(reasons.has(reason), `${pack}, ${what}: nobody knows the reason "${reason}"`);
    need(at <= bytes.length, `${pack}, ${what}: the place ${at} is not in the file`);
    return false;
  }
  ++sound;
  need(file.eyes.length > 0 && file.first < file.eyes.length && file.eyes.every((eye) => eye.name && eye.look < Math.max(file.looks, 1)),
       `${pack}, ${what}: it is taken, and is no sound pack`);
  return true;
}
for (const pack of PACKS) {
  const whole = good[pack];
  for (let i = 0; i < 300; ++i) {
    const end = i < 16 ? whole.length - 1 - i : dice(whole.length), short = whole.slice(0, end);
    need(!takes(pack, short, `cut at ${end}`), `${pack}: a file that ends at byte ${end} is taken`);
    need(!takes(pack, seal(whole.slice(0, end - end % 4)), `cut at ${end}, sealed`), `${pack}: a file that ends at byte ${end} with a right checksum is taken`);
    const changed = whole.slice(), from = i % 2 ? 24 : 0, most = i % 4 === 1 ? Math.min(900, whole.length) : whole.length;
    const places = Array.from({ length: dice(4) + 1 }, () => from + dice(most - from));
    for (const place of places) changed[place] = [0, 255, changed[place] ^ 1 << dice(8), dice(256)][dice(4)];
    if (changed.some((byte, at) => byte !== whole[at])) need(!takes(pack, changed, `bytes ${places}`), `${pack}: a file with other bytes at ${places} is taken`);
    if (takes(pack, seal(changed), `bytes ${places}, sealed`)) {
      const engine = engines[pack], at = engine._file_room(0), size = changed.length;
      const same = engine._file_again(), again = PackFile.read(engine, engine.HEAPU8.slice(at, at + size));
      need(!again.fault, `${pack}, bytes ${places}: it is sound only once`);
      // The writer writes all that the engine knows: what it skips, it leaves out.
      if (!same) need(places.some((place) => place >= 24), `${pack}: a changed head is written otherwise`);
    }
  }
}
need(heard.size > 10, `the dice find only ${heard.size} ways to be wrong`);
need(sound > 40 * PACKS.length, `only ${sound} files that were changed are sound`);

// -------------------------------------------- The file that the page writes ------------------------------------------

{
  const pack = PACKS[0], engine = engines[pack], Own = global.Own;
  const character = { pack, eye: engine.UTF8ToString(engine._pack_order()).split(/, */)[0] }, like = Own.told(engine, character);
  Own.take(engine, character, Own.packed(engine, character));
  const eyes = Own.shelf(engine).map((file, i) => ({ ...Own.from(engine, file, "写".repeat(i % 3 * 20) + "👁\u0000 \"<b>", -1), pack, character }));
  const wide = Own.table(engine).fields.find(({ name }) => name === "shadow_light");
  Own.restyle(engine, eyes[1], [[wide.name, 0.5]]), Own.restyle(engine, eyes[4], [[wide.name, 0.5]]), Own.restyle(engine, eyes[5], [[wide.name, 0.6]]);
  const about = { title: "<img src=x onerror=alert(1)>", author: "a\u0000b", licence: "MIT OR Apache-2.0", noName: "none" };
  const { file, bytes } = PackFile.write(engine, eyes, about, 3, CREDITS);
  need(!file.fault, `the page writes a file that is refused: ${JSON.stringify(file.fault)}`);
  if (!file.fault) {
    need(engine._file_again() && JSON.stringify(PackFile.read(engine, bytes)) === JSON.stringify(file), "the file is not what the page has said of it");
    need(file.effects === new Set([...like.effects, ...like.gestures].map(({ effect }) => effect)).size, `the file has ${file.effects} effects`);
    need(file.title === about.title && file.author === "a b", "the title and the author are not in the file");
    need(file.licence === `(MIT OR Apache-2.0) AND ${CREDITS.licence}`, `the licence has become "${file.licence}"`);
    need(file.first === 3 && file.eyes.length === eyes.length && new Set(file.eyes.map(({ id }) => id)).size === eyes.length, "the eyes are not all there");
    need(file.looks === 3 && file.eyes[1].look === 1 && file.eyes[4].look === 1 && file.eyes[5].look === 2 && file.eyes[0].look === 0, "the shapes of the eyes are not each there once");
    for (const drawing in CREDITS.drawings) {
      const { id } = file.eyes[eyes.findIndex((eye) => eye.shapes.some(({ from }) => from === drawing))];
      for (const line of CREDITS.drawings[drawing]) need(file.credits.split("\n").some((one) => one.includes(id) && one.endsWith(line)), `the credits do not say that ${id} is ${line}`);
    }
  }
  const mixed = PackFile.write(engine, eyes.map((eye, i) => ({ ...eye, turns: i % 2 === 0 })), about, 3, CREDITS).file, own = like.numbers.turns;
  need(!mixed.fault && mixed.characters === 1 + own && mixed.eyes.every(({ character }, i) => character === (i % 2) * own), "of the eyes that may not turn, each has the one character that says so");
  const plain = { ...eyes[0], shapes: [] };
  need(PackFile.write(engine, [plain], {}, 0, CREDITS).file.licence === "", "the page sets a licence that nobody asked for");
  const rings = (...places) => PackFile.write(engine, [{ ...plain, rings: places.map((at) => [at, 0.03, 0.6]) }], {}, 0, CREDITS).file.fault;
  need(!rings(0.8, 0.3, 0.5), "rings that were made in another order than they lie are refused");
  need(rings(0.5, 0.5)?.reason.startsWith("the rings go outward"), "two rings at one place are not refused");
  const many = (count) => PackFile.write(engine, Array(count).fill(plain), {}, 0, CREDITS).file.fault;
  need(!many(200) && PackFile.why(many(201))[0] === "manyEyes", "201 eyes are not refused as too many");
  const styles = (count) => PackFile.write(engine, Array.from({ length: count }, (_, i) => {
    const eye = { ...plain, style: {} };
    Own.restyle(engine, eye, [[wide.name, 0.5 + i / 100]]);
    return eye;
  }), {}, 0, CREDITS).file.fault;
  need(!styles(16) && PackFile.why(styles(17))[0] === "manyStyles", "17 shapes beside that of the pack are not refused as too many");
}

// -------------------------------------------- An eye of a file that is changed ---------------------------------------

// An eye of a file is taken into the editor, changed and saved. Opened again it lives as it did before it was saved, picture
// for picture, with its own character; and all else in the file is as it was. A watch that is switched on turns the eye
// beside it into the first one, so an eye is compared with the same eyes beside it, and after that.
const lives = (engine, place, pictures = 300) => {
  const all = createHash("sha256");
  engine._eye_open(place, 7);
  for (let i = 0; i < pictures; ++i) {
    engine._eye_touch(i >= 150 && i < 154 ? 1 : 0, 233, 233, i * 17);  // For every picture, or it is no tap.
    engine._eye_draw(0.017);
    if (i > 130 && i % 10 === 0) all.update(engine.HEAPU8.subarray(engine._eye_picture(), engine._eye_picture() + 2 * engine._eye_size() ** 2));
  }
  return all.digest("hex");
};
for (const pack of PACKS) {
  const engine = engines[pack], Own = global.Own, file = PackFile.read(engine, good[pack]);
  engine._file_show(), Own.forget(engine);
  const taken = (place, { eyes } = file) => ({ ...Own.from(engine, `file/${eyes[place].id}`, eyes[place].name, place), place });
  const save = (changed, texts = {}) => PackFile.change(engine, file, new Map(changed.map((eye) => [eye.place, eye])), texts, CREDITS);
  const shelf = Own.shelf(engine);
  need(shelf.length === shelf.filter((name) => !name.startsWith("file/")).length + file.eyes.length, `${pack}: the shelf does not have the eyes of the file`);
  need(!save([]).file.fault && Buffer.compare(save([], file).bytes.subarray(0, 8), good[pack].subarray(0, 8)) === 0, `${pack}: without a change the file is refused`);
  const some = file.eyes.length > 6 ? [0, 5, file.eyes.length - 1] : file.eyes.map((_, i) => i);
  const long = file.characters > 1 ? 600 : 300;  // Two characters may be alike for the first seconds.
  for (const place of some) {
    const eye = taken(place), other = (place + 1) % file.eyes.length;
    need(!Own.wrong(engine, eye), `${pack}: ${file.eyes[place].id} is refused as it is: ${Own.wrong(engine, eye)}`);
    const before = lives(engine, place, long), next = lives(engine, other, long);
    eye.pupil = 0.31, eye.colours[0][1] = "#30f0a0", eye.name = `Another \"<b>${place}`;
    Own.restyle(engine, eye, [["shadow_light", 0.4321]]);  // As no style has it: else the file would get no new one.
    Own.give(engine, eye);
    const changed = lives(engine, engine._own_place(), long), { file: said, bytes } = save([eye]);
    need(changed !== before, `${pack}: ${file.eyes[place].id} is the same after a change`);
    need(!said.fault, `${pack}: with another ${file.eyes[place].id} the file is refused: ${JSON.stringify(said.fault)}`);
    if (said.fault) continue;
    PackFile.read(engine, bytes), engine._file_show();
    if (other !== place) need(lives(engine, other, long) === next, `${pack}: with another ${file.eyes[place].id} the eye after it is another one, too`);
    need(said.effects === file.effects, `${pack}: with another ${file.eyes[place].id} the file has ${said.effects} effects`);
    const all = ({ eyes }) => JSON.stringify(eyes.map((one, i) => i === place ? { id: one.id, character: one.character } : one));
    need(all(said) === all(file) && said.eyes[place].name === eye.name && said.looks === file.looks + 1 && said.eyes[place].look === file.looks &&
         said.characters === file.characters && said.first === file.first && said.kinds === file.kinds && said.tags === file.tags && said.iris === file.iris,
         `${pack}: with another ${file.eyes[place].id} something else in the file is another`);
    need([said.title, said.author, said.licence, said.credits].join() === [file.title, file.author, file.licence, file.credits].join(), `${pack}: the file has lost its texts`);
    // Taken into the editor again it has the same eyes beside it as before.
    Own.forget(engine), Own.give(engine, taken(place, said));
    need(lives(engine, engine._own_place(), long) === changed, `${pack}: ${file.eyes[place].id} is saved otherwise than it was seen`);
    PackFile.read(engine, good[pack]), engine._file_show(), Own.forget(engine);
  }
  // An eye whose pattern may not turn gets a character of its own in the file, which is as its old one in all else.
  {
    const place = some.find((at) => (engine._eye_open(at, 7), engine._eye_could_turn()));
    if (place !== undefined) {
      const eye = { ...taken(place), turns: false };
      Own.give(engine, eye);
      const seen = lives(engine, engine._own_place(), long), { file: said, bytes } = save([eye]);
      need(!said.fault && said.characters === file.characters + 1 && said.eyes[place].character === file.characters &&
           said.eyes.every((one, i) => i === place || one.character === file.eyes[i].character), `${pack}: ${file.eyes[place].id} may not turn, and its file says: ${JSON.stringify(said.fault ?? said.eyes)}`);
      PackFile.read(engine, bytes), engine._file_show(), Own.forget(engine), engine._eye_open(place, 7);
      need(engine._eye_on_finger() !== 0 && !engine._eye_could_turn(), `${pack}: ${file.eyes[place].id} turns again in its file`);
      Own.give(engine, taken(place, said));
      need(lives(engine, engine._own_place(), long) === seen, `${pack}: ${file.eyes[place].id} without a turn is saved otherwise than it was seen`);
      PackFile.read(engine, good[pack]), engine._file_show(), Own.forget(engine);
    }
  }
  // A shape of somebody's drawing brings its credits along, behind those of the file, and once.
  const [from, [line]] = Object.entries(CREDITS.drawings)[0], eye = taken(0);
  eye.shapes = [{ ...Own.from(engine, from, "", -1).shapes[0], times: 1 }];
  const { file: said, bytes } = save([eye], { title: "T", licence: "X OR Y" });
  need(said.credits === [file.credits, `${file.eyes[0].id}: ${line}`].filter(Boolean).filter((one, i, all) => !i || !all[0].split("\n").includes(one)).join("\n"), `${pack}: the credits have become "${said.credits}"`);
  need(said.title === "T" && (said.credits === file.credits || said.licence === `(X OR Y) AND ${CREDITS.licence}`), `${pack}: the licence has become "${said.licence}"`);
  const again = PackFile.read(engine, bytes);
  engine._file_show(), Own.forget(engine);
  need(PackFile.textsOf(again, new Map([[0, eye]]), {}, CREDITS).credits === said.credits, `${pack}: the credits are there twice`);
  engine._file_hide(), Own.forget(engine);
  need(!Own.shelf(engine).some((name) => name.startsWith("file/")), `${pack}: the shelf keeps the eyes of a file`);
}

// ------------------------------------------------- Its own change ------------------------------------------------

// From an eye into another one and back, as every second picture of it: each has to be the same in a file that was saved. It goes
// there and back once before that: at first it has opened out of the eye beside it, which is another one in a file.
const goes = (engine, from, to) => {
  const all = [], show = (count, kept) => {
    for (let i = 0; i < count; ++i) {
      engine._eye_draw(0.017);
      if (kept && i % 2 === 0) all.push(createHash("sha256").update(engine.HEAPU8.subarray(engine._eye_picture(), engine._eye_picture() + 2 * engine._eye_size() ** 2)).digest("hex"));
    }
  };
  engine._eye_open(from, 7), show(200), engine._eye_go(to, 1), show(110), engine._eye_go(from, -1), show(110);
  engine._eye_go(to, 1), show(110, true), engine._eye_go(from, -1), show(110, true);
  return all.join();
};
const met = (engine, one, other) => JSON.parse(engine.UTF8ToString(engine._change_met(one, other)));
const named = (engine, eye) => engine.UTF8ToString(engine._change_names(eye));
const fits = (engine, name, one, other) => !!engine._change_can(global.Own.changes(engine).findIndex((change) => change.name === name), one, other);
const alone = [];
for (const pack of PACKS) {
  const engine = engines[pack], Own = global.Own, file = PackFile.read(engine, good[pack]), last = file.eyes.length - 1;
  need(file.changes === changesOf(pack).split(/, */).length, `${pack}/pack.bin has ${file.changes} changes`);
  if (!last) continue;
  engine._file_show(), Own.forget(engine);
  // Kindle can go between any two eyes. The last eye is not the lesser one of its kind: so the other one may name another.
  const eye = { ...Own.from(engine, `file/${file.eyes[last].id}`, file.eyes[last].name, last), place: last, change: { like: "Kindle", pace: 9, dark: 0.7, flare: 0.3 } };
  Own.give(engine, eye);
  const at = engine._own_place(), other = file.eyes.findIndex((_, i) => i < last && met(engine, at, i).name === "Kindle");
  if (other < 0) alone.push(pack);
  const to = Math.max(other, 0), seen = goes(engine, at, to), before = goes(engine, last, to), says = met(engine, at, to);
  need(says.name !== "Kindle" || seen !== before, `${pack}: with a change of its own ${file.eyes[last].id} goes as before`);
  const { file: said, bytes } = PackFile.change(engine, file, new Map([[last, eye]]), {}, CREDITS);
  const more = changesOf(pack).split(/, */).includes("Kindle") ? "Kindle 2" : "Kindle";
  need(!said.fault && said.changes === file.changes + 1 && said.characters === file.characters + 1, `${pack}: with a change of its own the file says ${JSON.stringify(said.fault ?? [said.changes, said.characters])}`);
  if (said.fault) continue;
  PackFile.read(engine, bytes), engine._file_show(), Own.forget(engine);
  need(named(engine, last) === more && JSON.stringify(met(engine, last, to)) === JSON.stringify({ ...says, name: says.whose === 1 ? more : says.name }), `${pack}: in the file ${file.eyes[last].id} names "${named(engine, last)}"`);
  need(goes(engine, last, to) === seen, `${pack}: the change of ${file.eyes[last].id} is saved otherwise than it was seen`);
  // Changed once more, but not in this, it keeps it; and the same change is not written twice.
  const again = { ...eye, change: null, pupil: 0.3 }, twice = { ...eye, place: to };
  const kept = PackFile.change(engine, said, new Map([[last, again]]), {}, CREDITS), shared = PackFile.change(engine, said, new Map([[to, twice]]), {}, CREDITS);
  need(kept.file.changes === said.changes && kept.file.eyes[last].character === said.eyes[last].character, `${pack}: a changed eye loses the change that its file names`);
  need(shared.file.changes === said.changes, `${pack}: the same change is written twice`);
  engine._file_hide(), Own.forget(engine);
}
need(alone.length < PACKS.length / 2, `in ${alone} the last eye gets its own change with nobody`);
{
  // Eyes that were made here: a file has each change once, under a name that no other one has. An eye that says nothing
  // has a quiet one, and nothing of the pack that it was made in.
  const pack = PACKS[0], engine = engines[pack], Own = global.Own, names = Array.from({ length: 5 }, (_, i) => engine.UTF8ToString(engine._eye_name(i)));
  const changes = [null, { like: "Kindle" }, { like: "Kindle", dark: 0.5 }, { like: "Kindle", dark: 0.5 }, { like: "Bloom" }];
  const eyes = names.map((name, i) => ({ ...Own.from(engine, name, name, i), change: changes[i] }));
  const { file, bytes } = PackFile.write(engine, eyes, {}, 0, CREDITS);
  need(!file.fault && file.changes === 3 && file.characters === 4, `five eyes with three changes give a file with ${JSON.stringify(file.fault ?? [file.changes, file.characters])}`);
  const made = [[0, 1], [1, 4], [3, 4]].map((pair) => {
    const [one, other] = pair.map((i) => (Own.give(engine, eyes[i]), engine._own_order(i), engine._own_place()));
    return [goes(engine, one, other), met(engine, one, other)];
  });
  need(made[0][1].name === "Kindle" && made[0][1].whose === 2 && made[1][1].name === "Kindle" && made[1][1].whose === 1, `of two eyes ${JSON.stringify(made.map(([, says]) => says))} decide`);
  PackFile.read(engine, bytes), engine._file_show();
  need(eyes.map((_, i) => named(engine, i)).join() === ",Kindle,Kindle 2,Kindle 2,Bloom", `the eyes of the file name ${eyes.map((_, i) => named(engine, i))}`);
  [[0, 1], [1, 4], [3, 4]].forEach(([one, other], i) => need(goes(engine, one, other) === made[i][0], `the change between eyes ${one} and ${other} is saved otherwise than it was seen`));
  const quiet = PackFile.write(engine, eyes.map((eye) => ({ ...eye, change: null })), {}, 0, CREDITS);
  need(quiet.file.changes === null, `eyes that say nothing have ${quiet.file.changes} changes in their file`);
  PackFile.read(engine, quiet.bytes), engine._file_show();
  need(met(engine, 0, 4).name === "" && met(engine, 0, 4).whose === 0, "eyes that say nothing get a change of the pack");
  // The shape that is the pupil is it in the file too, and in a copy of an eye of the file.
  const slit = { ...eyes[0], shapes: [{ ...Own.from(engine, "orochimaru", "").shapes[0], pupil: true }] };
  const pupils = PackFile.read(engine, PackFile.write(engine, [slit, eyes[1]], {}, 0, CREDITS).bytes);
  engine._file_show(), Own.forget(engine);
  need(pupils.eyes.map(({ id }) => Own.from(engine, `file/${id}`, "").shapes.some(({ pupil }) => pupil)).join() === "true,false", "the file of a pack does not say which shape is the pupil");
  engine._file_hide(), Own.forget(engine);
  need(met(engine, 0, 1).name !== "", "after a file the pack does not have its own changes");
  // Sixteen are the most that a file has.
  const many = (count) => PackFile.write(engine, Array.from({ length: count }, (_, i) => ({ ...eyes[0], change: { like: "Kindle", pace: 5 + i / 4 } })), {}, 0, CREDITS).file.fault;
  need(!many(16) && PackFile.why(many(17))[0] === "manyChanges", `17 changes are not refused as too many: ${JSON.stringify(many(17))}`);
}
if (PACKS.includes("uchiha")) {
  // What two eyes cannot have is not offered: a pattern that others join needs an eye that has them, and rings need a turn.
  const engine = engines.uchiha, at = (name) => Array.from({ length: engine._eye_count() }, (_, i) => engine.UTF8ToString(engine._eye_name(i))).indexOf(name);
  const pairs = Array.from({ length: engine._eye_count() }, (_, i) => fits(engine, "Eternal", i, (i + 1) % engine._eye_count()));
  need(pairs.some(Boolean) && !pairs.every(Boolean), "every two eyes, or none, can join");
  need(fits(engine, "Rings", at("itachi"), at("shisui")), "Itachi and Shisui cannot spin into rings");
  const Own = global.Own, character = { pack: "uchiha", eye: "itachi" }, own = (turns) => (Own.give(engine, { ...Own.from(engine, "itachi", "", at("itachi")), character, turns }), engine._own_place());
  Own.take(engine, character, Own.packed(engine, character));
  const stands = own(false);
  need(fits(engine, "Rings", own(true), at("shisui")), "a copy of Itachi cannot spin into rings");
  need(!fits(engine, "Rings", stands, at("shisui")) && fits(engine, "Dilate", stands, at("shisui")), "an eye that does not turn can spin into rings, or cannot open its pupil");
}

// The first eye of a file with the first character: that is the one that placeOf() finds.
const first = PackFile.read(engines[PACKS[0]], good[PACKS[0]]).eyes.findIndex(({ character }) => character === 0);
// A changed eye keeps the character that the file gives it, and not that of the pack: it has one of its own here.
{
  const pack = PACKS[0], engine = engines[pack], Own = global.Own, other = good[pack].slice(), view = new DataView(other.buffer), at = placeOf(other, 7, 21);
  view.setFloat32(at, view.getFloat32(at, true) * 3, true), seal(other);
  const life = (bytes) => {
    const file = PackFile.read(engine, bytes);
    engine._file_show(), Own.forget(engine);
    Own.give(engine, { ...Own.from(engine, `file/${file.eyes[first].id}`, "", first), place: first });
    return lives(engine, engine._own_place(), 450);  // Its first blink comes after 325 pictures.
  };
  need(life(good[pack]) !== life(other), "an eye that is changed has the character of the pack, and not that of its file");
  engine._file_hide(), Own.forget(engine);
}

// ------------------------------------------------------ The cost sheet -----------------------------------------------

// The eyes of a file cost what they cost in a build. An eye has the one of the table before it, and the first one the last: a
// change of a watch goes round.
{
  const sheet = async (bytes, eye, pack = PACKS[0]) => {
    const engine = await require(join(page, `cost_${pack}.js`))();
    if (bytes) PackFile.read(engine, bytes), engine._file_show();
    engine._cost_begin(eye), engine._cost_play(0), engine._cost_play(1);  // The two changes: to the eye before it, and to it.
    return engine.UTF8ToString(engine._cost_sheet());
  };
  const [built, its, another] = await Promise.all([sheet(null, first), sheet(good[PACKS[0]], first), sheet(good[PACKS[0]], first + 1)]);
  need(built === its, `eye ${first} of ${PACKS[0]}/pack.bin costs other than in the build:\n${built}\n${its}`);
  need(its !== another, "two eyes of a file cost the same");

  // Its powers are counted, and not those of the pack that shows it.
  const alike = PACKS.filter((pack) => PACKS.includes("gaara") && changesOf(pack) === changesOf("gaara"));
  if (alike.length > 1) {
    const other = alike.find((pack) => pack !== "gaara"), power = async (pack, bytes) => {
      const engine = await require(join(page, `cost_${pack}.js`))();
      if (bytes) PackFile.read(engine, bytes), engine._file_show();
      const scenes = engine._cost_begin(0);
      engine._cost_play(3);  // Behind two changes and a fight.
      // A build calls an effect by the name in its description, and a file by that of its code.
      return `${scenes} ${engine.UTF8ToString(engine._cost_sheet()).replaceAll("effect sand_coffin", "effect SandCoffin")}`;
    };
    const [built, there, its] = await Promise.all([power("gaara"), power(other, good.gaara), power(other)]);
    need(built === there, `the first power of gaara/pack.bin costs other in ${other}:\n${built}\n${there}`);
    need(there !== its, `the first power of gaara/pack.bin costs what that of ${other} does`);
  }

  // An eye that never fights is shaken, too, and the sheet goes on.
  const calm = good[PACKS[0]].slice();
  new DataView(calm.buffer).setFloat32(placeOf(calm, 7, 83), 1, true), seal(calm);
  const engine = await require(join(page, `cost_${PACKS[0]}.js`))();
  need(!PackFile.read(engine, calm).fault, "an eye that never fights is refused"), engine._file_show();
  engine._cost_begin(first);
  try { engine._cost_play(2); } catch (error) { need(false, `the shaking of an eye that never fights ends with ${error.name}`); }
  engine._cost_play(0), engine._cost_play(1);
  const counts = (sheet) => JSON.parse(sheet).counts, most = counts(engine.UTF8ToString(engine._cost_sheet()));
  need(counts(its).every(({ value }, i) => value <= most[i].value) && most.some(({ value }) => value > 0), "after the shaking of an eye that never fights the sheet is another one");
}

// The worker: one eye after the other, another one first if the page says so, and a new engine after an eye that broke off.
{
  // Such an engine is given to the worker as text, as the real one is. Eye 2 breaks off, and the first scene of eye 1 ends early.
  const make = async () => {
    let eye = -1, shown = 0;
    post({ made: true });
    return { HEAPU8: new Uint8Array(8), _file_room: () => 4, _file_open: (size) => { shown = size; }, _file_show() {}, _cost_begin: (at) => (eye = at, 2),
             _cost_seconds: () => 5, _cost_play(i) { if (eye === 2) throw new Error("it broke off"); if (eye === 1 && !i) throw { name: "ExitStatus" }; }, _cost_sheet: () => `{ "eye": ${eye}, "bytes": ${shown} }`, UTF8ToString: (text) => text };
  };
  const browser = openPage(page, { hash: `#${PACKS[0]}` });
  browser.ask("(name, make) => { modules[name] = Promise.resolve(make); }")(`cost_${PACKS[0]}`, make);
  await browser.settle(() => browser.ask("shown"));
  await browser.ask("Counting").counter(() => {}).start(PACKS[0], {});
  const heard = [], text = await browser.workers.at(-1).text.text();
  const post = (data) => { heard.push(data); if (data.place === 0 && data.part === 0.5) hear({ data: { next: 3 } }); };
  const hear = new Function("postMessage", "post", "onmessage", `${text}\nreturn onmessage;`)(post, post);
  hear({ data: { bytes: new Uint8Array(3), places: [0, 1, 2, 3, 4] } });
  await browser.settle(() => heard.some(({ place, part }) => place === 4 && part === 1));
  const told = heard.map(({ made, place, part, failed, eye, bytes }) => made ? "new" : failed ? `${place} failed` : `${place}:${part}${eye === place && bytes === 3 ? "" : " wrong"}`).join(", ");
  need(told === "new, 0:0.5, 0:1, 3:0.5, 3:1, 1:0.5, 1:1, 2 failed, new, 4:0.5, 4:1", `the worker of the cost sheet said ${told}`);
}

// ------------------------------------------------------ In the page --------------------------------------------------

// Nothing on the page is ever made of HTML, so no text of a file can be.
for (const file of ["own.js", "packfile.js", "page.js", "cost.js", "editor.js", "visitor.js", "language.js"])
  need(!/innerHTML|outerHTML|insertAdjacentHTML|document\.write|DOMParser|createContextualFragment|\beval\(/.test(readFileSync(join(page, file), "utf8")), `${file} makes something of HTML`);

for (const language of languages) {
  const browser = openPage(page, { search: `?lang=${language}`, hash: `#${PACKS[0]}` }), { get, ask, settle, pictures, location } = browser;
  await settle(() => ask("shown"));
  const fill = (text, values) => text.replace(/\{(\w+)\}/g, (_, name) => values[name]);
  const words = WORDS[language], panel = get("visitor");
  const open = async (bytes, more = {}) => {
    panel.hidden = true;
    get("pack-file").files = [{ name: "strange.bin", size: bytes.length, arrayBuffer: async () => bytes.slice().buffer, ...more }];
    get("pack-file").send("change");
    await settle(() => !panel.hidden);
    return get("visitor-wrong").textContent;
  };
  const refused = async (what, bytes, reason, more) => {
    const before = ask("pack"), said = await open(bytes, more);
    need(said === fill(words.packRefused, { reason }), `${language}, ${what}: "${said}"`);
    need(ask("pack") === before, `${language}, ${what}: the page has gone to another pack`);
  };
  const other = PACKS.find((pack) => NAMES[pack].iris !== NAMES[PACKS[0]].iris) ?? PACKS[0];
  await refused("a text", new TextEncoder().encode("{ \"name\": \"this is an eye and no pack\" }"), words.reasons["this is no pack"]);
  need(get("visitor-place").hidden && !get("visitor-title").textContent, `${language}: a text has a place or a title`);
  await refused("half a file", good[other].slice(0, 1000), words.reasons["a length is not what is there"]);
  await refused("a large file", good[other], fill(words.packTooLarge, { most: 2 }), { size: 1e9 });
  await refused("a file that is gone", good[other], words.packUnread, { arrayBuffer: async () => { throw new Error("gone"); } });
  const unknown = good[other].slice();
  new DataView(unknown.buffer).setUint16(26, 1, true), unknown[24] = 0;  // The first record gets the number 0.
  await refused("a record 0", seal(unknown), words.reasons["the numbers must go up"]);

  // A good file of another size, with texts that would be more than text if they were HTML.
  await open(good[other]);
  need(ask("pack") === PackFile.home(NAMES, PACKS[0], PackFile.read(engines[other], good[other])), `${language}: ${other}/pack.bin is shown in ${ask("pack")}`);
  if (other !== PACKS[0]) need(get("visitor-lines").textContent.includes(ask("packName")(ask("pack"))), `${language}: the page does not say that it has gone to another pack`);
  need(get("visitor-title").textContent && !get("visitor-wrong").textContent, `${language}: ${other}/pack.bin has no title`);
  // No pack of the page has an iris of this size: the file is opened all the same, and its eye is changed in that size.
  const one = PACKS.find((pack) => PackFile.read(engines[pack], good[pack]).looks === 1);
  if (one) {
    const rare = good[one].slice(), size = Math.fround(NAMES[one].iris * 0.99);
    for (const at of [placeOf(rare, 2, 9, 4), placeOf(rare, 6, 10)]) new DataView(rare.buffer).setFloat32(at, size, true);
    await open(seal(rare));
    need(!get("visitor-wrong").textContent, `${language}: an iris of ${size} is refused: "${get("visitor-wrong").textContent}"`);
    await settle(() => ask("visitor && shown?.inFile"));
    need(ask("engine._eye_iris()") === size && !Object.values(NAMES).some(({ iris }) => Math.fround(iris) === size), `${language}: an iris of ${size} is shown with ${ask("engine._eye_iris()")}`);
    pictures(70), get("edit").click(), pictures(5), get("done").click(), pictures(5);
  }
  await open(good[other]);
  const eye = global.Own.from(engines[other], global.Own.shelf(engines[other])[0], "<i>", -1), evil = "<img src=x onerror=alert(1)>";
  await open(PackFile.write(engines[other], [eye], { title: evil, author: evil }, 0, CREDITS).bytes);
  need(get("visitor-title").textContent === evil && get("visitor-lines").textContent.includes(evil) && !panel.everything.some((one) => one.tag === "img"), `${language}: a title is not shown as text`);

  // The eyes of a file are in the row. They have the names that it gives them; but those of this
  // repository, which have the id and the name of a drawing, are called as everywhere on the page.
  await open(good[other]), await settle(() => ask("visitor && shown?.inFile"));
  const { itachi } = NAMES.uchiha?.eyes ?? {}, called = (id, name) => ask("nameInFile")({ id, name });
  if (itachi) need(called("itachi", CALLED.itachi) === (itachi[language] ?? itachi.en), `${language}: Itachi of a file is called ${called("itachi", CALLED.itachi)}`);
  need(called("itachi", "Mine") === "Mine" && called("mine", CALLED.itachi) === CALLED.itachi && called("constructor", "Mine") === "Mine", `${language}: a file does not name its own eyes`);
  const known = (id) => Object.values(NAMES).find(({ eyes }) => eyes[id]).eyes[id];
  const names = PackFile.read(engines[other], good[other]).eyes.map(({ id }) => known(id)[language] ?? known(id).en);
  const row = () => get("eyes").children.map(({ title }) => title);
  need(row().join() === names.join(), `${language}: the row has ${row()}, and the file ${names}`);
  need(get("who").hidden, `${language}: the page says who the eye of a stranger is`);
  need(names.includes(get("name").textContent) && get("edit").textContent === words.changeEye, `${language}: the eye of a file is called ${get("name").textContent}, or cannot be changed`);
  pictures(30);
  if (names.length > 1) get("after").click(), pictures(30), need(names.includes(get("name").textContent), `${language}: the next eye is none of the file`);

  // Its cost sheet: the eye on the screen first, then the others, and what was counted is not counted again.
  const job = async (count) => { await settle(() => browser.workers.filter((one) => one.job?.places).length > count); return browser.workers.at(-1); };
  const jobs = () => browser.workers.filter((one) => one.job?.places).length, verdict = () => get("visitor-verdict").textContent;
  const its = PackFile.read(engines[other], good[other]), first = await job(0), all = names.length;
  need(first.job.places.length === all && first.job.places[0] === its.first && first.job.bytes.length === good[other].length, `${language}: the sheet is asked for ${first.job.places}`);
  const say = (place, more) => browser.workers.at(-1).onmessage({ data: { place, part: 1, beyond: [], counts: [{ name: "lit rows", value: 100 + place, share: 0.5 }], ...more } });
  say(its.first, { part: 0.5 }), need(verdict().includes(words.notHeavierYet), `${language}: half an eye gives "${verdict()}"`);
  say(its.first), need(all === 1 || verdict() === fill(words.eyesCounted, { verdict: words.notHeavierYet, done: 1, all }), `${language}: one eye gives "${verdict()}"`);
  const last = (its.first + 1) % all;
  need(get("visitor-lines").textContent.includes(fill(words.packFrom, { pack: ask("packName")(ask("pack")) })), `${language}: the page does not say what is from the file`);
  if (all > 1) say(last, { part: 0.5, beyond: ["more"] }), need(verdict().includes(fill(words.eyesHeavier, { eyes: names[last] })) && get("visitor-verdict").className === "heavy", `${language}: a heavy eye gives "${verdict()}"`);
  const before = jobs();
  const title = get("visitor-title").textContent, at = () => ask("[pack, !!visitor, items.length].join()"), there = at();
  // Another file is refused, and this one stays. Then to the pack, back to the file, and away with it.
  await open(good[other].slice(0, 99)), get("visitor-close").click();
  need(!panel.hidden && get("visitor-title").textContent === title && at() === there, `${language}: a file that is refused takes the last one away`);
  get("packs").children[0].click(), await settle(() => ask("!visitor && shown && !shown.inFile"));
  need(panel.hidden && !get("edit").hidden && ask("pack") === PACKS[0], `${language}: the pack does not come back`);
  need(first.gone, `${language}: the sheet is counted on while a pack is there`);
  get("visitor-tab").click(), await settle(() => ask("visitor && shown?.inFile"));
  need(!panel.hidden && at() === there, `${language}: the file does not come back`);
  if (all > 1) {
    const again = await job(before);
    need(again.job.places.length === all - 1 && !again.job.places.includes(its.first), `${language}: after the file has come back ${again.job.places} are counted`);
    for (let i = 0; i < all; ++i) if (i !== its.first) i === last ? say(i, { counts: undefined, failed: "it broke off" }) : say(i);
    need(verdict() === words.notHeavier && get("visitor-uncounted").textContent === fill(words.eyesNotCounted, { eyes: names[last] }), `${language}: at the end it says "${verdict()}", "${get("visitor-uncounted").textContent}"`);
  }

  // An eye of it is changed: its place in the row and in the file stays, and the page says what is another now.
  let saved = null;
  ask("(use) => { download = use; }")((name, bytes) => { saved = { name, bytes }; });
  const eyes = row().length, kept = ask("made.length"), rest = () => get("visitor-changed").hidden;
  const change = (pupil) => { const input = get("pupil").children[0].children[1]; input.value = pupil, input.send("input"), pictures(70); };
  get("edit").click(), pictures(5);
  need(!get("editor").hidden && ["save", "load", "request"].every((id) => get(id).hidden) && rest(), `${language}: the editor of an eye of a file offers what it cannot do, or it is changed already`);
  const which = ask("shown.place"), its_name = names[which];
  need(get("title").value === its_name, `${language}: the editor calls ${its_name} "${get("title").value}"`);
  change(0.4);
  need(!rest() && get("visitor-changes").textContent === fill(words.packChanged, { eyes: its_name }), `${language}: after a change the page says "${get("visitor-changes").textContent}"`);
  need(row().length === eyes && ask("made.length") === kept, `${language}: a changed eye of a file is one more`);
  get("title").value = "<b>New", get("title").send("input", { target: get("title") });
  need(row()[which] === "<b>New" && get("visitor-changes").textContent.includes("<b>New"), `${language}: an eye with another name is called ${row()[which]}`);
  const running = jobs();
  get("done").click(), pictures(5), await job(running);
  const next = browser.workers.at(-1).job, around = [-1, 0, 1].map((way) => (which + way + eyes) % eyes);
  need(PackFile.read(engines[other], next.bytes).eyes[which].name === "<b>New", `${language}: the sheet is counted from the file as it was`);
  need(next.places.every((place) => around.includes(place) || place === last) && around.every((place) => next.places.includes(place)), `${language}: after a change of ${which} the sheet is counted for ${next.places}`);
  // Another file does not take the changes away, and neither does one click on Close.
  await open(good[other]);
  need(get("visitor-wrong").textContent === fill(words.packRefused, { reason: words.packUnsaved }), `${language}: another file takes the changes away: "${get("visitor-wrong").textContent}"`);
  get("visitor-close").click(), need(!panel.hidden && !rest(), `${language}: after a refusal the changes are not said any more`);
  get("visitor-close").click(), need(!panel.hidden && get("visitor-close").textContent === words.closeSure, `${language}: a file with changes is closed at once`);
  // It is saved with the texts that it had, under its name.
  get("visitor-save").click();
  need(get("saving").open && get("save-all").parentElement.hidden && get("save-title").value === its.title && get("save-author").value === its.author, `${language}: the texts of the file are not offered`);
  get("save-file").click();
  await settle(() => saved || get("save-wrong").textContent);
  const now = saved && PackFile.read(engines[other], saved.bytes);
  need(saved?.name === "strange.bin" && now.eyes[which].name === "<b>New" && now.eyes[which].id === its.eyes[which].id && now.title === its.title, `${language}: the file is saved as ${saved?.name} with ${now?.eyes?.[which].name}: "${get("save-wrong").textContent}"`);
  // Undone it is the file that was opened.
  get("edit").click(), get("delete").click(), get("delete").click(), pictures(70);
  need(rest() && row().join() === names.join() && !ask("visitor.unsaved") && ask("visitor.now === visitor.bytes") && get("edit").textContent === words.changeEye, `${language}: a change is not undone`);
  get("visitor-close").click(), await settle(() => ask("!visitor && shown && !shown.inFile"));
  need(panel.hidden && !get("visitor-tab"), `${language}: the file does not go`);

  // Their own eye is saved, and the page opens the file.
  saved = null;
  pictures(70), get("edit").click(), pictures(70), get("save-pack").click();
  need(get("saving").open && get("save-all").parentElement.hidden, `${language}: one eye is offered as many`);
  get("save-title").value = "Mine", get("save-file").click();
  await settle(() => saved || get("save-wrong").textContent);
  need(saved?.name === "mine.bin", `${language}: the file is called ${saved?.name}, and the page says "${get("save-wrong").textContent}"`);
  if (saved) {
    await open(saved.bytes);
    need(get("visitor-title").textContent === "Mine" && !get("visitor-wrong").textContent, `${language}: the page refuses its own file: "${get("visitor-wrong").textContent}"`);
    // Its eye can be changed in its turn: the shelf has this file now, and not the one before.
    await settle(() => ask("visitor?.title === 'Mine' && shown?.inFile"));
    try { get("edit").click(), pictures(5); } catch (error) { need(false, `${language}: an eye of the second file cannot be changed: ${error}`); }
    need(ask("shown.own?.shapes.every(({ from }) => Own.shelf(engine).includes(from))"), `${language}: an eye of the second file has shapes that are not on the shelf`);
    if (ask("shown.own")) get("delete").click(), get("delete").click(), pictures(70);
  }
  get("visitor-close").click(), await settle(() => ask("!visitor && shown && !shown.inFile"));
  need(location.hash.startsWith(`#${ask("pack")}`), `${language}: the address names another pack`);
}

console.log(`${PACKS.length} pack files read and written, ${tried} broken ones tried: ${heard.size} reasons, and ${sound} are only other eyes; ` +
            `${reasons.size} reasons in ${languages.join(", ")}${faults ? `; ${faults} faults` : ""}`);
process.exit(faults ? 1 : 0);
