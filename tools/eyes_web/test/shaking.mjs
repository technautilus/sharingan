// The shaking of the page: a short press shakes weakly, holding the button grows to the hardest, and a phone that is shaken
// gives what the hand of the page gives. How hard it is comes from the class of the watch, engine/model/shaking.h.
//
//   node tools/eyes_web/test/shaking.mjs <folder of the page>
import { createRequire } from "node:module";
import { join, resolve } from "node:path";
import { openPage } from "./small_browser.mjs";

const page = resolve(process.argv[2]), require = createRequire(import.meta.url);
let faults = 0;
const need = (kept, what) => { if (!kept) console.log(what), ++faults; };
const mean = (all) => all.reduce((sum, one) => sum + one, 0) / all.length;

// ----------------------------------------------------- The engine ------------------------------------------------------

// The same strokes, once by the hand and once as a sensor says them: the eye is shaken as hard.
const engine = await require(join(page, "pack_uchiha.js"))(), Step = 0.017;
function strengths(force, felt) {
  engine._eye_open(3, 1), engine._eye_shake(0);
  const all = [];
  for (let i = 0; i < 400; ++i) {
    engine._eye_touch(0, 0, 0, 17 * i);
    const on = i >= 200, x = force * Math.sin(2 * Math.PI * 4 * Math.fround(Step) * (i - 199));
    if (felt) engine._eye_feel(on ? x : 0, 0, 1, 0, 0, 0);
    else engine._eye_shake(on ? force : 0);
    engine._eye_draw(Step), all.push(engine._eye_shaken());
  }
  return all;
}
const last = (all) => mean(all.slice(-120));
for (const [force, least, most] of [[0.8, 0.2, 0.35], [1.5, 0.35, 0.65], [3, 0.8, 1]]) {
  const hand = strengths(force, false), phone = strengths(force, true);
  need(hand.slice(0, 200).every((one) => one === 0), "the eye is shaken before anybody shakes it");
  need(last(hand) >= least && last(hand) <= most, `${force} g shakes with ${last(hand).toFixed(2)}, and not with ${least} to ${most}`);
  need(hand.every((one, i) => Math.abs(one - phone[i]) < 0.01), `${force} g of a sensor shake otherwise than the hand`);
}
need(last(strengths(0, true)) === 0, "a phone that lies still shakes the eye");

// ------------------------------------------------------ The page -------------------------------------------------------

const open = async (more) => {
  const browser = openPage(page, { hash: "#uchiha/itachi", ...more });
  await browser.settle(() => browser.ask("shown"));
  browser.pictures(200);
  browser.record = (count) => Array.from({ length: count }, () => (browser.pictures(1), browser.ask("engine")._eye_shaken()));
  browser.bar = () => Number(browser.get("stage").style["--hard"] ?? 0);
  return browser;
};
const Second = 59;
{
  const browser = await open(), { get, window, record, bar, ask } = browser, button = get("shake");
  need(get("sensor").parentElement.hidden, "a computer without a sensor is asked for it");
  const shaken = (all) => all.filter((one) => one > 0);

  // A short press: weak, and it ends by itself.
  button.send("pointerdown"), browser.pictures(5), window.send("pointerup");
  const short = record(3 * Second);
  need(shaken(short).length > 30 && Math.max(...short) < 0.4, `a short press shakes with up to ${Math.max(...short).toFixed(2)}, ${shaken(short).length} pictures long`);
  need(short.slice(-Second).every((one) => one === 0) && bar() === 0 && !get("watch").className, "a short press does not end");

  // Held, with the finger and with the space bar: it grows, and stays at the hardest for as long as it is held.
  for (const [what, down, up] of [["the button", () => button.send("pointerdown"), () => window.send("pointerup")],
                                  ["the space bar", () => button.send("keydown", { key: " " }), () => button.send("keyup", { key: " " })]]) {
    browser.pictures(8 * Second), down();
    const held = record(5 * Second), half = held.slice(0, Second), hard = held.slice(2 * Second);
    need(mean(half) < 0.5 && mean(hard) > 0.8 && Math.min(...hard) > 0.6, `${what} held: ${mean(half).toFixed(2)} in the first second, then ${mean(hard).toFixed(2)}, and ${Math.min(...hard).toFixed(2)} at least`);
    need(bar() > 0.8 && ask("engine")._eye_fights(), `${what} held: the bar is at ${bar()}`);
    up();
    need(record(Second).slice(-20).every((one) => one === 0), `${what} is let go, and it shakes on`);
  }
  // Enter is a click without a press, and as weak as one after the button was held.
  browser.pictures(8 * Second), button.send("click", { detail: 0 });
  const enter = record(3 * Second);
  need(shaken(enter).length > 30 && Math.max(...enter) < 0.4, `Enter shakes with up to ${Math.max(...enter).toFixed(2)}`);
}

// A phone. `answer` is what its owner says when the browser asks.
const phone = (answer) => class { static requestPermission = answer && (async () => answer); };
for (const [what, motion, says] of [["Android", phone(), "sensorShake"], ["an iPhone", phone("granted"), "sensorShake"], ["an iPhone that says no", phone("denied"), "sensorRefused"]]) {
  const browser = await open({ motion }), { get, window, bar, ask } = browser, said = () => get("sensor-says").textContent;
  need(!get("sensor").parentElement.hidden, `${what}: no button for the sensor`);
  const press = async (until) => { get("sensor").click(), await browser.settle(() => said() === (until ? ask("word")(until) : "")); };
  await press(says);
  let time = 0;
  const strokes = (count) => { for (let i = 0; i < count; ++i) {
    window.send("devicemotion", { accelerationIncludingGravity: { x: 9.81 * 3 * Math.sin(8 * Math.PI * (time += 0.017)), y: 0, z: 9.81 }, rotationRate: null }), browser.pictures(1);
  } };
  strokes(2 * Second);
  const on = says === "sensorShake";
  need(on ? bar() > 0.7 && ask("engine")._eye_fights() : bar() === 0, `${what}: the bar is at ${bar()} when the phone is shaken`);
  if (!on) continue;
  await press(""), strokes(2 * Second);
  need(bar() === 0, `${what}: the sensor is off, and the eye is shaken`);
  // A device that has the event and no sensor.
  await press("sensorShake"), browser.pictures(2 * Second);
  need(said() === ask("word")("noSensor") && get("sensor").hidden, `${what} without a sensor: "${said()}"`);
}

console.log(faults ? `${faults} faults` : "a short press shakes weakly, a held button as hard as can be, and a phone as the hand that shakes it");
process.exit(faults ? 1 : 0);
