// An eye that somebody makes, as an object: what the page edits, saves and gives to the engine.
//
//   { name, kind, white, tags, colours: [[at, "#rrggbb"], ...], shapes: [{ from, piece, times, out, turn }, ...],
//     rings: [[radius, width, strength], ...], pupil, core: [from, to], upright, turns, pack, style: { white: "#rrggbb", ... },
//     character: { pack, eye }, behaves: { tap, weak, after, hard, after_hard, numbers: { ... } }, change: { like, pace, turn, bounce, flare, dark } }
//
// Lengths are in radii of the iris, and `at` is a distance from its middle, 0, to its rim, 1. A shape is a black piece of
// a drawing of the repository: the file of the drawing, the number of the piece, how often it goes around, how far it is
// moved outward from where it is drawn, and how many degrees it is turned clockwise around the middle. One of them may have
// `pupil: true`: it, or its only hole, is the pupil that an effect narrows and opens. `kind`, `white`,
// `tags` and `upright` are those of a drawing: a kind and tags are words that the pack lists, and an eye without a kind has
// "". `turns` is no line of a drawing: false says that nothing turns its pattern, and all else is as its
// character says.
//
// `character` is how it behaves: as this eye of this pack of the repository, with the powers of that one, whatever pack is
// open. null is nobody: characters/plain.h. Then it looks about and blinks, and a tap only makes it look at you.
//
// `behaves` is what is otherwise than its character says, and {} if nothing is. `tap` is what a tap shows: one power, as
// { pack, effect } with a pack that has it, or "look" for no power. `weak` and `hard` are what it does while it is shaken, and
// `after` and `after_hard` what it does then, by the names in engine/kinds/answers.h. `numbers` are other ones of the table in
// engine/kinds/habits.h, by their names there.
//
// `style` is what is around the iris, the lids and the white and all else that a file of styles/ says: every number of the table
// in engine/kinds/style.h, by its name there, as such a file writes it. So the eye is the same in every pack that has room for its
// iris. `pack` is the pack in which it was seen last, so that a saved eye is opened among the same others.
//
// `change` is how it turns into the next eye, and back: `like` is the name of one of changes/, and the numbers are only
// those that are others here. null says nothing of it: then the eye has a quiet one, or in the file of a visitor what that
// file says of it. A file of an eye may leave the line out.
//
// An eye that takes the place of one in the file of a visitor has one more: `place`, where that one stands. Its shapes may
// be those of the file, "file/" and the id of an eye there. So it is saved with that file, and not as a file of its own.
//
// The file of an eye is this object with two more lines, and is a trial: another version may not read it. This one also
// reads versions 3 and 4, whose style said only what was not as in the pack, version 2, which had no character, version 1, which had no style and no pack, and version 0, which had a `level` in
// place of kind, white and tags. An eye from before version 3 had the character of the pack that was open: none was said,
// and so it has none here.
"use strict";

