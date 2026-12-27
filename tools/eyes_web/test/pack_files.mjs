// The file of a pack in the page: the ten good ones are read and written, and a broken one is refused in every language.
//
//   node tools/eyes_web/test/pack_files.mjs <folder of the page>
//
// A file that a visitor opens may come from anybody. Here the good files get random bytes and lose their ends, as they
// are and with a checksum that is right again. Each has to be refused, or to be a pack that the writer writes back byte
// for byte. Behind a file lie zeros, then ones, then what was cut off, and it must not matter: nothing beyond its end is read.
import { readFileSync } from "node:fs";
import { createRequire } from "node:module";
import { dirname, join, resolve } from "node:path";
import { fileURLToPath } from "node:url";
import { crc32 } from "node:zlib";
import { openPage } from "./small_browser.mjs";

const page = resolve(process.argv[2]), require = createRequire(import.meta.url);
const root = resolve(dirname(fileURLToPath(import.meta.url)), "../../..");
const { WORDS, NAMES, PACKS, CREDITS } = new Function(`${readFileSync(join(page, "words.js"), "utf8")}
  ${readFileSync(join(page, "packs.js"), "utf8")} return { WORDS, NAMES, PACKS, CREDITS };`)();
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
  const elsewhere = PACKS.find((other) => NAMES[other].iris !== NAMES[pack].iris);
  if (elsewhere) need(NAMES[PackFile.home(NAMES, elsewhere, file)].iris === NAMES[pack].iris, `${pack}/pack.bin finds no pack from ${elsewhere}`);
}
need(PackFile.home(NAMES, PACKS[0], { iris: 0.5 }) === undefined, "an iris that no pack has finds one");

// ------------------------------------------------- The broken files ----------------------------------------------

