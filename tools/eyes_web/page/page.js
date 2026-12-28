// The page: it passes the finger, the keys and the time to the engine, and puts the pictures that the engine draws onto
// the canvas. Nothing of the eye is drawn here. What the calls mean is said in ../eye_api.h.
"use strict";

const get = (id) => document.getElementById(id);
const canvas = get("eye"), context = canvas.getContext("2d", { alpha: false });

// The panel of the watch shows 59 pictures a second. A faster screen skips one here and there.
const LeastMs = 13;
const SmallMs = 6;         // So much of the time of a picture is for the small pictures.
const LongestStep = 0.05;  // Seconds: after a pause the eye goes on where it was.
const Weak = 0.8, Hard = 3;  // The hand that shakes the watch, in g: a short press, and the button held for so long:
const HardMs = 1500;       // it grows from
const ShortMs = 300;       // here on.
const ShakeMs = 1200;      // A click alone shakes the watch this long, and
const ShakeMostMs = 8000;  // up to this long until the eye fights: it does not while its pattern still turns. From
const OnceMs = 2600;       // Hard shaking that the editor shows takes this long.
const FightMs = 900;       // then on it is shaken for this long, and not again: the eye finds you and glares.

let engine = null;   // The module of the pack that is shown.
let pack = "";
let visitor = null;  // The file of a pack that is shown in place of its eyes: visitor.js says what it has.
let image = null;
const modules = {};  // Those that are loaded, by their names.

function script(name) {
  return modules[name] ??= new Promise((done, failed) => {
    const tag = document.createElement("script");
    tag.src = `${name}.js`;
    tag.onload = () => done(window[name]);
    tag.onerror = () => failed(new Error(`${tag.src} is not there`));
    document.head.append(tag);
  });
}
const engines = {}, ready = {};  // `ready` has those that are here.
const load = (name) => engines[name] ??= script(`pack_${name}`).then((make) => make()).then((its) => ready[name] = its);

function button(parent, title, use) {
  const made = document.createElement("button");
  made.type = "button";
  if (title) write(made, title, "title");  // Words, as language.js has them.
  made.addEventListener("click", use);
  parent.append(made);
  return made;
}

// Gives the visitor a file: a text, or bytes.
function download(name, content, type = "text/plain") {
  const link = document.createElement("a");
  link.href = URL.createObjectURL(new Blob([content], { type }));
  link.download = name;
  link.click();
  setTimeout(() => URL.revokeObjectURL(link.href), 10000);
}

// ------------------------------------------------ The packs and the eyes ------------------------------------------

// The eyes in the order of the keys: first those of the pack, each { place, file }, then those that were made here, each
// { own }. An eye of the pack has its place in the engine, and one that was made gets a new one whenever it is shown. The
// file of a visitor shows its own eyes alone, each { place, file, inFile }, and { own } besides if it was changed.
let items = [];
let shown = null;         // The one on the screen.
const placed = new Map();  // Which eye that was made is at a place.

const Kept = "irisling.eyes.trial";  // The name under which the browser keeps them.
let made = [];
let unread = [];  // What no eye can be made of here, as it was: another pack or another version may read it.

function keep() {
  try { localStorage.setItem(Kept, `[${[...made.map(Own.save), ...unread].join(",")}]`); } catch { /* Then they live as long as the page. */ }
}
function remember() {
  let kept = [];
  try { kept = JSON.parse(localStorage.getItem(Kept) ?? "[]"); } catch { /* Nothing that this page has written. */ }
  for (const eye of kept) {
    const text = JSON.stringify(eye);
    if (Own.needsPack(eye) && eye.pack !== pack && PACKS.includes(eye.pack)) unread.push(text), late(text, eye.pack);
    else try { made.push(Own.read(engine, text)); } catch { unread.push(text); }
  }
}
// An eye that an older page has kept says only what is not as in its pack: that one is asked for the rest.
async function late(text, home) {
  let own;
  try { own = Own.read(await load(home), text); } catch { return; }  // It stays as it was.
  unread.splice(unread.indexOf(text), 1), made.push(own), keep();
  if (visitor || !shown) return;
  const { own: seen, place } = shown;
  list(), show(items.find((one) => seen ? isOwn(one, seen) : !one.own && one.place === place));
}

