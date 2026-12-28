// node test_ramp.js definition.json calibration cases.json: the page's ramp for each case, as JSON (compared in test_explain.py)
"use strict";
const fs = require("fs"), Calc = require("./web/calc.js");
const [def, cal, cases] = process.argv.slice(2);
const T = Object.fromEntries(JSON.parse(fs.readFileSync(def)).items.map((i) => [i.title, i])), buf = new Uint8Array(fs.readFileSync(cal));
console.log(JSON.stringify(JSON.parse(fs.readFileSync(cases)).map((c) => Calc.ramp(buf, (n) => T[n], c).map((p) => p[1]))));
