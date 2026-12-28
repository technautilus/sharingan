// The part of the editor that says how an eye behaves: what a tap does, how it takes being shaken, and how it blinks and
// looks about when nobody touches it. It begins with the numbers of its character, and keeps in the eye only what is not
// as there (`behaves` in own.js). How often it blinks and looks aside is counted by the engine, which lives ten minutes
// for that.
"use strict";

// `slider` and `change` are those of the editor, and `eye` gives the eye that is edited.
function makeBehaviour({ slider, change, eye }) {
  const Never = 31;  // Seconds between two blinks: the end of the slider, where it does not blink any more.
  let shows = null;  // What was chosen is shown as soon as the eye is itself again: "tap", "weak" or "hard".
  let drawn = "";    // For which character the controls are.


  const now = () => Own.habits(engine, eye()), day = () => Own.day(engine, eye());
  const complain = (words) => write(get("acts-wrong"), words || (() => ""));
  // All of these numbers, or none if a build would refuse them.
  function set(numbers) {
    const says = Own.behave(engine, eye(), numbers);
    complain(says);
    return !says;
  }
  function done(what) {
    shows = what ?? null;
    change(), tell();
  }

  // ------------------------------------------------- A tap and shaking --------------------------------------------

  const places = Object.fromEntries(PACKS.flatMap((pack) => NAMES[pack].powers.map((effect) => [effect, pack])).reverse());
  function choices(list, all, chosen) {
    list.replaceChildren();
    const add = (parent, [value, words, title]) => {
      const one = document.createElement("option");
      one.value = value, write(one, words);
      if (title) write(one, title, "title");
      parent.append(one);
    };
    for (const one of all) {
      if (!one.group) { add(list, one); continue; }
      const group = document.createElement("optgroup");
      write(group, one.group, "label"), one.of.forEach((it) => add(group, it)), list.append(group);
    }
    list.value = chosen;
  }
  const power = (effect) => [effect, () => powerName(effect), () => powerText(effect)];
  // The powers of its character. One of a file has those that the file gives it.
  function its() {
    const own = { ...eye(), behaves: {} };
    return own.place !== undefined || !own.character ? [] : Own.told(ready[own.character.pack], own.character)?.effects.map(({ effect }) => effect) ?? [];
  }
  function drawTap() {
    const { tap } = eye().behaves, inFile = eye().place !== undefined, own = its();
    const others = Object.keys(places).filter((effect) => !own.includes(effect)).sort();
    const usual = inFile ? "tapAsInFile" : own.length ? "tapAsCharacter" : "tapOnlyLook";
    choices(get("on-tap"), [["", usual], ...own.length || inFile ? [["look", "tapOnlyLook"]] : [],
      ...inFile ? [] : [...own.length ? [{ group: "tapOfCharacter", of: own.map(power) }] : [], { group: "tapOthers", of: others.map(power) }]],
      tap?.effect ?? tap ?? "");
  }
  function sayTap() {
    const { tap } = eye().behaves, own = its();
    const shown = tap?.effect ? [tap.effect] : tap ? [] : own;
    write(get("on-tap-text"), shown.length === 1 ? () => powerText(shown[0]) : shown.length ? () => word("tapOneOf", { powers: shown.map(powerName).join(word("between")) }) : (() => ""));
    const can = tap?.effect && placed.get(engine._eye_current()) === eye() && !Own.powers(engine, engine._eye_current()).length;
    write(get("on-tap-wrong"), can ? "tapCannot" : () => "");
  }
  get("on-tap").addEventListener("change", async ({ target: { value } }) => {
    const own = eye(), pack = places[value];
    if (pack) await load(pack);
    if (own !== eye()) return;
    Own.taps(engine, own, value === "" ? undefined : value === "look" ? "look" : { pack, effect: value }, pack && ready[pack]);
    done("tap"), sayTap();
  });

  // Each line, and how the words for its answers begin. Which answers it can have is said by the engine.
  const Lines = [["weak", "shake"], ["after", "after"], ["hard", "shake"], ["after_hard", "after"]];
  const idOf = (line) => `on-${line.replace("_", "-")}`;
  // What its character has no list for is not offered: gestures.
  function drawShaken() {
    const gestures = eye().character && Own.told(ready[eye().character.pack], eye().character)?.events.some(({ does }) => does === "Gesture");
    for (const [line, begin] of Lines) {
      const chosen = Own.answer(engine, eye(), line);
      const all = Own.answersTo(engine, line).map(({ does }) => does).filter((name) => name !== "Gesture" || gestures || chosen === name);
      choices(get(idOf(line)), all.map((name) => [name, `${begin}${name}`]), chosen);
    }
  }
  for (const [line] of Lines) get(idOf(line)).addEventListener("change", ({ target: { value } }) => {
    if (set({ [line]: value })) done(line.includes("hard") ? "hard" : "weak");
    else drawShaken();
  });

  // ---------------------------------------------------- By itself -------------------------------------------------

  const three = (value) => Own.round(value, 4);
  function drawSliders() {
    const parent = get("acts-sliders");
    parent.replaceChildren();
    const add = (...all) => { slider(parent, ...all, () => done()); };
    const seconds = (digits) => (value) => word("seconds", { n: value.toFixed(digits) });
    const percent = (value) => word("percent", { n: Math.round(value) });
    // Like a clock, but never quite in time: that is one number of a character and how far it may be off.
    const beat = (every, { lid_shut, lid_held, lid_open }) =>
      ({ blink_every: every, blink_spread: three(Math.max(Math.min(0.35 * every, (every - lid_shut - lid_held - lid_open) / 2 - 0.05), 0)) });
    add("actsBlinks", [1, Never, 0.5], () => {
      const { blink_every } = now(), { blinks } = day();
      return blink_every || (blinks ? Math.min(600 / blinks, Never - 0.5) : Never);
    }, (value) => set(value < Never ? beat(value, now()) : { blink_every: 0, blink_spread: 0, blink_of: 0, blink_ends: 0 }),
        (value) => value >= Never ? word("actsNever") : word("actsEvery", { n: Own.round(value, 1) }));
    add("actsBlinkTakes", [0.15, 2, 0.05], () => { const { lid_shut, lid_held, lid_open } = now(); return lid_shut + lid_held + lid_open; }, (value) => {
      const has = now(), all = has.lid_shut + has.lid_held + has.lid_open, part = value / all;
      // The lid is shut for a picture at least, also in a blink that is quick.
      const least = 0.018 / Math.min(has.quick_from, has.slow_from, 1 - has.blink_varies);
      const lids = { lid_shut: three(Math.max(has.lid_shut * part, 0.01)), lid_held: three(Math.max(has.lid_held * part, least)), lid_open: three(Math.max(has.lid_open * part, 0.01)) };
      set({ ...lids, ...has.blink_every ? beat(has.blink_every, lids) : {} });
    }, seconds(2));
    add("actsRests", [1, 40, 0.5], () => { const { hold_from, hold_to } = now(); return (hold_from + hold_to) / 2; }, (value) => {
      const { hold_from, hold_to, brief_from, long_to } = now(), part = 2 * value / (hold_from + hold_to);
      set({ hold_from: three(Math.min(hold_from * part, 120)), hold_to: three(Math.min(hold_to * part, 120)), brief_from: three(Math.min(brief_from * part, 120)), long_to: three(Math.min(long_to * part, 600)) });
    }, seconds(1));
    // It looks aside for a glance, or because it loses interest, and may lose it more and more. How these stand to each other
    // is a trait of its character.
    const { stare_of, ember_of, gesture_of } = now(), most = 90 - stare_of - ember_of - gesture_of;
    add("actsAsides", [0, most, 1], () => { const { glance_of, away_of } = now(); return glance_of + away_of; }, (value) => {
      const { glance_of, away_of, away_most } = Own.habits(engine, { ...eye(), behaves: {} }), all = glance_of + away_of;
      const away = all ? Math.round(value * away_of / all) : 0, glances = value - away;
      const grown = away_most && away ? Math.min(Math.round(value * away_most / all), most - glances) : 0;
      set({ glance_of: glances, away_of: away, away_most: grown > away ? grown : 0 });
    }, percent);
    add("actsJump", [0.03, 1, 0.01], () => { const { jump_least, jump_each } = now(); return jump_least + jump_each; }, (value) => {
      const { jump_least, jump_each } = now(), part = value / (jump_least + jump_each);
      set({ jump_least: three(Math.max(jump_least * part, 0.005)), jump_each: three(jump_each * part) });
    }, seconds(2));
    add("actsDroop", [0, 0.6, 0.01], () => now().droop, (value) => set({ droop: value }), (value) => percent(100 * value));
  }

  // Its numbers are said anew. Only for another character the controls are made anew, so that a hand stays on its slider.
  function tell() {
    const { blinks, asides } = day();
    write(get("acts-day"), () => word("actsDay", { blinks, asides }));
    get("acts-off").hidden = !Object.keys(eye().behaves).length;
  }
  function draw() {
    if (!meet(eye())) return;  // Its character is on its way, and the page draws all of it again then.
    complain(""), drawTap(), sayTap(), drawShaken(), drawSliders(), tell();
  }
  get("acts-off").addEventListener("click", () => { eye().behaves = {}; draw(), change(); });

  // Before every picture: what was chosen is to be seen, and an eye that is only just changing does not answer.
  let rest = 0;
  function frame(seconds) {
    if (!shows || !engine._eye_formed()) return rest = 0;
    if ((rest += seconds) < 0.5) return;
    if (shows === "tap") tap();
    else shakeOnce(shows === "hard");
    shows = null, rest = 0;
  }
  return { draw, sayTap, frame, wait: () => { rest = 0; }, forget: () => { shows = null; } };
}
