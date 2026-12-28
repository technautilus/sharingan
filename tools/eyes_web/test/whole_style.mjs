// An eye that is made on the page has all of its style itself: it looks the same in every pack that has room for its iris, and
// so it is written into files. One that an older page has kept gets the rest from the pack in which it was made.
//
//   node tools/eyes_web/test/whole_style.mjs <folder of the page>
import { readdirSync } from "node:fs";
import { createRequire } from "node:module";
import { basename, join, resolve } from "node:path";
import { openPage } from "./small_browser.mjs";

const page = resolve(process.argv[2]), require = createRequire(import.meta.url);
const Own = global.Own = require(join(page, "own.js")), PackFile = require(join(page, "packfile.js"));
const PACKS = readdirSync(page).filter((file) => /^pack_\w+\.js$/.test(file)).map((file) => basename(file, ".js").slice(5)), engines = {};
for (const pack of PACKS) engines[pack] = await require(join(page, `pack_${pack}.js`))();

let faults = 0;
const need = (kept, what) => { if (!kept) console.log(what), ++faults; };
const Bytes = 466 * 466 * 4, sizeOf = (pack) => Own.table(engines[pack]).pack.iris_size;
const plain = (pack, place = 0) => {
  const engine = engines[pack];
  return { ...Own.from(engine, engine.UTF8ToString(engine._eye_name(place)), "Own", place), kind: "", tags: [] };  // The words of a pack are its own.
};
// The eye with its lids at rest.
const rest = Own.table(engines[PACKS[0]]).fields.find(({ name }) => name === "rest_upper").number;
function seen(engine, eye) {
  Own.give(engine, eye);
  const at = engine._own_posed(rest);
  return engine.HEAPU8.slice(at, at + Bytes);
}
const unlike = (one, other) => one.reduce((count, value, i) => count + (Math.abs(value - other[i]) > 24), 0);

// Every eye that wears another style than one before it, in every other pack.
let compared = 0;
for (const home of PACKS) {
  const engine = engines[home], styles = new Set();
  for (let place = 0; place < engine._eye_count(); ++place) {
    const eye = plain(home, place), style = JSON.stringify(eye.style);
    if (styles.has(style)) continue;
    styles.add(style);
    need(Object.keys(eye.style).length === Own.table(engine).fields.length, `${home}: an eye has only ${Object.keys(eye.style).length} numbers of its style`);
    engine._eye_open(place, 1);
    const as = seen(engine, eye);
    for (const pack of PACKS) {
      if (pack === home || !Own.fits(engines[pack], eye)) continue;
      const other = unlike(as, seen(engines[pack], eye));
      // An iris that is smaller than that of the pack has other edges: the tables of the pattern have the size of the pack.
      need(other <= (sizeOf(pack) === sizeOf(home) && sizeOf(home) === eye.style.iris_size ? 0 : Bytes / 300), `${home}: eye ${place} looks otherwise in ${pack}: ${other} values`);
      ++compared;
    }
  }
}
need(compared > 20, `only ${compared} eyes were looked at in another pack`);

// An eye whose iris is too large for the open pack: the files that the page writes are for a pack with its style.
{
  const [small, large] = [Math.min, Math.max].map((which) => PACKS.find((pack) => sizeOf(pack) === which(...PACKS.map(sizeOf)))), engine = engines[small];
  const eye = plain(large), beside = plain(small);
  need(!Own.fits(engine, eye) && !Own.wrong(engine, eye, true, true), `an eye of ${large} fits into ${small}, or cannot have a pack of its own`);
  const text = Own.pack(engine, eye, "mine", null);
  need(text.includes("#define EYES_STYLE mine\n") && !text.includes("EYES_STYLES"), "its pack has another style than that of the eye");
  need(Own.style(engine, eye, "mine").includes(`IrisSize = ${eye.style.iris_size}f`), "its style does not say how large its iris is");
  const file = (eyes) => PackFile.write(engine, eyes, { title: "Large" }, 0, { licence: "", drawings: {} });
  const { bytes, file: { fault } } = file([eye]);
  need(!fault, `the pack file of a large eye is refused: ${JSON.stringify(fault)}`);
  PackFile.read(engine, bytes), engine._file_show(), Own.forget(engine);
  need(Own.table(engine).pack.iris_size === eye.style.iris_size, `its pack file has an iris of ${Own.table(engine).pack.iris_size}`);
  engine._file_hide(), Own.forget(engine);
  // Beside one of the open pack, which is too small then: the reason is said.
  need(!!file([beside, eye]).file.fault === !(sizeOf(small) >= 0.6 * eye.style.iris_size - 0.0005), "a small eye and a large one are taken together, or refused, against the rule");
}

// The browser has eyes of version 4, each made in another pack than the one that opens.
if (["gaara", "uchiha"].every((pack) => PACKS.includes(pack))) {
  const old = (pack, name) => ({ ...JSON.parse(Own.save({ ...plain(pack), name })), version: 4, pack, style: { white: "#f8f0e8" } });
  const kept = [old("gaara", "First"), old("uchiha", "Second"), { ...old("gaara", "Third"), pack: "no_such_pack" }];
  const { ask, settle, pictures } = openPage(page, { hash: "#uchiha", kept: { "irisling.eyes.trial": JSON.stringify(kept) } });
  await settle(() => ask("shown && made.length === 3")), pictures(5);
  const style = (name) => ask(`JSON.stringify(made.find((one) => one.name === "${name}").style)`), as = (pack) => JSON.stringify({ ...Own.table(engines[pack]).pack, white: "#f8f0e8" });
  need(style("First") === as("gaara"), "an old eye of the pack gaara has the lids of the pack that is open");
  need(style("Second") === as("uchiha"), "an old eye of the open pack is another one");
  need(style("Third") === as("uchiha"), "an old eye of a pack that is not there has not the rest of the open pack");
  need(ask("items.filter(({ own }) => own).length") === 3 && ask("items.includes(shown)"), "the row does not show the old eyes");
  need(ask(`JSON.parse(localStorage.getItem("irisling.eyes.trial")).every(({ version }) => version === 5)`), "the old eyes are kept as they were");
}
console.log(faults ? `${faults} faults` : `${compared} times an eye was looked at in another pack: it looks the same there`);
process.exit(faults ? 1 : 0);
