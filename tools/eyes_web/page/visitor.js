// The controls for the file of a pack: opening one, and saving the eyes that were made here as one. What is in a file comes
// from anybody. It is read by the engine alone, and its texts go into the page as text, never as HTML.
//
// The file that is open is `visitor` in page.js: what PackFile.read() says of it, and { bytes, called, home, went, tab }.
// `changed` has the eyes that were changed, each an eye of own.js, by their places. The bytes stay as they were opened, so
// every change can be undone; `now` are the bytes with the changes. `fault` says why these cannot be written, `dirty` which
// eyes are others since then, and `unsaved` that nobody has saved them.
"use strict";

const Visitor = (() => {
  let turn = 0;  // Of the files that were opened: only the last one counts.

  // Fills the panel below the packs. `lines` are words; `code` is where something is wrong, and `credits` a text.
  function tell({ title = "", refused = "", lines = [], code = "", credits = "" }) {
    get("visitor").hidden = false;
    get("visitor-title").hidden = !title;
    write(get("visitor-title"), title || (() => ""));
    write(get("visitor-wrong"), refused || (() => ""));
    get("visitor-lines").replaceChildren(...lines.map((words) => {
      const line = document.createElement("span");
      write(line, words);
      return line;
    }));
    get("visitor-cost").hidden = !title;
    get("visitor-place").hidden = !code;
    get("visitor-place").querySelector("code").textContent = code;
    get("visitor-changed").hidden = true;
    get("visitor-credits").hidden = !credits;
    get("visitor-credits").querySelector("pre").textContent = credits;
  }
  const percent = (value) => ["percent", { n: Math.round(value * 100) }];

  async function openFile(file) {
    if (!file) return;
    const mine = ++turn;
    const refuse = (reason, code) => tell({ refused: ["packRefused", { reason }], code });
    if (fileOpen()?.unsaved) return refuse(["packUnsaved"]);
    if (file.size > PackFile.Largest) return refuse(["packTooLarge", { most: PackFile.Largest / 2 ** 20 }]);
    let bytes;
    try { bytes = new Uint8Array(await file.arrayBuffer()); } catch { return mine === turn && refuse(["packUnread"]); }
    let its = await load(pack), found = PackFile.read(its, bytes);
    if (mine !== turn) return;
    if (found.fault) return refuse(PackFile.why(found.fault), PackFile.where(found.fault));

    // It is shown in the pack that knows its eyes best. The engine takes the size of the iris from the file.
    const before = pack, home = PackFile.home(NAMES, pack, found);
    if (home !== before) its = await load(home), found = PackFile.read(its, bytes);
    if (mine !== turn) return;
    if (found.style) return refuse(["packStyle", { reason: [found.style] }]);
    show({ ...found, again: !!its._file_again(), bytes, now: bytes, called: file.name, home, went: home !== before, changed: new Map() });
  }

  // Its tab stands behind those of the packs, and there is one: another file takes the place of the last.
  let tab = null, opened = null;
  const fileOpen = () => tab && opened;
  const nameAt = ({ eyes, changed }, place) => nameInFile({ ...eyes[place], ...changed.has(place) && { name: changed.get(place).name || eyes[place].id } });
  const title = (file) => file.title ? () => file.title : "packNoTitle";
  function describe(file) {
    const { author, licence, credits, home, went, eyes } = file;
    tell({
      title: title(file),
      lines: [...went ? [() => word("packWent", { pack: packName(home) })] : [],
              () => word(file.effects === null ? "packFromOld" : "packFrom", { pack: packName(home) }),
              ...file.changes === null ? ["packQuiet"] : [],
              ...author ? [["packAuthor", { author }]] : [], ...licence ? [["packLicence", { licence }]] : [],
              ["packEyes", { n: eyes.length }]],
      credits,
    });
    describeChanges(file);
  }
  function describeChanges(file) {
    const { changed, fault, again } = file, names = [...changed.keys()].sort((a, b) => a - b);
    get("visitor-changed").hidden = !changed.size;
    get("visitor-newer").hidden = again;
    write(get("visitor-changes"), () => word("packChanged", { eyes: names.map((place) => nameAt(file, place)).join(word("between")) }));
    write(get("visitor-wrong"), fault ? ["packNotSaved", { reason: PackFile.why(fault) }] : () => "");
    get("visitor-place").hidden = !fault;
    get("visitor-place").querySelector("code").textContent = fault ? PackFile.where(fault) : "";
  }

  // An eye of the file is another one now. The file is written again when the editor is left, and not at every step.
  function touch() {
    (visitor.dirty ??= new Set()).add(shown.place);
    visitor.unsaved = visitor.changed.size > 0;
    counted = null, counter.stop();
    describeChanges(visitor);
  }
  function settle() {
    if (!visitor?.dirty) return;
    const { file, bytes } = visitor.changed.size ? PackFile.change(engine, visitor, visitor.changed, {}, CREDITS) : { file: {}, bytes: visitor.bytes };
    visitor.fault = file.fault;
    describeChanges(visitor);
    get("visitor-cost").hidden = !bytes;
    if (!bytes) return;
    // Another eye has another sheet, and so have its two neighbours, which turn into it. What was counted of the others is
    // still true.
    const { length } = visitor.eyes;
    for (const place of visitor.dirty) for (const way of [-1, 0, 1]) visitor.sheets?.delete((place + way + length) % length);
    visitor.dirty = null;
    visitor.now = bytes;
    if (shown) follow(shown);
  }
  function show(file) {
    opened = file;
    if (!tab) (tab = button(get("packs"), "", () => {})).id = "visitor-tab";
    write(tab, title(file));
    tab.onclick = () => {
      file.went = false;  // Now it is where the visitor goes.
      if (visitor !== file) open(file.home, "", file);
      describe(file);
    };
    file.tab = tab;
    describe(file);
    return open(file.home, "", file);
  }

  // The cost sheet of the file. Nobody should have to put it on a watch to learn that it stutters there. The eye on the
  // screen is counted first, then the others. `file.sheets` keeps what was counted while the visitor looks at a pack.
  const counter = Counting.counter((sheet) => {
    if (sheet.place === undefined) return counter.stop(), console.error(sheet.failed), write(get("visitor-verdict"), "noSheet");
    visitor.sheets.set(sheet.place, sheet), tellCost(visitor);
  });
  let counted = null;  // The file whose eyes the counter has.
  const finished = ({ failed, part }) => failed || part === 1;
  function follow({ place }) {
    if (!visitor) return counted = null, counter.stop();
    if (counted === visitor) return counter.next(place);
    counted = visitor;
    const file = visitor;
    file.sheets ??= new Map();
    tellCost(file);
    const left = file.eyes.map((_, i) => i).filter((i) => !finished(file.sheets.get(i) ?? {}));
    const places = [...left.filter((i) => i === place), ...left.filter((i) => i !== place)];
    if (places.length) counter.start(file.home, { bytes: file.now, places }).then((there) => {
      if (!there && counted === file) write(get("visitor-verdict"), "noSheet");
    });
  }
  function tellCost(file) {
    const { eyes, sheets } = file;
    const all = [...sheets].sort(([a], [b]) => a - b), done = all.filter(([, sheet]) => finished(sheet)).length;
    const good = all.filter(([, { counts }]) => counts), heavy = good.filter(([, { beyond }]) => beyond.length);
    const failed = all.filter(([, sheet]) => sheet.failed);
    const names = (some) => some.map(([place]) => nameAt(file, place)).join(word("between"));
    const at30 = file.at_30 || file.at_30 === 0 && file.changed.size;  // Saved with another eye it says so: file_save().
    const verdict = () => heavy.length ? word(at30 ? "eyesAt30" : "eyesHeavier", { eyes: names(heavy) }) :
      word(done < eyes.length ? "notHeavierYet" : "notHeavier");
    get("visitor-verdict").className = heavy.length ? "heavy" : "";
    write(get("visitor-verdict"), !good.length ? done < eyes.length ? "counting" : () => "" :
      done < eyes.length ? () => word("eyesCounted", { verdict: verdict(), done, all: eyes.length }) : verdict);
    write(get("visitor-uncounted"), failed.length ? () => word("eyesNotCounted", { eyes: names(failed) }) : () => "");
    get("visitor-sheet").parentElement.hidden = !good.length;
    get("visitor-sheet").replaceChildren(...good.length ? Counting.rows(Counting.together(good.map(([, sheet]) => sheet))) : []);
  }

  get("open-pack").addEventListener("click", () => get("pack-file").click());
  get("pack-file").addEventListener("change", (event) => {
    const [file] = event.target.files;
    event.target.value = "";
    openFile(file);
  });
  let sure = 0;
  get("visitor-close").addEventListener("click", () => {
    if (visitor?.unsaved && !get("visitor-changed").hidden && Date.now() - sure > 3000) {
      sure = Date.now(), write(get("visitor-close"), "closeSure");
      return setTimeout(() => write(get("visitor-close"), "close"), 3000);
    }
    sure = 0, write(get("visitor-close"), "close");
    ++turn, get("visitor").hidden = true;
    if (!visitor) return;
    if (get("visitor-wrong").textContent) return describe(visitor);  // Another file was refused, and this one is still there.
    tab.remove(), tab = opened = null;
    open(pack);
  });
  const files = (event) => event.dataTransfer?.types?.includes("Files");
  window.addEventListener("dragover", (event) => { if (files(event)) event.preventDefault(); });
  window.addEventListener("drop", (event) => {
    if (!files(event)) return;
    event.preventDefault(), openFile(event.dataTransfer.files[0]);
  });

  window.addEventListener("beforeunload", (event) => { if (fileOpen()?.unsaved) event.preventDefault(); });

  // ------------------------------- Saving: the eyes that were made here, or the file with its changes -------------------

  const chosen = () => get("save-all").checked ? made : [shown.own];

  function offer() {
    const eyes = chosen(), credits = visitor ? PackFile.textsOf(visitor, visitor.changed, {}, CREDITS).credits :
      PackFile.credits(CREDITS.drawings, eyes).join("\n");
    get("save-wrong").textContent = "", get("save-place").hidden = true;
    write(get("save-shown"), visitor ? ["packOfFile", { n: visitor.eyes.length }] : () => word("packAsShown", { pack: packName(pack) }));
    get("save-credits").hidden = !credits;
    write(get("save-credits").firstElementChild, visitor ? "creditsKept" : "creditsWritten");
    get("save-credits").querySelector("pre").textContent = credits;
  }
  const Texts = { title: "save-title", author: "save-author", licence: "save-licence" };
  for (const button of ["save-pack", "visitor-save"]) get(button).addEventListener("click", () => {
    // The texts of a file stand there to be kept, and are not left for the eyes of the visitor.
    if (visitor || get("saving").of) for (const text in Texts) get(Texts[text]).value = visitor?.[text] ?? "";
    get("saving").of = visitor;
    get("save-all").parentElement.hidden = !!visitor || made.length < 2;
    if (made.length < 2) get("save-all").checked = false;
    write(get("save-all-text"), () => word("allMyEyes", { n: made.length }));
    offer();
    get("saving").showModal();
  });
  get("save-all").addEventListener("change", offer);
  get("saving-done").addEventListener("click", () => get("saving").close());
  get("save-file").addEventListener("click", async () => {
    const eyes = visitor ? [...visitor.changed.values()] : chosen(), refuse = (words) => write(get("save-wrong"), words);
    offer();
    if (!visitor && !await meetAll(eyes)) return refuse("manyPowers");
    for (const eye of eyes) {
      const reason = Own.wrong(engine, eye);
      if (reason) return refuse(["packEyeWrong", { eye: eye.name || word("noName"), reason: [reason] }]);
    }
    const [title, author, licence] = Object.values(Texts).map((id) => get(id).value);
    const { file, bytes } = visitor ? PackFile.change(engine, visitor, visitor.changed, { title, author, licence }, CREDITS) :
      PackFile.write(engine, eyes, { title, author, licence, noName: word("noName") }, eyes.indexOf(shown.own), CREDITS);
    if (!file.fault) {
      if (visitor) visitor.unsaved = false;
      const name = visitor ? visitor.called : `${Own.fileName({ name: title || eyes[0].name, shapes: eyes[0].shapes })}.bin`;
      return download(name, bytes, "application/octet-stream");
    }
    refuse(["packNotSaved", { reason: PackFile.why(file.fault) }]);
    const code = PackFile.where(file.fault);
    get("save-place").hidden = !code;
    get("save-place").querySelector("code").textContent = code;
  });

  return { follow, touch, settle };
})();
