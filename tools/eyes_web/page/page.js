// The page: it passes the finger, the keys and the time to the engine, and puts the pictures that the engine draws onto
// the canvas. Nothing of the eye is drawn here. What the calls mean is said in ../eye_api.h.
"use strict";

const get = (id) => document.getElementById(id);
const canvas = get("eye"), context = canvas.getContext("2d", { alpha: false });

// The panel of the watch shows 59 pictures a second. A faster screen skips one here and there.
const LeastMs = 13;
const LongestStep = 0.05;  // Seconds: after a pause the eye goes on where it was.
const ShakeMs = 1200;      // A click alone shakes the watch this long, and
const ShakeMostMs = 8000;  // up to this long until the eye fights: it does not while its pattern still turns.

let engine = null;   // The module of the pack that is shown.
let pack = "";
let image = null;
const modules = {};  // Those that are loaded, by the names of their packs.

const spoken = (file) => file[0].toUpperCase() + file.slice(1).replaceAll("_", " ");
const nameOf = (eye) => engine.UTF8ToString(engine._eye_name(eye));

function load(name) {
  return modules[name] ??= new Promise((done, failed) => {
    const script = document.createElement("script");
    script.src = `pack_${name}.js`;
    script.onload = () => window[`pack_${name}`]().then(done, failed);
    script.onerror = () => failed(new Error(`${script.src} is not there`));
    document.head.append(script);
  });
}

// ------------------------------------------------ The packs and the eyes ------------------------------------------

function button(parent, title, use) {
  const made = document.createElement("button");
  made.title = title;
  made.addEventListener("click", use);
  parent.append(made);
  return made;
}

async function open(name, eye) {
  pack = name;
  for (const tab of get("packs").children) tab.setAttribute("aria-pressed", tab.dataset.pack === name);
  const loaded = await load(name);
  if (pack !== name) return;  // Another one was chosen in the meantime.
  engine = loaded;
  const names = Array.from({ length: engine._eye_count() }, (_, i) => nameOf(i));
  const first = names.includes(eye) ? names.indexOf(eye) : engine._eye_first();
  engine._eye_open(first, crypto.getRandomValues(new Uint32Array(1))[0]);
  const size = engine._eye_size();
  if (canvas.width !== size) canvas.width = canvas.height = size;
  image = context.createImageData(size, size);
  events.length = 0;
  shown = -1;

  const strip = get("eyes");
  strip.replaceChildren();
  strip.hidden = names.length < 2;
  get("before").hidden = get("after").hidden = get("keys").hidden = names.length < 2;
  small.length = 0;
  names.forEach((file, i) => {
    const made = button(strip, spoken(file), () => go(i));
    const picture = document.createElement("canvas");
    picture.width = picture.height = 104;
    made.append(picture);
    if (names.length > 1) small.push({ eye: i, picture });
  });
}

// The way there is that of the key: the shorter one.
function go(eye) {
  const count = engine._eye_count(), way = (eye - engine._eye_current() + count) % count;
  if (way) engine._eye_step(way <= count / 2 ? way : way - count);
}

// The eye that is on the screen now, once it is another one.
let shown = -1;
function tell() {
  const eye = engine._eye_current();
  if (eye === shown) return;
  shown = eye;
  const file = nameOf(eye);
  get("name").textContent = spoken(file);
  history.replaceState(null, "", `#${pack}/${file}`);
  [...get("eyes").children].forEach((made, i) => {
    made.setAttribute("aria-pressed", i === eye);
    if (i === eye) made.scrollIntoView({ block: "nearest", inline: "nearest" });
  });
}

// The small pictures are drawn by the engine too, one between two pictures of the living eye.
const small = [];
function drawSmall() {
  const { eye, picture } = small.shift();
  const size = engine._eye_size(), at = engine._eye_still(eye);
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

const shake = { from: 0, held: false, on: false };
function hold(held) {
  if (held && !shake.held) shake.from = performance.now();
  shake.held = held;
}
get("shake").addEventListener("pointerdown", () => hold(true));
for (const end of ["pointerup", "pointercancel", "blur"]) window.addEventListener(end, () => hold(false));
get("shake").addEventListener("click", (event) => {
  if (event.detail === 0) hold(true), hold(false);  // By the keyboard.
});
function shaking(now) {
  const time = now - shake.from;
  const on = shake.held || (shake.from > 0 && (time < ShakeMs || (time < ShakeMostMs && !engine._eye_fights())));
  if (on === shake.on) return;
  shake.on = on;
  get("watch").classList.toggle("shaken", on);
  engine._eye_shake(on ? 1 : 0);
}

const step = (eyes) => engine && engine._eye_count() > 1 && engine._eye_step(eyes);
get("before").addEventListener("click", () => step(-1));
get("after").addEventListener("click", () => step(1));
window.addEventListener("keydown", (event) => {
  if (event.target.closest("input, select, textarea, dialog") || event.ctrlKey || event.metaKey || event.altKey) return;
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
  if (!engine || now - last < LeastMs) return;
  const seconds = Math.min((now - last) / 1000, LongestStep);
  last = now;
  touch(now);
  shaking(now);
  engine._eye_draw(seconds);
  const at = engine._eye_rgba();
  image.data.set(engine.HEAPU8.subarray(at, at + image.data.length));
  context.putImageData(image, 0, 0);
  tell();
  if (small.length && !finger) drawSmall();
}

for (const name of PACKS) button(get("packs"), "", () => open(name)).append(spoken(name));
[...get("packs").children].forEach((tab, i) => { tab.dataset.pack = PACKS[i]; tab.removeAttribute("title"); });
const [asked, eye] = decodeURIComponent(location.hash.slice(1)).split("/");
open(PACKS.includes(asked) ? asked : PACKS[0], eye);
requestAnimationFrame(frame);
