// The editor of an eye that was made here. It changes the object that own.js describes, and the engine shows the new eye
// through a change from the old one, as the watch shows any other.
"use strict";

const Editor = (() => {
  let eye = null;       // The one on the screen, if it was made here.
  let editing = false;
  let changed = false;  // The engine has not shown the last change yet.
  let stop = 0, shape = 0, ring = 0;  // The colour, the shape and the ring that the controls are for.
  let shelfFor = "";    // What a click on the shelf does: "add", "swap", or nothing.
  const MostStops = 24;

  function follow(own) {
    if (own !== eye) stop = shape = ring = 0, shelfFor = "";
    eye = own;
    write(get("edit"), own ? "edit" : "makeOwn");
    if (!own) editing = false;
    layout();
  }
  function layout() {
    get("editor").hidden = !editing;
    get("edit").parentElement.hidden = editing;
    document.body.classList.toggle("editing", editing);
    if (editing) draw(), Cost.ask();
    else Cost.stop();
  }

  // Something of the eye is another now.
  function change() {
    changed = true;
    keepSoon();
    Cost.ask();
  }
  let waiting = 0;
  function keepSoon() {
    clearTimeout(waiting);
    waiting = setTimeout(keep, 300);
  }

  // Before every picture. A change waits until the one before it has its shapes: so a slider that moves on and on is
  // seen all the way, and not only at its end.
  function frame() {
    if (changed && eye && engine._eye_formed()) tell();
  }
  function tell() {
    changed = false;
    engine._eye_go(place(shown), 1);
    sync();
    const picture = shown.button.querySelector("canvas");
    picturize(get("eyes"), picture, () => drawItem(shown.own ? shown : items[0]));
  }

  // --------------------------------------------------- Controls --------------------------------------------------

  let sliders = [];
  const sync = () => sliders.forEach((one) => one());  // The engine may have set something back.
  function slider(parent, name, [least, most, step], read, set, spell) {
    const label = document.createElement("label"), input = document.createElement("input"), out = document.createElement("output");
    label.className = "slider";
    Object.assign(input, { type: "range", min: least, max: most, step });
    const called = document.createElement("span"), spelt = () => write(out, () => spell(read()));
    write(called, name);
    const show = () => { input.value = read(); spelt(); };
    input.addEventListener("input", () => { set(Number(input.value)); spelt(); change(); });
    label.append(called, input, out);
    parent.append(label);
    sliders.push(show);
    show();
  }
  const percent = (value) => word("percent", { n: Math.round(value * 100) });
  const signed = (value) => (value > 0 ? "+" : "") + percent(value);

  function chips(parent, count, chosen, choose, fill) {
    parent.replaceChildren();
    for (let i = 0; i < count; ++i) {
      const chip = button(parent, "", () => { choose(i); draw(); });
      chip.setAttribute("aria-pressed", i === chosen);
      fill(chip, i);
    }
  }
  function plus(parent, title, can, use) {
    const more = button(parent, title, use);
    more.className = "plus";
    more.textContent = "+";
    more.disabled = !can;
    return more;
  }
  function removes(parent, use) {
    const less = button(parent, "", use);
    less.className = "small";
    write(less, "remove");
    return less;
  }

  // A shape alone, on a pale iris.
  function picture(owner, parent, alone) {
    const canvas = document.createElement("canvas");
    canvas.width = canvas.height = 88;
    parent.append(canvas);
    picturize(owner, canvas, () => {
      Own.give(engine, { kind: "", white: true, tags: [], colours: [[0, "#dcdce4"], [1, "#dcdce4"]], shapes: [{ ...alone }], rings: [], pupil: 0, core: [0, 0],
        upright: 0, turns: true });
      return engine._own_still();
    });
  }

  function draw() {
    sliders = [];
    if (document.activeElement !== get("title")) get("title").value = eye.name;
    drawColours();
    drawShapes();
    get("pupil").replaceChildren();
    slider(get("pupil"), "size", [0, 0.6, 0.005], () => eye.pupil, (value) => { eye.pupil = value; }, percent);
    drawRings();
    get("upright").replaceChildren();
    slider(get("upright"), "upright", [0, Own.MostUpright, 1], () => eye.upright, (value) => { eye.upright = value; },
           (value) => word(value === 0 ? "uprightFree" : value === 1 ? "uprightOne" : "uprightWays", { n: value }));
    get("turns").checked = eye.turns;
    get("turns").onchange = (event) => { eye.turns = event.target.checked; change(); };
  }

  function drawColours() {
    const bar = get("bar"), stops = eye.colours;
    stop = Math.min(stop, stops.length - 1);
    const paint = () => {
      bar.style.background = `linear-gradient(90deg, ${stops.map(([at, colour]) => `${colour} ${at * 100}%`).join(", ")})`;
      [...bar.children].forEach((handle, i) => {
        handle.style.left = `${stops[i][0] * 100}%`;
        handle.style.background = stops[i][1];
        handle.setAttribute("aria-pressed", i === stop);
      });
      get("colour").value = stops[stop][1];
      const at = stops[stop][0];
      write(get("where"), at === 0 ? "inTheMiddle" : at === 1 ? "atTheRim" : () => word("wayOut", { part: percent(at) }));
      get("colour-off").hidden = stop === 0 || stop === stops.length - 1;
    };
    bar.replaceChildren();
    stops.forEach((one, i) => {
      const handle = button(bar, "", () => { stop = i; paint(); });
      write(handle, ["colourNumber", { n: i + 1 }], "aria-label");
      const move = (at) => {
        if (i === 0 || i === stops.length - 1) return;
        one[0] = Own.round(Math.min(Math.max(at, stops[i - 1][0] + 0.01), stops[i + 1][0] - 0.01), 3);
        paint(), change();
      };
      handle.addEventListener("pointerdown", (event) => { stop = i; paint(); handle.setPointerCapture(event.pointerId); });
      handle.addEventListener("pointermove", (event) => {
        if (!handle.hasPointerCapture(event.pointerId) || !event.buttons) return;
        const box = bar.getBoundingClientRect();
        const at = (event.clientX - box.left) / box.width;
        if (Math.abs(at - one[0]) * box.width >= 2) move(at);
      });
      handle.addEventListener("keydown", (event) => {
        const way = { ArrowLeft: -0.01, ArrowRight: 0.01 }[event.key];
        if (way) event.stopPropagation(), event.preventDefault(), move(one[0] + way);
      });
    });
    bar.onclick = (event) => {
      if (event.target !== bar || stops.length >= MostStops) return;
      const box = bar.getBoundingClientRect(), at = Own.round((event.clientX - box.left) / box.width, 3);
      const next = stops.findIndex(([place]) => place > at), before = stops[next - 1], after = stops[next];
      if (next < 1 || at - before[0] < 0.01 || after[0] - at < 0.01) return;
      const part = (at - before[0]) / (after[0] - before[0]), of = (colour, i) => parseInt(colour.slice(i, i + 2), 16);
      const mixed = [1, 3, 5].map((i) => Math.round(of(before[1], i) + (of(after[1], i) - of(before[1], i)) * part));
      stops.splice(next, 0, [at, "#" + mixed.map((value) => value.toString(16).padStart(2, "0")).join("")]);
      stop = next;
      drawColours(), change();
    };
    get("colour").oninput = (event) => { stops[stop][1] = event.target.value; paint(); change(); };
    get("colour-off").onclick = () => { stops.splice(stop--, 1); drawColours(); change(); };
    paint();
  }

  function drawShapes() {
    const row = get("shapes"), controls = get("shape");
    shape = Math.min(shape, eye.shapes.length - 1);
    const now = eye.shapes[shape];
    forgetSmall(row);
    chips(row, eye.shapes.length, shape, (i) => { shape = i; shelfFor = ""; }, (chip, i) => {
      const { from } = eye.shapes[i];
      write(chip, () => eyeName(from), "title");
      picture(row, chip, eye.shapes[i]);
    });
    const more = plus(row, "anotherShape", Own.room(engine, eye) > 0, () => { shelfFor = shelfFor === "add" ? "" : "add"; draw(); });
    more.setAttribute("aria-pressed", shelfFor === "add");
    controls.replaceChildren();
    if (now && shelfFor !== "add") {
      const most = Math.min(Math.floor(Own.room(engine, eye, now) / Own.outlines(engine, now)), 24);
      // Its small picture is drawn again once the eye has it.
      const set = (change) => (value) => { change(value); picturizeShape(); };
      const picturizeShape = () => {
        const chip = row.children[shape];
        forgetPicture(chip.querySelector("canvas"));
        chip.replaceChildren();
        picture(row, chip, now);
      };
      slider(controls, "timesAround", [1, most, 1], () => now.times, set((value) => { now.times = value; }), String);
      slider(controls, "furtherOut", [-1, 1, 0.01], () => now.out, set((value) => { now.out = value; }), signed);
      slider(controls, "angle", [-180, 180, 1], () => now.turn, set((value) => { now.turn = value; }), (value) => `${value}°`);
      const line = document.createElement("div");
      line.className = "line";
      const swap = button(line, "", () => { shelfFor = shelfFor === "swap" ? "" : "swap"; draw(); });
      swap.className = "small";
      write(swap, "swapShape");
      if (eye.shapes.length > 1) removes(line, () => { eye.shapes.splice(shape, 1); draw(); change(); });
      controls.append(line);
    }
    drawShelf();
  }

  // Every black piece of every drawing of the repository, each once.
  function drawShelf() {
    const shelf = get("shelf");
    shelf.hidden = !shelfFor;
    if (shelf.hidden) return forgetSmall(shelf), shelf.replaceChildren();
    if (shelf.children.length) return;
    Own.shelf(engine).forEach((from, drawing) => {
      const drawn = JSON.parse(engine.UTF8ToString(engine._shelf_eye(drawing))).shapes;
      drawn.forEach((one, piece) => {
        if (engine._shelf_known(drawing, piece)) return;
        const chip = button(shelf, () => eyeName(from), () => take(one));
        picture(shelf, chip, one);
      });
    });
  }
  function take(one) {
    const room = Own.room(engine, eye, shelfFor === "swap" ? eye.shapes[shape] : undefined);
    const times = Math.min(one.times, Math.floor(room / Own.outlines(engine, one)));
    if (times < 1) return complain(["noRoom", { most: engine._own_most() }]);
    complain("");
    if (shelfFor === "swap") eye.shapes[shape] = { ...one, times };
    else shape = eye.shapes.push({ ...one, times }) - 1;
    shelfFor = "";
    draw(), change();
  }

  function drawRings() {
    const row = get("rings"), controls = get("ring");
    ring = Math.max(Math.min(ring, eye.rings.length - 1), 0);
    chips(row, eye.rings.length, ring, (i) => { ring = i; }, (chip, i) => { chip.textContent = i + 1; });
    plus(row, "anotherRing", eye.rings.length < 12, () => { ring = eye.rings.push([0.6, 0.03, 0.6]) - 1; draw(); change(); });
    controls.replaceChildren();
    const now = eye.rings[ring];
    if (!now) return;
    slider(controls, "distance", [0.05, 1, 0.005], () => now[0], (value) => { now[0] = value; }, percent);
    slider(controls, "width", [0.005, 0.2, 0.005], () => now[1], (value) => { now[1] = value; }, (value) => word("percent", { n: Own.round(value * 100, 1) }));
    slider(controls, "darkness", [0.05, 1, 0.05], () => now[2], (value) => { now[2] = value; }, percent);
    removes(controls, () => { eye.rings.splice(ring, 1); draw(); change(); });
  }

  // --------------------------------------------------- Its files --------------------------------------------------

  const complain = (words) => write(get("wrong"), words || (() => ""));

  function download(name, text, type = "text/plain") {
    const link = document.createElement("a");
    link.href = URL.createObjectURL(new Blob([text], { type }));
    link.download = name;
    link.click();
    setTimeout(() => URL.revokeObjectURL(link.href), 10000);
  }

  // Adds an eye to the row and shows it in the editor.
  function begin(own) {
    made.push(own);
    keep();
    list();
    editing = true;  // Only now: list() has shown the old eye once more, and that one cannot be edited.
    go(items.at(-1), 1);
  }

  function drawTexts() {
    const file = get("file-name").value, good = Own.goodFile(engine, file), texts = get("texts");
    write(get("file-wrong"), good ? () => "" : Own.shelf(engine).includes(file) ? "nameTaken" : "nameWrong");
    texts.replaceChildren();
    if (!good) return;
    if (Own.powers(engine, engine._eye_current()).length < 2)
      write(get("file-wrong"), "onePower");
    for (const [path, text] of [[`tools/eyes/patterns/${file}.py`, Own.pattern(engine, eye, file)],
                                [`main/apps/app_eyes/packs/${file}/pack.h`, Own.pack(engine, eye, file, engine._eye_current())]]) {
      const line = document.createElement("div"), name = document.createElement("code"), show = document.createElement("pre");
      line.className = "line";
      name.textContent = path, show.textContent = text;
      line.append(name);
      const get = button(line, "", () => download(path.split("/").at(-1), text));
      get.className = "round", write(get, "download");
      texts.append(line, show);
    }
  }

  get("edit").addEventListener("click", () => {
    if (!shown) return;
    if (!eye) return begin(Own.from(engine, shown.file, word("myEye", { eye: eyeName(shown.file) })));
    editing = true;
    layout();
  });
  get("done").addEventListener("click", () => { editing = false; layout(); });
  get("title").addEventListener("input", (event) => {
    eye.name = event.target.value;
    rewrite(get("name")), rewrite(shown.button);
    keepSoon();
  });
  get("save").addEventListener("click", () => download(`${Own.fileName(eye)}.eye.json`, Own.save(eye), "application/json"));
  get("load").addEventListener("click", () => get("file").click());
  get("file").addEventListener("change", async (event) => {
    const [file] = event.target.files;
    event.target.value = "";
    if (!file) return;
    try {
      if (file.size > 100000) throw Own.trouble("notSaved");
      const own = Own.read(engine, await file.text());
      complain(""), begin(own);
    } catch (error) { complain(error.words ?? (() => error.message)); }
  });
  get("request").addEventListener("click", () => {
    if (changed) tell();  // The files name the powers of the eye that the engine has.
    get("file-name").value = Own.fileName(eye);
    drawTexts();
    get("files").showModal();
  });
  get("file-name").addEventListener("input", drawTexts);
  get("files-done").addEventListener("click", () => get("files").close());
  let sure = 0;
  get("delete").addEventListener("click", (event) => {
    if (Date.now() - sure > 3000) {
      sure = Date.now(), write(event.target, "deleteSure");
      setTimeout(() => write(get("delete"), "delete"), 3000);
      return;
    }
    sure = 0, write(event.target, "delete");
    made.splice(made.indexOf(eye), 1);
    keep();
    const next = items[Math.max(items.indexOf(shown) - 1, 0)];
    go(next, -1), list();
  });

  return { follow, frame };
})();

