// The lids help: a point that is dragged takes along what stands in its way, stops at its limit and says why, and a style
// that is refused can be repaired.
//
//   node tools/eyes_web/test/help.mjs <folder of the page>
import { readFileSync } from "node:fs";
import { createRequire } from "node:module";
import { dirname, join, resolve } from "node:path";
import { fileURLToPath } from "node:url";
import { openPage } from "./small_browser.mjs";

const page = resolve(process.argv[2]), require = createRequire(import.meta.url), root = resolve(dirname(fileURLToPath(import.meta.url)), "../../..");
const Own = require(join(page, "own.js")), Help = require(join(page, "help.js"))(Own);
let faults = 0;
const need = (kept, what) => { if (!kept) console.log(what), ++faults; };

// Every rule has a way out, or is a limit of the hand alone: the range of a number, the side of a corner. The colours are
// always those of the panel here.
const { en } = new Function(`${readFileSync(join(page, "words.js"), "utf8")} return WORDS;`)();
const Limits = ["a number of the style is outside its range", "the inner corner of Shape lies at the left", "is a colour that the panel has"];
for (const says of Object.keys(en.refusals))
  need(Help.known(says) !== Limits.some((words) => says.includes(words)), `help.js has no way out of this, or it is a limit and has one: "${says}"`);
