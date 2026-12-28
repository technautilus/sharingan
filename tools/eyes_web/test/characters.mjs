// An eye that is made on the page has the character that its maker chooses: that of an eye of any pack, with its powers, in
// whatever pack it is shown. One without a character is nobody, and has nothing of the pack that is open.
//
//   node tools/eyes_web/test/characters.mjs <folder of the page>
//
// First the modules: every character of every pack is taken into another one. Then the page: a copy, the list in the
// editor, the files, and the cost sheet.
import { createHash } from "node:crypto";
import { readFileSync, readdirSync } from "node:fs";
import { createRequire } from "node:module";
import { basename, join, resolve } from "node:path";
import { openPage } from "./small_browser.mjs";

const page = resolve(process.argv[2]), require = createRequire(import.meta.url);
const Own = global.Own = require(join(page, "own.js")), PackFile = require(join(page, "packfile.js"));
let faults = 0;
const need = (kept, what) => { if (!kept && ++faults < 40) console.log(what); };

const PACKS = readdirSync(page).filter((file) => /^pack_\w+\.js$/.test(file)).map((file) => basename(file, ".js").slice(5)), engines = {};
for (const pack of PACKS) engines[pack] = await require(join(page, `pack_${pack}.js`))();
const order = (pack) => engines[pack].UTF8ToString(engines[pack]._pack_order()).split(/, */);
const everybody = PACKS.flatMap((pack) => order(pack).map((eye) => ({ pack, eye })));
const told = (character) => Own.told(engines[character.pack], character), packed = (character) => Own.packed(engines[character.pack], character);
const fresh = (engine) => (engine._file_hide(), Own.forget(engine));
const takes = (engine, character) => Own.met(engine, character) || Own.take(engine, character, packed(character));
// The place of an eye that was made with this character, beside the same eyes as the one at `order` of the pack.
const make = (engine, eye, at = -1) => (Own.give(engine, eye), engine._own_order(at), engine._own_place());
// What is seen of an eye that is tapped, shaken hard and touched, after it has opened out of the one beside it.
function lives(engine, place, from = 130) {
  const all = createHash("sha256");
  let now = 0;
  engine._eye_open(place, 7);
  for (let i = 0; i < 700; ++i) {
    // The finger is reported for every picture, or a tap is no tap.
    if (i > 420 && i < 478) engine._eye_touch(1, 233 + (i - 420) * 2, 150, now);
    else engine._eye_touch(i >= 150 && i < 154 ? 1 : 0, 233, 233, now);
    if (i === 260) engine._eye_shake(0.9);
    engine._eye_draw(0.017), now += 17;
    if (i > from && i % 12 === 0) all.update(engine.HEAPU8.subarray(engine._eye_picture(), engine._eye_picture() + 2 * engine._eye_size() ** 2));
  }
  return all.digest("hex");
}
const names = (list) => list.map(({ effect }) => effect).sort().join();

// ------------------------------------------------------ The modules --------------------------------------------------

// The events and their answers are the same in every module, and each row of a character is one of them.
const events = PACKS.map((pack) => engines[pack].UTF8ToString(engines[pack]._character_events()));
need(new Set(events).size === 1, "two modules know other events");
const Events = JSON.parse(events[0]), may = (on) => Events.find((one) => one.on === on)?.answers.map(({ does }) => does) ?? [];
need(Events.length === 8 && Events[1].on === "Tap" && Events[1].nobody === "Look", `the events are ${Events.map(({ on }) => on)}`);
for (const { on, nobody, answers } of Events) need(may(on).includes(nobody) && answers.every(({ needs }) => ["nothing", "effects", "sign"].includes(needs)), `nobody cannot do ${nobody} at ${on}`);
for (const character of everybody)
  for (const { on, does } of told(character).events) need(may(on).includes(does), `${character.eye} does ${does} at ${on}, and that is no answer`);

