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
  let pose = "rest", posedOld = false;  // The lids that are shown and dragged, and whether their picture is an old one.
  let refused = "";     // What the build would say against the style of the eye as it is.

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
    eye.pack = pack;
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
    if (posedOld && editing) drawPosed();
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
  // With `whenDone` the living eye is told when the slider is let go, and not all the way.
  function slider(parent, name, [least, most, step], read, set, spell, whenDone = false) {
    const [label, called, input, out] = ["label", "span", "input", "output"].map((kind) => document.createElement(kind));
    label.className = "slider";
    Object.assign(input, { type: "range", min: least, max: most, step });
    write(called, name);
    const spelt = () => write(out, () => spell(read())), show = () => { input.value = read(); spelt(); };
    input.addEventListener("input", () => {
      set(Number(input.value)), spelt();
      if (whenDone) input.value = read();  // It may have been refused.
      else change();
    });
    if (whenDone) input.addEventListener("change", change);
    label.append(called, input, out);
    parent.append(label);
    sliders.push(show);
    show();
    return label;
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
    drawAround();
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

  // ---------------------------------------------- The eye around its pattern ---------------------------------------

  // Every control here is made from the table of the engine. What is not in one of these groups is under More: so a new
  // number is there without a line in this file.
  const Groups = [["groupWhite", /^(white|rim_line)$/], ["groupShadow", /^shadow_/], ["groupSkin", /^skin/],
                  ["groupLids", /^(lid_line|tip_.*|(upper|lower)_line.*)$/]];
  const Poses = { rest: "poseRest", wide: "poseWide", glare: "poseGlare", shut: "poseShut" };
  // A skin is one tone as far as the rim of the screen: how it fades is not for this page yet.
  const SkinTo = 8, Skin = { colour: "skin", ends: ["skin_full", "skin_end"] };
  const words = (text) => write(get("style-wrong"), text || (() => ""));
  const about = (field) => write(get("style-text"), () => word("sentence", { text: fieldText(field) }));

  // Gives the style other numbers, if the build would take them. One that the build refuses already may change anyhow: so
  // there is a way out, in a pack for which it was not made.
  function restyle(numbers) {
    const before = eye.style;
    Own.restyle(engine, eye, numbers);
    const says = Own.wrong(engine, eye), taken = !says || !!refused;
    if (taken) refused = says, posedOld = true, get("style-off").hidden = !Object.keys(eye.style).length;
    else eye.style = before;
    words(says);
    return taken;
  }

  // One field on its way to another value, as far as the build takes it: if not all the way, then a part of it. `at` gives
  // the value at a part of the way.
  function towards(name, at) {
    for (const part of [1, 0.5, 0.25, 0.12, 0.06]) {
      if (!restyle([[name, at(part)]])) continue;
      if (part === 1) return;
      // The words still say why it went no further.
      const { style } = eye;
      Own.restyle(engine, eye, [[name, at(1)]]);
      words(Own.wrong(engine, eye));
      eye.style = style;
      return;
    }
  }

  function drawPosed() {
    posedOld = false;
    Own.give(engine, eye);
    const canvas = get("posed").firstElementChild, size = engine._eye_size();
    const arc = Own.table(engine).fields.find(({ type, name }) => type === "arc" && name.startsWith(pose));
    const at = engine._own_posed(arc.number);
    canvas.getContext("2d").putImageData(new ImageData(new Uint8ClampedArray(engine.HEAPU8.buffer, at, size * size * 4).slice(), size, size), 0, 0);
  }

  function drawAround() {
    const { fields } = Own.table(engine), now = (name) => Own.whole(engine, eye)[name];
    const arcs = fields.filter(({ type }) => type === "arc"), parent = get("style");
    const known = Object.keys(Poses), order = (one) => known.includes(one) ? known.indexOf(one) : known.length;
    const poses = [...new Set(arcs.map(({ name }) => name.split("_")[0]))].sort((a, b) => order(a) - order(b));
    if (!poses.includes(pose)) pose = poses[0];
    refused = Own.wrong(engine, eye), posedOld = true;
    words(refused);
    write(get("style-text"), "dragPoints");
    get("poses").replaceChildren();
    for (const one of poses) {
      const tab = button(get("poses"), "", () => { pose = one; drawAround(); });
      write(tab, Poses[one] ?? (() => spoken(one)));
      tab.setAttribute("aria-pressed", one === pose);
    }
    drawPoints(fields, arcs.filter(({ name }) => name.startsWith(pose)), now);

    const opened = [...parent.querySelectorAll("details[open]")].map(({ id }) => id);
    parent.replaceChildren();
    const explain = (control, field) => {
      write(control, () => fieldText(field), "title");
      for (const type of ["focusin", "pointerdown"]) control.addEventListener(type, () => about(field));
      return control;
    };
    const number = (to, field, name = () => fieldName(field), i = -1) => {
      const [least, most] = i < 0 ? [field.least, field.greatest] : field.pull;
      const step = 10 ** Math.round(Math.log10((most - least) / 100)), digits = Math.max(-Math.log10(step), 0);
      const control = slider(to, name, [least, most, step], () => i < 0 ? now(field.name) : now(field.name)[i], (value) => {
        const all = now(field.name), from = i < 0 ? all : all[i];
        const set = (part) => Own.round(from + (value - from) * part, digits);
        towards(field.name, (part) => i < 0 ? set(part) : all.with(i, set(part)));
      }, (value) => field.unit === "pixels" ? word("pixels", { n: Own.round(value, 1) }) : String(Own.round(value, 3)), true);
      return explain(control, field);
    };
    const colour = (to, field, set = (value) => [[field.name, value]]) => {
      const [label, called, input] = ["label", "span", "input"].map((kind) => document.createElement(kind));
      label.className = "tint";
      write(called, () => fieldName(field));
      Object.assign(input, { type: "color", value: now(field.name) });
      input.addEventListener("input", () => restyle(set(Own.ofPanel(input.value))));
      input.addEventListener("change", change);
      label.append(called, input);
      to.append(explain(label, field));
      return input;
    };
    const tick = (to, name, on, set) => {
      const [label, called, input] = ["label", "span", "input"].map((kind) => document.createElement(kind));
      label.className = "tick";
      write(called, name);
      Object.assign(input, { type: "checkbox", checked: on });
      input.addEventListener("change", () => { if (set(input.checked)) change(); drawAround(); });
      label.append(input, called);
      to.append(label);
      return label;
    };
    const one = (to, field) => {
      if (field.type === "number") number(to, field);
      if (field.type === "colour") colour(to, field);
      if (field.type === "flag") explain(tick(to, () => fieldName(field), now(field.name), (on) => restyle([[field.name, on]])), field);
    };
    const group = (name, folded) => {
      const made = document.createElement(folded ? "details" : "div");
      made.id = name.replace("group", "style-").toLowerCase();
      if (folded) {
        made.open = opened.includes(made.id);
        write(made.appendChild(document.createElement("summary")), name);
      }
      parent.append(made);
      return made;
    };

    for (const arc of arcs.filter(({ name }) => name.startsWith(pose)))
      number(parent, arc, arc.name.endsWith("upper") ? "upperBend" : arc.name.endsWith("lower") ? "lowerBend" : "bend", 2);
    const left = new Set(fields.filter(({ type }) => type !== "arc" && type !== "point"));
    for (const [name, which] of Groups) {
      const its = [...left].filter((field) => which.test(field.name));
      its.forEach((field) => left.delete(field));
      if (!its.length) continue;
      if (name !== "groupSkin") {
        const to = group(name, name === "groupLids");
        its.forEach((field) => one(to, field));
        continue;
      }
      const to = group(name), has = now("skin") !== "#000000" && now("skin_end") > 0;
      const skin = (value) => [[Skin.colour, value], ...Skin.ends.map((end) => [end, SkinTo])];
      tick(to, "skinToRim", has, (on) => restyle(on ? skin("#c89878") : [[Skin.colour, "#000000"], ...Skin.ends.map((end) => [end, 0])]));
      if (!has) continue;
      colour(to, its.find((field) => field.name === Skin.colour), skin);
      const slow = document.createElement("p");
      slow.className = "heavy", write(slow, "slowSkin");
      to.append(slow);
    }
    const more = group("groupMore", true);
    left.forEach((field) => one(more, field));
    const off = button(parent, "", () => { eye.style = {}; change(); drawAround(); });
    off.id = "style-off", off.className = "small", write(off, "asInPack");
    off.hidden = !Object.keys(eye.style).length;
  }

  // The points on the picture: the two corners, and the middle of each lid. A lid is an arc that a point pulls and never
  // reaches: that one is worked out from where the middle is to be.
  function drawPoints(fields, arcs, now) {
    const box = get("posed"), pack = Own.table(engine).pack.iris_size;
    // The lengths of a style count in the radius of the iris, which can be smaller than that of the pack.
    const iris = () => engine._eye_iris() / 2 * Math.min(now("iris_size") / pack, 1);
    box.querySelectorAll("button").forEach((one) => one.remove());
    const corners = () => fields.filter(({ type }) => type === "point").map(({ name }) => now(name));
    const middle = ([x, y, pull]) => {
      const [a, b] = corners();
      return [0, 1].map((i) => (a[i] + b[i] + 2 * pull * [x, y][i]) / (2 + 2 * pull));
    };
    const pulled = (to, pull) => {
      const [a, b] = corners();
      return [...[0, 1].map((i) => Own.round(((2 + 2 * pull) * to[i] - a[i] - b[i]) / (2 * pull), 3)), pull];
    };
    const points = [];
    const put = () => points.forEach(({ handle, at }) => {
      const [x, y] = at();
      handle.style.left = `${(0.5 + x * iris()) * 100}%`, handle.style.top = `${(0.5 + y * iris()) * 100}%`;
    });
    const point = (field, kind, at, set) => {
      const handle = button(box, () => fieldText(field), () => {});
      handle.className = kind;
      write(handle, () => fieldText(field), "aria-label");
      points.push({ handle, at });
      const move = (to) => {
        const from = at();
        towards(field.name, (part) => set([0, 1].map((i) => from[i] + (to[i] - from[i]) * part)));
        put();
      };
      let held = null;
      handle.addEventListener("pointerdown", (event) => {
        handle.setPointerCapture(event.pointerId);
        about(field);
        held = { x: event.clientX, y: event.clientY, at: at(), moved: false };
      });
      handle.addEventListener("pointermove", (event) => {
        if (!held || !event.buttons) return;
        const scale = box.getBoundingClientRect().width * iris();
        held.moved = true;
        move([held.at[0] + (event.clientX - held.x) / scale, held.at[1] + (event.clientY - held.y) / scale]);
      });
      for (const end of ["pointerup", "pointercancel"]) handle.addEventListener(end, () => {
        if (held?.moved) change();
        held = null;
      });
      handle.addEventListener("keydown", (event) => {
        const way = { ArrowLeft: [-0.02, 0], ArrowRight: [0.02, 0], ArrowUp: [0, -0.02], ArrowDown: [0, 0.02] }[event.key];
        if (!way) return;
        event.stopPropagation(), event.preventDefault();
        move(at().map((value, i) => value + way[i])), change();
      });
    };
    for (const field of fields.filter(({ type }) => type === "point"))
      point(field, "corner", () => now(field.name), (to) => to.map((value) => Own.round(value, 3)));
    for (const arc of arcs)
      point(arc, arc.name.endsWith("lower") ? "below" : "above", () => middle(now(arc.name)), (to) => pulled(to, now(arc.name)[2]));
    put();
    sliders.push(put);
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
    const file = get("file-name").value, bad = Own.badFile(engine, file, PACKS) || Own.wrong(engine, eye), texts = get("texts");
    write(get("file-wrong"), bad || (() => ""));
    texts.replaceChildren();
    if (bad) return;
    if (Own.powers(engine, engine._eye_current()).length < 2)
      write(get("file-wrong"), "onePower");
    const style = Own.style(engine, eye, file);
    for (const [path, text] of [[`tools/eyes/patterns/${file}.py`, Own.pattern(engine, eye, file)],
                                [`main/apps/app_eyes/packs/${file}/pack.h`, Own.pack(engine, eye, file, engine._eye_current(), Cost.heavy())],
                                ...style ? [[`main/apps/app_eyes/styles/${file}.h`, style]] : []]) {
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
    if (!eye) return begin({ ...Own.from(engine, shown.file, word("myEye", { eye: eyeName(shown.file) }), shown.place), pack });
    editing = true;
    layout();
  });
  get("done").addEventListener("click", () => { editing = false; layout(); });
  get("title").addEventListener("input", (event) => {
    eye.name = event.target.value;
    rewrite(get("name")), rewrite(shown.button);
    keepSoon();
  });
  get("save").addEventListener("click", () => {
    eye.pack = pack;  // As it is seen now.
    download(`${Own.fileName(eye)}.eye.json`, Own.save(eye), "application/json");
  });
  get("load").addEventListener("click", () => get("file").click());
  get("file").addEventListener("change", async (event) => {
    const [file] = event.target.files;
    event.target.value = "";
    if (!file) return;
    try {
      if (file.size > 100000) throw Own.trouble("notSaved");
      // It is read by the pack in which it was made, and shown there: the rest of its style is that of this pack.
      const text = await file.text(), home = PACKS.includes(Own.packOf(text)) ? Own.packOf(text) : pack, its = await load(home);
      const own = Own.read(its, text), words = Own.wrong(its, own);
      if (words) throw Own.trouble(words);
      if (home !== pack) await open(home);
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

  // The files are on the screen, and one of them says something else now.
  const retell = () => { if (get("files").open) drawTexts(); };

  return { follow, frame, retell };
})();

// The cost sheet of the eye in the editor, counted beside the page in a worker: half a minute of work, and the first
// words come after a second or two.
const Cost = (() => {
  let worker = null, timer = 0, run = 0, heavy = false;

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
    heavy = false;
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
    if (beyond.length && !heavy) heavy = true, Editor.retell();  // The pack of this eye says so, too.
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
  return { ask, stop, heavy: () => heavy };
})();
