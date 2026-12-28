// How an eye that is made on the page behaves: what a tap does, how it takes being shaken, and how it blinks and looks about.
//
//   node tools/eyes_web/test/behaviour.mjs <folder of the page>
//
// First the modules: what is said of an eye is what its life does, it goes with the eye into its file and into the file of a
// pack, and what a build would refuse is refused. Then the page: the controls, and the steps back and on.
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
const { WORDS, NAMES } = new Function(`${readFileSync(join(page, "words.js"), "utf8")}
  ${readFileSync(join(page, "packs.js"), "utf8")} return { WORDS, NAMES };`)(), words = WORDS.en;
const take = (engine, eye) => Own.guestsOf(eye).every((one) => Own.met(engine, one) || Own.take(engine, one, Own.packed(engines[one.pack], one)));
const fresh = (engine) => (engine._file_hide(), Own.forget(engine));
const make = (engine, eye) => (need(take(engine, eye), "there is no room for its powers"), Own.give(engine, eye), engine._own_place());
// What is seen of an eye that is tapped, and shaken hard afterwards.
function lives(engine, place) {
  const all = createHash("sha256");
  let now = 0;
  engine._eye_open(place, 7);
  for (let i = 0; i < 900; ++i) {
    engine._eye_touch(i >= 300 && i < 304 ? 1 : 0, 233, 233, now);  // For every picture, or it is no tap.
    if (i === 560 || i === 660) engine._eye_shake(i === 560 ? 3 : 0);
    engine._eye_draw(0.017), now += 17;
    if (i > 200 && i % 9 === 0) all.update(engine.HEAPU8.subarray(engine._eye_picture(), engine._eye_picture() + 2 * engine._eye_size() ** 2));
  }
  return all.digest("hex");
}

// ------------------------------------------------------ The modules --------------------------------------------------

const engine = engines[PACKS[0]], home = PACKS.includes("kimetsu") ? "kimetsu" : PACKS[0];
const somebody = { pack: home, eye: engines[home].UTF8ToString(engines[home]._pack_order()).split(/, */)[0] };
const eyeLike = (character, behaves = {}) => ({ ...Own.from(engine, "itachi", "Made"), character, behaves });

// Every power of every pack can be what a tap shows, also in a pack that has not got it. A copy of the page's list is what
// the modules say of themselves.
let shown = 0;
for (const pack of PACKS) {
  const all = engines[pack].UTF8ToString(engines[pack]._pack_powers()).split(/, */);
  need(all.join() === NAMES[pack].powers.join(), `the page says that ${pack} has the powers ${NAMES[pack].powers}, and it has ${all}`);
  for (const effect of all) {
    const there = engines[PACKS[(PACKS.indexOf(pack) + 1) % PACKS.length]];
    fresh(there);
    const eye = { ...Own.from(there, "itachi", "Made"), behaves: { tap: { pack, effect } } }, powers = Own.powers(there, make(there, eye));
    need(powers.length <= 1, `a tap that shows ${effect} shows ${powers}`), shown += powers.length;
  }
  fresh(engine);
}
need(shown > 25, `only ${shown} powers can be shown by an eye with a white and shapes`);
{
  const eye = eyeLike(somebody, { tap: "look" });
  need(!Own.powers(engine, make(engine, eye)).length, "an eye that only looks has a power");
  need(Own.powers(engine, make(engine, eyeLike(somebody))).length > 0, `${somebody.eye} has no power: this test needs one`);
}