const nameOf = (item) => item.inFile ? nameInFile({ id: item.inFile.id, name: item.own ? item.own.name || item.inFile.id : item.inFile.name }) : (item.own ? item.own.name || word("noName") : eyeName(item.file));
const isOwn = (item, eye) => item.own === eye;

// An eye that was made here has the character of an eye of some pack. The engine that is shown takes it from the module of
// that pack. Returns false if that one is not here yet: the eye is nobody until it comes, and then it is shown anew.
function meet(own) {
  if (visitor) return true;
  const all = Own.guestsOf(own), left = all.filter((one) => !Own.met(engine, one));
  if (!left.length) return true;
  if (left.some(({ pack }) => !ready[pack])) {
    Promise.all(left.map(({ pack }) => load(pack))).then(() => {
      if (shown?.own !== own || visitor || !left.every((one) => Own.guestsOf(own).includes(one))) return;
      engine._eye_go(place(shown), 1), show(shown);
    }, console.error);
    return false;
  }
  const taken = (one) => {
    const bytes = Own.met(engine, one) || Own.packed(ready[one.pack], one);
    return bytes === true || !bytes || Own.take(engine, one, bytes);  // A pack may not have such an eye any more.
  };
  if (!left.every(taken)) forgetAll(), all.forEach(taken);
  return all.every((one) => Own.met(engine, one));
}
// The engine has room for the powers of a few characters. When it is full it forgets them all, and the eye on the screen
// begins anew.
function forgetAll() {
  engine._file_hide(), Own.forget(engine), placed.clear();
  if (shown) engine._eye_open(place(shown), crypto.getRandomValues(new Uint32Array(1))[0]);
}
// All of these at once, for a file with all of them. Returns false if there is no room.
async function meetAll(eyes) {
  const its = eyes.flatMap(Own.guestsOf), now = engine;
  await Promise.all(its.map(({ pack }) => load(pack)));
  if (now !== engine) return false;
  const all = () => its.every((one) => Own.met(engine, one) || Own.take(engine, one, Own.packed(ready[one.pack], one)));
  return all() || (forgetAll(), all());
}

function place(item) {
  if (!item.own) return item.place;
  meet(item.own);
  Own.give(engine, item.own);
  engine._own_order(items.indexOf(item));
  const at = engine._own_place();
  placed.set(at, item.own);
  return at;
}

// The pack with this name, or the file of a visitor in it: visitor.js.
async function open(name, wanted, file = null) {
  pack = name, visitor = file;
  get("edit").disabled = true;  // The eye on the screen is still one of the pack before.
  for (const tab of get("packs").children) tab.setAttribute("aria-pressed", file ? tab === file.tab : tab.dataset.pack === name);
  if (!file) get("visitor").hidden = true;  // Its tab brings the words about a file back.
  const loaded = await load(name);
  if (pack !== name || visitor !== file) return;  // Another one was chosen in the meantime.
  if (!engine) engine = loaded, remember();
  engine = loaded;
  if (file) PackFile.read(engine, file.bytes), engine._file_show();
  else engine._file_hide();
  Own.forget(engine);
  placed.clear();
  events.length = 0;
  const size = engine._eye_size();
  if (canvas.width !== size) canvas.width = canvas.height = size;
  image = context.createImageData(size, size);

  // An eye that was made here stays on the screen, but if another one is wanted.
  const own = wanted ? null : shown?.own;
  shown = null;
  list();
  const item = items.find((one) => own ? isOwn(one, own) : !one.own && one.file === wanted) ?? items[engine._eye_first()];
  if (item.own && !file) {
    await Promise.all(Own.guestsOf(item.own).map(({ pack }) => load(pack))).catch(console.error);
    if (pack !== name || visitor !== file) return;
  }
  engine._eye_open(place(item), crypto.getRandomValues(new Uint32Array(1))[0]);
  show(item);
  get("edit").disabled = false;
}

// The address has the pack and the eye, #pack/eye, and opens the page there. Another one that is put into the open page
// leads there too, and one that leads nowhere goes away again.
const sayAddress = () => history.replaceState(null, "", shown.own || visitor ? `#${pack}` : `#${pack}/${shown.file}`);
function asked() {
  try {
    const [name, eye] = decodeURIComponent(location.hash.slice(1)).split("/");
    return PACKS.includes(name) ? { name, eye } : null;
  } catch { return null; }  // It has a % that stands for no letter.
}
window.addEventListener("hashchange", () => {
  const to = asked();
  if (to && (to.name !== pack || visitor)) return open(to.name, to.eye);
  const item = to && items.find((one) => !one.own && one.file === to.eye);
  if (item && item !== shown) go(item);
  else if (shown) sayAddress();
});

