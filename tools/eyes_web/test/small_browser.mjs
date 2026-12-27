// As much of a browser as the page needs, for a test in Node: the elements of index.html with their attributes, their
// children and their events, and a clock that only the test moves. Nothing is laid out and nothing is painted: what the
// page gives to a canvas goes to `painted`.
import { readFileSync } from "node:fs";
import { createRequire } from "node:module";
import { join } from "node:path";
import { createContext, runInContext } from "node:vm";

const Patience = 60000;  // Milliseconds that a test waits for the page at most.
const Alone = new Set(["meta", "link", "input"]);  // Elements without an end.
const entities = (text) => text.replace(/&#(\d+);/g, (_, code) => String.fromCodePoint(code)).replace("&larr;", "←").replace("&rarr;", "→");

export function openPage(folder, { search = "", hash = "", kept = {}, languages = ["en"], painted = () => {}, motion = null }) {
  let now = 1000, frame = null;
  const timers = new Map(), workers = [], require = createRequire(import.meta.url);

  class Element {
    childNodes = []; attributes = {}; listeners = {}; dataset = {}; style = { setProperty(name, value) { this[name] = value; } }; parentElement = null;
    hidden = false; disabled = false; title = ""; placeholder = ""; value = ""; checked = false; open = false; className = ""; type = "";
    constructor(tag) { this.tag = tag; }
    get children() { return this.childNodes.filter((one) => one instanceof Element); }
    get firstElementChild() { return this.children[0] ?? null; }
    get id() { return this.attributes.id ?? ""; }
    set id(name) { this.attributes.id = name; }
    get lastChild() { return this.childNodes.at(-1); }
    get textContent() { return this.childNodes.map((one) => one instanceof Element ? one.textContent : one).join(""); }
    set textContent(text) { this.replaceChildren(...text === "" ? [] : [String(text)]); }
    append(...nodes) {
      for (const node of nodes) {
        if (node instanceof Element) node.parentElement?.drop(node), node.parentElement = this;
        this.childNodes.push(node instanceof Element ? node : String(node));
        if (node.tag === "script") {  // A module: Node makes it.
          const name = node.src.replace(/\.js$/, "");
          window[name] = require(join(folder, node.src));
          Promise.resolve().then(() => node.onload());
        }
      }
    }
    appendChild(node) { this.append(node); return node; }
    remove() { this.parentElement?.drop(this), this.parentElement = null; }
    drop(node) { this.childNodes = this.childNodes.filter((one) => one !== node); }
    replaceChildren(...nodes) {
      for (const one of this.children) one.parentElement = null;
      this.childNodes = [];
      this.append(...nodes);
    }
    setAttribute(name, value) { this.attributes[name] = String(value); }
    get classList() {
      const set = (names) => { this.className = [...names].join(" "); }, now = new Set(this.className.split(" ").filter(Boolean));
      return { add: (name) => set(now.add(name)), remove: (name) => (now.delete(name), set(now)),
               toggle: (name, on) => { if (on) now.add(name); else now.delete(name); set(now); } };
    }
    get everything() { return this.children.flatMap((one) => [one, ...one.everything]); }
    querySelectorAll(what) {
      if (what === "*") return this.everything;
      if (/^\w+$/.test(what)) return this.everything.filter((one) => one.tag === what);
      if (what === "details[open]") return this.everything.filter((one) => one.tag === "details" && one.open);
      const names = [...what.matchAll(/\[data-(\w+)\]/g)].map(([, name]) => name);
      return this.everything.filter((one) => names.some((name) => name in one.dataset));
    }
    querySelector(tag) { return this.everything.find((one) => one.tag === tag) ?? null; }
    closest() { return null; }
    addEventListener(kind, use) { (this.listeners[kind] ??= []).push(use); }
    removeEventListener(kind, use) { this.listeners[kind] = this.listeners[kind]?.filter((one) => one !== use); }
    send(kind, event = {}) {
      const whole = { target: this, timeStamp: now, button: 0, buttons: 1, detail: 1, preventDefault() {}, stopPropagation() {}, ...event };
      for (const use of [...this.listeners[kind] ?? [], ...this[`on${kind}`] ? [this[`on${kind}`]] : []]) use.call(this, whole);
    }
    click() { if (this.disabled) throw new Error("a button that is off was pressed"); this.send("click"); }
    getBoundingClientRect() { return { left: 0, top: 0, width: 466, height: 466 }; }
    scrollIntoView() {} setPointerCapture() {} hasPointerCapture() { return false; } showModal() { this.open = true; } close() { this.open = false; }
    getContext() {
      return { createImageData: (width, height) => new ImageData(new Uint8ClampedArray(width * height * 4), width, height),
               putImageData: ({ data }) => { if (this.attributes.id === "eye") painted(data); }, drawImage() {} };
    }
  }
  class ImageData { constructor(data, width, height) { Object.assign(this, { data, width, height }); } }

  // index.html: tags, and text between them.
  const document = new Element("document"), scripts = [];
  let at = document;
  const html = readFileSync(join(folder, "index.html"), "utf8").replace(/<script(?: src="([^"]+)")?>(.*?)<\/script>/gs,
    (_, file, text) => { scripts.push(file ? readFileSync(join(folder, file), "utf8") : text); return ""; });
  for (const [, end, tag, inside, text] of html.replace(/<!.*?>/gs, "").matchAll(/<(\/?)([a-z]\w*)((?:\s[^>]*)?)>|([^<]+)/g)) {
    if (text !== undefined) { if (text.trim()) at.append(entities(text.trim())); continue; }
    if (end) { at = at.parentElement; continue; }
    const one = new Element(tag);
    for (const [, name, value = ""] of inside.matchAll(/([\w-]+)(?:="([^"]*)")?/g)) {
      one.attributes[name] = value;
      if (name.startsWith("data-")) one.dataset[name.slice(5)] = value;
      if (name === "class") one.className = value;
      if (["hidden", "type"].includes(name)) one[name] = value || true;
    }
    at.append(one);
    if (!Alone.has(tag)) at = one;
  }
  Object.assign(document, { getElementById: (id) => document.everything.find((one) => one.attributes.id === id),
                            createElement: (tag) => new Element(tag), documentElement: document.querySelector("html"),
                            head: document.querySelector("head"), body: document.querySelector("body"), activeElement: null });

  const window = new Element("window"), location = { search, hash };
  const store = { ...kept };
  Object.assign(window, {
    window, document, location, ImageData, URLSearchParams, TextEncoder, console, Blob, structuredClone,
    navigator: { languages }, performance: { now: () => now }, crypto: { getRandomValues: () => [2463534242] },
    URL: { createObjectURL: (blob) => blob, revokeObjectURL() {} },
    localStorage: { getItem: (name) => store[name] ?? null, setItem: (name, value) => { store[name] = String(value); } },
    history: { replaceState: (_, __, to) => {
      const [, asked, place] = to.match(/^(\?[^#]*)?(#.*)?$/);
      if (asked !== undefined) location.search = asked, location.hash = "";
      if (place !== undefined) location.hash = place;
    } },
    requestAnimationFrame: (use) => { frame = use; },
    setTimeout: (use, after = 0, ...values) => { const id = timers.size + 1; timers.set(id, { at: now + after, use: () => use(...values) }); return id; },
    clearTimeout: (id) => { if (timers.has(id)) timers.get(id).use = null; },
    // A worker does nothing: `text` is what it would run, and `job` the first message to it.
    Worker: class { constructor(blob) { workers.push(this), this.text = blob; } postMessage(job) { this.job ??= job; } terminate() { this.gone = true; } },
  });
  // `motion` is the DeviceMotionEvent of a phone. Without it this is a computer with a mouse: its browser has the event, too.
  Object.assign(window, { isSecureContext: true, matchMedia: () => ({ matches: !!motion }), DeviceMotionEvent: motion ?? class {} });
  // It keeps what is asked of it only by name: a window is no plain object.
  window.addEventListener = window.addEventListener.bind(window);
  const context = createContext(window);
  for (const text of scripts) runInContext(text, context);

  // The test goes on when `until` says so. Mostly that is after a promise or two. An engine is compiled beside this, and
  // the worker of the cost sheet makes pauses: so it is time that has to go by, and not rounds of this loop, of which a
  // fast computer makes thousands in one of those pauses. The end is only there for what never comes.
  const settle = async (until) => {
    const end = performance.now() + Patience;
    for (let round = 0; !until(); ++round) {
      if (performance.now() > end) throw new Error(`after ${Patience / 1000} seconds this has not come: ${until}`);
      await new Promise((done) => round < 100 ? setImmediate(done) : setTimeout(done, 2));
    }
  };
  return {
    document, window, location, store, workers, settle,
    get: (id) => document.getElementById(id),
    ask: (text) => runInContext(text, context),
    pictures(count) {
      for (let i = 0; i < count; ++i) {
        now += 17;
        for (const timer of timers.values()) if (timer.use && timer.at <= now) { const { use } = timer; timer.use = null; use(); }
        const use = frame;
        frame = null, use(now);
      }
    },
  };
}