// The numbers of a slider are those of its life.
for (const character of [null, somebody]) {
  const plain = eyeLike(character);
  make(engine, plain);
  const usual = Own.day(engine, plain);
  need(usual.blinks > 0 && usual.asides >= 0, `in ten minutes it blinks ${usual.blinks} times`);
  const changed = (numbers) => { const eye = eyeLike(character), says = Own.behave(engine, eye, numbers); need(!says, `${JSON.stringify(numbers)} is refused: ${says}`); return Own.day(engine, eye); };
  const { blinks } = changed({ blink_every: 5, blink_spread: 1 });
  need(Math.abs(blinks - 120) < 15, `an eye that blinks every 5 seconds does it ${blinks} times in ten minutes`);
  need(changed({ blink_every: 0, blink_of: 0, blink_ends: 0 }).blinks <= 2, "an eye that never blinks does it");
  need(changed({ glance_of: 0, away_of: 0, away_most: 0 }).asides < changed({ glance_of: 60, away_of: 0, away_most: 0 }).asides, "an eye that glances more often does not");
}
// What is as the character says is not kept, and what breaks a rule changes nothing.
{
  const eye = eyeLike(somebody);
  make(engine, eye);
  const has = Own.habits(engine, eye), weak = Own.answer(engine, eye, "weak");
  need(Own.behave(engine, eye, { droop: 0.3, weak: "Rocked" }) === "" && eye.behaves.numbers.droop === 0.3 && eye.behaves.weak === "Rocked", `two answers give ${JSON.stringify(eye.behaves)}`);
  need(Own.habits(engine, eye).droop === 0.3 && Own.answer(engine, eye, "weak") === "Rocked", "the engine has other numbers");
  Own.behave(engine, eye, { droop: has.droop, weak });
  need(JSON.stringify(eye.behaves) === "{}", `as its character it keeps ${JSON.stringify(eye.behaves)}`);
  const says = Own.behave(engine, eye, { hold_from: 0, hold_to: 0 });
  need(says && JSON.stringify(eye.behaves) === "{}", `an eye that rests for no time is taken, and says "${says}"`);
  for (const language in WORDS) need(WORDS[language].reasons[says], `${language}: there are no words for "${says}"`);
  need(Own.behave(engine, eye, { hard: "KnockedOut" }) === "" && Own.habits(engine, eye).knock_out > 0, "one who is knocked out has no sign for it");
}
// A power that lives of a smile brings along how far the eye smiles, and takes it away again.
{
  const smiles = PACKS.flatMap((pack) => NAMES[pack].powers.map((effect) => ({ pack, effect }))).filter((tap) => {
    const eye = eyeLike(null);
    Own.taps(engine, eye, tap, engines[tap.pack]);
    const kept = JSON.stringify(Own.read(engine, Own.save(eye)).behaves) === JSON.stringify(eye.behaves), { numbers } = eye.behaves;
    need(kept, `the file of an eye with ${tap.effect} says something else than the eye`);
    Own.taps(engine, eye, undefined);
    need(JSON.stringify(eye.behaves) === "{}", `after ${tap.effect} there is still ${JSON.stringify(eye.behaves)}`);
    return numbers;
  });
  need(smiles.length > 4, `only ${smiles.length} powers bring a face`);
}
// Files. An eye keeps it there, and in the file of a pack it lives as on the page, picture for picture.
{
  const eye = eyeLike(somebody), nobody = eyeLike(null), tap = { pack: PACKS.find((pack) => pack !== PACKS[0] && NAMES[pack].powers.includes("Glow")), effect: "Glow" };
  fresh(engine), make(engine, eye), Own.taps(engine, eye, tap, engines[tap.pack]);
  need(Own.behave(engine, eye, { weak: "Fight", hard: "Dizzy", after_hard: "Sleep", blink_every: 3, blink_spread: 1, droop: 0.2 }) === "", "the eye for the files is refused");
  Own.behave(engine, nobody, { hard: "Shut", glance_of: 50 }), Own.taps(engine, nobody, "look");
  const eyes = [eye, nobody, { ...eye, behaves: { ...eye.behaves, tap: "look" } }, eyeLike(somebody)];
  eyes.forEach((one, i) => { one.name = `Eye ${i}`; });
  for (const one of eyes) need(JSON.stringify(Own.read(engine, Own.save(one)).behaves) === JSON.stringify(one.behaves), `an eye loses how it behaves by saving it: ${JSON.stringify(one.behaves)}`);
  need(eyes.every((one) => take(engine, one)), "there is no room for the powers of four eyes");
  const seen = eyes.map((one) => lives(engine, make(engine, one)));
  // The tap is felt: with nothing to show the eye is another one.
  need(new Set(seen).size === eyes.length, `two eyes that behave otherwise are the same: ${seen.map((one) => one.slice(0, 4))}`);
  const { file, bytes } = PackFile.write(engine, eyes, {}, 0, { licence: "", drawings: {} });
  need(!file.fault && file.characters === eyes.length, `four eyes that behave otherwise give a file with ${JSON.stringify(file.fault ?? file.characters)}`);
  PackFile.read(engine, bytes), engine._file_show();
  eyes.forEach((_, i) => need(lives(engine, i) === seen[i], `eye ${i} lives otherwise in the file of a pack`));
  // An eye of a file can be changed in its place there.
  Own.forget(engine);  // The shelf has the eyes of the file now.
  const changed = { ...Own.from(engine, "file/eye_1", "Eye 1", 1), place: 1 };
  need(Own.behave(engine, changed, { hard: "Fight" }) === "" && Own.answer(engine, changed, "hard") === "Fight" && Own.habits(engine, changed).glance_of === 50, `an eye of a file has the numbers of somebody else: ${JSON.stringify(changed.behaves)}`);
  fresh(engine);

  // The files for a pull request. The character is one of its own then, and says all of it.
  const like = Own.told(engines[home], somebody), text = Own.character(engine, eye, "made", like), pack = Own.pack(engine, eye, "made", like);
  for (const line of ["{On::ShakeLight, Does::Fight},", "{On::ShakeHard, Does::Dizzy},", "{On::AfterShakeHard, Does::Sleep},", "BlinkEvery = 3.0f;", "Droop = 0.2f;", `{On::Tap, Does::Power, {{"${tap.effect}"}}},`])
    need(text.includes(line), `characters/made.h does not say "${line}"`);
  need(pack.includes("#define EYES_CHARACTER made\n") && pack.includes(`#define EYES_EFFECTS ${[...new Set([tap.effect, ...like.gestures.map(({ effect }) => effect)])].join(", ")}\n`), `pack.h says ${pack.match(/#define EYES_(CHARACTER|EFFECTS).*/g)}`);
  const none = Own.character(engine, nobody, "made", null);
  need(none.includes("It began as plain.h") && none.includes("GlanceOf = 50;") && !none.includes("Does::Power"), "the character of nobody is not written");

  // An eye of a day before the table of the events calls one answer in another way.
  need(Own.read(engine, Own.save({ ...eye, behaves: { hard: "AsWeak" } })).behaves.hard === "AsLight", "a file with the old name of an answer is not read");
  const saved = JSON.parse(Own.save(eye)), why = (behaves) => { try { Own.read(engine, JSON.stringify({ ...saved, behaves })); } catch (error) { return error.words?.[0]; } return ""; };
  for (const [wrong, key] of [[undefined, "noBehaves"], [[], "noBehaves"], [{ weak: "Fly" }, "noBehaves"], [{ weak: "toString" }, "noBehaves"], [{ weak: "AsLight" }, "noBehaves"], [{ numbers: 3 }, "noBehaves"], [{ tap: "nothing" }, "noPower"],
                              [{ tap: { pack: "../x", effect: "Glow" } }, "noPower"], [{ numbers: { droop: 9 } }, "habitValue"], [{ numbers: { turns: 1 } }, "habitValue"], [{ numbers: { on_shake: 1 } }, "habitValue"],
                              [{ numbers: { glance_of: 1.5 } }, "habitValue"], [{ numbers: { height: 1 } }, "habitValue"], [{ numbers: { droop: null } }, "habitValue"]])
    need(why(wrong) === key, `a file that says ${JSON.stringify(wrong)} gives "${why(wrong)}"`);
  need(JSON.stringify(Own.read(engine, JSON.stringify({ ...saved, version: 3 })).behaves) === "{}", "a file of version 3 says how its eye behaves");
  // Each number is in its range here, and together they would stop its life: the eye has those of its character then.
  const stopped = Own.read(engine, JSON.stringify({ ...saved, character: null, behaves: { numbers: { hold_from: 0, hold_to: 0 } } }));
  need(Own.day(engine, stopped).blinks > 0, "a file can stop the life of an eye"), lives(engine, make(engine, stopped));
}

