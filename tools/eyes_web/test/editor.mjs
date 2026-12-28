// What a visitor does in the editor is seen there, and is not lost: an eye that was saved can be opened, the points stay on
// the picture, the picture follows every control, a skin that was taken off comes back in its colour, and an address that is
// put into the open page leads to its eye.
//
//   node tools/eyes_web/test/editor.mjs <folder of the page>
import { resolve } from "node:path";
import { openPage } from "./small_browser.mjs";

const page = resolve(process.argv[2]);
let faults = 0;
const need = (kept, what) => { if (!kept) console.log(what), ++faults; };

const browser = openPage(page, { hash: "#gaara" }), { get, ask, settle, pictures, window, location } = browser;
const go = async (pack) => { [...get("packs").children].find((tab) => tab.dataset.pack === pack).click(); await opened(pack); };
// open() has a promise: the page has the pack as soon as its eyes are in the row.
const opened = async (pack) => { await settle(() => ask(`pack === "${pack}" && shown && items[0].file === engine.UTF8ToString(engine._eye_name(0)) && NAMES["${pack}"].eyes[items[0].file]`)); pictures(5); };
const labelled = (text) => get("style").everything.find((one) => one.tag === "label" && one.children.some((part) => part.textContent === text));
const why = (read) => { try { read(); } catch (error) { return error.words?.[0] ?? error.message; } return ""; };
const words = (key) => ask(`word("${key}")`);

await opened("gaara"), pictures(40);
// Nothing is copied while another pack loads: the eye on the screen is none of that pack.
[...get("packs").children].find((tab) => tab.dataset.pack === "hollow").click();
need(get("edit").disabled, "an eye can be copied while another pack loads");
await opened("hollow"), need(!get("edit").disabled, "no eye can be copied once the pack is there");
await go("gaara"), pictures(40);
get("edit").click(), pictures(70);
const eye = () => ask("shown.own"), saved = () => ask("Own.save(shown.own)");

// 3: the picture with the points follows every control, and not only those of the lids.
let posed = "";
const canvas = get("posed").firstElementChild;
canvas.getContext = () => ({ putImageData: ({ data }) => { posed = Buffer.from(data).toString("base64"); } });
{
  const move = (parent, i, value) => { const input = get(parent).children[i].children[1]; input.value = value, input.send("input"); };
  const follows = (what, change) => {
    pictures(5);
    const before = posed;
    change(), pictures(5);
    need(posed && posed !== before, `the picture with the points does not show another ${what}`);
  };
  const last = get("shapes").children.length - 2;
  get("shapes").children[last].click(), get("poses").children[0].click();
  follows("angle of a shape", () => move("shape", 2, 37));
  follows("number of times around", () => move("shape", 0, eye().shapes[last].times === 1 ? 2 : 1));
  follows("colour", () => { get("colour").value = "#40c0ff", get("colour").send("input"); });
  follows("pupil", () => move("pupil", 0, 0.45));
  follows("ring", () => get("rings").lastChild.click());
}

// While a hand holds a slider or chooses a colour, the living eye waits with its turn, and a small picture shows the change.
{
  const held = get("held"), input = get("pupil").children[0].children[1], turning = () => !ask("engine")._eye_formed();
  let small = 0;
  held.getContext = () => ({ putImageData: () => { ++small; } });
  pictures(120), need(held.hidden && !turning(), "a hand holds something, or the eye turns, before the test begins");
  input.send("pointerdown");
  for (const value of [0.2, 0.3, 0.4]) input.value = value, input.send("input"), pictures(20), need(!turning() && !held.hidden, `the eye turns under the hand, or the small picture is not there, at ${value}`);
  need(small === 3, `the small picture was drawn ${small} times for 3 changes`);
  window.send("pointerup"), input.send("change"), pictures(2);
  need(turning() && held.hidden, "the hand has let go, and the eye does not turn");
  pictures(120);
  get("colour").value = "#80ff40", get("colour").send("input"), pictures(30);
  need(!turning() && !held.hidden, "the eye turns while a colour is chosen");
  pictures(35), need(turning() && held.hidden, "nobody chooses a colour any more, and the eye does not turn");
  pictures(120), get("colour").value = "#80ff80", get("colour").send("input"), pictures(5), get("colour").send("change"), pictures(2);
  need(turning(), "the colour is chosen, and the eye does not turn");
  pictures(120);
}

// Which of its shapes is the pupil: one at most, that goes around once. It is kept in the file of the eye and in that of a pack.
{
  const last = get("shapes").children.length - 2, slide = (value) => { const input = get("shape").children[0].children[1]; input.value = value, input.send("input"), pictures(5); };
  const tick = () => get("opens").everything.find((one) => one.type === "checkbox"), set = (on) => { tick().checked = on, tick().send("change"), pictures(5); };
  const marked = () => eye().shapes.flatMap(({ pupil }, i) => pupil ? [i] : []).join();
  const count = () => ask("(() => { const at = engine._own_outlines(engine._eye_current()) >> 2; return Array.from({ length: engine.HEAPF32[at] }, (_, i) => engine.HEAPF32[at + 1 + 133 * i + 4]).reduce((a, b) => a + b, 0); })()");
  get("shapes").children[last].click(), slide(1);
  need(!get("opens").hidden, "a shape that stands once cannot be the pupil");
  set(true), pictures(70);
  need(marked() === String(last) && count() === 1, `the shapes ${marked()} are the pupil, and the engine has ${count()}`);
  need(ask("Own.save(Own.read(engine, Own.save(shown.own))) === Own.save(shown.own)") && /    slit=/.test(ask('Own.pattern(engine, shown.own, "x")')), "the files of the eye do not say which shape is the pupil");
  need(why(() => ask("Own.read(engine, JSON.stringify({ ...JSON.parse(Own.save(shown.own)), shapes: shown.own.shapes.map((one) => ({ ...one, times: 2, pupil: true })) }))")) === "onePupil", "a file has a pupil that goes around twice");
  slide(2), need(marked() === "" && get("opens").hidden, "a shape that goes around twice is still the pupil");
  slide(1), need(!tick().checked, "the tick comes back by itself");
}

