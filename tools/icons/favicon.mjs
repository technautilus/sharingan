// Makes the icon of the living page: the iris of the eye `example`, which is an invention of this project, as the engine
// draws it at rest. It needs a page that has been built with the pack example, and nothing else.
//
//   node tools/icons/favicon.mjs build/eyes_web/page tools/eyes_web/page/favicon.ico
import { writeFileSync } from "node:fs";
import { createRequire } from "node:module";
import { join, resolve } from "node:path";
import { crc32, deflateSync } from "node:zlib";

const [page, to] = process.argv.slice(2), Sizes = [16, 32, 48];
const engine = await createRequire(import.meta.url)(join(resolve(page), "pack_example.js"))();
const wide = engine._eye_size(), iris = wide * engine._eye_iris();
const place = Array.from({ length: engine._eye_count() }, (_, i) => engine.UTF8ToString(engine._eye_name(i))).indexOf("example");
const at = engine._eye_still(place), picture = engine.HEAPU8.slice(at, at + wide * wide * 4);

// Every pixel is the mean of what lies under it. Outside the iris it is clear.
function pixels(size) {
  const Fine = 16, all = Buffer.alloc(size * size * 4), step = iris / size, from = (wide - iris) / 2;
  for (let y = 0; y < size; ++y) for (let x = 0; x < size; ++x) {
    const sum = [0, 0, 0];
    let inside = 0;
    for (let i = 0; i < Fine * Fine; ++i) {
      const px = from + (x + (i % Fine + 0.5) / Fine) * step, py = from + (y + (Math.floor(i / Fine) + 0.5) / Fine) * step;
      if (Math.hypot(px - wide / 2, py - wide / 2) > iris / 2) continue;
      ++inside;
      for (let c = 0; c < 3; ++c) sum[c] += picture[(Math.floor(py) * wide + Math.floor(px)) * 4 + c];
    }
    if (inside) all.set([...sum.map((one) => Math.round(one / inside)), Math.round(inside / Fine ** 2 * 255)], (y * size + x) * 4);
  }
  return all;
}
function png(size) {
  const chunk = (name, data) => {
    const body = Buffer.concat([Buffer.from(name), data]), whole = Buffer.alloc(body.length + 8);
    whole.writeUInt32BE(data.length), body.copy(whole, 4), whole.writeUInt32BE(crc32(body), body.length + 4);
    return whole;
  };
  const head = Buffer.alloc(13), all = pixels(size);
  head.writeUInt32BE(size, 0), head.writeUInt32BE(size, 4), head.set([8, 6], 8);
  const rows = Array.from({ length: size }, (_, y) => Buffer.concat([Buffer.from([0]), all.subarray(y * size * 4, (y + 1) * size * 4)]));
  return Buffer.concat([Buffer.from("\x89PNG\r\n\x1a\n", "latin1"), chunk("IHDR", head), chunk("IDAT", deflateSync(Buffer.concat(rows), { level: 9 })), chunk("IEND", Buffer.alloc(0))]);
}

const pictures = Sizes.map(png), head = Buffer.alloc(6 + 16 * Sizes.length);
head.writeUInt16LE(1, 2), head.writeUInt16LE(Sizes.length, 4);
Sizes.reduce((offset, size, i) => {
  const line = 6 + 16 * i;
  head.set([size, size], line), head.writeUInt16LE(1, line + 4), head.writeUInt16LE(32, line + 6);
  head.writeUInt32LE(pictures[i].length, line + 8), head.writeUInt32LE(offset, line + 12);
  return offset + pictures[i].length;
}, head.length);
writeFileSync(to, Buffer.concat([head, ...pictures]));
