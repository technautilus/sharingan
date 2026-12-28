// The page in all its languages: no word is missing in one, nothing of another is left on the page, and the eye is the same.
//
//   node tools/eyes_web/test/languages.mjs <folder of the page>
//
// A visitor who is always the same one plays with the page in every language: looks at an eye, taps it, makes one of
// their own, changes it, asks for its files and saves it as a pack. Every picture has to be the same in all of them. Another visitor changes the
// language in between: from there on their page is the one of the visitor who had it from the beginning, word for word, with
// every slider where it was.
import { createHash } from "node:crypto";
import { readFileSync } from "node:fs";
import { createRequire } from "node:module";
import { dirname, join, resolve } from "node:path";
import { fileURLToPath } from "node:url";
import { openPage } from "./small_browser.mjs";

const page = resolve(process.argv[2]), require = createRequire(import.meta.url);
const { WORDS, NAMES, PACKS } = new Function(`${readFileSync(join(page, "words.js"), "utf8")}
  ${readFileSync(join(page, "packs.js"), "utf8")} return { WORDS, NAMES, PACKS };`)();
const languages = Object.keys(WORDS);
let faults = 0;
const need = (kept, what) => { if (!kept) console.log(what), ++faults; };

// -------------------------------------------------- The tables ---------------------------------------------------------

const places = (text) => [...text.matchAll(/\{(\w+)\}/g)].map(([, name]) => name).sort().join(", ");
for (const language of languages) {
  const words = WORDS[language];
  for (const other of languages) for (const key in WORDS[other]) need(key in words, `${language}.js has no "${key}", as ${other}.js has`);
  for (const [key, text] of Object.entries(words)) {
    if (typeof text !== "string") continue;
    need(text.trim(), `${language}.js: "${key}" is empty`);
    if (key in WORDS.en) need(places(text) === places(WORDS.en[key]), `${language}.js: "${key}" has other places than in English`);
  }
}
// The names of a pack and of its eyes are on the page of the pack, and may be left out there. The page shows others then,
// which is told here and is no fault.
for (const pack of PACKS) for (const [language, names] of Object.entries(NAMES[pack].missing))
  if (names.length) console.log(`packs/${pack}/README.md has no name in ${language} for ${names.join(", ")}. The page shows the English name, or for an eye without a line the name of its file.`);
// Who the eyes are stands there too. An eye of a pack has it under its name, in every language; one that was made here has not.
for (const pack of PACKS) {
  const { told, eyes } = NAMES[pack], [file] = Object.keys(told);
  for (const eye in told) {
    need(eye in eyes, `words.js says who ${eye} is, and ${pack} has no such eye`);
    for (const line of ["signature", "never", "shaken"]) for (const language of languages)
      need(told[eye][line]?.[language] && languages.every((other) => other === language || told[eye][line][other] !== told[eye][line][language]),
           `packs/${pack}/README.md does not say in ${language} what is ${line} of ${eye}`);
  }
  for (const language of languages) {
    const { get, ask, settle, pictures } = openPage(page, { search: `?lang=${language}`, hash: `#${pack}/${file ?? ""}` });
    await settle(() => ask("shown"));
    need(get("who").hidden === !file, `${language}, ${pack}: the page ${file ? "does not say" : "says"} who the eye is`);
    const does = WORDS[language][["dragDoes", "dragLooks", "dragPushes", "dragNothing"][ask("engine")._eye_on_finger()]];
    need(does && get("drag-does").textContent === does, `${language}, ${pack}: of a finger the page says "${get("drag-does").textContent}", and not "${does}"`);
    if (!file) continue;
    for (const line in told[file]) need(get(`who-${line}`).textContent === told[file][line][language], `${language}, ${pack}: ${line} of ${file} is "${get(`who-${line}`).textContent}"`);
    pictures(70), get("edit").click(), pictures(5);
    need(get("who").hidden && !get("like").hidden && !get("character-told").hidden, `${language}, ${pack}: an eye that was made here is said to be ${file}, or not to behave like it`);
    // The hint goes with the tick, and with what the eye does then.
    for (const turns of get("may-turn").hidden ? [] : [false, true]) {
      get("turns").checked = turns, get("turns").onchange({ target: get("turns") }), pictures(40);
      need(turns === (get("drag-does").textContent === WORDS[language].dragDoes) && turns !== get("upright").hidden && turns === get("stands-still").hidden,
           `${language}, ${pack}: its pattern ${turns ? "may" : "may not"} turn, and of a finger the page says "${get("drag-does").textContent}"`);
    }
  }
}
// The names of keys in the code: such a word with a capital in the middle is nothing else there.
for (const file of ["own.js", "packfile.js", "cost.js", "editor.js", "page.js", "visitor.js"])
  for (const [, key] of readFileSync(join(page, file), "utf8").matchAll(/"([a-z]+[A-Z]\w*)"/g))
    need(key === "textContent" || key in WORDS.en, `${file} asks for "${key}", and no language has it`);

