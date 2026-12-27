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

  // What is in a file: { size, title, author, licence, credits, tool, kinds, tags, iris, looks, characters, style, first,
  // eyes: [{ id, name, look, character }, ...] }. `style` is what the tests of a build would say against one of its looks
  // beside the pack of this engine, or "". A file that is not sound gives { fault: { reason, record, one, field, at } }.
  const read = (engine, bytes) => JSON.parse(engine.UTF8ToString(engine._file_open(put(engine, bytes))));

  // Why a file is refused, as words for language.js. For three numbers there is more to say than that they are too large.
  const Many = { "sizes.eyes": "manyEyes", "sizes.outlines": "manyOutlines", "sizes.looks": "manyStyles" };
  const why = ({ reason, field }) => [Many[field] ?? reason];
  // Where that is, for somebody who makes such files: "eyes[3] contour.outline, byte 1204".
  const where = ({ record, one, field, at }) =>
    record && [record + (one < 0 ? "" : `[${one}]`), field && ` ${field}`, `, byte ${at}`].join("");

  // The pack that can show a file: this one, or one with the same words, or any, if its iris has the size of the file.
  // `packs` has { iris, kinds, tags } of each by its name.
  function home(packs, now, file) {
    const fitting = Object.keys(packs).filter((name) => Math.fround(packs[name].iris) === Math.fround(file.iris));
    return fitting.includes(now) ? now :
      fitting.find((name) => packs[name].kinds === file.kinds && packs[name].tags === file.tags) ?? fitting[0];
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
  // `drawings` has the lines of each drawing.
  function credits(drawings, eyes) {
    const lines = new Map(), names = ids(eyes);
    eyes.forEach((eye, i) => {
      for (const line of new Set(eye.shapes.flatMap(({ from }) => drawings[from] ?? [])))
        lines.set(line, [...lines.get(line) ?? [], names[i]]);
    });
    return [...lines].map(([line, names]) => `${names.join(", ")}: ${line}`);
  }

  // Writes a file with these eyes as the engine shows them now: { bytes, file }, where `file` is what read() says of it.
  // The licence is what the maker says, and that of the shapes behind it.
  function write(engine, eyes, { title = "", author = "", licence = "", noName = "" }, first, { licence: shared, drawings }) {
    const text = (which, words, most = 200) => engine._file_text(which, put(engine, bytesOf(cut(words, most))));
    const lines = credits(drawings, eyes), names = ids(eyes), theirs = cut(licence, 150);
    engine._file_begin();
    text(0, title), text(1, author), text(4, Tool);
    text(2, [/ OR /.test(theirs) && lines.length ? `(${theirs})` : theirs, lines.length ? shared : ""].filter(Boolean).join(" AND "));
    engine._file_text(3, put(engine, bytesOf(lines.join("\n"))));
    eyes.forEach((eye, i) => {
      text(5, names[i]), text(6, cut(eye.name, NameBytes) || noName || names[i], NameBytes);
      Own.give(engine, eye), engine._file_eye();
    });
    const file = JSON.parse(engine.UTF8ToString(engine._file_write(Math.max(first, 0)))), at = engine._file_room(0);
    return { file, bytes: file.fault ? null : engine.HEAPU8.slice(at, at + file.size) };
  }

  return { Largest, read, why, where, home, credits, write };
})();
if (typeof module === "object") module.exports = PackFile;
