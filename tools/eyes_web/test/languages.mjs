// The page in all its languages: no word is missing in one, nothing of another is left on the page, and the eye is the same.
//
//   node tools/eyes_web/test/languages.mjs <folder of the page>
//
// A visitor who is always the same one plays with the page in every language: looks at an eye, taps it, makes one of
// their own, changes it and asks for its files. Every picture has to be the same in all of them. Another visitor changes the
// language in between: from there on their page is the one of the visitor who had it from the beginning, word for word, with
// every slider where it was.
import { createHash } from "node:crypto";
import { readFileSync } from "node:fs";
import { createRequire } from "node:module";
import { join, resolve } from "node:path";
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
// The names of keys in the code: such a word with a capital in the middle is nothing else there.
for (const file of ["own.js", "editor.js", "page.js"])
  for (const [, key] of readFileSync(join(page, file), "utf8").matchAll(/"([a-z]+[A-Z]\w*)"/g))
    need(key === "textContent" || key in WORDS.en, `${file} asks for "${key}", and no language has it`);

const cost = await require(join(page, `cost_${PACKS[0]}.js`))();
cost._cost_begin(0);
const { counts } = JSON.parse(cost.UTF8ToString(cost._cost_sheet()));
for (const language of languages) if (language !== "en") {
  for (const { name } of counts) need(WORDS[language].counts[name], `${language}.js has no word for the count "${name}" of tests/eye_cost.h`);
  for (const name in WORDS[language].counts) need(counts.some((one) => one.name === name), `${language}.js: the cost sheet has no count "${name}"`);
}

// --------------------------------------------------- The visitors ------------------------------------------------------

// All that a visitor sees or hears of the page, but for its pictures; and only the words, without those of the files.
const whole = (one) => typeof one === "string" ? one : [one.tag, one.hidden, one.disabled, one.title, one.placeholder, String(one.value),
  one.checked, one.open, one.className, one.style, { ...one.attributes }, one.childNodes.map(whole)];
function words(one) {
  if (typeof one === "string") return [one];
  if (["code", "pre", "style"].includes(one.tag)) return [];
  return [one.title, one.placeholder, one.attributes["aria-label"] ?? "", ...one.childNodes.flatMap(words)].filter(Boolean);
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
  get("bar").children[1].click();
  await settle(() => browser.workers.length);
  const all = counts.map((one, i) => ({ ...one, value: 1234567, share: i ? 0.5 : 10 }));
  browser.workers.at(-1).onmessage({ data: { part: 0.4, beyond: [], counts: all } }), say("a part of the cost sheet");
  browser.workers.at(-1).onmessage({ data: { part: 1, beyond: ["more"], counts: all } }), say("the cost sheet");

  get("file").files = [{ size: 10, text: async () => "{}" }];
  get("file").send("change");
  await settle(() => get("wrong").textContent), say("a file that is no eye");
  get("request").click(), say("the files");
  need(get("texts").children.length === 4, `${language}: there are not two files for a pull request`);
  get("file-name").value = "Class", get("file-name").send("input"), say("a wrong name");
  get("files-done").click();
  if (turn) turn(browser);  // Back: now all controls are drawn in the first language, and stand there as the other one comes.
  get("shapes").children[0].click(), get("bar").children[1].click();
  if (turn) turn(browser);
  say("all of it"), get("delete").click(), say("before it is deleted");
  get("done").click(), browser.pictures(40), say("the end");
  return { pictures, hash: hash.digest("hex"), seen, browser };
}

const visits = {};
for (const language of languages) visits[language] = await visit(language);
const { pictures, hash } = visits.en;
need(pictures > 300, "the page has hardly drawn");
// What stays as it is in every language: the name of the project and of its form of pull requests, the switch, and what is typed.
const Same = ["Irisling", "pull", "request", "English", "true", "false", "A1", "rrggbb"];
const latin = (text) => text.match(/[A-Za-z]{2,}\d?/g) ?? [];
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

console.log(`${languages.join(", ")}: ${Object.keys(WORDS.en).length} words in each; ${pictures} pictures of a visit, ` +
            `${faults ? `and ${faults} faults` : "the same in each language and when it is changed in between"}`);
process.exit(faults ? 1 : 0);
