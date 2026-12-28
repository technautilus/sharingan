// The languages of the page. Every word that a visitor reads stands in words/<language>.js, or, for the eyes, on the
// page of their pack; ../words.py puts all of it into words.js. What goes into a pull request is in no language.
"use strict";

const Language = (() => {
  const Kept = "irisling.language";  // What was chosen on this page last time.
  const known = Object.keys(WORDS);
  const asked = () => new URLSearchParams(location.search).get("lang");
  // "zh-Hans-CN", "zh-TW" and "ZH" are all zh.
  const like = (name) => known.find((one) => one === name?.toLowerCase().split(/[-_]/)[0]);
  const last = () => { try { return localStorage.getItem(Kept); } catch { return null; } };
  // First the link says it, then the last choice, then the browser.
  let now = like(asked()) ?? like(last()) ?? navigator.languages.map(like).find(Boolean) ?? "en";

  // Another language: every word on the page is written again, and all else stays as it is.
  function choose(name) {
    now = name;
    try { localStorage.setItem(Kept, name); } catch { /* Then the address alone remembers it. */ }
    const address = new URLSearchParams(location.search);
    address.set("lang", name);
    history.replaceState(null, "", `?${address.toString().replace(/=(?=&|$)/g, "")}${location.hash}`);
    document.querySelectorAll("*").forEach(rewrite);
    show();
  }
  function show() {
    document.documentElement.lang = WORDS[now].tag;
    for (const one of get("languages").children) one.setAttribute("aria-pressed", one.lang === WORDS[now].tag);
  }

  // The words in index.html, and the switch.
  function start() {
    for (const element of document.querySelectorAll("[data-word], [data-label], [data-placeholder]")) {
      const { word, label, placeholder } = element.dataset;
      if (word) write(element, word, element.children.length ? "around" : "textContent");
      if (label) write(element, label, "aria-label");
      if (placeholder) write(element, placeholder, "placeholder");
    }
    for (const name of known) {
      const made = button(get("languages"), "", () => choose(name));
      made.lang = WORDS[name].tag;
      made.textContent = WORDS[name].called;
    }
    show();
  }
  return { start, get now() { return now; }, get tag() { return WORDS[now].tag; } };
})();

// What is no key is a sentence of the build. `reasons` of a language has those that say why a pack file is refused. The
// others are about a style, as "the skin ends at 3 of the way": `refusals` has them with places for what changes in them,
// and {name} there is the name of a number of a style.
function sentence(text) {
  const reason = WORDS[Language.now].reasons[text];
  if (reason) return reason;
  for (const [its, ours] of Object.entries(WORDS[Language.now].refusals)) {
    const shape = its.replace(/[.*+?^$()|[\]\\]/g, "\\$&").replace(/\{(\w+)\}/g, "(?<$1>.+?)");
    const found = text.match(new RegExp(`^${shape}$`));
    if (found) return ours.replace(/\{(\w+)\}/g, (_, name) => name === "name" ? fieldName({ name: found.groups.name }) : found.groups[name]);
  }
  return text;
}

// A text of the table. The values fill its places, and may be such texts themselves: [key, values].
function word(key, values = {}) {
  const text = WORDS[Language.now][key] ?? WORDS.en[key] ?? sentence(key);
  return text.replace(/\{([a-z]\w*)\}/gi, (_, name) => Array.isArray(values[name]) ? word(...values[name]) : values[name]);
}

// Writes words into an element, or into an attribute of it, and again when the language changes. They are a key, [key,
// values], or a function that gives the text. "around" is for a text around the elements in it, which are {1}, {2} there.
function write(element, words, where = "textContent") {
  const inside = where === "around" && [...element.children];
  const again = () => {
    const text = typeof words === "function" ? words() : word(...[words].flat());
    if (inside) element.replaceChildren(...text.split(/\{(\d)\}/).map((part, i) => i % 2 ? inside[part - 1] : part));
    else if (where in element) element[where] = text;
    else element.setAttribute(where, text);
  };
  (element.words ??= {})[where] = again;
  again();
}
const rewrite = (element) => Object.values(element.words ?? {}).forEach((again) => again());

const spoken = (file) => file[0].toUpperCase() + file.slice(1).replaceAll("_", " ");
const inLanguage = (names) => names?.[Language.now] ?? names?.en;
const packName = (name) => inLanguage(NAMES[name]?.called) ?? spoken(name);
const seriesName = (name) => inLanguage(NAMES[name]?.series) ?? spoken(name);
// A number of a style: its name on a control, and what it is.
const fieldName = ({ name }) => WORDS[Language.now].fields[name]?.[0] ?? spoken(name);
const fieldText = ({ name, text }) => WORDS[Language.now].fields[name]?.[1] ?? text;
// A change by its name in the code: its name on a button, and what is seen. One of a file may be called anything.
const changeName = (name) => WORDS[Language.now].changes[name]?.[0] ?? name;
const changeText = (name) => WORDS[Language.now].changes[name]?.[1] ?? "";
// A power by the name of its class: its name in a list, and what is seen.
const powerName = (name) => WORDS[Language.now].powers[name]?.[0] ?? name;
const powerText = (name) => WORDS[Language.now].powers[name]?.[1] ?? "";
const countName = (name) => WORDS[Language.now].counts[name] ?? name;
// An eye by its drawing: a name is the same in every pack that has the eye. A drawing that no pack has is among the words.
const eyeName = (file) =>
  inLanguage(Object.values(NAMES).find((pack) => pack.eyes[file])?.eyes[file]) ?? WORDS[Language.now].drawings[file] ?? spoken(file);
// An eye in the file of a pack has the name that the file gives it, in every language. Only where the id and the name are
// both those of a drawing of this repository it is that eye, and has its name in the language of the page.
const nameInFile = ({ id, name }) => CALLED[id] === name ? eyeName(id) : name;
// A drawing of the shelf. Those of an open file are "file/" and the id of an eye there.
const drawingName = (from) => from.startsWith("file/") ? nameInFile(visitor.eyes.find(({ id }) => `file/${id}` === from)) : eyeName(from);