// Every reason of the engine has its words: those of its list, and those that are not in one of its tables.
const reasons = new Set(JSON.parse(engines[PACKS[0]].UTF8ToString(engines[PACKS[0]]._file_reasons())));
need(reasons.size > 25, `the engine gives only ${reasons.size} reasons`);
for (const file of ["check.h", "fields.h"]) {
  const code = readFileSync(join(root, "main/apps/app_eyes/engine/pack", file), "utf8").replace(/^\s*(\/\/|\*).*$/gm, "");
  for (const [, texts] of code.matchAll(/(?:\brule\s*=|\breturn|\?|Wrong::\w+,)\s*((?:"[^"]*"\s*)+)/g))
    reasons.add([...texts.matchAll(/"([^"]*)"/g)].map(([, text]) => text).join(""));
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
const seal = (bytes) => {
  if (bytes.length < 24) return bytes;
  const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.length);
  view.setUint32(8, bytes.length, true), view.setUint32(12, crc32(bytes.subarray(24)), true);
  return bytes;
};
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
  const eyes = Own.shelf(engine).map((file, i) => ({ ...Own.from(engine, file, "写".repeat(i % 3 * 20) + "👁\u0000 \"<b>", -1), pack }));
  const wide = Own.table(engine).fields.find(({ name }) => name === "shadow_light");
  Own.restyle(engine, eyes[1], [[wide.name, 0.5]]), Own.restyle(engine, eyes[4], [[wide.name, 0.5]]), Own.restyle(engine, eyes[5], [[wide.name, 0.6]]);
  const about = { title: "<img src=x onerror=alert(1)>", author: "a\u0000b", licence: "MIT OR Apache-2.0", noName: "none" };
  const { file, bytes } = PackFile.write(engine, eyes, about, 3, CREDITS);
  need(!file.fault, `the page writes a file that is refused: ${JSON.stringify(file.fault)}`);
  if (!file.fault) {
    need(engine._file_again() && JSON.stringify(PackFile.read(engine, bytes)) === JSON.stringify(file), "the file is not what the page has said of it");
    need(file.title === about.title && file.author === "a b", "the title and the author are not in the file");
    need(file.licence === `(MIT OR Apache-2.0) AND ${CREDITS.licence}`, `the licence has become "${file.licence}"`);
    need(file.first === 3 && file.eyes.length === eyes.length && new Set(file.eyes.map(({ id }) => id)).size === eyes.length, "the eyes are not all there");
    need(file.looks === 3 && file.eyes[1].look === 1 && file.eyes[4].look === 1 && file.eyes[5].look === 2 && file.eyes[0].look === 0, "the shapes of the eyes are not each there once");
    for (const drawing in CREDITS.drawings) {
      const { id } = file.eyes[eyes.findIndex((eye) => eye.shapes.some(({ from }) => from === drawing))];
      for (const line of CREDITS.drawings[drawing]) need(file.credits.split("\n").some((one) => one.includes(id) && one.endsWith(line)), `the credits do not say that ${id} is ${line}`);
    }
  }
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

// ------------------------------------------------------ In the page --------------------------------------------------

// Nothing on the page is ever made of HTML, so no text of a file can be.
for (const file of ["own.js", "packfile.js", "page.js", "editor.js", "visitor.js", "language.js"])
  need(!/innerHTML|outerHTML|insertAdjacentHTML|document\.write|DOMParser|createContextualFragment|\beval\(/.test(readFileSync(join(page, file), "utf8")), `${file} makes something of HTML`);

for (const language of languages) {
  const { get, ask, settle, pictures, location } = openPage(page, { search: `?lang=${language}`, hash: `#${PACKS[0]}` });
  await settle(() => ask("shown"));
  const fill = (text, values) => text.replace(/\{(\w+)\}/g, (_, name) => values[name]);
  const words = WORDS[language], panel = get("visitor");
  const open = async (bytes, more = {}) => {
    panel.hidden = true;
    get("pack-file").files = [{ size: bytes.length, arrayBuffer: async () => bytes.slice().buffer, ...more }];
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
  if (other !== PACKS[0]) need(get("visitor-lines").textContent.includes(words.packs[ask("pack")] ?? "\"" + ask("pack")[0].toUpperCase()), `${language}: the page does not say that it has gone to another pack`);
  need(get("visitor-title").textContent && !get("visitor-wrong").textContent, `${language}: ${other}/pack.bin has no title`);
  const eye = global.Own.from(engines[other], global.Own.shelf(engines[other])[0], "<i>", -1), evil = "<img src=x onerror=alert(1)>";
  await open(PackFile.write(engines[other], [eye], { title: evil, author: evil }, 0, CREDITS).bytes);
  need(get("visitor-title").textContent === evil && get("visitor-lines").textContent.includes(evil) && !panel.everything.some((one) => one.tag === "img"), `${language}: a title is not shown as text`);
  get("visitor-close").click();
  need(panel.hidden, `${language}: the panel does not close`);

  // Their own eye is saved, and the page opens the file.
  let saved = null;
  ask("(use) => { download = use; }")((name, bytes) => { saved = { name, bytes }; });
  pictures(70), get("edit").click(), pictures(70), get("save-pack").click();
  need(get("saving").open && get("save-all").parentElement.hidden, `${language}: one eye is offered as many`);
  get("save-title").value = "Mine", get("save-file").click();
  need(saved?.name === "mine.bin", `${language}: the file is called ${saved?.name}, and the page says "${get("save-wrong").textContent}"`);
  if (saved) {
    await open(saved.bytes);
    need(get("visitor-title").textContent === "Mine" && !get("visitor-wrong").textContent, `${language}: the page refuses its own file: "${get("visitor-wrong").textContent}"`);
  }
  need(location.hash.startsWith(`#${ask("pack")}`), `${language}: the address names another pack`);
}

console.log(`${PACKS.length} pack files read and written, ${tried} broken ones tried: ${heard.size} reasons, and ${sound} are only other eyes; ` +
            `${reasons.size} reasons in ${languages.join(", ")}${faults ? `; ${faults} faults` : ""}`);
process.exit(faults ? 1 : 0);