// The row of the eyes.
function list() {
  const count = engine._eye_count();
  items = Array.from({ length: count }, (_, i) => ({ place: i, file: engine.UTF8ToString(engine._eye_name(i)), inFile: visitor?.eyes[i], own: visitor?.changed.get(i) }));
  if (!visitor) for (const own of made) items.push({ own });
  const row = get("eyes");
  row.replaceChildren();
  const alone = items.length < 2;
  row.hidden = get("before").hidden = get("after").hidden = get("keys").hidden = alone;
  forgetSmall(row);
  for (const item of items) {
    const it = button(row, () => nameOf(item), () => go(item));
    const picture = document.createElement("canvas");
    picture.width = picture.height = 104;
    it.append(picture);
    item.button = it;
    if (!alone) picturize(row, picture, () => drawItem(item));
  }
  const still = shown && items.find((item) => item.inFile ? item.place === shown.place : item.own ? isOwn(item, shown.own) : item.file === shown.file);
  if (still) show(still);
}
function drawItem(item) {
  if (!item.own) return engine._eye_still(item.place);
  Own.give(engine, item.own);
  return engine._own_still();
}

// To another eye, as the right key turns (1) or the left one (-1): without a side, the shorter way.
function go(item, side = 0) {
  if (!item || item === shown) return;
  const way = items.indexOf(item) - items.indexOf(shown), half = items.length / 2;
  engine._eye_go(place(item), side || (way > 0 === Math.abs(way) <= half ? 1 : -1));
  show(item);
}
function step(eyes) {
  if (items.length > 1) go(items[(items.indexOf(shown) + eyes + items.length) % items.length], eyes);
  else engine._eye_go(place(shown), eyes);  // A watch with one eye shows its change all the same.
}

// What a finger does to an eye, as eye_on_finger() counts it.
const OnFinger = ["dragDoes", "dragLooks", "dragPushes", "dragNothing"];
// Whose character an eye has that was made here.
function sayLike() {
  const { own } = shown;
  get("like").hidden = !!visitor || !own;
  if (own) write(get("like"), own.character ? () => word("likeWhom", { eye: eyeName(own.character.eye) }) : "likeNobody");
}
function sayFinger() {
  write(get("drag-does"), OnFinger[engine._eye_on_finger()]);
  write(get("tap-does"), Own.powers(engine, engine._eye_current()).length ? "tapDoes" : "tapLooks");
}
function show(item) {
  shown = item;
  sayFinger();
  write(get("name"), () => nameOf(item));
  sayAddress();
  // Who it is stands on the page of its pack. An eye that was made here has no line there, and one from a file is somebody else.
  const told = !visitor && NAMES[pack]?.told[item.file];
  get("who").hidden = !told;
  if (told) for (const line in told) write(get(`who-${line}`), () => inLanguage(told[line]));
  sayLike();
  for (const one of items) one.button.setAttribute("aria-pressed", one === item);
  // Only the row moves. scrollIntoView() would move the page as well, and hide its top.
  const row = get("eyes"), left = item.button.offsetLeft - row.offsetLeft;
  row.scrollLeft = Math.max(left + item.button.offsetWidth + 6 - row.clientWidth, Math.min(left - 6, row.scrollLeft));
  Editor.follow(item.own ?? null);
  Visitor.follow(item);
}

// The small pictures are drawn by the engine too, some between two pictures of the living eye. `draw` returns where one is.
let small = [];
function picturize(owner, picture, draw) {
  forgetPicture(picture);
  small.push({ owner, picture, draw });
}
function forgetPicture(picture) {
  small = small.filter((one) => one.picture !== picture);
}
function forgetSmall(owner) {
  small = small.filter((one) => one.owner !== owner);
}
function drawSmall() {
  const { picture, draw } = small.shift();
  const size = engine._eye_size(), at = draw();
  const still = new ImageData(new Uint8ClampedArray(engine.HEAPU8.buffer, at, size * size * 4).slice(), size, size);
  const whole = drawSmall.canvas ??= document.createElement("canvas");
  whole.width = whole.height = size;
  whole.getContext("2d").putImageData(still, 0, 0);
  const wide = size * engine._eye_iris() * 1.04, from = (size - wide) / 2;
  const to = picture.getContext("2d");
  to.imageSmoothingQuality = "high";
  to.drawImage(whole, from, from, wide, wide, 0, 0, picture.width, picture.height);
}

