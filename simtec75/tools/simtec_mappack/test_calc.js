// Run by test_explain.py: node test_calc.js <definition.json> <stock.dr> <expected.json>
"use strict";
const fs = require("fs"), assert = require("assert"), C = require("./web/calc.js");
const def = JSON.parse(fs.readFileSync(process.argv[2])), stock = fs.readFileSync(process.argv[3]);
const T = Object.fromEntries(def.items.map((i) => [i.title, i]));

// raw values of every item and axis are the same as the Python reader's
const want = JSON.parse(fs.readFileSync(process.argv[4]));
for (const it of def.items) {
  assert.deepStrictEqual(C.readRaw(stock, it.addr, it.dtype, it.rows * it.cols), want[it.id][0], it.title);
  [it.row_axis, it.col_axis].forEach((ax, i) => ax && assert.deepStrictEqual(C.readRaw(stock, ax.addr, ax.dtype, ax.n), want[it.id][1 + i], it.title));
}

const t = (x, y, v, o) => ({ col: { x }, row: { x: y }, v, ...o });
// interpolation, holding the last value outside, repeated breakpoints, steps
const m = t([0, 10], [0, 100], [[0, 10], [100, 110]]);
assert.strictEqual(C.at(m, 5, 50), 55);
assert.strictEqual(C.at(m, -5, 0), 0);
assert.strictEqual(C.at(m, 99, 999), 110);
const gears = t([0, 0, 0, 1, 2], [0], [[7, 7, 7, 1, 2]]);
assert.strictEqual(C.at(gears, 0, 0), 7);
assert.strictEqual(C.at(gears, 1, 0), 1);
const stage = t([90, 100, 105], [0], [[0, 1, 2]], { step: true });
assert.strictEqual(C.at(stage, 104.9, 0), 1);
assert.strictEqual(C.at(stage, 105, 0), 2);
assert.deepStrictEqual(C.line(m, "col", 50), [[0, 50], [10, 60]]);
assert.deepStrictEqual(C.line(m, "row", 0), [[0, 0], [100, 100]]);

// what a setting does counts, not the cells: another axis with the same line is the same
assert.strictEqual(C.compare(t([0, 10], [0], [[0, 10]]), t([0, 5, 10], [0], [[0, 5, 10]])).kind, "same");
assert.strictEqual(C.compare(t([0, 10], [0], [[0, 10]]), t([0, 5, 10], [0], [[0, 6, 10]])).kind, "higher");
assert.strictEqual(C.compare(t([0, 10], [0], [[0, 10]]), t([0, 10], [0], [[1, 9]])).kind, "mixed");
// a fan that comes on at a lower temperature is "lower", although its stage is higher there
const fan = (a, b) => t([80, a, b], [0], [[0, 1, 2]]);
assert.strictEqual(C.compareOnset(fan(110, 112), fan(100, 105)).kind, "lower");

// pedal travel with this car's dead zones: stock ignores the first 6.2 % and the last 10.7 %
const adc = { rest: 200, floor: 768 };
assert.strictEqual(C.pedal(6, adc, 235, 707), 0);
assert.ok(C.pedal(7, adc, 235, 707) > 0);
assert.strictEqual(C.pedal(90, adc, 235, 707), 100);

// numbers as people write them
assert.strictEqual(C.fmt(300, "ms"), "0.3 s");
assert.strictEqual(C.fmt(20, "ms"), "20 ms");
assert.deepStrictEqual(C.pair(180, 90, "ms"), ["0.18 s", "0.09 s"]);
assert.strictEqual(C.fmt(35000, "km"), "35,000 km");
assert.strictEqual(C.fmt(-12, "%"), "−12 %");
assert.strictEqual(C.fmt(100, "rpm"), "100 rpm");
assert.strictEqual(C.fmt(0, "flag"), "off");
const [p, q] = C.pair(0.5401, 0.5402, "factor");
assert.notStrictEqual(p, q);
const a = T.c_antistall_filt_k;
assert.ok(Math.abs(C.table(stock, a, { as_time: 0.04 }).v[0][0] - 3.41) < 0.01);
console.log("calc.js ok");