// In its own pack a copy has the powers of the eye that it was copied from, and lives as that one, picture for picture:
// each different character once.
let compared = 0;
for (const pack of PACKS) {
  const engine = engines[pack], seen = new Set();
  for (const [place, eye] of order(pack).entries()) {
    const character = { pack, eye }, says = told(character);
    if (seen.has(says.file)) continue;
    seen.add(says.file), fresh(engine);
    const copy = { ...Own.from(engine, eye, "Copy", place), character };
    need(takes(engine, character), `${pack}: the character of ${eye} is not taken in its own pack`);
    const at = make(engine, copy, place);
    need(Own.powers(engine, at).join() === Own.powers(engine, place).join(), `${pack}: a copy of ${eye} has the powers ${Own.powers(engine, at)}, and ${eye} has ${Own.powers(engine, place)}`);
    // A copy comes with a quiet change, so the change with which the other one comes is given to it here.
    const beside = (place + order(pack).length - 1) % order(pack).length, met = JSON.parse(engine.UTF8ToString(engine._change_met(beside, place)));
    if (seen.size > 6 || !Own.changes(engine).some(({ name }) => name === met.name)) continue;
    const change = { like: met.name, ...Object.fromEntries(["pace", "turn", "bounce", "flare", "dark"].map((number) => [number, met[number]])) };
    // Eternal joins the very shapes of the other eye, and those of a copy are rounded: it is looked at when it has opened.
    const from = met.name === "Eternal" ? 160 : 130;
    // The lengths of a drawing have 150 units from the middle to the rim, and an eye of the page has three digits: one of the
    // two is what the drawing says.
    const exact = (value) => Own.round(value * 150, 2) / 150, whole = lives(engine, place, from);
    const drawn = (one) => ({ ...one, pupil: exact(one.pupil), core: one.core.map(exact), rings: one.rings.map(([at, wide, strength]) => [exact(at), exact(wide), strength]) });
    // It opens out of the eye before it in the table of the engine: a copy of the one that stands there in the pack.
    const alike = (as, asBeside) => {
      fresh(engine), takes(engine, character);
      const other = { ...asBeside(Own.from(engine, order(pack)[beside], "Beside", beside)), character: { pack, eye: order(pack)[beside] } };
      takes(engine, other.character), make(engine, other, beside);
      return lives(engine, make(engine, as({ ...copy, change }), place), from) === whole;
    };
    const asItIs = (one) => one;
    need([asItIs, drawn].some((as) => alike(as, asItIs) || alike(as, drawn)), `${pack}: a copy of ${eye} lives otherwise than ${eye}`), ++compared;
  }
  need(seen.size > 0, `${pack} has no characters`), fresh(engine);
}
need(compared >= PACKS.length, `only ${compared} copies were looked at`);
// In every other pack it has the same powers, and does the same under a finger. A power that asks for something that the
// eye has not is left out, and that is so in its own pack too.
for (const [i, character] of everybody.entries()) {
  const home = engines[character.pack], pack = PACKS[(PACKS.indexOf(character.pack) + 1 + i % (PACKS.length - 1)) % PACKS.length], there = engines[pack];
  const says = told(character), plain = (engine) => ({ ...Own.from(engine, "example", "Made"), kind: "", tags: [], character });
  const does = [home, there].map((engine) => {
    fresh(engine), need(takes(engine, character), `${pack}: the character of ${character.pack}/${character.eye} is not taken`);
    const at = make(engine, plain(engine));
    engine._eye_open(at, 7);
    return [Own.powers(engine, at).sort().join(), engine._eye_on_finger(), engine._eye_could_turn()].join(" ");
  });
  need(does[0] === does[1], `${character.pack}/${character.eye} is "${does[0]}" at home, and "${does[1]}" in ${pack}`);
  need(says.effects.length && says.effects.every(({ effect }) => says.builds.includes(effect)), `${character.pack}/${character.eye} names an effect that its pack does not build`);
  fresh(home), fresh(there);
}
// Nobody: no power, and the same in every pack of the same size but for its look. The packs give it nothing.
for (const pack of PACKS) {
  const engine = engines[pack], at = make(engine, Own.from(engine, "itachi", "Nobody"));
  engine._eye_open(at, 7);
  need(!Own.powers(engine, at).length && !engine._eye_could_turn(), `${pack}: an eye without a character has ${Own.powers(engine, at)} there, or turns`);
}
// The room for powers is not endless. What finds none is not taken, and after forgetting there is room again.
{
  const engine = engines[PACKS[0]];
  fresh(engine);
  const refused = everybody.filter((character) => !takes(engine, character));
  need(refused.length > 0 && refused.length < everybody.length, `${refused.length} of ${everybody.length} characters find no room: this test needs some`);
  fresh(engine), need(!refused.length || takes(engine, refused[0]), "after forgetting there is no room");
  const broken = packed(everybody[0]);
  broken[60] ^= 1;
  need(!Own.take(engine, { pack: "broken", eye: "one" }, broken) && !Own.met(engine, { pack: "broken", eye: "one" }), "a character with a broken byte is taken");
  fresh(engine);
}
// Eyes with several characters in the file of a pack: opened again each lives as it was seen, without the page's help.
{
  const pack = PACKS[0], engine = engines[pack], some = [everybody.at(-1), null, everybody[0], everybody.at(-1), everybody[Math.floor(everybody.length / 2)]];
  fresh(engine);
  const eyes = some.map((character, i) => ({ ...Own.from(engine, "itachi", `Eye ${i}`), character }));
  need(some.every((character) => takes(engine, character)), "five characters find no room");
  const { file, bytes } = PackFile.write(engine, eyes, {}, 0, { licence: "", drawings: {} });
  need(!file.fault && file.characters === new Set(some.map((one) => one && one.pack + one.eye)).size, `five eyes with four characters give a file with ${JSON.stringify(file.fault ?? file.characters)}`);
  const all = new Set(some.filter(Boolean).flatMap((one) => [...told(one).effects, ...told(one).gestures].map(({ effect }) => effect)));
  need(file.effects === all.size, `the file has ${file.effects} powers, and its characters name ${[...all]}`);
  const seen = eyes.map((eye) => [Own.powers(engine, make(engine, eye)).length]);
  PackFile.read(engine, bytes), engine._file_show();
  eyes.forEach((_, i) => need(Own.powers(engine, i).length === seen[i][0], `eye ${i} has the powers ${Own.powers(engine, i)} in the file, and ${seen[i][0]} on the page`));
  fresh(engine);
  const alone = PackFile.write(engine, [eyes[1]], {}, 0, { licence: "", drawings: {} });
  need(!alone.file.fault && !alone.file.effects, `an eye that is nobody has ${JSON.stringify(alone.file.fault ?? alone.file.effects)} powers in its file`);
}
// Some characters name a change of their own. In a compiled pack it would stand before the one that the maker has chosen: so
// the editor writes such a character as a file without it.
for (const character of everybody) {
  const says = told(character), eye = { ...Own.from(engines[character.pack], character.eye, "Goes", 0), character };
  const file = Own.character(engines[character.pack], eye, "goes", says), text = Own.pack(engines[character.pack], eye, "goes", says);
  need(!says.goes || (file && !file.includes(" Changes[]") && text.includes("\n#define EYES_CHARACTER goes\n")), `${character.pack}/${character.eye}: its own change stands before that of the maker`);
}
need(everybody.some((character) => told(character).goes), "no character names a change: this test needs one");
// What stands in the file of an eye.
{
  const engine = engines[PACKS[0]], character = everybody.at(-1), eye = { ...Own.from(engine, "itachi", "Saved"), character }, text = Own.save(eye);
  need(JSON.stringify(Own.read(engine, text).character) === JSON.stringify(character), "an eye loses its character by saving and opening it");
  need(Own.read(engine, Own.save({ ...eye, character: null })).character === null, "an eye that is nobody gets a character by saving it");
  for (const version of [1, 2]) need(Own.read(engine, JSON.stringify({ ...JSON.parse(text), version })).character === null, `a file of version ${version} has a character`);
  for (const wrong of [undefined, {}, "itachi", [], 3, { pack: "../x", eye: "itachi" }, { pack: "uchiha" }]) {
    let why = "";
    try { Own.read(engine, JSON.stringify({ ...JSON.parse(text), character: wrong })); } catch (error) { why = error.words?.[0]; }
    need(why === "noCharacter", `the character ${JSON.stringify(wrong)} gives "${why}"`);
  }
}