// ------------------------------------------------- The finger and the keys ----------------------------------------

const events = [];  // What the finger did since the last picture.
let finger = null;  // The one that is on the glass, by its number, and where it is.

function report(event, down) {
  const box = canvas.getBoundingClientRect(), scale = canvas.width / box.width;
  const x = Math.round((event.clientX - box.left) * scale), y = Math.round((event.clientY - box.top) * scale);
  finger = down ? { id: event.pointerId, x, y } : null;
  events.push([down ? 1 : 0, x, y, Math.round(event.timeStamp)]);
}
canvas.addEventListener("pointerdown", (event) => {
  if (finger || event.button) return;
  canvas.setPointerCapture(event.pointerId);
  report(event, true);
});
canvas.addEventListener("pointermove", (event) => {
  if (finger?.id === event.pointerId) report(event, true);
});
for (const end of ["pointerup", "pointercancel"])
  canvas.addEventListener(end, (event) => {
    if (finger?.id === event.pointerId) report(event, false);
  });

// The panel reports a finger that lies still, too: so there is a report for every picture.
function touch(now) {
  if (events.length) for (const event of events.splice(0)) engine._eye_touch(...event);
  else engine._eye_touch(finger ? 1 : 0, finger?.x ?? 0, finger?.y ?? 0, Math.round(now));
}

// from: the click, fight: the first of the fight after it. force: of the hand, in g. shown: how full the buttons are.
const shake = { from: 0, once: 0, held: false, on: false, fight: 0, force: 0, shown: 0 };
function hold(held) {
  if (held && !shake.held) shake.from = performance.now(), shake.fight = 0, shake.force = Weak;
  shake.held = held;
}
get("shake").addEventListener("pointerdown", () => hold(true));
get("shake").addEventListener("contextmenu", (event) => event.preventDefault());  // A long press on a phone asks for it.
for (const kind of ["keydown", "keyup"])
  get("shake").addEventListener(kind, (event) => {
    if (event.key === " ") event.preventDefault(), hold(kind === "keydown");
  });
for (const end of ["pointerup", "pointercancel", "blur"]) window.addEventListener(end, () => hold(false));
get("shake").addEventListener("click", (event) => {
  if (event.detail === 0) hold(true), hold(false);  // By the Enter key, or by a program that reads the page aloud.
});
// A hand that shakes it once, weakly or hard, until it has answered.
function shakeOnce(hard) {
  hold(true), hold(false);
  shake.once = hard ? performance.now() + OnceMs : 0;
}
function shaking(now) {
  const time = now - shake.from, hard = now < shake.once;
  if (engine._eye_fights()) shake.fight ||= now;
  const more = shake.fight ? now - shake.fight < FightMs : time < ShakeMostMs;
  const on = shake.held || hard || (shake.from > 0 && (time < ShakeMs || more));
  if (hard) shake.force = Hard;
  if (shake.held) shake.force = Weak + (Hard - Weak) * Math.min(Math.max((time - ShortMs) / (HardMs - ShortMs), 0), 1);
  engine._eye_shake(on ? shake.force : 0);
  if (on !== shake.on) get("watch").classList.toggle("shaken", shake.on = on);
}
// The buttons are filled as far as the number says that the eye gets. It falls between two strokes: they fall slower.
function showShaking(seconds) {
  const shown = Math.max(engine._eye_shaken(), shake.shown - 1.5 * seconds, 0);
  if (shown !== shake.shown) get("stage").style.setProperty("--hard", (shake.shown = shown).toFixed(2));
}

