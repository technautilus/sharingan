// The controls for the file of a pack: opening one, and saving the eyes that were made here as one. What is in a file comes
// from anybody. It is read by the engine alone, and its texts go into the page as text, never as HTML.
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
    get("visitor-credits").hidden = !credits;
    get("visitor-credits").querySelector("pre").textContent = credits;
  }
  const percent = (value) => ["percent", { n: Math.round(value * 100) }];

  async function openFile(file) {
    if (!file) return;
    const mine = ++turn;
    const refuse = (reason, code) => tell({ refused: ["packRefused", { reason }], code });
    if (file.size > PackFile.Largest) return refuse(["packTooLarge", { most: PackFile.Largest / 2 ** 20 }]);
    let bytes;
    try { bytes = new Uint8Array(await file.arrayBuffer()); } catch { return mine === turn && refuse(["packUnread"]); }
    let its = await load(pack), found = PackFile.read(its, bytes);
    if (mine !== turn) return;
    if (found.fault) return refuse(PackFile.why(found.fault), PackFile.where(found.fault));

    // It is shown in a pack whose iris has the same size: the pictures of the powers are made for one size.
    const before = pack, home = PackFile.home(NAMES, pack, found);
    if (!home) return refuse(["packNoIris", { size: percent(found.iris) }]);
    if (home !== before) its = await load(home), found = PackFile.read(its, bytes);
    if (mine !== turn) return;
    if (found.style) return refuse(["packStyle", { reason: [found.style] }]);
    show({ ...found, bytes, home, went: home !== before });
  }

  // Its tab stands behind those of the packs, and there is one: another file takes the place of the last.
  let tab = null;
  const title = (file) => file.title ? () => file.title : "packNoTitle";
  function describe(file) {
    const { author, licence, credits, home, went, eyes } = file;
    tell({
      title: title(file),
      lines: [...went ? [() => word("packWent", { pack: packName(home) })] : [],
              () => word("packFrom", { pack: packName(home) }),
              ...author ? [["packAuthor", { author }]] : [], ...licence ? [["packLicence", { licence }]] : [],
              ["packEyes", { n: eyes.length }]],
      credits,
    });
  }
  function show(file) {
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
    if (places.length) counter.start(file.home, { bytes: file.bytes, places }).then((there) => {
      if (!there && counted === file) write(get("visitor-verdict"), "noSheet");
    });
  }
  function tellCost({ eyes, sheets }) {
    const all = [...sheets].sort(([a], [b]) => a - b), done = all.filter(([, sheet]) => finished(sheet)).length;
    const good = all.filter(([, { counts }]) => counts), heavy = good.filter(([, { beyond }]) => beyond.length);
    const failed = all.filter(([, sheet]) => sheet.failed);
    const names = (some) => some.map(([place]) => nameInFile(eyes[place])).join(word("between"));
    const verdict = () => heavy.length ? word("eyesHeavier", { eyes: names(heavy) }) :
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
  get("visitor-close").addEventListener("click", () => {
    ++turn, get("visitor").hidden = true;
    if (!visitor) return;
    if (get("visitor-wrong").textContent) return describe(visitor);  // Another file was refused, and this one is still there.
    tab.remove(), tab = null;
    open(pack);
  });
  const files = (event) => event.dataTransfer?.types?.includes("Files");
  window.addEventListener("dragover", (event) => { if (files(event)) event.preventDefault(); });
  window.addEventListener("drop", (event) => {
    if (!files(event)) return;
    event.preventDefault(), openFile(event.dataTransfer.files[0]);
  });

  // ------------------------------------------------- The eyes that were made here ---------------------------------------

  const chosen = () => get("save-all").checked ? made : [shown.own];

  function offer() {
    const eyes = chosen(), credits = PackFile.credits(CREDITS.drawings, eyes);
    get("save-wrong").textContent = "", get("save-place").hidden = true;
    write(get("save-shown"), () => word("packAsShown", { pack: packName(pack) }));
    get("save-credits").hidden = !credits.length;
    get("save-credits").querySelector("pre").textContent = credits.join("\n");
  }
  get("save-pack").addEventListener("click", () => {
    get("save-all").parentElement.hidden = made.length < 2;
    if (made.length < 2) get("save-all").checked = false;
    write(get("save-all-text"), () => word("allMyEyes", { n: made.length }));
    offer();
    get("saving").showModal();
  });
  get("save-all").addEventListener("change", offer);
  get("saving-done").addEventListener("click", () => get("saving").close());
  get("save-file").addEventListener("click", () => {
    const eyes = chosen(), refuse = (words) => write(get("save-wrong"), words);
    offer();
    for (const eye of eyes) {
      const reason = Own.wrong(engine, eye);
      if (reason) return refuse(["packEyeWrong", { eye: eye.name || word("noName"), reason: [reason] }]);
    }
    const [title, author, licence] = ["save-title", "save-author", "save-licence"].map((id) => get(id).value);
    const { file, bytes } = PackFile.write(engine, eyes, { title, author, licence, noName: word("noName") }, eyes.indexOf(shown.own), CREDITS);
    if (!file.fault) return download(`${Own.fileName({ name: title || eyes[0].name, shapes: eyes[0].shapes })}.bin`, bytes, "application/octet-stream");
    refuse(["packNotSaved", { reason: PackFile.why(file.fault) }]);
    const code = PackFile.where(file.fault);
    get("save-place").hidden = !code;
    get("save-place").querySelector("code").textContent = code;
  });

  return { follow };
})();