function makeOwn() {
  const Format = "irisling-eye-trial", Version = 5;
  const Levels = ["Tomoe", "Mangekyo", "Eternal", "Rinnegan"];  // Of version 0.
  const Units = 150;  // Of a drawing, from the middle to the rim.
  const MostUpright = 12;  // As the drawing tool allows.
  const Letters = 31;  // Of the name of a file: as FILE_LETTERS in tools/eyes/bake_eyes.py.
  const Words = new Set(("alignas alignof and and_eq asm auto bitand bitor bool break case catch char class compl concept " +
    "const consteval constexpr constinit continue decltype default delete do double else enum explicit export extern " +
    "false float for friend goto if inline int long mutable namespace new noexcept not not_eq nullptr operator or or_eq " +
    "private protected public register requires return short signed sizeof static struct switch template this throw true " +
    "try typedef typeid typename union unsigned using virtual void volatile while xor xor_eq eyes std drawing patterns " +
    // And of Python.
    "as assert async await def del elif except finally from global import in is lambda none nonlocal pass raise with yield")
    .split(" "));

  const all = (count, one) => Array.from({ length: count }, (_, i) => one(i));
  const round = (value, digits) => Number(value.toFixed(digits));

  // The shelf: the name of each drawing, and its place there.
  const shelves = new WeakMap();
  function shelf(engine) {
    if (!shelves.has(engine))
      shelves.set(engine, all(engine._shelf_size(), (i) => engine.UTF8ToString(engine._shelf_name(i))));
    return shelves.get(engine);
  }
  // Other eyes have come, those of a file or those of the pack: the shelf and the style of the pack are others too.
  const forget = (engine) => { shelves.delete(engine), styles.delete(engine), guests.delete(engine); };
  // The words of the pack.
  const kinds = (engine) => all(engine._own_kinds(), (i) => engine.UTF8ToString(engine._own_kind(i)));
  const tags = (engine) => all(engine._own_tags(), (i) => engine.UTF8ToString(engine._own_tag(i)));

  // The eye of a drawing, to begin with. With its place in the pack it also has the style that it has there.
  function from(engine, drawing, name, place = -1) {
    const style = JSON.parse(engine.UTF8ToString(engine._style_numbers(place)));
    const eye = { name, ...JSON.parse(engine.UTF8ToString(engine._shelf_eye(shelf(engine).indexOf(drawing)))), turns: true, pack: "", style, character: null, behaves: {}, change: null };
    // The file of a visitor may say it of more shapes than an eye of the page has.
    const opens = eye.shapes.find((shape) => shape.pupil && canOpen(engine, shape));
    for (const shape of eye.shapes) if (shape !== opens) delete shape.pupil;
    return eye;
  }

  // ------------------------------------------- The style around its pattern --------------------------------------

  // The table of the engine, each field { number, name, file, type, unit, least, greatest, pull, face, text }, what the style of
  // the pack says for each, and what a style that says nothing has. `face` is for the lids of a smile, of worry and of anger. They
  // have no controls: all 0 says that they follow the lids at rest.
  const styles = new WeakMap();
  function table(engine) {
    if (!styles.has(engine))
      styles.set(engine, { fields: JSON.parse(engine.UTF8ToString(engine._style_fields())),
                           pack: JSON.parse(engine.UTF8ToString(engine._style_numbers(-1))),
                           none: JSON.parse(engine.UTF8ToString(engine._style_numbers(-2))) });
    return styles.get(engine);
  }
  const same = (one, other) => JSON.stringify(one) === JSON.stringify(other);
  const inOutline = ({ type }) => type === "point" || type === "arc";
  // All the numbers of its style. An eye that is made here has all of them itself.
  const whole = (engine, eye) => ({ ...table(engine).pack, ...eye.style });
  // What of its style is not as in the pack, or as in another style. The outline is one thing: a file says all of it, or nothing.
  function said(engine, eye, pack = table(engine).pack) {
    const { fields } = table(engine), all = whole(engine, eye);
    const other = ({ name }) => !same(all[name], pack[name]);
    const outline = fields.some((field) => inOutline(field) && other(field));
    return fields.filter((field) => inOutline(field) ? outline : other(field));
  }
  // Gives it other numbers: a list of [name, value].
  function restyle(engine, eye, numbers) {
    eye.style = { ...whole(engine, eye), ...Object.fromEntries(numbers) };
  }
  // What the build or its tests would refuse in its style, in their words, or "". `alone` is for a pack that has its style.
  function wrong(engine, eye, all = true, alone = false) {
    give(engine, eye);
    return engine.UTF8ToString(engine._own_style_wrong(alone ? 2 : all ? 1 : 0));
  }
  // Whether the pack has room for the size of its iris: size_of() in engine/kinds/style.h. If not, a pack of this eye alone has
  // the style of the eye.
  function fits(engine, eye) {
    const { iris_size: size, whole_eye } = whole(engine, eye), { iris_size: most } = table(engine).pack;
    return size === most || whole_eye && size < most && size >= 0.6 * most - 0.0005;
  }
  const rgbOf = (colour) => [1, 3, 5].map((i) => parseInt(colour.slice(i, i + 2), 16));
  // The colour of the panel that is next to this one: red and blue in steps of 8, green in steps of 4.
  const ofPanel = (colour) => "#" + rgbOf(colour)
    .map((value, i) => Math.min(Math.round(value / [8, 4, 8][i]) * [8, 4, 8][i], [248, 252, 248][i]).toString(16).padStart(2, "0")).join("");

  // ------------------------------------------------- Its character ------------------------------------------------

  // A module has the characters of its pack. So `from`, the engine of the pack of a character, says what it is, and the
  // engine that shows the eye takes it from there. What it is: character_told() in ../eye_api.h.
  const guests = new WeakMap(), tellings = new WeakMap();  // Of each engine: those that it has taken, and what it told.
  const nameOf = ({ pack, eye, effect }) => effect ? `${pack}:${effect}` : `${pack}/${eye}`;
  const placeIn = (from, { eye }) => from.UTF8ToString(from._pack_order()).split(/, */).indexOf(eye);
  // What a tap shows can be the power of another pack. It is taken like a character that has this power alone.
  const guestsOf = ({ character, behaves }) => [character, behaves?.tap].filter((one) => one && typeof one === "object");
  const effects = (from) => from.UTF8ToString(from._pack_powers()).split(/, */);
  function told(from, character) {
    const all = tellings.get(from) ?? tellings.set(from, new Map()).get(from), place = placeIn(from, character);
    if (place >= 0 && !all.has(place)) all.set(place, JSON.parse(from.UTF8ToString(from._character_told(place))));
    return all.get(place);
  }
  // The same in bytes, for take(). Nothing if that pack has no such eye.
  function packed(from, character) {
    const place = character.effect ? effects(from).indexOf(character.effect) : placeIn(from, character);
    if (place < 0) return null;
    const size = character.effect ? from._power_pack(place) : from._character_pack(place), at = from._character_bytes();
    return from.HEAPU8.slice(at, at + size);
  }
  const met = (engine, character) => !character || !!guests.get(engine)?.has(nameOf(character));
  // Returns false if the engine has no room for its powers beside those of the others that it has taken.
  function take(engine, character, bytes) {
    engine.HEAPU8.set(bytes, engine._file_room(bytes.length));
    const guest = engine._guest_take(bytes.length);
    if (guest >= 0) (guests.get(engine) ?? guests.set(engine, new Map()).get(engine)).set(nameOf(character), guest);
    return guest >= 0;
  }

  // ------------------------------------------------- How it behaves -----------------------------------------------

  const Answers = {
    Shake: ["Disturbed", "Fight", "Unmoved", "Rocked", "Shut", "AsWeak", "Dizzy", "KnockedOut", "Gesture"],
    After: ["Blink", "Glare", "SlowBlink", "Gaze", "Sleep", "AsWeak", "Gesture", "Power"],
    Sign: ["None", "Spiral", "Cross", "Pinpoint"], Finger: ["Look", "Push", "Nothing"],
  };
  // The answers to shaking: what they are called in an eye, their kind, their number in the table of the numbers, and their
  // event.
  const Shaken = { weak: ["Shake", "on_shake", "ShakeLight"], after: ["After", "after_shake", "AfterShakeLight"],
                   hard: ["Shake", "on_shake_hard", "ShakeHard"], after_hard: ["After", "after_shake_hard", "AfterShakeHard"] };
  const Events = ["Rest", "Tap", "Finger", "AfterFinger", "ShakeLight", "AfterShakeLight", "ShakeHard", "AfterShakeHard"];
  const habitTables = new WeakMap();  // Of each engine: the table of the numbers.
  function habitTable(engine) {
    if (!habitTables.has(engine)) habitTables.set(engine, JSON.parse(engine.UTF8ToString(engine._character_fields())));
    return habitTables.get(engine);
  }
  // Every number that is not that of its character, by its name.
  const others = ({ behaves = {} }) => ({ ...behaves.numbers, ...Object.fromEntries(Object.entries(Shaken)
    .filter(([line]) => line in behaves).map(([line, [type, name]]) => [name, Answers[type].indexOf(behaves[line])])) });
  // All its numbers as they are, by their names, and one of its answers among them.
  const habits = (engine, eye) => (give(engine, eye), JSON.parse(engine.UTF8ToString(engine._own_habits())));
  const answer = (numbers, line) => Answers[Shaken[line][0]][numbers[Shaken[line][1]]];
  // What is said of it, always in the same order, and nothing that is empty.
  const inOrder = ({ tap, numbers = {}, ...said }) => ({
    ...tap === undefined ? {} : { tap }, ...Object.fromEntries(Object.keys(Shaken).filter((line) => line in said).map((line) => [line, said[line]])),
    ...Object.keys(numbers).length ? { numbers } : {},
  });
  // Gives it other numbers or answers. Returns why a build would refuse them, or "": then the eye is as before.
  function behave(engine, eye, said) {
    const before = eye.behaves, usual = habits(engine, { ...eye, behaves: {} });
    const all = { ...before, numbers: { ...before.numbers } };
    // One who is knocked out shows a sign, and a character may have none for that.
    if (said.hard) delete all.numbers.knock_out;
    if (said.hard === "KnockedOut" && !usual.knock_out) all.numbers.knock_out = Answers.Sign.indexOf("Cross");
    for (const name in said) (name in Shaken ? all : all.numbers)[name] = said[name];
    for (const line in Shaken) if (all[line] === answer(usual, line)) delete all[line];
    for (const name in all.numbers) if (all.numbers[name] === usual[name]) delete all.numbers[name];
    eye.behaves = inOrder(all), give(engine, eye);
    const says = engine.UTF8ToString(engine._own_habits_wrong());
    if (says) eye.behaves = before;
    return says;
  }
  // How far the lids go in a smile, in worry and in anger is said by a character, and is nothing for who never does that. A
  // power that lives of it brings that along, from a character of its pack that has it. `from` is the engine of that pack.
  const Faces = ["smile_most", "worry_most", "anger_most", "laugh_most"];
  function taps(engine, eye, tap, from) {
    const numbers = { ...eye.behaves.numbers };
    for (const face of Faces) delete numbers[face];
    if (tap?.effect) {
      const usual = habits(engine, { ...eye, behaves: {} });
      const whose = from.UTF8ToString(from._pack_order()).split(/, */).map((one) => told(from, { eye: one }))
        .find((one) => [...one.effects, ...one.gestures].some(({ effect }) => effect === tap.effect));
      for (const face of Faces) if (whose?.numbers[face] && !usual[face]) numbers[face] = whose.numbers[face];
    }
    eye.behaves = inOrder({ ...eye.behaves, tap, numbers });
  }
  // How often it blinks and looks aside in ten minutes.
  const days = new WeakMap();
  function day(engine, eye) {
    const key = JSON.stringify([eye.character, eye.behaves, eye.place, eye.style]), last = days.get(engine);
    if (last?.key === key && last.whole) return last.day;
    give(engine, eye);
    const now = JSON.parse(engine.UTF8ToString(engine._own_day()));
    days.set(engine, { key, day: now, whole: guestsOf(eye).every((one) => met(engine, one)) });
    return now;
  }

  // ----------------------------------------------- How it comes and goes ------------------------------------------

  // The changes that an eye can name: { name, pace, turn, bounce, flare, dark, every } of each.
  const Numbers = ["pace", "turn", "bounce", "flare", "dark"], changeLists = new WeakMap();
  function changes(engine) {
    if (!changeLists.has(engine)) changeLists.set(engine, JSON.parse(engine.UTF8ToString(engine._change_list())));
    return changeLists.get(engine);
  }
  const placeOf = (engine, { like }) => changes(engine).findIndex(({ name }) => name === like);
  // All the numbers of its change, whether the eye says them or the one that it is like.
  const moves = (engine, { change }) => ({ ...changes(engine)[placeOf(engine, change)], ...change });
  const changeWrong = (engine, eye) => (give(engine, eye), engine.UTF8ToString(engine._own_change_wrong()));
  // Gives its change another number, if a file would be taken with it. Returns why not, or "".
  function move(engine, eye, number, value) {
    const before = eye.change, { [number]: usual } = changes(engine)[placeOf(engine, before)];
    const { [number]: _, ...others } = before;
    eye.change = value === usual ? others : { ...others, [number]: value };
    const says = changeWrong(engine, eye);
    if (says) eye.change = before;
    return says;
  }
  // How many seconds it goes on.
  const lasts = (engine, eye) => (give(engine, eye), engine._own_change_seconds());

  // The rings of a drawing go from the inner one to the outer one, in whatever order they were made.
  const outward = (rings) => [...rings].sort((one, other) => one[0] - other[0]);

  // Gives an eye to the engine: own_place() or own_still() ends it. What went further out than the engine allows is
  // set back in the eye, too.
  function give(engine, eye) {
    const bits = tags(engine).reduce((sum, tag, i) => sum | (eye.tags.includes(tag) ? 1 << i : 0), 0);
    engine._own_begin(kinds(engine).indexOf(eye.kind), eye.white ? 1 : 0, bits, eye.pupil, ...eye.core);
    engine._own_behave(eye.place ?? -1, eye.turns ? 1 : 0);
    const guest = (one) => guests.get(engine)?.get(nameOf(one)) ?? -1, tap = eye.behaves?.tap, said = others(eye);
    if (eye.character) engine._own_character(guest(eye.character));
    if (tap) engine._own_tap(tap === "look" ? -1 : guest(tap));
    for (const name in said) engine._own_habit(habitTable(engine).find((field) => field.name === name).number, said[name]);
    for (const [at, colour] of eye.colours)
      engine._own_colour(at, ...[1, 3, 5].map((i) => parseInt(colour.slice(i, i + 2), 16)));
    for (const shape of eye.shapes) {
      const out = engine._own_shape(shelf(engine).indexOf(shape.from), shape.piece, shape.times, shape.out, shape.turn, shape.pupil ? 1 : 0);
      if (Math.abs(out - shape.out) > 1e-4) shape.out = round(out, 3);
    }
    for (const ring of outward(eye.rings)) engine._own_ring(...ring);
    engine._own_stand(eye.upright);
    engine._own_order(eye.place ?? -1);
    if (eye.change) engine._own_change(placeOf(engine, eye.change), ...Numbers.map((number) => eye.change[number] ?? -1));
    for (const { number, name, type } of eye.style ? table(engine).fields : []) {
      if (!(name in eye.style)) continue;
      const value = eye.style[name], [one, two = 0, three = 0] = type === "colour" ? rgbOf(value) : [value].flat().map(Number);
      engine._own_style(number, one, two, three);
    }
  }

  // How many outlines an eye has, but for one of its shapes.
  const outlines = (engine, shape) => engine._shelf_outlines(shelf(engine).indexOf(shape.from), shape.piece);
  function room(engine, eye, except) {
    const used = eye.shapes.reduce((sum, shape) => sum + (shape === except ? 0 : shape.times * outlines(engine, shape)), 0);
    return engine._own_most() - used;
  }

  // Whether a shape can be the pupil: it stands once, and has one hole at most. Then the hole is it.
  const canOpen = (engine, shape) => shape.times === 1 && outlines(engine, shape) <= 2;

  // ------------------------------------------------- Its file -----------------------------------------------------

  const save = ({ name, kind, white, tags, colours, shapes, rings, pupil, core, upright, turns, pack, style, character, behaves, change }) =>
    JSON.stringify({ format: Format, version: Version, name, kind, white, tags, colours, shapes, rings, pupil, core, upright, turns, pack, style, character, behaves, change },
                   null, 1)
      .replace(/\[\s+([^[\]{}]*?)\s+\]/g, (_, inner) => `[${inner.replace(/\s+/g, " ")}]`) + "\n";

  // Whether the eye in a file needs its pack to be read: so was it before version 5.
  const needsPack = ({ version, pack }) => version < 5 && !!pack;
  // The pack in which a file was saved, or "": what is in it has to be read by the engine of that one.
  function packOf(text) {
    try {
      const { pack } = JSON.parse(text);
      return typeof pack === "string" ? pack : "";
    } catch { return ""; }
  }
  // An error with the words for it, as language.js wants them: [key, values].
  const trouble = (key, values) => Object.assign(new Error(key), { words: [key, values] });

  // What of it is not as its character says. Whether its numbers go together is asked by the engine, once it has the character:
  // if not, the eye has the numbers of its character.
  function readBehaves(engine, said, need) {
    need(said && typeof said === "object" && !Array.isArray(said), "noBehaves");
    const { tap, numbers = {} } = said, eye = {}, answers = Object.values(Shaken).map(([, name]) => name);
    if (tap !== undefined) {
      need(tap === "look" || [tap?.pack, tap?.effect].every((name) => typeof name === "string" && /^\w{1,40}$/.test(name)), "noPower");
      eye.tap = tap === "look" ? tap : { pack: tap.pack, effect: tap.effect };
    }
    for (const line in Shaken) if (line in said) {
      need(Answers[Shaken[line][0]].includes(said[line]), "noBehaves");
      eye[line] = said[line];
    }
    need(numbers && typeof numbers === "object" && !Array.isArray(numbers), "noBehaves");
    for (const name in numbers) {
      const field = habitTable(engine).find((one) => one.name === name && name !== "turns" && !answers.includes(name)), value = numbers[name];
      need(field && Number.isFinite(value) && value >= field.least && value <= field.greatest && (field.type === "float" || Number.isInteger(value)), "habitValue", { name: name.slice(0, 40) });
      (eye.numbers ??= {})[name] = value;
    }
    return eye;
  }

  // Reads such a file, and says what is wrong with it. It may come from anybody: only what is checked here goes on.
  function read(engine, text) {
    const need = (kept, key, values) => { if (!kept) throw trouble(key, values); };
    let file;
    try { file = JSON.parse(text); } catch { throw trouble("notSaved"); }
    need(file && typeof file === "object" && file.format === Format, "notSaved");
    need([0, 1, 2, 3, 4, Version].includes(file.version), "otherVersion");
    let pupils = 0;
    if (file.version === 0) {
      need(Levels.includes(file.level), "noLevel");
      file = { ...file, kind: file.level.toLowerCase(), white: file.level !== "Rinnegan", tags: [] };
    }
    const number = (value, least, most, what) => {
      need(typeof value === "number" && value >= least && value <= most, "notInRange", { what: [what], least, most });
      return value;
    };
    const list = (value, least, most, what) => {
      need(Array.isArray(value) && value.length >= least && value.length <= most, "noList", { what: [what] });
      return value;
    };
    need(file.kind === "" || kinds(engine).includes(file.kind), "noKind");
    need(typeof file.white === "boolean", "whiteForm");
    list(file.tags, 0, 15, "listTags").forEach((tag) => need(tags(engine).includes(tag), "noTag"));
    const eye = {
      name: typeof file.name === "string" ? file.name.slice(0, 60) : "",
      kind: file.kind,
      white: file.white,
      tags: [...new Set(file.tags)],
      colours: list(file.colours, 2, 64, "listColours").map((stop) => {
        list(stop, 2, 2, "listColours");
        need(/^#[0-9a-f]{6}$/i.test(stop[1]), "colourForm");
        return [number(stop[0], 0, 1, "colourPlace"), stop[1].toLowerCase()];
      }),
      shapes: list(file.shapes, 0, 36, "listShapes").map((shape) => {
        const drawing = shelf(engine).indexOf(shape?.from);
        need(drawing >= 0, "noDrawing", { drawing: String(shape?.from).slice(0, 40) });
        need(Number.isInteger(shape.piece) && shape.piece >= 0 && shape.piece < engine._shelf_pieces(drawing),
             "noPiece", { drawing: shape.from });
        need(Number.isInteger(shape.times), "timesWhole");
        const one = { from: shape.from, piece: shape.piece, times: number(shape.times, 1, engine._own_most(), "shapeTimes"),
                 out: number(shape.out, -2, 2, "shapeOut"), turn: number(shape.turn, -360, 360, "shapeAngle") };
        need(!shape.pupil || shape.pupil === true && canOpen(engine, one) && !pupils++, "onePupil");
        return shape.pupil ? { ...one, pupil: true } : one;
      }),
      rings: list(file.rings, 0, 36, "listRings").map((ring) => {
        list(ring, 3, 3, "listRings");
        return [number(ring[0], 0, 1.1, "ringRadius"), number(ring[1], 0, 1, "ringWidth"),
                number(ring[2], 0, 1, "ringStrength")];
      }),
      pupil: number(file.pupil, 0, 1, "thePupil"),
      core: list(file.core, 2, 2, "listCore").map((value) => number(value, 0, 1, "theCore")),
      // A file from before these two has none of them.
      upright: number(file.upright ?? 0, 0, MostUpright, "uprightNumber"),
      turns: file.turns ?? true,
      pack: typeof file.pack === "string" && /^\w{1,40}$/.test(file.pack) ? file.pack : "",
      style: {},
      character: null,
      behaves: {},
      change: null,
    };
    need(Number.isInteger(eye.upright), "uprightWhole");
    need(typeof eye.turns === "boolean", "turnsForm");
    const places = eye.colours.map(([at]) => at);
    need(places[0] === 0 && places.at(-1) === 1 && places.every((at, i) => !i || at > places[i - 1]),
         "colourOrder");
    need(eye.core[0] <= eye.core[1], "coreOrder");
    need(room(engine, eye) >= 0, "tooMany");
    const { fields } = table(engine), style = file.version >= 2 ? file.style : {};
    need(style && typeof style === "object" && !Array.isArray(style), "noStyle");
    for (const name of Object.keys(style))
      need(fields.some((field) => field.name === name), "styleUnknown", { name: name.slice(0, 40) });
    const numbers = (value, count) => Array.isArray(value) && value.length === count && value.every(Number.isFinite);
    for (const { name, type } of fields.filter(({ name }) => name in style)) {
      const value = style[name];
      need(type === "number" ? Number.isFinite(value) : type === "count" ? Number.isInteger(value) : type === "flag" ? typeof value === "boolean" :
           type === "colour" ? /^#[0-9a-f]{6}$/i.test(value) : numbers(value, type === "arc" ? 3 : 2), "styleValue", { name });
      eye.style[name] = type === "colour" ? value.toLowerCase() : value;
    }
    const outline = fields.filter((field) => inOutline(field) && !field.face).map(({ name }) => name in style);
    need(outline.every(Boolean) || !outline.some(Boolean), "outlineWhole");
    // Before version 5 it said only what was not as in its pack. A number that is not in a file of today is one that came later.
    eye.style = { ...table(engine)[file.version >= 5 ? "none" : "pack"], ...eye.style };
    const words = wrong(engine, eye, false);
    need(!words, words);
    const { change, character } = file;
    if (file.version >= 3 && character !== null) {
      need([character?.pack, character?.eye].every((name) => typeof name === "string" && /^\w{1,40}$/.test(name)), "noCharacter");
      eye.character = { pack: character.pack, eye: character.eye };
    }
    if (file.version >= 4) eye.behaves = readBehaves(engine, file.behaves, need);
    if (change === undefined || change === null) return eye;
    need(changes(engine).some(({ name }) => name === change.like), "noChange");
    eye.change = { like: change.like };
    for (const number of Numbers) if (number in change) {
      need(Number.isFinite(change[number]) && change[number] >= 0, "changeValue", { name: number });
      eye.change[number] = change[number];
    }
    const says = changeWrong(engine, eye);
    need(!says, says);
    return eye;
  }

  // ------------------------------------------ As files of the repository -----------------------------------------

  // The name of its file: small letters and digits, in words joined by one _. A name in other letters
  // gives none, and then the file is called after the drawing that the eye began with.
  function fileName({ name, shapes: [first] }) {
    const file = name.normalize("NFKD").replace(/[\u0300-\u036f]/g, "").toLowerCase()
      .replace(/[^a-z0-9]+/g, "_").replace(/^[_0-9]+|_+$/g, "").slice(0, Letters).replace(/_+$/, "");
    return file || (first ? `my_${first.from}`.slice(0, Letters).replace(/_+$/, "") : "my_eye");
  }
  // What is not good about such a name, as a key of the words, or "". The packs are those of the page.
  function badFile(engine, file, packs = []) {
    if (!/^[a-z][a-z0-9]*(_[a-z0-9]+)*$/.test(file) || file.length > Letters || Words.has(file))
      return "nameWrong";
    return shelf(engine).includes(file) ? "nameTaken" : packs.includes(file) ? "packTaken" :
      ["styles", "slot", ...engine.UTF8ToString(engine._style_files()).split(/, */)].includes(file) ? "styleTaken" :
      engine.UTF8ToString(engine._character_files()).split(/, */).includes(file) ? "characterTaken" : "";
  }

  // One line of text without what would end it in Python or in C++.
  const line = (text) => text.replace(/["\\\u0000-\u001f\u007f\u0085\u2028\u2029]/g, "").trim();

  // tools/eyes/patterns/<file>.py
  function pattern(engine, eye, file) {
    const used = [...new Set(eye.shapes.map((shape) => shape.from))].sort();
    const rgb = (colour) => `(${[1, 3, 5].map((i) => parseInt(colour.slice(i, i + 2), 16)).join(", ")})`;
    const units = (value) => String(round(value * Units, 2));
    const names = eye.shapes.map((_, i) => `SHAPE_${i + 1}`);
    const three = eye.colours.length === 3 && eye.colours[1][0] === 0.55;
    const colours = eye.colours.map(([at, colour]) => three ? rgb(colour) : `(${round(at, 4)}, ${rgb(colour)})`).join(", ");
    const shapes = eye.shapes.map((shape, i) => {
      const angle = engine._shelf_angle(shelf(engine).indexOf(shape.from), shape.piece);
      const [x, y] = [Math.cos(angle), Math.sin(angle)].map((way) => round(way * shape.out * Units, 3) + 0);
      let text = `piece(${shape.from}, ${shape.piece})`;
      if (x || y) text = `affinity.translate(${text}, ${x}, ${y})`;
      if (shape.turn) text = `turned(${text}, ${shape.turn})`;
      return `${names[i]} = ${text}\n`;
    });
    const opens = eye.shapes.findIndex((shape) => shape.pupil), hole = opens >= 0 && outlines(engine, eye.shapes[opens]) > 1;
    const slit = opens < 0 ? "" : `    slit=${hole ? `Polygon(${names[opens]}.interiors[0])` : names[opens]},\n`;
    const moved = shapes.some((text) => text.includes("affinity")), turns = shapes.some((text) => text.includes("turned"));
    const title = line(eye.name) || file;
    const what = (eye.kind ? `    kind="${eye.kind}",\n` : "") + (eye.white ? "" : "    white=False,\n") +
      (eye.tags.length ? `    tags=[${eye.tags.map((tag) => `"${tag}"`).join(", ")}],\n` : "");
    return `"""${title}, made in the editor of tools/eyes_web.` + (used.length ?
`

Its shapes are pieces of other eyes: ${used.map((name) => `${name}.py`).join(", ")}. Where one of those comes from
somebody's drawing, its licence holds here too: see main/apps/app_eyes/CREDITS.md."""

${moved || hole ? `from shapely import ${[hole && "Polygon", moved && "affinity"].filter(Boolean).join(", ")}\n\n` : ""}from drawing import Eye${turns ? ", turned" : ""}
from patterns import ${used.join(", ")}


def piece(drawing, number):
    """One black piece of another eye."""
    shapes = [*drawing.EYE.shapes, *(shape for ink in drawing.EYE.inks for shape in ink.shapes)]
    parts = [part for shape, _ in shapes for part in getattr(shape, "geoms", [shape])]
    return [part for part in parts if part.area > 1][number]


${shapes.join("")}` : `"""\n\nfrom drawing import Eye\n`) + `
EYE = Eye(
    name="${title}",
    about="Made in the editor",
${what}    shapes=[${eye.shapes.map((shape, i) => `(${names[i]}, ${shape.times})`).join(", ")}],
    colours=[${colours}],
${eye.rings.length ? `    rings=[${outward(eye.rings).map((ring) => `(${units(ring[0])}, ${units(ring[1])}, ${round(ring[2], 2)})`).join(", ")}],\n` : ""}` +
`    pupil=${units(eye.pupil)},
${slit}${eye.core[1] > 0 ? `    core=(${units(eye.core[0])}, ${units(eye.core[1])}),\n` : ""}` +
`${eye.upright ? `    upright=${eye.upright},\n` : ""})
`;
  }

  // main/apps/app_eyes/styles/<file>.h: what its style says otherwise than that of the pack, or "" if it says nothing. In a pack
  // that has no room for its iris: otherwise than a style that says nothing.
  function style(engine, eye, file) {
    const all = whole(engine, eye), alone = !fits(engine, eye), fields = said(engine, eye, alone ? table(engine).none : undefined), outline = fields.filter(inOutline);
    if (!fields.length) return "";
    // The faces stand behind the lids, and are left out if none is given.
    const arcs = outline.filter(({ type, face }) => type === "arc" && !face), faces = outline.filter(({ face }) => face);
    if (faces.some(({ name }) => all[name].some(Boolean))) arcs.push(...faces);
    const line_of = ({ file, name, type, unit, text }) =>
      `// ${text}${unit === "pixels" ? ", in pixels" : ""}.\n` + `inline constexpr ` +
      (type === "colour" ? `Rgb ${file} = {${rgbOf(all[name]).join(", ")}}` :
       type === "flag" ? `bool ${file} = ${all[name]}` : type === "count" ? `int ${file} = ${all[name]}` : `float ${file} = ${float(all[name])}`) + ";\n";
    const shape = outline.length ? `// The outline of the lids: the inner corner and the outer one, and then arcs, each the point that pulls it and how hard.
inline constexpr Outline Shape = {
    ${outline.filter(({ type, face }) => type === "point" && !face).map(({ name }) => all[name].map(float).join(", ")).join(", ")},
${arcs.map(({ name, text, face }, i, { length }) =>
  `    {${face && all[name].every((value) => !value) ? "" : all[name].map(float).join(", ")}}${i < length - 1 ? "," : "};"}  // ${text}.`).join("\n")}
` : "";
    return `#pragma once
// ${line(eye.name) || file}: what is around this eye, made in the editor of tools/eyes_web. It says only what is not as in ${alone ? `a
// style that says nothing: the numbers of the engine. README.md says how a style works.` : `the
// style of its pack, ${engine.UTF8ToString(engine._pack_style())}.h. README.md says how a style for single eyes works.`}
#include "../engine/model/eye_design.h"
${outline.length ? `#include "../engine/kinds/outline.h"\n` : ""}
namespace eyes::feel {

${shape}${fields.filter((field) => !inOutline(field)).map(line_of).join("")}
}  // namespace eyes::feel
`;
  }

  const float = (value) => `${/[.e]/.test(String(value)) ? value : `${value}.0`}f`;
  // main/apps/app_eyes/characters/<file>.h: how it behaves, or "" if a file that is there says it: that of its character, or
  // characters/plain.h. `like` is what told() says of its character.
  // The same with what a tap shows, if the eye says that itself. Then it began as that character, or as nobody, and what that
  // one never does is no word about this eye.
  function ownLike(engine, eye, base) {
    if (!Object.keys(eye.behaves).length) return base;
    const { tap } = eye.behaves, like = base ?? JSON.parse(engine.UTF8ToString(engine._character_told(-1)));
    const effects = !tap ? like.effects : tap === "look" ? [] : [{ effect: tap.effect, share: 1, closes_of: 0 }];
    // The rows of its table (../../../main/apps/app_eyes/engine/kinds/events.h). A power after shaking names the first effect.
    const rows = new Map(like.events.map((row) => [row.on, row]));
    if (tap) rows.set("Tap", { on: "Tap", does: effects.length ? "Power" : "Look", list: effects });
    for (const line in Shaken) if (line in eye.behaves)
      rows.set(Shaken[line][2], { on: Shaken[line][2], does: eye.behaves[line].replace("AsWeak", "AsLight"), list: [] });
    for (const row of [...rows.values()]) if (row.on.startsWith("After") && row.does === "Power")
      rows.set(row.on, { ...row, list: row.on === "AfterFinger" || like.every && !tap ? [] : effects.slice(0, 1).map(({ effect }) => ({ effect, share: 1, closes_of: 0 })) });
    return { ...like, never: [], effects, events: Events.filter((on) => rows.has(on)).map((on) => rows.get(on)) };
  }
  // The powers of a character are said for each kind of its own pack, and this eye may have another place among those here.
  const costs = (engine, eye, { powers }) => powers[Math.min(kinds(engine).indexOf(eye.kind) >>> 0, powers.length - 1)];
  // A character may name a change of its own. On the page the eye goes as its maker says, so its file has none.
  function character(engine, eye, file, base) {
    const own = Object.keys(eye.behaves).length > 0, like = ownLike(engine, eye, base);
    if (!like || (!own && !like.goes && (eye.turns || !like.numbers.turns) && same(costs(engine, eye, like), like.power))) return "";
    const numbers = { ...like.numbers, ...others(eye), ...eye.turns ? {} : { turns: 0 } };
    const written = (type, value) => type === "float" ? float(value) : type in Answers ? `${type}::${Answers[type][value]}` : value;
    const lines = JSON.parse(engine.UTF8ToString(engine._character_fields())).filter(({ name, usual, row }) => !row && numbers[name] !== usual)
      .map(({ name, file, type, text }) => `// ${text}.\ninline constexpr ${type === "uint32_t" ? "int" : type} ${file} = ${written(type, numbers[name])};\n`);
    const list = (all) => all.length ? `, {${all.map(({ effect, share, closes_of }) =>
      `{${[`"${effect}"`, ...share !== 1 || closes_of ? [share] : [], ...closes_of ? [closes_of] : []].join(", ")}}`).join(", ")}}` : "";
    return `#pragma once
// ${line(eye.name) || file}: how this eye behaves, made in the editor of tools/eyes_web. It began as ${like.file}.h, and says all that is not as
// in plain.h. README.md says how a character works.
#include "../engine/kinds/character.h"
#include <string_view>

namespace eyes::feel {

// What its power costs it: how far the lids open, how much the lower one strains, how fast it is, and whether it tires.
inline constexpr Power Powers[] = {
${like.powers.map(() => `    {${like.power.map((value) => typeof value === "number" ? float(value) : value).join(", ")}},\n`).join("")}};

${lines.join("")}${like.events.length ? `
// What it does when something happens: ../engine/kinds/events.h.
// clang-format off
inline constexpr Event Events[] = {
${like.events.map((row) => `    {On::${row.on}, Does::${row.does}${list(row.list)}},\n`).join("")}};
// clang-format on
` : ""}${like.never.length ? `
// What it never does.
inline constexpr std::string_view Never[] = {${like.never.map((word) => `"${word}"`).join(", ")}};
` : ""}
}  // namespace eyes::feel
`;
  }

  // The change of that pack, which has to be one for every two eyes. A pack names a change and has no numbers for it: those
  // that are others here are said beside it, for a file in changes/.
  function changeLine(engine, eye, named) {
    // A change that its character names has to be there, and the last one is that for all.
    const line_of = (last) => `#define EYES_CHANGES ${[...named.filter((one) => one !== last), last].join(", ")}`;
    const its = eye.change && changes(engine)[placeOf(engine, eye.change)];
    if (!its) return "// It says nothing else, so this one is quiet: the pupil opens and closes.\n" + line_of("Dilate");
    const said = Numbers.filter((number) => number in eye.change)
      .map((number) => `${number} ${eye.change[number]}${number === "turn" ? " degrees" : ""}`).join(", ");
    return (its.every ? "" : `// On the page it comes and goes with ${its.name}, which not every two eyes can have.\n`) +
      (said ? `// On the page ${its.name} has other numbers: ${said}. A file of its own in changes/ can say them.\n` : "") +
      line_of(its.every ? its.name : "Dilate");
  }

  // The powers that the eye at a place shows.
  const powers = (engine, place) => engine.UTF8ToString(engine._pack_effects(place)).split(", ").filter(Boolean);

  // main/apps/app_eyes/packs/<file>/pack.h: this eye alone, with the style of the pack in which it was made. `like` is what
  // told() says of its character.
  function pack(engine, eye, file, base) {
    const text = (at) => engine.UTF8ToString(at), own = character(engine, eye, file, base), like = ownLike(engine, eye, base);
    const builds = own ? [...new Set([...like.effects, ...like.gestures].map(({ effect }) => effect))] : like?.builds ?? [];
    return `// ${line(eye.name) || file}: a watch of one eye, made in the editor of tools/eyes_web. ../README.md says what each line does.

${fits(engine, eye) ? "" : `// The size of its iris asks for a style of its own: ../../styles/${file}.h.
`}#define EYES_STYLE ${fits(engine, eye) ? text(engine._pack_style()) : file}
${fits(engine, eye) && said(engine, eye).length ? `// What is around the eye is its own: ../../styles/${file}.h says what is not as in the style above.
#define EYES_STYLES (${file}, ${file})
` : ""}
${own ? `// Its own character: ../../characters/${file}.h.
#define EYES_CHARACTER ${file}
` : !like ? `// Nobody yet: it looks about and blinks, and has no power. ../../characters/README.md says how to make a character.
#define EYES_CHARACTER plain
` : `#define EYES_CHARACTER ${like.base}
${like.file === like.base ? "" : `#define EYES_CHARACTERS (${like.file}, ${file})
`}`}${builds.length ? `
// The effects that its character names.
#define EYES_EFFECTS ${builds.join(", ")}
` : ""}
// A watch with one eye needs one change, for a key that shows the same eye again.
${changeLine(engine, eye, own ? [] : like?.changes ?? [])}
// The kinds and the tags of its drawing are words of these lists.
#define EYES_KINDS ${kinds(engine).join(", ")}
${tags(engine).length ? `#define EYES_TAGS ${tags(engine).join(", ")}
` : ""}
#define EYES_ORDER ${file}
`;
  }

  return { shelf, forget, needsPack, kinds, tags, from, give, room, outlines, canOpen, table, whole, said, restyle, wrong, fits, told, packed, met, take, guestsOf, Answers, habits, answer, behave, taps, day, changes, moves, move, lasts, ofPanel, save, packOf, read, trouble,
           fileName, badFile, pattern, style, character, powers, pack, round, MostUpright };
}
const Own = makeOwn();  // The worker of the cost sheet makes its own one.
if (typeof module === "object") module.exports = Own;