// ------------------------------------------------------- The page ----------------------------------------------------

if (!["gaara", "kimetsu"].every((pack) => PACKS.includes(pack))) console.log("without gaara and kimetsu the page itself is not asked");
else {
  const { get, ask, settle, pictures, workers } = openPage(page, { hash: "#gaara" });
  const eye = () => ask("shown.own"), powers = () => ask("Own.powers(engine, engine._eye_current()).join()"), pause = () => pictures(70);
  const choose = async (id, value, done) => { get(id).value = value, get(id).send("change"), await settle(done), pause(); };
  const sliders = () => get("acts-sliders").children.map((label) => ({ name: label.children[0].textContent, input: label.children[1], says: label.children[2].textContent }));
  const move = (name, value) => { const { input } = sliders().find((one) => one.name === name); input.value = value, input.send("input"), input.send("change"), pause(); };
  await settle(() => ask("shown")), pictures(40), get("edit").click(), pause();
  need(get("on-tap").value === "" && get("step-back").disabled && get("acts-off").hidden, "a new copy behaves otherwise than its character");
  need(["weak", "after", "hard", "after-hard"].every((line) => get(`on-${line}`).value), "a list for the shaking has nothing chosen");
  need(sliders().length === 6 && sliders().every(({ says }) => /\d|never/.test(says)), `the sliders say ${sliders().map(({ says }) => says)}`);
  const offered = get("on-tap").everything.filter(({ tag }) => tag === "option").map(({ value }) => value);
  need(new Set(offered).size === offered.length && PACKS.every((pack) => NAMES[pack].powers.every((effect) => offered.includes(effect))), "the list of powers lacks one, or has one twice");
  for (const language in WORDS) for (const effect of offered.slice(2)) need(WORDS[language].powers[effect]?.length === 2 && WORDS[language].powers[effect].every(Boolean), `${language}.js has no words for the power "${effect}" of effects/`);
  for (const language in WORDS) for (const effect in WORDS[language].powers) need(offered.includes(effect), `${language}.js: no pack has a power "${effect}"`);

  // A power of another pack, which the eye shows at once.
  await choose("on-tap", "Beam", () => eye().behaves.tap?.effect === "Beam");
  need(powers() === "Beam" && get("on-tap-text").textContent === words.powers.Beam[1] && !get("on-tap-wrong").textContent, `with Beam it has the powers ${powers()}, and the page says "${get("on-tap-text").textContent}"`);
  await settle(() => (pictures(1), ask("events.length > 0 || engine._eye_fights()")) || ask("last") > 60000);
  await settle(() => workers.at(-1)?.job?.likes?.length === 2);
  need(workers.at(-1).job.likes.length === 2, "the cost sheet is counted without the power of the tap");
  await choose("on-tap", "look", () => eye().behaves.tap === "look");
  need(!powers() && get("tap-does").textContent === words.tapLooks, `an eye that only looks has the powers ${powers()}`);
  await choose("on-hard", "Dizzy", () => eye().behaves.hard === "Dizzy");
  move(words.actsBlinks, 4);
  need(eye().behaves.numbers.blink_every === 4 && /1[3-6]\d/.test(get("acts-day").textContent), `it is to blink every 4 seconds, and the page says "${get("acts-day").textContent}"`);
  move(words.actsBlinkTakes, 1), move(words.actsDroop, 0.4), move(words.actsJump, 0.5), move(words.actsAsides, 0), move(words.actsRests, 10);
  const has = ask("Own.habits(engine, shown.own)");
  need(Math.abs(has.lid_shut + has.lid_held + has.lid_open - 1) < 0.01 && has.droop === 0.4 && Math.abs(has.jump_least + has.jump_each - 0.5) < 0.01 && has.glance_of === 0 && Math.abs(has.hold_from + has.hold_to - 20) < 0.01,
       `the sliders give ${JSON.stringify(eye().behaves.numbers)}`);

  // Back, step for step, and on again.
  const all = JSON.stringify(eye()), steps = [];
  while (!get("step-back").disabled && steps.length < 30) get("step-back").click(), pause(), steps.push(JSON.stringify(eye()));
  need(steps.length === 9 && JSON.stringify(eye().behaves) === "{}" && powers().includes("SandCoffin") && get("on-tap").value === "", `after ${steps.length} steps back it behaves as ${JSON.stringify(eye().behaves)}`);
  while (!get("step-on").disabled) get("step-on").click(), pause();
  need(JSON.stringify(eye()) === all && get("on-tap").value === "look" && get("on-hard").value === "Dizzy", "all steps on lead to another eye");
  get("step-back").click(), pause(), get("title").value = "Another", get("title").send("input"), pause();
  need(get("step-on").disabled && eye().name === "Another", "after a change there is still something to do again");
  get("step-back").click(), pause();
  need(eye().name !== "Another" && get("name").textContent === eye().name && get("title").value === eye().name, `the name goes back to "${eye().name}", and the page says "${get("name").textContent}"`);

  get("acts-off").click(), pause();
  need(JSON.stringify(eye().behaves) === "{}" && get("on-hard").value !== "Dizzy" && get("acts-off").hidden, "the button for all as its character does leaves something");
  await choose("on-hard", "Rocked", () => eye().behaves.hard === "Rocked");
  await choose("character", "kimetsu/rengoku", () => eye().character?.eye === "rengoku");
  need(JSON.stringify(eye().behaves) === "{}", "another character does not begin as it is");
  await choose("character", "", () => !eye().character);
  need(get("on-tap").value === "" && !powers(), "nobody has a power");
  await choose("on-tap", "Glow", () => eye().behaves.tap?.effect === "Glow");
  need(powers() === "Glow", `nobody with a power has the powers ${powers()}`);
  get("request").click();
  need(get("texts").textContent.includes("#define EYES_EFFECTS Glow\n") && !get("file-wrong").textContent, `the files of nobody with a power say "${get("file-wrong").textContent}"`);
  get("files-done").click();
  // Opened again, also one with a power that no pack has.
  let saved = null;
  ask("(use) => { download = use; }")((_, content) => { saved = content; });
  get("save").click();
  const open = async (text) => {
    const count = ask("made.length"), said = get("wrong").textContent;
    get("file").files = [{ size: text.length, text: async () => text }], get("file").send("change");
    await settle(() => ask("made.length") > count || get("wrong").textContent !== said), pause();
  };
  await open(saved);
  need(powers() === "Glow" && get("on-tap").value === "Glow", `the eye that is opened has the powers ${powers()}`);
  await open(saved.replace(`"Glow"`, `"Flight"`));
  need(get("wrong").textContent.includes(words.noPower), `an eye with a power that nobody has: "${get("wrong").textContent}"`);
}
console.log(faults ? `${faults} faults` : `${PACKS.length} packs: an eye behaves as its maker says, on the page, in its files and in the file of a pack`);
process.exit(faults ? 1 : 0);