const rules = readFileSync(join(root, "tests/eye_style_rules.h"), "utf8").match(/\bneed\(/g).length;
need(rules >= 18, `there are only ${rules} rules`);

const browser = openPage(page, { hash: "#gaara" }), { get, ask, settle, pictures } = browser;
const go = async (pack) => {
  [...get("packs").children].find((tab) => tab.dataset.pack === pack).click();
  await settle(() => ask(`pack === "${pack}" && shown && items[0].file === engine.UTF8ToString(engine._eye_name(0)) && NAMES["${pack}"].eyes[items[0].file]`)), pictures(5);
};
await settle(() => ask("shown")), pictures(40);
const wrong = () => ask("Own.wrong(engine, shown.own)"), style = () => JSON.stringify(ask("Own.whole(engine, shown.own)"));
const give = (numbers) => { ask("(numbers) => { Own.restyle(engine, shown.own, numbers); }")(numbers), get("poses").children[0].click(); };

// Every point of a new copy to the four edges of the picture, in the pack with the largest iris, in one with a small one, and in the default.
let dragged = 0, stopped = 0, along = 0;
for (const pack of ["uchiha", "gaara", "byakugan"]) {
  await go(pack), get("edit").click(), pictures(70);
  need(!wrong(), `${pack}: the copy is refused already`);
  const fresh = JSON.parse(style()), poses = get("poses").children.length;
  for (let pose = 0; pose < poses; ++pose) for (let i = 0; ; ++i) {
    get("poses").children[pose].click();
    const points = get("posed").children.filter((one) => one.tag === "button");
    if (i >= points.length) break;
    if (pose && points[i].className === "corner") continue;  // The corners are the same in every pose.
    for (const [x, y] of [[1, 0], [-1, 0], [0, 1], [0, -1]]) {
      give(Object.entries(fresh)), get("poses").children[pose].click();
      const before = style(), point = get("posed").children.filter((one) => one.tag === "button")[i], at = [point.style.left, point.style.top].map((text) => parseFloat(text) / 100 * 466);
      const move = (toX, toY) => point.send("pointermove", { pointerId: 1, clientX: toX, clientY: toY });
      point.send("pointerdown", { pointerId: 1, clientX: at[0], clientY: at[1] });
      move(233 + 0.96 * 233 * x, 233 + 0.96 * 233 * y), ++dragged;
      const said = get("style-wrong").textContent, name = `${pack}: ${point.title} to ${x}, ${y}`;
      need(!wrong(), `${name}: the build refuses the lids: ${wrong()}`);
      need(!said || said.startsWith(en.stopsHere.replace("{text}", "")), `${name}: the page says "${said}", as if the eye were wrong`);
      need(said || style() !== before, `${name}: nothing moves, and the page does not say why`);
      stopped += !!said, along += !!get("style-moved").textContent;
      move(at[0], at[1]);  // Back where it was, and all that went with it too.
      const own = Object.keys(fresh).filter((key) => ask("(name) => fieldText({ name, text: Own.table(engine).fields.find((one) => one.name === name).text })")(key) === point.title);
      const other = Object.entries(JSON.parse(style())).filter(([key, value]) => !own.includes(key) && [value].flat().some((one, k) => typeof one === "number" && Math.abs(one - [fresh[key]].flat()[k]) > 0.02));
      need(!other.length && !get("style-moved").textContent, `${name}, and back: ${other.map(([key]) => key)} did not come back`);
      point.send("pointerup", { pointerId: 1 });
    }
  }
  get("delete").click(), get("delete").click(), pictures(5);
}
need(along >= 5 && stopped > along, `of ${dragged} points ${along} took others along, and ${stopped} stopped at a limit`);

// A larger iris takes the corners along, so that they stay on the screen. Undo is one step.
await go("uchiha"), get("edit").click(), pictures(70);
{
  const size = ask("Own.table(engine).pack.iris_size"), input = get("style").everything.find((one) => one.tag === "label" && one.children.some((part) => part.textContent === "Iris size")).querySelector("input");
  give([["iris_size", Own.round(size * 0.7, 3)], ["inner", [-3, 0]], ["outer", [3, 0]]]);
  give(Object.entries((() => { const eye = structuredClone(ask("shown.own")); Help.follow(ask("engine"), eye); return eye.style; })()));
  need(!wrong(), `the eye with a small iris is refused: ${wrong()}`);
  const corners = () => JSON.parse(style()).outer[0], before = corners();
  const now = get("style").everything.find((one) => one.tag === "label" && one.children.some((part) => part.textContent === "Iris size")).querySelector("input");
  now.value = size, now.send("input"), now.send("change"), pictures(5);
  need(JSON.parse(style()).iris_size === size && !wrong() && corners() < before, `a larger iris: ${JSON.parse(style()).iris_size} of ${size}, the corner goes from ${before} to ${corners()}, "${wrong()}"`);
  need(/Left corner.*Right corner/.test(get("style-moved").textContent), `the page says "${get("style-moved").textContent}" and does not name the corners`);
}
// Round ends take the tips of the line away, and a tip takes the round ends away. Back on the way, both are as they were.
{
  const numbers = () => { const { round, tip_in, tip_out } = JSON.parse(style()); return [round, tip_in, tip_out].join(); };
  const slide = (name, ...values) => {
    const input = get("style").everything.find((one) => one.tag === "label" && one.children.some((part) => part.textContent === name)).querySelector("input");
    return values.map((value) => { input.value = value, input.send("input"); return numbers(); }).concat((input.send("change"), pictures(5), numbers()));
  };
  give([["round", 0], ["tip_in", 0.2], ["tip_out", 0.3], ["tip_out_drop", 0]]);
  need(!wrong(), `the tips are refused: ${wrong()}`);
  const round = slide("Round", 0.5, 0, 0.5), tip = slide("Tip out", 0.4);
  need(round.join(" ") === "0.5,0,0 0,0.2,0.3 0.5,0,0 0.5,0,0", `Round and the tips are ${round.join(" ")}`);
  need(tip.at(-1) === "0,0,0.4" && !wrong(), `a tip at a round end gives ${tip.at(-1)}`);
}
// Two streaks of blood that come near to each other.
give([["blood_left", 1], ["blood_right", 1.42]]);
need(wrong() && !get("style-repair").hidden, "two streaks of blood on each other cannot be repaired");
get("style-repair").click(), need(!wrong(), `after the repair: ${wrong()}`);
give([["blood_left", -1.12]]);
// Repair: a corner beyond the screen, lids over the iris, and an iris for which the pack has no room.
for (const [what, numbers, button] of [["corners beyond the screen", [["inner", [-3.9, 0]], ["outer", [3.9, 0]]], en.repair], ["a lid over the iris", [["wide_upper", [0, -0.5, 1]]], en.repair],
                                       ["a lid at rest over the pupil", [["rest_upper", [0, 0.9, 1]]], en.repair], ["an iris too large for the pack", [["iris_size", 0.6]], en.makeFit]]) {
  const fresh = style();
  give(numbers);
  need(wrong() && get("style-wrong").textContent === ask("sentence")(wrong()), `${what}: the page says "${get("style-wrong").textContent}"`);
  need(!get("style-repair").hidden && get("style-repair").textContent === button, `${what}: there is no button "${button}"`);
  get("style-repair").click(), pictures(5);
  need(!wrong() && get("style-repair").hidden && !get("style-wrong").textContent && get("style-moved").textContent, `${what}: after the repair: ${wrong()}`);
  give(Object.entries(JSON.parse(fresh)));
}

if (faults) process.exit(1);
console.log(`${dragged} points were dragged to the edge: ${along} took others along, ${stopped} stopped where the page says why, and no eye was refused`);
