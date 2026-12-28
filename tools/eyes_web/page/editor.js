// The editor of an eye that was made here. It changes the object that own.js describes, and the engine shows the new eye
// through a change from the old one, as the watch shows any other.
"use strict";

const Help = makeHelp(Own);

const Editor = (() => {
  let eye = null;       // The one on the screen, if it was made here.
  let editing = false;
  let changed = false;  // The engine has not shown the last change yet.
  let stop = 0, shape = 0, ring = 0;  // The colour, the shape and the ring that the controls are for.
  let shelfFor = "";    // What a click on the shelf does: "add", "swap", or nothing.
  const MostStops = 24;
  let pose = "rest", posedOld = false;  // The lids that are shown and dragged, and whether their picture is an old one.
  let refused = "";     // What the build would say against the style of the eye as it is.
  let skinWas = null;   // The skin that was taken off, until another eye is here: its numbers, as restyle() takes them.

  function follow(own) {
    if (own !== eye) stop = shape = ring = 0, shelfFor = "", played = null, skinWas = null, before = [], after = [], behaviour.forget();
    eye = own;
    was = own ? JSON.stringify(own) : "";
    drawSteps();
    write(get("edit"), own ? "edit" : visitor ? "changeEye" : "makeOwn");
    // An eye of a file is saved with that file, and has shapes that no other file knows.
    for (const id of ["save", "load", "request"]) get(id).hidden = !!visitor;
    write(get("delete"), visitor ? "undoEye" : "delete");
    if (!own) editing = false;
    layout();
  }
  function layout() {
    get("editor").hidden = !editing;
    get("edit").parentElement.hidden = editing;
    document.body.classList.toggle("editing", editing);
    if (editing) draw(), Cost.ask();
    else Cost.stop(), Visitor.settle();
  }

  // Something of the eye is another now.
  function change() {
    changed = posedOld = true, begun = null;
    eye.pack = pack;
    complain("");  // It was about the eye before.
    kept();
    Cost.ask();
  }
  let waiting = 0;
  function kept() {
    record();
    if (visitor) return Visitor.touch();
    clearTimeout(waiting);
    waiting = setTimeout(keep, 300);
  }

  // Every state of the eye before the one that is seen, and those that were taken back. What a hand does in one go, as
  // moving a slider, is one step.
  let before = [], after = [], was = "", last = 0;
  const Go = 600, MostSteps = 200;  // Milliseconds.
  function record() {
    const now = JSON.stringify(eye), time = performance.now();
    if (now === was) return;
    if (time - last > Go || !before.length) before.push(was), before.splice(0, before.length - MostSteps);
    was = now, last = time, after = [];
    drawSteps();
  }
  function step(from, to) {
    if (!from.length) return;
    to.push(was), was = from.pop(), last = 0;
    for (const name of Object.keys(eye)) delete eye[name];
    Object.assign(eye, JSON.parse(was));
    shelfFor = "", played = null, skinWas = null;
    draw(), rewrite(get("name")), rewrite(shown.button), sayLike(), change(), drawSteps();
  }
  const drawSteps = () => { get("step-back").disabled = !before.length, get("step-on").disabled = !after.length; };
  get("step-back").addEventListener("click", () => step(before, after));
  get("step-on").addEventListener("click", () => step(after, before));
  window.addEventListener("keydown", (event) => {
    if (!editing || !(event.ctrlKey || event.metaKey) || event.altKey || event.key.toLowerCase() !== "z") return;
    if (event.target.closest?.("dialog, input:not([type=range]):not([type=checkbox]):not([type=color])")) return;
    event.preventDefault();
    if (event.shiftKey) step(after, before);
    else step(before, after);
  });

  // A change goes through a turn, and the lids are gone for that time. So the living eye waits with it until the hand lets go,
  // and a small picture beside it shows the eye as it is now. Of a colour nobody says for sure when the hand is done with
  // it: its window can stay open. There a pause is the end, too.
  const Pause = 1000;  // Milliseconds.
  let holding = false, until = Infinity;
  const hold = () => { holding = true, until = Infinity; };
  const letGo = () => { holding = false; };
  for (const end of ["pointerup", "pointercancel", "blur"]) window.addEventListener(end, letGo);

  // Before every picture. A change waits until the one before it has its shapes.
  function frame(seconds) {
    if (holding && (!editing || performance.now() > until)) letGo();
    if (changed && eye && !holding && engine._eye_formed()) tell();
    if (posedOld && editing && holding && changed) drawHeld();
    get("held").hidden = !(holding && changed);
    if (played && engine._eye_formed()) play(seconds);
    if (posedOld && editing) drawPosed();
    if (editing && !changed && !played) behaviour.frame(seconds);
    else behaviour.wait();
  }
  function tell() {
    changed = false;
    if (played?.there) played = null;
    engine._eye_go(place(shown), 1);
    sayFinger();  // Its pattern may turn now, or no longer.
    sync();
    if (editing) drawStands(), drawChanges(), behaviour.sayTap();  // It may go with another one now.
    const picture = shown.button.querySelector("canvas");
    picturize(get("eyes"), picture, () => drawItem(shown.own ? shown : items[0]));
  }

  // --------------------------------------------------- Controls --------------------------------------------------

  let sliders = [];
  const sync = () => sliders.forEach((one) => one());  // The engine may have set something back.
  // With `whenDone` the living eye is told when the slider is let go, and not all the way: by change(), or by this function.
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
    if (whenDone) input.addEventListener("change", whenDone === true ? change : whenDone);
    else input.addEventListener("pointerdown", hold), input.addEventListener("change", letGo);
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
    if (document.activeElement !== get("title")) get("title").value = visitor ? nameOf(shown) : eye.name;
    drawColours();
    drawShapes();
    get("pupil").replaceChildren();
    slider(get("pupil"), "size", [0, 0.6, 0.005], () => eye.pupil, (value) => { eye.pupil = value; }, percent);
    drawRings();
    drawStands();
    drawAround();
    drawCharacter();
    behaviour.draw();
    drawChanges();
  }
  // Its character says whether its pattern may turn at all.
  function drawStands() {
    get("may-turn").hidden = !engine._eye_could_turn();
    const stands = () => { get("stands-still").hidden = !(get("upright").hidden = !engine._eye_could_turn() || !eye.turns); };
    stands();
    get("upright").replaceChildren();
    slider(get("upright"), "upright", [0, Own.MostUpright, 1], () => eye.upright, (value) => { eye.upright = value; },
           (value) => word(value === 0 ? "uprightFree" : value === 1 ? "uprightOne" : "uprightWays", { n: value }));
    get("turns").checked = eye.turns;
    get("turns").onchange = (event) => { eye.turns = event.target.checked; stands(), change(); };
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
      handle.addEventListener("pointerdown", (event) => { hold(); stop = i; paint(); handle.setPointerCapture(event.pointerId); });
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
    get("colour").oninput = (event) => { hold(), until = performance.now() + Pause; stops[stop][1] = event.target.value; paint(); change(); };
    get("colour").onchange = letGo;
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
      write(chip, () => drawingName(from), "title");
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
      slider(controls, "timesAround", [1, most, 1], () => now.times, set((value) => {
        now.times = value;
        // One that goes around more than once is no pupil.
        if (value > 1) delete now.pupil;
        if (get("opens").hidden !== !Own.canOpen(engine, now)) opens(get("opens"), now);
      }), String);
      slider(controls, "furtherOut", [-1, 1, 0.01], () => now.out, set((value) => { now.out = value; }), signed);
      slider(controls, "angle", [-180, 180, 1], () => now.turn, set((value) => { now.turn = value; }), (value) => `${value}°`);
      const part = document.createElement("div");
      part.id = "opens", controls.append(part), opens(part, now);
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

  // The tick that says which of its shapes is the pupil. It is there for a shape that can be it, and one at most is.
  function opens(part, now) {
    const label = document.createElement("label"), tick = document.createElement("input");
    const says = document.createElement("span"), note = document.createElement("p");
    part.hidden = !Own.canOpen(engine, now), label.className = "tick", note.className = "quiet";
    tick.type = "checkbox", tick.checked = !!now.pupil, note.hidden = !now.pupil;
    write(says, Own.outlines(engine, now) > 1 ? "holeIsPupil" : "isPupil"), write(note, "pupilMoves");
    tick.onchange = () => {
      for (const one of eye.shapes) delete one.pupil;
      if (tick.checked) now.pupil = true;
      note.hidden = !now.pupil, change();
    };
    label.append(tick, " ", says), part.replaceChildren(label, note);
  }

  // Every black piece of every drawing of the repository, and of the file that is open, each once.
  function drawShelf() {
    const shelf = get("shelf");
    shelf.hidden = !shelfFor;
    if (shelf.hidden) return forgetSmall(shelf), shelf.replaceChildren();
    if (shelf.children.length && shelf.of === visitor) return;
    shelf.of = visitor, forgetSmall(shelf), shelf.replaceChildren();
    Own.shelf(engine).forEach((from, drawing) => {
      const drawn = JSON.parse(engine.UTF8ToString(engine._shelf_eye(drawing))).shapes;
      drawn.forEach((one, piece) => {
        if (engine._shelf_known(drawing, piece)) return;
        const chip = button(shelf, () => drawingName(from), () => take(one));
        picture(shelf, chip, one);
      });
    });
  }
  function take({ pupil, ...one }) {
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
    plus(row, "anotherRing", eye.rings.length < 12, () => {
      // Where no other one is, as near as can be to where the first one comes.
      const places = Array.from({ length: 20 }, (_, i) => (i + 1) / 20).sort((a, b) => Math.abs(a - 0.6) - Math.abs(b - 0.6));
      const at = places.find((place) => eye.rings.every(([other]) => Math.abs(other - place) > 0.02));
      ring = eye.rings.push([at, 0.03, 0.6]) - 1;
      draw(), change();
    });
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
  const Groups = [["groupIris", /^iris_/], ["groupWhite", /^(white|rim_line)$/], ["groupShadow", /^shadow_/],
                  ["groupSkin", /^skin/],
                  ["groupPaint", /^(lid_shade|(upper|lower)_shade.*|shade_(in|out)|fold.*)$/],
                  ["groupLids", /^(lid_line|tip_.*|(upper|lower)_line.*)$/]];
  const Poses = { rest: "poseRest", wide: "poseWide", glare: "poseGlare", shut: "poseShut" };
  // The shade and the fold are painted on the skin: without one they are not shown.
  // A skin is one tone as far as the rim of the screen: how it fades is not for this page yet.
  const SkinTo = 8, Skin = { colour: "skin", ends: ["skin_full", "skin_end"] };
  // What the rules said to the last change: why it went no further, or what is wrong with the style as it is; and what of the
  // eye went with it.
  let lastWords = {};
  function words(said = {}) {
    const { stopped = "", moved = [] } = lastWords = said;
    write(get("style-wrong"), stopped && !refused ? () => word("stopsHere", { text: word(stopped) }) : refused || (() => ""));
    write(get("style-moved"), moved.length ? () => word("movedToo", { names: moved.map((name) => word("oneOf", { name: fieldName({ name }) })).join(word("between")) }) : () => "");
    // Whether there is a way out is tried, and not only thought.
    const tried = { ...eye };
    const way = refused && Help.follow(engine, tried);
    get("style-repair").hidden = !way?.length;
    write(get("style-repair"), refused.startsWith("IrisSize") ? "makeFit" : "repair");
  }
  get("style-repair").addEventListener("click", () => {
    const moved = Help.follow(engine, eye) ?? [];
    change(), drawAround(), words({ moved });
  });
  const taken = (says) => { refused = says, posedOld = true, get("style-off").hidden = !Own.said(engine, eye).length; };
  const about = (field) => write(get("style-text"), () => word("sentence", { text: fieldText(field) }));

  // Gives the style other numbers, if the build would take them, with what has to go with them. One that the build refuses
  // already may change anyhow: so there is a way out, in a pack for which it was not made.
  function restyle(numbers) {
    const before = eye.style;
    Own.restyle(engine, eye, numbers);
    const says = Own.wrong(engine, eye), moved = says ? Help.follow(engine, eye, numbers.map(([name]) => name), says) : [];
    const kept = moved || refused;
    if (kept) taken(moved ? "" : says);
    else eye.style = before;
    words(moved ? { moved } : { stopped: says });
    return !!kept;
  }

  // One field on its way to another value, as far as the build takes it (help.js). `at` gives the value at a part of the way
  // from the style that the eye had when the hand began: so what went with it comes back with it.
  let begun = null;
  function towards(name, at) {
    if (begun?.name !== name) begun = { name, style: Own.whole(engine, eye) };
    const { moved, says } = Help.towards(engine, eye, name, at, begun.style);
    if (!moved) return restyle([[name, at(1)]]);
    taken(""), words({ stopped: says, moved });
  }

  function drawPosed() {
    posedOld = false;
    drawLids(get("posed").firstElementChild, pose);
  }
  const drawHeld = () => drawLids(get("held"), "wide");  // Then no lid lies over the pattern.
  function drawLids(canvas, pose) {
    Own.give(engine, eye);
    const size = engine._eye_size(), arc = Own.table(engine).fields.find(({ type, name }) => type === "arc" && name.startsWith(pose));
    const at = engine._own_posed(arc.number);
    canvas.getContext("2d").putImageData(new ImageData(new Uint8ClampedArray(engine.HEAPU8.buffer, at, size * size * 4).slice(), size, size), 0, 0);
  }

  function drawAround() {
    const fields = Own.table(engine).fields.filter(({ face }) => !face), now = (name) => Own.whole(engine, eye)[name];
    const arcs = fields.filter(({ type }) => type === "arc"), parent = get("style");
    const known = Object.keys(Poses), order = (one) => known.includes(one) ? known.indexOf(one) : known.length;
    const poses = [...new Set(arcs.map(({ name }) => name.split("_")[0]))].sort((a, b) => order(a) - order(b));
    if (!poses.includes(pose)) pose = poses[0];
    refused = Own.wrong(engine, eye), posedOld = true, begun = null;
    words();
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
      const step = field.type === "count" ? 1 : 10 ** Math.round(Math.log10((most - least) / 100)), digits = Math.max(-Math.log10(step), 0);
      const control = slider(to, name, [least, most, step], () => i < 0 ? now(field.name) : now(field.name)[i], (value) => {
        const all = begun?.name === field.name ? begun.style[field.name] : now(field.name), from = i < 0 ? all : all[i];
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
      input.addEventListener("change", () => {
        const kept = set(input.checked), said = lastWords;
        if (kept) change();
        drawAround(), words(said);
      });
      label.append(input, called);
      to.append(label);
      return label;
    };
    const one = (to, field) => {
      if (field.type === "number" || field.type === "count") number(to, field);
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
      const has = now("skin") !== "#000000" && now("skin_end") > 0;
      if (name === "groupPaint" && !has) continue;
      if (name !== "groupSkin") {
        const to = group(name, name === "groupLids" || name === "groupPaint");
        its.forEach((field) => one(to, field));
        continue;
      }
      const to = group(name);
      const skin = (value) => [[Skin.colour, value], ...Skin.ends.map((end) => [end, SkinTo])];
      tick(to, "skinToRim", has, (on) => {
        if (on) return restyle(skinWas ?? skin("#c89878"));
        skinWas = [Skin.colour, ...Skin.ends].map((name) => [name, now(name)]);
        return restyle([[Skin.colour, "#000000"], ...Skin.ends.map((end) => [end, 0])]);
      });
      if (!has) continue;
      colour(to, its.find((field) => field.name === Skin.colour), skin);
      const slow = document.createElement("p");
      slow.className = "heavy", write(slow, "slowSkin");
      to.append(slow);
    }
    const more = group("groupMore", true);
    left.forEach((field) => one(more, field));
    const off = button(parent, "", () => { Own.restyle(engine, eye, Object.entries(Own.table(engine).pack)); change(); drawAround(); });
    off.id = "style-off", off.className = "small", write(off, "asInPack");
    off.hidden = !Own.said(engine, eye).length;
  }

  // The points on the picture: the two corners, and the middle of each lid. A lid is an arc that a point pulls and never
  // reaches: that one is worked out from where the middle is to be.
  function drawPoints(fields, arcs, now) {
    const box = get("posed"), pack = Own.table(engine).pack.iris_size;
    // The lengths of a style count in the radius of the iris, which can be smaller than that of the pack.
    const iris = () => engine._eye_iris() / 2 * Math.min(now("iris_size") / pack, 1);
    box.querySelectorAll("button").forEach((one) => one.remove());
    const points = [];
    // A point can lie beyond the round picture, as that of a lid which is wide open. It is shown and held at the edge then.
    const seen = ([x, y]) => {
      const far = Math.hypot(x, y) * iris() / 0.48;
      return far > 1 ? [x / far, y / far] : [x, y];
    };
    const put = () => points.forEach(({ handle, at }) => {
      const [x, y] = seen(at());
      handle.style.left = `${(0.5 + x * iris()) * 100}%`, handle.style.top = `${(0.5 + y * iris()) * 100}%`;
    });
    const point = (field, kind, at, set) => {
      const handle = button(box, () => fieldText(field), () => {});
      handle.className = kind;
      write(handle, () => fieldText(field), "aria-label");
      points.push({ handle, at });
      const move = (to) => {
        const from = begun?.name === field.name ? at(begun.style) : at();
        towards(field.name, (part) => set([0, 1].map((i) => from[i] + (to[i] - from[i]) * part)));
        put();
      };
      let held = null;
      handle.addEventListener("pointerdown", (event) => {
        handle.setPointerCapture(event.pointerId);
        about(field);
        held = { x: event.clientX, y: event.clientY, at: seen(at()), moved: false };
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
        move(seen(at()).map((value, i) => value + way[i])), change();
      });
    };
    for (const field of fields.filter(({ type }) => type === "point"))
      point(field, "corner", (style = Own.whole(engine, eye)) => style[field.name], (to) => to.map((value) => Own.round(value, 3)));
    for (const arc of arcs)
      point(arc, arc.name.endsWith("lower") ? "below" : "above", (style = Own.whole(engine, eye)) => Help.middle(style, arc.name),
        (to) => Help.through(begun?.name === arc.name ? begun.style : Own.whole(engine, eye), to, now(arc.name)[2]));
    put();
    sliders.push(put);
  }

  // -------------------------------------------------- Its character ------------------------------------------------

  // Every eye of every pack, and nobody. Who they are is said on the pages of the packs.
  const nameOfCharacter = ({ pack, eye }) => `${pack}/${eye}`;
  function drawCharacter() {
    const list = get("character"), now = eye.character, inFile = eye.place !== undefined;
    list.hidden = inFile;
    if (!list.children.length) {
      const offer = (parent, value, words) => {
        const one = document.createElement("option");
        one.value = value, write(one, words), parent.append(one);
      };
      offer(list, "", "characterNone");
      for (const name of PACKS) {
        const group = document.createElement("optgroup");
        write(group, () => packName(name), "label");
        for (const file in NAMES[name].eyes) offer(group, nameOfCharacter({ pack: name, eye: file }), () => eyeName(file));
        list.append(group);
      }
    }
    list.value = now ? nameOfCharacter(now) : "";
    write(get("character-text"), inFile ? "characterInFile" : now ? "characterText" : "characterNoneText");
    const told = !inFile && now && NAMES[now.pack]?.told[now.eye];
    get("character-told").hidden = !told;
    if (told) for (const line in told) write(get(`told-${line}`), () => inLanguage(told[line]));
  }
  get("character").addEventListener("change", async ({ target: { value } }) => {
    const own = eye, [name, file] = value.split("/");
    if (name) await load(name);
    if (eye !== own) return;
    eye.character = name ? { pack: name, eye: file } : null, eye.behaves = {};
    drawCharacter(), behaviour.draw(), sayLike(), change();
  });

  const behaviour = makeBehaviour({ slider, change, eye: () => eye });

  // ---------------------------------------------- How it comes and goes --------------------------------------------

  let played = null;  // The change is shown: { to, side, there, rest }, an eye beside this one and whether it is there.
  const RestSeconds = 0.4;  // So long the other eye is seen.

  // The eyes beside it: the next one first. A watch with one eye has it beside itself.
  const beside = () => {
    const at = items.indexOf(shown), { length } = items;
    return [[1, items[(at + 1) % length]], [-1, items[(at + length - 1) % length]]]
      .filter(([, item], i, [[, first]]) => !i || item !== first).map(([side, item]) => ({ side, item }));
  };
  // Where the engine has such an eye, for a question about it. One that was made here gets a place that nobody sees.
  function asideOf(item) {
    if (!item.own) return item.place;
    meet(item.own);
    Own.give(engine, item.own);
    engine._own_order(items.indexOf(item));
    return engine._own_aside();
  }
  const metWith = (item) => JSON.parse(engine.UTF8ToString(engine._change_met(engine._eye_current(), asideOf(item))));
  const placeOf = (name) => Own.changes(engine).findIndex((one) => one.name === name);

  // One was chosen, or a number of it is another now.
  function changeChange() {
    eye.pack = pack;
    kept();
    Cost.ask();
    if (placed.get(engine._eye_current()) !== eye) changed = false, engine._eye_go(place(shown), 1);  // It was not made yet.
    else Own.give(engine, eye), engine._own_change_now();
    drawNotes();
    const sides = beside(), mine = sides.find(({ item }) => metWith(item).whose === 1) ?? sides[0];
    played = { to: mine.item, side: mine.side, there: false, rest: 0 };
  }
  // There, a moment of the other eye, and back.
  function play(seconds) {
    if (!played.there) return engine._eye_go(place(played.to), played.side), played.there = true;
    if ((played.rest += seconds) < RestSeconds) return;
    engine._eye_go(place(shown), -played.side), played = null;
  }

  // What a click on the first button gives: a quiet change, or in the file of a visitor what the file says of this eye.
  const usual = () => eye.place === undefined ? "quiet" : "asInFile";
  function drawChanges() {
    if (eye.change && placeOf(eye.change.like) < 0) eye.change = null;
    const row = get("changes"), sides = beside();
    row.replaceChildren();
    const offer = (words, name) => {
      const one = button(row, "", () => { eye.change = name ? { like: name } : null; changeChange(), drawChanges(); });
      write(one, words);
      if (name) write(one, () => changeText(name), "title");
      one.setAttribute("aria-pressed", (eye.change?.like ?? "") === name);
    };
    offer(usual(), "");
    const all = Own.changes(engine).map(({ name }) => name), can = new Set();
    for (const { item } of sides) {
      const other = asideOf(item);
      all.forEach((name, i) => { if (engine._change_can(i, engine._eye_current(), other)) can.add(name); });
    }
    for (const name of all) if (can.has(name) || name === eye.change?.like) offer(() => changeName(name), name);
    write(get("change-text"), eye.change ? () => changeText(eye.change?.like) : eye.place === undefined ? "quietText" : () => {
      const names = engine.UTF8ToString(engine._change_names(eye.place));
      return names ? word("fileNames", { names: names.split(" ").map(changeName).join(word("between")) }) : word("fileNamesNone");
    });
    write(get("change-wrong"), () => "");
    drawNumbers(), drawNotes();
  }

  function drawNumbers() {
    const parent = get("change");
    sliders = sliders.filter((one) => one.of !== parent), parent.replaceChildren();
    if (!eye.change) return;
    const now = (number) => Own.moves(engine, eye)[number];
    // `turned` is for a number that is larger where there is less of it on the slider.
    const number = (name, which, [least, most, step], spell, turned = false) => {
      const side = (value) => turned ? least + most - value : value;
      const label = slider(parent, name, [least, most, step], () => side(now(which)), (value) => {
        const says = Own.move(engine, eye, which, side(value));
        write(get("change-wrong"), says || (() => ""));
      }, spell, () => { changeChange(); if (which === "turn" && now("turn") > 0 !== swings) drawNumbers(); });
      sliders.at(-1).of = parent;
      return label;
    };
    const turns = engine._eye_could_turn() && eye.turns, swings = now("turn") > 0;
    let seconds = 0;
    number("pace", "pace", [1, 25, 0.5], () => word("seconds", { n: (seconds = eye?.change ? Own.lasts(engine, eye) : seconds).toFixed(1) }), true);
    if (turns) number("changeTurn", "turn", [0, 720, 5], (value) => `${Math.round(value)}°`);
    if (turns && swings) number("changeBounce", "bounce", [0, 0.45, 0.01], percent);
    number("changeFlare", "flare", [0, 1, 0.05], percent);
    number("changeDark", "dark", [0, 1, 0.05], percent);
  }

  // With whom it is another change than the one that was chosen.
  function drawNotes() {
    get("change-notes").replaceChildren(...items.length < 2 || placed.get(engine._eye_current()) !== eye ? [] : beside().flatMap(({ item }) => {
      const { name, whose } = metWith(item), called = () => name ? changeName(name) : word("quiet");
      const key = whose === 2 ? "changeTheirs" : eye.change && whose !== 1 ? "changeNot" : "";
      if (!key) return [];
      const note = document.createElement("p");
      write(note, () => word(key, { eye: nameOf(item), change: called() }));
      return [note];
    }));
  }

  // --------------------------------------------------- Its files --------------------------------------------------

  const complain = (words) => write(get("wrong"), words || (() => ""));

  // Adds an eye to the row and shows it in the editor.
  function begin(own) {
    made.push(own);
    keep();
    list();
    editing = true;  // Only now: list() has shown the old eye once more, and that one cannot be edited.
    go(items.at(-1), 1);
  }

  // An eye of a file is changed in its place there. It looks as before until the first change.
  function changeInFile() {
    const { id, name } = shown.inFile;
    shown.own = { ...Own.from(engine, `file/${id}`, name, shown.place), pack, place: shown.place };
    visitor.changed.set(shown.place, shown.own);
    show(shown);
  }
  function undo() {
    visitor.changed.delete(shown.place);
    delete shown.own;
    Visitor.touch();
    engine._eye_go(shown.place, -1);
    rewrite(shown.button);
    const item = shown;
    picturize(get("eyes"), item.button.querySelector("canvas"), () => drawItem(item));
    show(item);
  }

  function drawTexts() {
    const file = get("file-name").value, bad = Own.badFile(engine, file, PACKS) || Own.wrong(engine, eye, true, !Own.fits(engine, eye)), texts = get("texts");
    write(get("file-wrong"), bad || (() => ""));
    texts.replaceChildren();
    if (bad) return;
    const from = eye.character && ready[eye.character.pack], like = from ? Own.told(from, eye.character) : null;
    if (!like && !Object.keys(eye.behaves).length) write(get("file-wrong"), "characterMissing");
    else if (like?.every && !eye.behaves.tap && Own.powers(engine, engine._eye_current()).length < 2) write(get("file-wrong"), "onePower");
    const style = Own.style(engine, eye, file), character = Own.character(engine, eye, file, like);
    for (const [path, text] of [[`tools/eyes/patterns/${file}.py`, Own.pattern(engine, eye, file)],
                                [`main/apps/app_eyes/packs/${file}/pack.h`, Own.pack(engine, eye, file, like)],
                                ...style ? [[`main/apps/app_eyes/styles/${file}.h`, style]] : [],
                                ...character ? [[`main/apps/app_eyes/characters/${file}.h`, character]] : []]) {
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
    if (!eye && visitor) return editing = true, changeInFile();
    if (!eye) return begin({ ...Own.from(engine, shown.file, word("myEye", { eye: eyeName(shown.file) }), shown.place), pack, character: { pack, eye: shown.file } });
    editing = true;
    layout();
  });
  get("done").addEventListener("click", () => { editing = false; layout(); });
  get("title").addEventListener("input", (event) => {
    eye.name = event.target.value;
    rewrite(get("name")), rewrite(shown.button);
    kept();
  });
  get("save").addEventListener("click", () => {
    eye.pack = pack;  // As it is seen now.
    download(`${Own.fileName(eye)}.eye.json`, Own.save(eye), "application/json");
    const reason = Own.wrong(engine, eye);
    complain(reason && ["savedWrong", { reason: [reason] }]);
  });
  get("load").addEventListener("click", () => get("file").click());
  get("file").addEventListener("change", async (event) => {
    const [file] = event.target.files;
    event.target.value = "";
    if (!file) return;
    try {
      if (file.size > 100000) throw Own.trouble("notSaved");
      // It is read by the pack in which it was made, and shown there. In an old file the rest of its style is that of this pack.
      const text = await file.text(), home = PACKS.includes(Own.packOf(text)) ? Own.packOf(text) : pack, its = await load(home);
      const own = Own.read(its, text);  // One that breaks a rule of the build is opened: the editor says which, and has the way out.
      const { character } = own, from = character && PACKS.includes(character.pack) ? await load(character.pack) : null;
      if (character && !(from && Own.told(from, character))) throw Own.trouble("noCharacter");
      const { tap } = own.behaves, has = tap?.pack && PACKS.includes(tap.pack) ? await load(tap.pack) : null;
      if (tap?.pack && !(has && Own.packed(has, tap))) throw Own.trouble("noPower");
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
      sure = Date.now(), write(event.target, visitor ? "undoSure" : "deleteSure");
      setTimeout(() => write(get("delete"), visitor ? "undoEye" : "delete"), 3000);
      return;
    }
    sure = 0, write(event.target, visitor ? "undoEye" : "delete");
    changed = false;
    if (visitor) return undo();
    made.splice(made.indexOf(eye), 1);
    keep();
    const next = items[Math.max(items.indexOf(shown) - 1, 0)];
    go(next, -1), list();
  });

  // The files are on the screen, and one of them says something else now.

  return { follow, frame };
})();