// The motion sensor of a phone. The page asks for it only when the visitor wants it, and hides the button where there is
// none. What it says goes to the engine as the sensor of the watch does there. Which axis is which does not matter: one
// stroke is compared with the next.
const sensor = { on: false, heard: false };
get("sensor").parentElement.hidden = !(window.isSecureContext && "DeviceMotionEvent" in window && matchMedia("(any-pointer: coarse)").matches);
function feel({ accelerationIncludingGravity: force, rotationRate: turn }) {
  if (typeof force?.x !== "number") return;
  const G = 9.81;
  sensor.heard = true;
  engine?._eye_feel(force.x / G, force.y / G, force.z / G, turn?.alpha ?? 0, turn?.beta ?? 0, turn?.gamma ?? 0);
}
function useSensor(on, says) {
  sensor.on = on;
  if (on) window.addEventListener("devicemotion", feel);
  else window.removeEventListener("devicemotion", feel), engine?._eye_feel(0, 0, 1, 0, 0, 0);
  write(get("sensor").querySelector("span"), on ? "sensorOff" : "sensorOn");
  write(get("sensor-says"), says || (() => ""));
}
get("sensor").addEventListener("click", async () => {
  if (sensor.on) return useSensor(false);
  let allowed = "granted";
  try { allowed = await DeviceMotionEvent.requestPermission?.() ?? allowed; } catch { allowed = "denied"; }
  if (allowed !== "granted") return useSensor(false, "sensorRefused");
  sensor.heard = false;
  useSensor(true, "sensorShake");
  setTimeout(() => {
    if (sensor.on && !sensor.heard) useSensor(false, "noSensor"), get("sensor").hidden = true;
  }, 1500);
});

get("before").addEventListener("click", () => step(-1));
get("after").addEventListener("click", () => step(1));
window.addEventListener("keydown", (event) => {
  if (event.target.closest?.("input, select, textarea, dialog") || event.ctrlKey || event.metaKey || event.altKey) return;
  if (event.key === "ArrowLeft") step(-1);
  else if (event.key === "ArrowRight") step(1);
  else if (event.key === " " && event.target === canvas && !event.repeat) tap();
  else return;
  event.preventDefault();
});
function tap() {
  const now = Math.round(performance.now()), middle = canvas.width / 2;
  events.push([1, middle, middle, now], [0, middle, middle, now + 1]);
}

// ----------------------------------------------------- The pictures -----------------------------------------------

let last = 0;
function frame(now) {
  requestAnimationFrame(frame);
  if (!engine || !shown || now - last < LeastMs) return;
  const seconds = Math.min((now - last) / 1000, LongestStep);
  last = now;
  touch(now);
  shaking(now);
  Editor.frame(seconds);
  engine._eye_draw(seconds);
  showShaking(seconds);
  const at = engine._eye_rgba();
  image.data.set(engine.HEAPU8.subarray(at, at + image.data.length));
  context.putImageData(image, 0, 0);
  if (!finger) for (const from = performance.now(); small.length;) {
    drawSmall();
    if (performance.now() - from > SmallMs) break;
  }
  rate?.(now);
}

// With ?rate in the address the page says how evenly the pictures come: those of the last ten seconds.
const rate = new URLSearchParams(location.search).has("rate") ? (() => {
  const Seconds = 10, Late = 25;  // More than one refresh of 60 in a second, in milliseconds.
  const text = document.body.appendChild(document.createElement("output"));
  text.id = "rate";
  let pictures = [], told = 0;
  document.addEventListener("visibilitychange", () => { pictures = []; });  // A page that is not seen gets no pictures.
  return (now) => {
    pictures.push({ now, work: performance.now() - now });
    while (now - pictures[0].now > Seconds * 1000) pictures.shift();
    if (now - told < 500 || pictures.length < 2) return;
    told = now;
    const time = now - pictures[0].now, gaps = pictures.slice(1).map((one, i) => one.now - pictures[i].now);
    text.textContent = word("rate", {
      rate: (gaps.length / time * 1000).toFixed(1), gap: Math.max(...gaps).toFixed(0), late: gaps.filter((gap) => gap > Late).length,
      limit: Late, ready: Math.max(...pictures.map((one) => one.work)).toFixed(1), seconds: Math.round(time / 1000),
    });
  };
})() : null;

function start() {
  Language.start();
  for (const name of PACKS) {
    const tab = button(get("packs"), () => seriesName(name), () => open(name));
    write(tab, () => packName(name));
    tab.dataset.pack = name;
  }
  const { name, eye } = asked() ?? { name: PACKS[0] };
  open(name, eye);
  requestAnimationFrame(frame);
}
