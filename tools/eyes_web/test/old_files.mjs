// An eye that somebody saved with an older page can still be opened, and what cannot be an eye is refused with its reason:
// the words that the page has for it in each language, by their key.
//
//   node tools/eyes_web/test/old_files.mjs <folder of the page>
//
// The file below was written by the page while its files had version 0. It is not to be changed.
import { readdirSync } from "node:fs";
import { createRequire } from "node:module";
import { join, resolve } from "node:path";

const require = createRequire(import.meta.url), page = resolve(process.argv[2]);
// With the words of the watch as it comes: version 0 had no others.
const engine = await require(join(page, readdirSync(page).find((file) => file === "pack_uchiha.js")))();
const Own = require(join(page, "own.js"));

const Saved = `{
 "format": "irisling-eye-trial",
 "version": 0,
 "name": "Two rings",
 "level": "Rinnegan",
 "colours": [
  [0, "#c8bee6"],
  [0.55, "#9b8cc8"],
  [1, "#50467d"]
 ],
 "shapes": [
  {
   "from": "example",
   "piece": 0,
   "times": 3,
   "out": 0.1,
   "turn": 15
  }
 ],
 "rings": [
  [0.4, 0.03, 0.9],
  [0.7, 0.03, 0.9]
 ],
 "pupil": 0.1,
 "core": [0, 0],
 "upright": 0,
 "turns": true
}
`;

let faults = 0;
const need = (kept, what) => { if (!kept) { console.log(what); ++faults; } };
const refused = (change, key, what) => {
  try {
    Own.read(engine, JSON.stringify({ ...JSON.parse(change.level === undefined ? Own.save(eye) : Saved), ...change }));
    need(false, `taken: ${JSON.stringify(change)}`);
  } catch (error) {
    need(error.words?.[0] === key && error.words[1]?.what?.[0] === what, `${JSON.stringify(change)} gives: ${error.message}`);
  }
};

const eye = Own.read(engine, Saved), old = JSON.parse(Saved);
need(eye.kind === "rinnegan" && eye.white === false && eye.tags.length === 0 && !("level" in eye), "its level is not what it was");
for (const part of ["name", "colours", "shapes", "rings", "pupil", "core", "upright", "turns"])
  need(JSON.stringify(eye[part]) === JSON.stringify(old[part]), `another ${part} than in the file`);
for (const [level, kind, white] of [["Tomoe", "tomoe", true], ["Mangekyo", "mangekyo", true], ["Eternal", "eternal", true]]) {
  const other = Own.read(engine, Saved.replace("Rinnegan", level));
  need(other.kind === kind && other.white === white, `${level} is read as ${other.kind}`);
}
// One that its power might not turn is read as before.
{
  const still = Own.read(engine, Saved.replace('"turns": true', '"turns": false'));
  need(still.turns === false && JSON.parse(Own.save(still)).turns === false, "an old eye that may not turn is another one");
  // Its file names no character: so it has none, and nothing of the pack.
  Own.give(engine, still), engine._eye_open(engine._own_place(), 1);
  need(still.character === null && engine._eye_on_finger() !== 0 && !Own.powers(engine, engine._eye_current()).length, "an old eye gets the character of the pack that is open");
}
// One of version 3 has a character, and says nothing of what is otherwise than there.
{
  const { behaves, ...rest } = JSON.parse(Own.save({ ...Own.from(engine, "itachi", "A"), character: { pack: "gaara", eye: "gaara" } })), three = Own.read(engine, JSON.stringify({ ...rest, version: 3 }));
  need(three.character.eye === "gaara" && JSON.stringify(three.behaves) === "{}", "a file of version 3 is another eye");
}
// Saved again, it is a file of today, and the same eye.
need(JSON.parse(Own.save(eye)).version === 5 && Own.save(Own.read(engine, Own.save(eye))) === Own.save(eye), "another eye after saving it");
// The engine takes it: with its two rings and without a white, as the same drawing in the repository would be.
Own.give(engine, eye);
need(engine._own_place() > 0, "the engine has no place for it");
// A file of version 1 has neither a style nor a pack: its eye looks out of the lids of the pack.
const { style, pack, ...rest } = JSON.parse(Own.save(Own.from(engine, "itachi", "A"))), one = Own.read(engine, JSON.stringify({ ...rest, version: 1 }));
need(JSON.stringify(one.style) === JSON.stringify(Own.table(engine).pack) && one.pack === "" && JSON.stringify(one.tags) === `["bleeds"]`, "a file of version 1 is another eye");
// One of version 2 has them, and its change. It says nothing of a character.
{
  const { character, ...rest } = JSON.parse(Own.save({ ...Own.from(engine, "itachi", "A"), change: { like: "Kindle", pace: 8 } })), two = Own.read(engine, JSON.stringify({ ...rest, version: 2 }));
  need(two.character === null && two.change.pace === 8 && Own.save(two) === Own.save(Own.read(engine, Own.save(two))), "a file of version 2 is another eye");
}
// One of version 4 says only what is not as in its pack. What such a file leaves out is that of the pack.
{
  const { pack, none } = Own.table(engine), { style, ...rest } = JSON.parse(Own.save(Own.from(engine, "itachi", "A"))), text = (version, style) => JSON.stringify({ ...rest, version, style });
  const four = Own.read(engine, text(4, { white: "#ffe8d8" })), five = Own.read(engine, text(5, { white: "#ffe8d8" }));
  need(JSON.stringify(four.style) === JSON.stringify({ ...pack, white: "#ffe8d8" }), "a file of version 4 is another eye");
  need(JSON.stringify(five.style) === JSON.stringify({ ...none, white: "#ffe8d8" }) && none.white !== pack.white, "a number that a file of today leaves out is that of the pack");
}
// Its words are those of a drawing.
const itachi = Own.from(engine, "itachi", "A");
need(itachi.kind === "mangekyo" && itachi.white === true && itachi.tags.join() === "bleeds", "the shelf says something else of itachi");
need(Own.pattern(engine, itachi, "a").includes(`    kind="mangekyo",\n    tags=["bleeds"],\n    shapes`), "the pattern has other words");
need(Own.pattern(engine, eye, "a").includes(`    kind="rinnegan",\n    white=False,\n    shapes`), "the pattern has other words");

refused({ level: "Highest" }, "noLevel");
refused({ version: 6 }, "otherVersion");
refused({ kind: "highest" }, "noKind");
refused({ white: 1 }, "whiteForm");
refused({ tags: ["sings"] }, "noTag");
refused({ tags: "bleeds" }, "noList", "listTags");
console.log(faults ? `${faults} faults` : "eyes of version 0 to 4 are read as the eyes that they were");
process.exit(faults ? 1 : 0);