// 4: the colour of the skin.
{
  const tick = (on) => { const input = labelled(words("skinToRim")).querySelector("input"); input.checked = on, input.send("change"), pictures(5); };
  tick(false), tick(true);
  const input = get("style").everything.find((one) => one.tag === "input" && one.type === "color" && one.value === ask("Own.whole(engine, shown.own).skin"));
  input.value = "#285078", input.send("input"), input.send("change");
  const skin = ["skin", "skin_full", "skin_end"], now = () => JSON.stringify(skin.map((name) => ask("Own.whole(engine, shown.own)")[name])), before = now();
  need(before.includes("#285078"), `the skin is ${before}, and not the colour that was chosen`);
  tick(false), need(now() !== before, "the skin does not come off");
  tick(true), need(now() === before, `the skin comes back as ${now()}, and was ${before}`);
}

// 1 and 2: corners that this pack takes and another one refuses.
{
  ask(`Own.restyle(engine, shown.own, [["inner", [-3.491, 0]], ["outer", [3.491, 0]], ["wide_upper", [0.001, -6.815, 1.05]], ["wide_lower", [0, 6.665, 1.1]],
       ["rest_upper", [0.001, -7.2, 0.8]], ["rest_lower", [0, 5.867, 1.2]], ["glare_upper", [0.001, -6.873, 0.8]], ["glare_lower", [0, 5.6, 1.2]],
       ["shut", [-0.041, 0.092, 1.2]]])`);
  need(!ask("Own.wrong(engine, shown.own)"), `the pack gaara refuses the lids already: ${ask("Own.wrong(engine, shown.own)")}`);
  await go("byakugan");
  need(eye()?.style.inner, "the eye that was made does not stay on the screen in another pack");
  need(ask("Own.wrong(engine, shown.own)"), "the pack byakugan takes the lids of gaara: this test needs others");
  for (let i = 0; i < get("poses").children.length; ++i) {
    get("poses").children[i].click();
    for (const point of get("posed").children.filter((one) => one.tag === "button")) {
      const [x, y] = [point.style.left, point.style.top].map((text) => parseFloat(text) / 50 - 1);
      need(Math.hypot(x, y) <= 1, `${get("poses").children[i].textContent}: a point lies at ${point.style.left}, ${point.style.top}, beside the picture`);
    }
  }
  // One that is held there comes along at once.
  const point = get("posed").children.find((one) => one.className === "corner"), at = parseFloat(point.style.left);
  point.send("pointerdown", { pointerId: 1, clientX: 100, clientY: 100 });
  point.send("pointermove", { pointerId: 1, clientX: 100 + Math.sign(50 - at) * 60, clientY: 100 });
  need(Math.abs(parseFloat(point.style.left) - at) > 5, `a point at the edge is moved by 60 pixels, and goes from ${at} to ${point.style.left}`);
  point.send("pointerup", { pointerId: 1 });
}
{
  ask(`Own.restyle(engine, shown.own, [["inner", [-3.491, 0]], ["outer", [3.491, 0]]])`);
  const wrong = ask("Own.wrong(engine, shown.own)"), before = saved();
  need(wrong, "the lids are right: this test needs wrong ones");
  let file = "";
  ask("(use) => { download = use; }")((_, text) => { file = text; });
  get("save").click();
  need(file === before, "the eye is not saved");
  need(get("wrong").textContent.includes(ask("sentence")(wrong)), `the page saves an eye that breaks a rule, and says "${get("wrong").textContent}"`);
  const count = ask("made.length");
  get("file").files = [{ size: file.length, text: async () => file }], get("file").send("change");
  const said = get("wrong").textContent;
  await settle(() => ask("made.length") > count || get("wrong").textContent !== said);
  pictures(5);
  need(ask("made.length") === count + 1, `the page does not open what it has saved: "${get("wrong").textContent}"`);
  need(saved() === file, "the eye that is opened is not the one that was saved");
  need(get("style-wrong").textContent, "an eye that breaks a rule is opened, and nothing says so");
}

// 6: another address in the open page.
{
  const visit = (hash) => { location.hash = hash, window.send("hashchange"); };
  get("done").click();
  const [first, second] = ["itachi", "madara"];
  for (const [hash, pack, file] of [[`#uchiha/${first}`, "uchiha", first], [`#uchiha/${second}`, "uchiha", second], ["#example", "example", null]]) {
    visit(hash);
    const there = () => ask("pack") === pack && ask("shown") && !ask("shown.own") && (!file || ask("shown.file") === file);
    await Promise.race([settle(there), new Promise((done) => setTimeout(done, 5000))]);
    need(there(), `the address ${hash} leads to ${ask("pack")}/${ask("shown?.file")}`);
    pictures(70);
  }
  for (const hash of ["#nobody/here", "#%E0%A4%A"]) {
    visit(hash);
    need(ask("shown") && location.hash.startsWith("#example/"), `after an address that leads nowhere, ${hash}, the page has ${location.hash}`);
  }
}

console.log(faults ? `${faults} faults` : "what is done in the editor is seen there and kept");
process.exit(faults ? 1 : 0);