// ------------------------------------------------------- The page ----------------------------------------------------

const { WORDS, NAMES } = new Function(`${readFileSync(join(page, "words.js"), "utf8")}
  ${readFileSync(join(page, "packs.js"), "utf8")} return { WORDS, NAMES };`)(), words = WORDS.en;
if (!["gaara", "byakugan", "kimetsu"].every((pack) => PACKS.includes(pack))) console.log("without gaara, byakugan and kimetsu the page itself is not asked");
else {
  const { get, ask, settle, pictures, workers } = openPage(page, { hash: "#gaara" });
  const eye = () => ask("shown.own"), powers = () => ask("Own.powers(engine, engine._eye_current()).join()"), like = () => get("like").textContent;
  const go = async (pack) => {
    [...get("packs").children].find((tab) => tab.dataset.pack === pack).click();
    await settle(() => ask(`pack === "${pack}" && shown && items[0].file === engine.UTF8ToString(engine._eye_name(0))`) && !get("edit").disabled), pictures(70);
  };
  const choose = async (character) => {
    get("character").value = character, get("character").send("change");
    await settle(() => ask("shown.own.character ? `${shown.own.character.pack}/${shown.own.character.eye}` : ''") === character);
    pictures(70);
  };
  const named = (file) => ask("eyeName")(file);
  await settle(() => ask("shown")), pictures(40);
  need(get("like").hidden, "the page says of an eye of a pack whose character it has");
  const before = powers(), finger = ask("engine._eye_on_finger()");
  get("edit").click(), pictures(70);
  need(powers() === before && ask("engine._eye_on_finger()") === finger, `a copy of Gaara has the powers ${powers()}, and Gaara has ${before}`);
  need(eye().character?.pack === "gaara" && get("character").value === "gaara/gaara", `the character of a copy is ${JSON.stringify(eye().character)}`);
  for (const line of ["signature", "never", "shaken"])
    need(get(`told-${line}`).textContent === NAMES.gaara.told.gaara[line].en, `the editor says of ${line}: "${get(`told-${line}`).textContent}"`);
  const offered = get("character").everything.filter(({ tag }) => tag === "option").map(({ value }) => value);
  need(offered.length === everybody.length + 1 && everybody.every(({ pack, eye }) => offered.includes(`${pack}/${eye}`)) && offered[0] === "", `the list has ${offered.length} characters, and the packs have ${everybody.length}`);

  // It keeps it in another pack.
  get("done").click(), await go("byakugan");
  need(powers() === before && like() === words.likeWhom.replace("{eye}", named("gaara")), `in another pack a copy of Gaara has the powers ${powers()}, and the page says "${like()}"`);
  // One of a third pack, which is loaded for it.
  get("edit").click(), pictures(5), await choose("kimetsu/rengoku");
  need(powers().split(",").sort().join() === names(told({ pack: "kimetsu", eye: "rengoku" }).effects),
       `with the character of Rengoku it has the powers ${powers()}`);
  need(get("told-signature").textContent === NAMES.kimetsu.told.rengoku.signature.en, "the sentences are not those of Rengoku");
  // Its files, the sheet and what is saved.
  let saved = null;
  ask("(use) => { download = use; }")((_, content) => { saved = content; });
  get("save").click();
  need(JSON.stringify(JSON.parse(saved).character) === `{"pack":"kimetsu","eye":"rengoku"}`, `the file of the eye says ${JSON.stringify(JSON.parse(saved).character)}`);
  get("request").click();
  const text = get("texts").textContent;
  need(/#define EYES_CHARACTER tanjiro\n#define EYES_CHARACTERS \(rengoku, \w+\)/.test(text) && text.includes("#define EYES_EFFECTS ") && !text.includes("inline constexpr Power"), `its pack.h says of its character: ${text.match(/.*EYES_(CHARACTER|EFFECTS).*/g)}`);
  get("files-done").click(), pictures(60);
  // The sheet of the eye before this character may have been begun, too: the last one counts.
  const likes = () => workers.at(-1)?.job?.likes?.[0]?.[1], its = Buffer.from(packed({ pack: "kimetsu", eye: "rengoku" }));
  await settle(() => likes() && Buffer.compare(Buffer.from(likes()), its) === 0);

  // Nobody.
  await choose("");
  need(!powers() && like() === words.likeNobody && get("character-told").hidden && get("character-text").textContent === words.characterNoneText,
       `without a character it has the powers ${powers()}, and the page says "${like()}"`);
  need(get("tap-does").textContent === words.tapLooks, `of a tap the page says "${get("tap-does").textContent}"`);
  get("request").click();
  need(get("texts").textContent.includes("#define EYES_CHARACTER plain\n") && !get("texts").textContent.includes("EYES_EFFECTS") && get("file-wrong").textContent === words.characterMissing, `the files of nobody say "${get("file-wrong").textContent}"`);
  get("files-done").click();

  // Opened, it has the character that its file names, also if that is one that this page does not have.
  const open = async (text) => {
    const count = ask("made.length"), said = get("wrong").textContent;
    get("file").files = [{ size: text.length, text: async () => text }], get("file").send("change");
    await settle(() => ask("made.length") > count || get("wrong").textContent !== said), pictures(70);
  };
  await open(saved);
  need(eye().character?.eye === "rengoku" && powers().includes("Glow"), `the eye that is opened has the character ${JSON.stringify(eye().character)}`);
  const count = ask("made.length");
  await open(saved.replace(`"rengoku"`, `"nobody_here"`));
  need(ask("made.length") === count && get("wrong").textContent.includes(words.noCharacter), `an eye with a character that nobody has: "${get("wrong").textContent}"`);
}
console.log(faults ? `${faults} faults` : `${everybody.length} characters of ${PACKS.length} packs: an eye keeps its own in every pack, in its files and in the list of the editor`);
process.exit(faults ? 1 : 0);
