// Writes the firmware of a pack to a watch, as `idf.py flash` does: four separate files, each to its place, and nothing
// is erased but what they cover. tools/make_site.py has looked that none of them reaches into anything that the watch
// has saved.
import { ESPLoader, Transport } from "./esptool-js/bundle.js";

// The USB port of the chip itself. An older firmware had the apps Talk and Monitor: while one of them is open, the watch
// is another device, and not in the list.
const Watch = { usbVendorId: 0x303a, usbProductId: 0x1001 };

const NotFound = `If the watch still has an older firmware, leave its apps Talk and Monitor first: they use the USB
  port themselves. If it is still not in the list, hold its power button for about 2 seconds until the green LED
  lights, let go, and try again. When that was needed, press the power button once after the installation: the watch
  may not start by itself.`;

const element = id => document.getElementById(id);
const log = line => { element("log").textContent += line + "\n"; };

// What went wrong, in words for the page. The cause goes to the log.
class Trouble extends Error {
  constructor(says, cause) {
    super(says, { cause });
  }
}

function say(text, kind = "") {
  text = text.replace(/\s+/g, " ");
  if (element("status").textContent !== text) element("status").textContent = text;  // A screen reader says each change.
  element("status").className = kind;
}

async function fetchFile(part) {
  const answer = await fetch(part.file);
  if (!answer.ok) throw new Trouble("The firmware could not be loaded. Reload the page and try again.", part.file);
  const data = new Uint8Array(await answer.arrayBuffer());
  const sum = new Uint8Array(await crypto.subtle.digest("SHA-256", data));
  const hex = [...sum].map(byte => byte.toString(16).padStart(2, "0")).join("");
  if (hex !== part.sha256) {
    throw new Trouble("The firmware is not the one that this page knows. Reload the page and try again.", part.file);
  }
  return { data, address: part.offset };
}

async function choosePort() {
  try {
    return await navigator.serial.requestPort({ filters: [Watch] });
  } catch (error) {
    throw new Trouble(`No watch was chosen. ${NotFound}`, error);
  }
}

async function connect(loader) {
  try {
    await loader.main();
  } catch (error) {
    // The browser does not open a port that another program has.
    const busy = ["NetworkError", "InvalidStateError"].includes(error?.name);
    throw new Trouble(busy ? "The port of the watch is busy. Close other programs and tabs that use it, and try again."
                           : `The watch does not answer. ${NotFound}`, error);
  }
}

async function install(pack) {
  const port = await choosePort();
  say("Loading the firmware …");
  const files = await Promise.all(pack.parts.map(fetchFile));  // All of it, before anything on the watch changes.

  say("Connecting to the watch …");
  const terminal = { clean() {}, write(text) { element("log").textContent += text; }, writeLine: log };
  const transport = new Transport(port);
  const loader = new ESPLoader({ transport, baudrate: 115200, romBaudrate: 115200, terminal });
  try {
    await connect(loader);
    const size = await loader.detectFlashSize();
    if (loader.chip.CHIP_NAME !== "ESP32-S3" || size !== "16MB") {
      await loader.after("hard_reset");
      throw new Trouble(`This is not an M5Stack StopWatch: it has the chip ${loader.chip.CHIP_NAME} and ${size ?? "an unknown size"} of flash.
        Nothing was changed.`);
    }

    const all = files.reduce((sum, file) => sum + file.data.length, 0);
    const before = files.map((_, i) => files.slice(0, i).reduce((sum, file) => sum + file.data.length, 0));
    element("progress").hidden = false;
    try {
      await loader.writeFlash({
        fileArray: files,
        eraseAll: false,  // What the watch has saved stays.
        flashSize: "keep",
        flashMode: "keep",
        flashFreq: "keep",
        compress: true,
        reportProgress(i, written, total) {
          const part = (before[i] + files[i].data.length * written / total) / all;
          element("progress").value = part;
          say(`Writing: ${Math.floor(100 * part)} %. Leave the watch connected.`);
        },
      });
    } catch (error) {
      throw new Trouble(`The writing stopped, and the watch may not start now. Nothing is broken for good: hold its power
        button for about 2 seconds until the green LED lights, let go, and install again.`, error);
    }
    await loader.after("hard_reset");
  } finally {
    await transport.disconnect().catch(error => log(`disconnect: ${error}`));
  }
}

function show(packs) {
  for (const pack of packs) {
    const card = document.createElement("label");
    card.className = "pack";
    card.append(Object.assign(document.createElement("input"), { type: "radio", name: "pack", value: pack.pack }),
                Object.assign(new Image(), { src: pack.picture, alt: pack.alt }),
                Object.assign(document.createElement("b"), { textContent: pack.title }), pack.text);
    element("packs").append(card);
  }
  document.querySelector(".pack input").checked = true;
}

async function start() {
  const answer = await fetch("packs.json", { cache: "no-cache" });
  const { packs } = await answer.json();
  show(packs);
  if (!("serial" in navigator)) {
    say(window.isSecureContext ? "This browser cannot reach the watch. Please open the page in Chrome or Edge on a computer."
                               : "The browser allows this only on a page that is opened with https.", "bad");
    return;
  }

  let busy = false;
  const button = element("install");
  const allow = () => { button.disabled = busy || !element("sure").checked; };
  element("sure").addEventListener("change", allow);
  allow();  // The browser may remember the tick from an earlier visit.
  window.addEventListener("beforeunload", event => { if (busy) event.preventDefault(); });
  button.addEventListener("click", async () => {
    const pack = packs.find(({ pack }) => pack === document.querySelector(".pack input:checked").value);
    busy = true;
    allow();
    element("packs").disabled = true;
    element("log").textContent = "";
    element("progress").value = 0;
    say("Choose the watch in the list of the browser.");
    try {
      await install(pack);
      say(`Done. The watch starts in its launcher: open Sharingan there. If the screen stays dark, press the power button
        once.`, "good");
    } catch (error) {
      log(String(error.cause ?? error));
      say(error instanceof Trouble ? error.message : "Something went wrong. The log below says what.", "bad");
    } finally {
      busy = false;
      allow();
      element("packs").disabled = false;
      element("progress").hidden = true;
    }
  });
}

start().catch(error => {
  log(String(error));
  say("The page could not be loaded. Reload it and try again.", "bad");
});
