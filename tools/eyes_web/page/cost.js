// The cost sheet, counted beside the page in a worker: for the eye in the editor, and for the eyes in the file of a
// visitor. One eye is half a minute of work, and the first words come after a second or two.
"use strict";

const Counting = (() => {
  // This is the whole worker. It is made of the text of its parts, as a page from the disk may not load one from a file.
  // It gets { own }, an eye of the editor, with the bytes of its character, `like`, or those of the file if it is one of a file; or { bytes, places }: a file,
  // and which of its eyes to count in which order.
  // { next } puts one of these before the others. For every scene it says { place, part, beyond, counts }, and for an eye
  // that cannot be counted { place, failed }.
  function work(make, Own) {
    let left = [];
    async function begin({ own, bytes, like }) {
      const engine = await make();
      if (bytes) {
        engine.HEAPU8.set(bytes, engine._file_room(bytes.length));
        engine._file_open(bytes.length), engine._file_show();
      }
      if (!own) return [engine];
      if (like) Own.take(engine, own.character, like);
      Own.give(engine, own), engine._own_place();
      Own.give(engine, own);
      return [engine, engine._own_place()];
    }
    async function count(engine, at, place) {
      const scenes = engine._cost_begin(at);
      const seconds = Array.from({ length: scenes }, (_, i) => engine._cost_seconds(i));
      const all = seconds.reduce((sum, one) => sum + one, 0);
      let done = 0;
      for (let i = 0; i < scenes; ++i) {
        try { engine._cost_play(i); } catch (error) {
          if (error?.name !== "ExitStatus") throw error;  // The scene went by without what it is about: ../cost.cpp.
        }
        done += seconds[i];
        postMessage({ place, part: done / all, ...JSON.parse(engine.UTF8ToString(engine._cost_sheet())) });
        await new Promise((go) => setTimeout(go));  // A message may have come.
      }
    }
    async function start(job) {
      let ready = null;
      left = job.places ?? [0];
      while (left.length) {
        const place = left.shift();
        try {
          ready ??= await begin(job);
          await count(ready[0], ready[1] ?? place, place);
        } catch (error) {
          ready = null;  // A scene that breaks off leaves an engine that is of no use any more.
          postMessage({ place, failed: String(error) });
        }
      }
    }
    onmessage = ({ data }) => {
      if (!("next" in data)) start(data);
      else if (left.includes(data.next)) left = [data.next, ...left.filter((place) => place !== data.next)];
    };
  }

  // A place for one worker at a time. `tell` hears what it says.
  function counter(tell) {
    let worker = null, run = 0;
    function stop() {
      ++run;
      worker?.terminate();
      worker = null;
    }
    // Returns false if there is no module that counts. The worker of an older call says nothing any more.
    async function start(pack, job) {
      stop();
      const mine = run;
      let make;
      try { make = await script(`cost_${pack}`); } catch { return mine !== run; }
      if (mine !== run) return true;
      const text = `"use strict"; var _scriptName = ""; (${work})(${make}, (${makeOwn})());`;
      const address = URL.createObjectURL(new Blob([text], { type: "text/javascript" }));
      worker = new Worker(address);
      URL.revokeObjectURL(address);
      worker.onmessage = ({ data }) => mine === run && tell(data);
      worker.onerror = (event) => mine === run && tell({ failed: event.message });
      worker.postMessage(job);
      return true;
    }
    return { start, stop, next: (place) => worker?.postMessage({ next: place }) };
  }

  // The lines of a sheet, each with a bar: its mark is at the largest measured picture that is alike.
  const rows = (counts) => counts.map(({ name, value, share }) => {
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
  // The three that are nearest to the measured watch, or furthest beyond it.
  const most = (counts) => [...counts].sort((a, b) => b.share - a.share).slice(0, 3);

  // The sheet of several eyes: of each count the largest.
  const together = (sheets) => sheets[0].counts.map(({ name }, i) => ({
    name, value: Math.max(...sheets.map(({ counts }) => counts[i].value)), share: Math.max(...sheets.map(({ counts }) => counts[i].share)),
  }));

  return { counter, rows, most, together };
})();

// That of the eye in the editor.
const Cost = (() => {
  const counter = Counting.counter(tell);
  let timer = 0, heavy = false;

  function stop() {
    clearTimeout(timer);
    counter.stop();
  }
  // An eye that is still being changed is not worth a sheet.
  function ask() {
    stop();
    heavy = false;
    get("cost").classList.add("old");
    write(get("verdict"), "counting");
    timer = setTimeout(async () => {
      const { own } = shown, from = !visitor && own.character && await load(own.character.pack).catch(() => null);
      const like = from ? Own.packed(from, own.character) : null;
      if (own === shown?.own && !await counter.start(pack, { own: JSON.parse(JSON.stringify(own)), bytes: visitor?.bytes, like })) write(get("verdict"), "noSheet");
    }, 900);
  }
  function tell({ failed, part, beyond, counts }) {
    if (failed) return console.error(failed), write(get("verdict"), "notCounted");
    get("cost").classList.remove("old");
    if (beyond.length && !heavy) heavy = true, Editor.retell();  // The pack of this eye says so, too.
    const verdict = [beyond.length ? "heavier" : part < 1 ? "notHeavierYet" : "notHeavier"];
    write(get("verdict"), part < 1 ? ["counted", { verdict, part: ["percent", { n: Math.round(part * 100) }] }] : verdict);
    get("verdict").className = beyond.length ? "heavy" : "";
    get("cost").replaceChildren(...Counting.rows(Counting.most(counts)));
    get("sheet").replaceChildren(...Counting.rows(counts));
  }
  return { ask, stop, heavy: () => heavy };
})();
