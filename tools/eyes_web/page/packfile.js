// The file of a pack, main/apps/app_eyes/engine/pack/FORMAT.md: reading one that a visitor opens, and writing one of the
// eyes that they made. The engine does both, and here are only the texts around it.
"use strict";

const PackFile = (() => {
  const Largest = 2 ** 21;                    // In bytes: more than a pack with all that the engine takes.
  const NameBytes = 100, IdLetters = 31;      // Of an eye: as in engine/pack/fields.h.
  const Tool = "Irisling, tools/eyes_web";
  const bytesOf = (text) => new TextEncoder().encode(text);

  function put(engine, bytes) {
    const at = engine._file_room(bytes.length);
    engine.HEAPU8.set(bytes, at);
    return bytes.length;
  }

  // What is in a file: { size, title, author, licence, credits, tool, kinds, tags, iris, looks, characters, effects, at_30, changes, style,
  // first, eyes: [{ id, name, look, character }, ...] }. `effects` is how many it has, and `at_30` its word for the heavy
  // scenes; both are null in a file from before there were any. `changes` is how many changes it has, or null. `style` is what the tests of a build would say against one of its looks
  // beside the pack of this engine, or "". A file that is not sound gives { fault: { reason, record, one, field, at } }.
  const read = (engine, bytes) => JSON.parse(engine.UTF8ToString(engine._file_open(put(engine, bytes))));

  // Why a file is refused, as words for language.js. For four numbers there is more to say than that they are too large.
  const Many = { "sizes.eyes": "manyEyes", "sizes.outlines": "manyOutlines", "sizes.looks": "manyStyles", "sizes.changes": "manyChanges" };
  const why = ({ reason, field }) => [Many[field] ?? reason];
  // Where that is, for somebody who makes such files: "eyes[3] contour.outline, byte 1204".
  const where = ({ record, one, field, at }) =>
    record && [record + (one < 0 ? "" : `[${one}]`), field && ` ${field}`, `, byte ${at}`].join("");

  // The pack that shows a file. Which eyes a change is meant for is said by the code of that pack, and the powers are its
  // own if the file has none. With the same words they know what the eyes are. Among such packs one with an iris of the same size comes first, as that may be where the file is from, and
  // then the one that is open. Without any the open pack shows it. `packs` has { iris, kinds, tags } of each by its name.
  function home(packs, now, file) {
    const alike = Object.keys(packs).filter((name) => packs[name].kinds === file.kinds && packs[name].tags === file.tags);
    const fitting = alike.filter((name) => Math.fround(packs[name].iris) === Math.fround(file.iris));
    return [fitting, alike].map((some) => some.includes(now) ? now : some[0]).find(Boolean) ?? now;
  }

  // No more bytes than so many, and only whole letters.
  function cut(text, most) {
    let all = "", used = 0;
    for (const letter of text.replace(/[\u0000-\u001f\u007f]/g, " ").trim()) {
      used += bytesOf(letter).length;
      if (used > most) break;
      all += letter;
    }
    return all;
  }
  function ids(eyes) {
    const all = [];
    for (const eye of eyes) {
      const id = Own.fileName(eye);
      let other = id;
      for (let i = 2; all.includes(other); ++i) other = id.slice(0, IdLetters - 1 - String(i).length) + `_${i}`;
      all.push(other);
    }
    return all;
  }
  // What the licences of the drawings ask to be passed on, a line for each, as tools/eyes/write_packs.py writes it.
  // `drawings` has the lines of each drawing, and `names` the ids that the eyes have in the file.
  function credits(drawings, eyes, names = ids(eyes)) {
    const lines = new Map();
    eyes.forEach((eye, i) => {
      for (const line of new Set(eye.shapes.flatMap(({ from }) => drawings[from] ?? [])))
        lines.set(line, [...lines.get(line) ?? [], names[i]]);
    });
    return [...lines].map(([line, names]) => `${names.join(", ")}: ${line}`);
  }
  // What a maker says of the licence, and that of the drawings behind the shapes.
  const licences = (theirs, shared) => [/ OR /.test(theirs) && shared ? `(${theirs})` : theirs, shared].filter(Boolean).join(" AND ");

  // The texts of a file, and one of them alone: page/visitor.js shows them before they are written.
  const text = (engine, which, words, most = 200) => engine._file_text(which, put(engine, bytesOf(cut(words, most))));
  function about(engine, { title = "", author = "", licence = "", credits = "" }) {
    engine._file_begin();
    text(engine, 0, title), text(engine, 1, author), text(engine, 2, licence), text(engine, 4, Tool);
    engine._file_text(3, put(engine, bytesOf(credits)));
  }
  // The answer of the engine, which has written a file and read it again.
  function written(engine, answer) {
    const file = JSON.parse(engine.UTF8ToString(answer)), at = engine._file_room(0);
    return { file, bytes: file.fault ? null : engine.HEAPU8.slice(at, at + file.size) };
  }

  // Writes a file with these eyes as the engine shows them now: { bytes, file }, where `file` is what read() says of it.
  // The licence is what the maker says, and that of the shapes behind it.
  function write(engine, eyes, { title, author, licence = "", noName = "" }, first, { licence: shared, drawings }) {
    const lines = credits(drawings, eyes), names = ids(eyes);
    about(engine, { title, author, licence: licences(cut(licence, 150), lines.length ? shared : ""), credits: lines.join("\n") });
    eyes.forEach((eye, i) => {
      text(engine, 5, names[i]), text(engine, 6, cut(eye.name, NameBytes) || noName || names[i], NameBytes);
      Own.give(engine, eye), engine._file_eye();
    });
    return written(engine, engine._file_write(Math.max(first, 0)));
  }

  // The texts of the file that is open when some of its eyes are others: `changed` has these by their places. The file
  // keeps its credits and its licence. What the eyes have from drawings of this repository comes behind them.
  function textsOf(file, changed, { title = file.title, author = file.author, licence = file.licence }, { licence: shared, drawings }) {
    const said = file.credits.split("\n").filter(Boolean), eyes = [...changed.values()];
    const more = credits(drawings, eyes, [...changed.keys()].map((place) => file.eyes[place].id)).filter((line) => !said.includes(line));
    const theirs = cut(licence, 150);
    return { title, author, licence: licences(theirs, more.length && !theirs.includes(shared) ? shared : ""), credits: [...said, ...more].join("\n") };
  }
  // Writes the file that the engine shows with these eyes in it, as write() does.
  function change(engine, file, changed, texts, shared) {
    about(engine, textsOf(file, changed, texts, shared));
    for (const [place, eye] of changed) {
      text(engine, 6, cut(eye.name, NameBytes) || file.eyes[place].id, NameBytes);
      Own.give(engine, eye), engine._file_change(place);
    }
    return written(engine, engine._file_save());
  }

  return { Largest, read, why, where, home, credits, write, textsOf, change };
})();
if (typeof module === "object") module.exports = PackFile;