// The cost sheet of the eye in the editor, counted beside the page in a worker: half a minute of work, and the first
// words come after a second or two.
const Cost = (() => {
  let worker = null, timer = 0, run = 0;

  // This is the whole worker. It is made of the text of its parts, as a page from the disk may not load one from a file.
  function work(make, Own) {
    const count = async (eye) => {
      const engine = await make();
      Own.give(engine, eye), engine._own_place();
      Own.give(engine, eye);
      const scenes = engine._cost_begin(engine._own_place());
      const seconds = Array.from({ length: scenes }, (_, i) => engine._cost_seconds(i));
      const all = seconds.reduce((sum, one) => sum + one, 0);
      let done = 0;
      for (let i = 0; i < scenes; ++i) {
        engine._cost_play(i);
        done += seconds[i];
        postMessage({ part: done / all, ...JSON.parse(engine.UTF8ToString(engine._cost_sheet())) });
      }
    };
    onmessage = ({ data }) => count(data).catch((error) => postMessage({ failed: String(error) }));
  }

  function stop() {
    clearTimeout(timer);
    ++run;
    worker?.terminate();
    worker = null;
  }
  // An eye that is still being changed is not worth a sheet.
  function ask() {
    stop();
    get("cost").classList.add("old");
    write(get("verdict"), "counting");
    timer = setTimeout(start, 900, run);
  }
  async function start(mine) {
    const name = `cost_${pack}`, eye = JSON.parse(JSON.stringify(shown.own));
    try {
      const make = await script(name);
      if (mine !== run) return;
      const text = `"use strict"; var _scriptName = ""; (${work})(${make}, (${makeOwn})());`;
      const address = URL.createObjectURL(new Blob([text], { type: "text/javascript" }));
      worker = new Worker(address);
      URL.revokeObjectURL(address);
      worker.onmessage = ({ data }) => tell(data);
      worker.onerror = (event) => tell({ failed: event.message });
      worker.postMessage(eye);
    } catch { write(get("verdict"), "noSheet"); }
  }

  function tell({ failed, part, beyond, counts }) {
    if (failed) return console.error(failed), write(get("verdict"), "notCounted");
    get("cost").classList.remove("old");
    const verdict = [beyond.length ? "heavier" : part < 1 ? "notHeavierYet" : "notHeavier"];
    write(get("verdict"), part < 1 ? ["counted", { verdict, part: ["percent", { n: Math.round(part * 100) }] }] : verdict);
    get("verdict").className = beyond.length ? "heavy" : "";
    const rows = (list) => list.map(({ name, value, share }) => {
      const [row, called, much, bar] = ["div", "span", "output", "i"].map((kind) => document.createElement(kind));
      row.className = "count";
      write(row, () => `${value.toLocaleString(Language.tag)} ${countName(name)}`, "title");
      write(called, () => countName(name));
      bar.style.width = `${Math.min(share, 1.5) / 1.5 * 100}%`;
      if (share > 1.1) row.classList.add("heavy");
      write(much, share >= 10 ? "isNew" : ["percent", { n: Math.round(share * 100) }]);
      row.append(called, much, document.createElement("b"));
      row.lastChild.append(bar);
      return row;
    });
    get("cost").replaceChildren(...rows([...counts].sort((a, b) => b.share - a.share).slice(0, 3)));
    get("sheet").replaceChildren(...rows(counts));
  }
  return { ask, stop };
})();