const cost = await require(join(page, `cost_${PACKS[0]}.js`))();
cost._cost_begin(0);
const { counts } = JSON.parse(cost.UTF8ToString(cost._cost_sheet()));
for (const language of languages) if (language !== "en") {
  for (const { name } of counts) need(WORDS[language].counts[name], `${language}.js has no word for the count "${name}" of tests/eye_cost.h`);
  for (const name in WORDS[language].counts) need(counts.some((one) => one.name === name), `${language}.js: the cost sheet has no count "${name}"`);
}

// What the build says of a style: the numbers of the table of the engine, and every sentence of the rules.
const engine = await require(join(page, `pack_${PACKS[0]}.js`))(), changes = JSON.parse(engine.UTF8ToString(engine._change_list()));
for (const language of languages) {
  const ours = WORDS[language].changes;
  for (const { name } of changes) need(ours[name]?.length === 2 && ours[name].every(Boolean), `${language}.js has no words for the change "${name}" of changes/`);
  for (const name in ours) need(changes.some((one) => one.name === name), `${language}.js: there is no change "${name}"`);
}
need(changes.length > 10, `the page has only ${changes.length} changes`);
const root = resolve(dirname(fileURLToPath(import.meta.url)), "../../..");
const fields = JSON.parse(engine.UTF8ToString(engine._style_fields()));
const sentences = ["tests/eye_style_rules.h", "tests/eye_style_ranges.h", "tools/eyes_web/own_style.cpp"].flatMap((file) => {
  const code = readFileSync(join(root, file), "utf8").replace(/^\s*(\/\/|#|\*).*$/gm, "");
  return [...code.matchAll(/"((?:[^"\\\n]|\\.)*)"/g)].flatMap(([, text]) => text.split(/%[.\d]*\w/)).map((text) => text.trim())
    .filter((text) => /[a-z]{2}.* .*[a-z]{2}/.test(text)).map((text) => ({ file, text }));
});
need(sentences.length > 20, `there are only ${sentences.length} sentences in the rules of a style`);
for (const language of languages) {
  const { fields: ours, refusals } = WORDS[language], keys = Object.keys(refusals);
  if (language !== "en") for (const { name } of fields) need(ours[name]?.length === 2, `${language}.js has no words for the number "${name}" of engine/kinds/style.h`);
  for (const name in ours) need(fields.some((one) => one.name === name), `${language}.js: a style has no number "${name}"`);
  for (const { file, text } of sentences) need(keys.some((key) => key.includes(text)), `${language}.js has no refusal with the words "${text}" of ${file}`);
  for (const key of keys) need([...refusals[key].matchAll(/\{(\w+)\}/g)].every(([place]) => key.includes(place)), `${language}.js: "${refusals[key]}" has a place that the sentence has not`);
}
// No sentence of the page has a name out of the code: two words in one, or with a line between them.
const inCode = /\b[A-Z]?[a-z]+[A-Z]\w*|\b[a-z]+_\w+/, texts = (one) => typeof one === "string" ? [one] : Object.values(one).flatMap(texts);
for (const language of languages) for (const text of texts(WORDS[language]).filter((one) => !/StopWatch|GitHub/.test(one)))
  need(!inCode.test(text.replace(/\{\w+\}/g, "")), `${language}.js: "${text}" has a name out of the code`);
for (const { name, text } of fields) need(!inCode.test(WORDS.en.fields[name]?.[1] ?? text), `the page explains ${name} with a name out of the code: "${text}"`);

// --------------------------------------------------- The visitors ------------------------------------------------------

// All that a visitor sees or hears of the page, but for its pictures; and only the words, without those of the files.
const whole = (one) => typeof one === "string" ? one : [one.tag, one.hidden, one.disabled, one.title, one.placeholder, String(one.value),
  one.checked, one.open, one.className, one.style, { ...one.attributes }, one.childNodes.map(whole)];
function words(one) {
  if (typeof one === "string") return [one];
  if (["code", "pre", "style"].includes(one.tag)) return [];
  return [one.title, one.placeholder, one.attributes["aria-label"] ?? "", one.attributes.label ?? "", ...one.childNodes.flatMap(words)].filter(Boolean);
}

// `turn` changes the language in the middle.
async function visit(language, turn) {
  const hash = createHash("sha256"), seen = [];
  let pictures = 0;
  const browser = openPage(page, { search: `?lang=${language}`, painted: (data) => { hash.update(data), ++pictures; } });
  const { get, ask, settle } = browser;
  const say = (step) => seen.push({ step, whole: JSON.stringify(whole(browser.document)), words: words(browser.document) });
  const slider = (parent, i, value) => { const input = get(parent).children[i].children[1]; input.value = value, input.send("input"); };
  const tap = () => { get("eye").send("pointerdown", { pointerId: 1, clientX: 233, clientY: 233 }), browser.pictures(2);
                      get("eye").send("pointerup", { pointerId: 1, clientX: 233, clientY: 233 }); };
  await settle(() => ask("shown"));
  browser.pictures(30), tap(), browser.pictures(60), say("a tap");
  get("after").click(), browser.pictures(70), say("the next eye");

  get("edit").click();
  get("title").value = "A1", get("title").send("input");  // The name that the page gives is in its language, and then the visitor's.
  if (turn) turn(browser);
  browser.pictures(70);
  slider("pupil", 0, 0.3), slider("upright", 0, 2);
  get("shapes").lastChild.click();  // The shelf.
  browser.pictures(5), say("the shelf");
  get("shelf").children[3].click();
  browser.pictures(70), slider("shape", 0, 2), slider("shape", 1, 0.1);
  get("rings").lastChild.click(), browser.pictures(70);
  // The eye around the pattern: a number for the glare, one that the build refuses, a skin, and an explanation.
  const field = (name, value) => {
    const { text } = fields.find((one) => one.name === name), known = [text, ...languages.map((one) => WORDS[one].fields[name]?.[1])];
    const label = get("style").everything.find((one) => one.tag === "label" && known.includes(one.title));
    const input = label.querySelector("input");
    label.send("pointerdown"), input.value = value, input.send("input"), input.send("change");
  };
  get("poses").children[2].click(), browser.pictures(5), say("the lids in the glare");
  field("shadow_light", 0.6), browser.pictures(70);
  field("shadow_deep", 2), need(get("style-wrong").textContent, `${language}: a shadow over the iris is not refused`), say("a refusal");
  field("white", "#ffeedd"), browser.pictures(70);
  // How it comes and goes: a click shows the other eye and comes back, and so does a number that is changed.
  const here = () => ask("placed.get(engine._eye_current()) === shown.own"), plays = (what) => {
    let away = 0;
    for (let i = 0; i < 300 && (i < 90 || !here()); ++i) browser.pictures(1), away += !here();
    need(away > 20 && here() && !ask("shown.inFile"), `${language}: ${what} is not shown: ${away} pictures of the other eye`);
  };
  const row = () => get("changes").children, pressed = () => row().findIndex((one) => one.attributes["aria-pressed"] === "true");
  need(pressed() === 0 && row()[0].textContent === ask("word")("quiet") && !get("change").children.length, `${language}: an eye that was made here has a change, or numbers of it`);
  const kindle = row().findIndex((one) => one.textContent === ask("changeName")("Kindle"));
  row()[kindle].click(), need(pressed() === kindle && get("change-text").textContent === ask("changeText")("Kindle"), `${language}: the change that was chosen is not marked`);
  plays("a change"), say("a change of its own");
  const move = (i, value) => { const input = get("change").children[i].children[1]; input.value = value, input.send("input"), input.send("change"); };
  move(0, 25), need(get("change-wrong").textContent && !ask("shown.own.change.pace"), `${language}: a change of a minute is not refused`), say("a change that is too long");
  move(0, 17), plays("another pace"), need(ask("shown.own.change.pace") === 9 && !get("change-wrong").textContent, `${language}: the pace is ${ask("shown.own.change.pace")}`);
  need(get("change").children.length === 4, `${language}: a change without a turn has ${get("change").children.length} numbers`);
  move(1, 90), plays("a turn"), need(get("change").children.length === 5, `${language}: a turn does not swing over`), say("a change with other numbers");
  move(1, 0), plays("no turn");
  browser.pictures(60);  // Then the sheet is counted anew.
  get("bar").children[1].click();
  await settle(() => browser.workers.length && !browser.workers.at(-1).gone);
  const all = counts.map((one, i) => ({ ...one, value: 1234567, share: i ? 0.5 : 10 }));
  browser.workers.at(-1).onmessage({ data: { part: 0.4, beyond: [], counts: all } }), say("a part of the cost sheet");
  browser.workers.at(-1).onmessage({ data: { part: 1, beyond: ["more"], counts: all } }), say("the cost sheet");

  get("file").files = [{ size: 10, text: async () => "{}" }];
  get("file").send("change");
  await settle(() => get("wrong").textContent), say("a file that is no eye");
  get("request").click(), say("the files");
  need(get("texts").children.length === 6, `${language}: there are not three files for a pull request`);
  get("file-name").value = "Class", get("file-name").send("input"), say("a wrong name");
  get("files-done").click();

  // A file of a pack: their eye is saved as one and opened again, and one that is none is refused.
  let saved = null;
  ask("(use) => { download = use; }")((_, bytes) => { saved = bytes; });
  const openPack = async (bytes) => {
    get("visitor").hidden = true;
    get("pack-file").files = [{ size: bytes.length, arrayBuffer: async () => bytes.slice().buffer }];
    get("pack-file").send("change");
    await settle(() => !get("visitor").hidden);
  };
  get("save-pack").click();
  for (const id of ["save-title", "save-author", "save-licence"]) get(id).value = "A1";
  say("a pack to be saved"), get("save-file").click();
  await settle(() => saved || get("save-wrong").textContent);
  need(saved, `${language}: no pack is saved: "${get("save-wrong").textContent}"`);
  get("saving-done").click(), await openPack(saved), await settle(() => ask("visitor && shown?.inFile"));
  browser.pictures(40), say("their pack is opened");
  await settle(() => browser.workers.at(-1).job?.places);
  const sheet = (more) => browser.workers.at(-1).onmessage({ data: { place: 0, beyond: [], counts: all, ...more } });
  sheet({ part: 0.4 }), say("a part of the sheet of their pack"), sheet({ part: 0.9, beyond: ["more"] }), say("their pack is heavy");
  sheet({ part: 1 }), say("the sheet of their pack"), sheet({ failed: "it broke off" }), say("their pack cannot be counted");
  saved[60] ^= 1, await openPack(saved), say("a pack that is broken");
  need(get("visitor-wrong").textContent, `${language}: a broken pack is not refused`);
  get("visitor-close").click(), get("visitor-close").click(), await settle(() => ask("!visitor && shown && !shown.inFile"));
  ask("go(items.at(-1))"), browser.pictures(70), get("edit").click(), browser.pictures(70);
  if (turn) turn(browser);  // Back: now all controls are drawn in the first language, and stand there as the other one comes.
  get("shapes").children[0].click(), get("bar").children[1].click();
  if (turn) turn(browser);
  field("shadow_light", 0.7);
  say("all of it"), get("delete").click(), say("before it is deleted");
  get("done").click(), browser.pictures(40), say("the end");
  return { pictures, hash: hash.digest("hex"), seen, browser };
}

const visits = {};
for (const language of languages) visits[language] = await visit(language);
const { pictures, hash } = visits.en;
need(pictures > 300, "the page has hardly drawn");
// What stays as it is in every language: the names of the project and of the watch, its form of pull requests, the switch,
// what is typed, and the name of the licence of the shapes.
const Same = ["Irisling", "pull", "request", "English", "Stack", "StopWatch", "true", "false", "A1", "rrggbb", "AND", "CC", "BY", "SA"];
// And a name from the code, as the whole that it is.
const Code = /\bpack\.h\b/g;
const latin = (text) => text.replace(Code, "").match(/[A-Za-z]{2,}\d?/g) ?? [];
// A name may have Latin letters in any language, as BLEACH has in Japanese. And where the pages of the packs have no name in
// a language, the page shows the English one.
const named = (language) => Object.values(NAMES).flatMap(({ called, series, eyes }) =>
  [called, series, ...Object.values(eyes)].map((names) => names[language] ?? names.en)).flatMap(latin);
for (const language of languages) {
  const known = new Set([...Same, ...named(language)]);
  need(visits[language].hash === hash, `the pictures in ${language} are not those in English`);
  for (const { step, words } of visits[language].seen) for (const text of words) {
    need(!/\{\w+\}|undefined|\[object/.test(text), `${language}, ${step}: "${text}"`);
    if (language !== "en") for (const left of latin(text)) need(known.has(left), `${language}, ${step}: "${left}" is left in "${text}"`);
  }
}
for (const from of languages) for (const to of languages) if (from !== to) {
  let now = from;
  const press = ({ get }) => { now = now === from ? to : from; get("languages").children[languages.indexOf(now)].click(); };
  const turned = await visit(from, press);
  need(turned.hash === hash, `changing from ${from} to ${to} changes the pictures`);
  need(turned.browser.location.search === `?lang=${to}`, `after ${to} was chosen the address says ${turned.browser.location.search}`);
  need(turned.browser.store["irisling.language"] === to, `${to} was chosen, and is not kept`);
  turned.seen.slice(2).forEach(({ step, whole }, i) => {
    const wanted = visits[to].seen[i + 2].whole;
    let at = 0;
    while (at < whole.length && whole[at] === wanted[at]) ++at;
    need(whole === wanted, `from ${from} to ${to}, ${step}: ...${whole.slice(Math.max(at - 60, 0), at + 60)}... and not ...${wanted.slice(Math.max(at - 60, 0), at + 60)}...`);
  });
}

// Every number of a style is moved to and fro: what the build then says is said in each language, whole.
const heard = new Set();
{
  const Own = require(join(page, "own.js")), file = engine.UTF8ToString(engine._eye_name(0));
  const says = (numbers) => {
    const eye = Own.from(engine, file, "A1", 0);
    Own.restyle(engine, eye, numbers);
    const text = Own.wrong(engine, eye);
    if (text) heard.add(text);
  };
  const now = Own.whole(engine, Own.from(engine, file, "A1", 0));
  for (const { name, type, least, greatest } of fields) {
    if (type === "colour") says([[name, "#010101"]]);
    if (type === "number") for (const part of [-0.1, 0, 0.3, 0.7, 1]) says([[name, least + (greatest - least) * part]]);
    if (type === "point" || type === "arc") for (const by of [-9, -2, -0.6, 0.6, 2, 9]) for (const i of [0, 1])
      says([[name, now[name].map((value, k) => k === i ? value + by : value)]]);
    if (type === "count") for (const value of [least - 1, greatest, greatest + 1]) says([[name, value]]);
  }
  says([["skin_full", 3], ["skin_end", 1]]);
  says([["iris_tall", 1.4], ["fight_down", 1.2]]);
  says([["iris_size", now.iris_size * 1.05]]), says([["iris_size", now.iris_size * 0.8], ["whole_eye", false]]);
  for (const language of languages) if (language !== "en")
    for (const text of heard) need(visits[language].browser.ask(`sentence(${JSON.stringify(text)})`) !== text, `${language}.js cannot say "${text}"`);
}

// -------------------------------------------- Which language it is -----------------------------------------------------

// First the link says it, then the last choice, then the browser.
for (const [search, last, browser, wanted] of [
  ["?lang=zh", "en", ["en-US"], "zh"], ["?lang=en", "zh", ["zh-CN"], "en"], ["?rate&lang=zh-CN", null, ["en"], "zh"],
  ["", "zh", ["en-US"], "zh"], ["", "en", ["zh-CN"], "en"], ["?lang=xx", "zh", ["en"], "zh"],
  ["", null, ["zh-TW", "en"], "zh"], ["", null, ["de-DE", "zh-Hans-CN", "en"], "zh"], ["", null, ["de"], "en"], ["", null, [], "en"],
  ["?lang=ja", "zh", ["en"], "ja"], ["", null, ["ja-JP", "en"], "ja"], ["", "ja", ["zh-CN"], "ja"]]) {
  const { document, location, get, ask, settle } = openPage(page, {
    search, hash: "#uchiha/itachi", languages: browser, kept: last ? { "irisling.language": last } : {} });
  await settle(() => ask("shown"));
  need(document.documentElement.lang === WORDS[wanted].tag, `${search || "no link"}, last ${last}, browser ${browser}: ${document.documentElement.lang}`);
  need(get("name").textContent === (NAMES.uchiha.eyes.itachi[wanted] ?? NAMES.uchiha.eyes.itachi.en), `#uchiha/itachi with ${search || "no language"} shows ${get("name").textContent}`);
  if (search.startsWith("?rate")) {
    get("languages").children[0].click();
    need(location.search + location.hash === "?rate&lang=en#uchiha/itachi", `the address has become ${location.search}${location.hash}`);
  }
}

console.log(`${languages.join(", ")}: ${Object.keys(WORDS.en).length} words in each, and ${heard.size} refusals; ${pictures} pictures of a visit, ` +
            `${faults ? `and ${faults} faults` : "the same in each language and when it is changed in between"}`);
process.exit(faults ? 1 : 0);
