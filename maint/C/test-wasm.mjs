import assert from "node:assert/strict";
import { execFileSync, spawn } from "node:child_process";
import { createServer } from "node:http";
import { readFile } from "node:fs/promises";
import { join } from "node:path";
import { pathToFileURL } from "node:url";
import { Worker } from "node:worker_threads";

const [workspace, mode] = process.argv.slice(2);
const common = [
  "", "あ漢字🦋", "\u0000", "left\u0000right", "\ufeffstarts with BOM", "{",
  '{"const":9007199254740993}', '{"maximum":1.000000000000000000001}',
  '"90071992547409931234567890.00000000000000000001"', "[]", "true", "false",
];
const cases = [...common, ...Array.from({ length: 32 }, (_, i) => String(i) + "🦋\u0000abc")];
const expected = {};
const numbers = [0n, 1n, 2n ** 128n + 123n, 10n ** 150n + 9n];
for (const bits of [30n, 31n, 32n, 53n, 63n, 64n, 65n]) {
  for (const delta of [-1n, 0n, 1n]) numbers.push(2n ** bits + delta);
}
const decimals = numbers.map(String);
const native = JSON.parse(execFileSync("lake",
  ["env", "lean", "--run", "Oracle.lean", "numbers", JSON.stringify(decimals)],
  { cwd: workspace, encoding: "utf8" }));

// Run this exact function in Node, a module Worker and Chromium.
function typed(exports, decimals) {
  const f = name => exports["Fixture.Entry." + name];
  return decimals.map(text => {
    const n = BigInt(text);
    return [String(f("add")(n, n)), String(f("difference")(-n, n)), f("mix")("青葉\0", n, true, "🦋")];
  });
}

for (const kind of ["first", "other"]) {
  const ref = execFileSync("lake", ["env", "lean", "--run", "Oracle.lean", kind, JSON.stringify(cases)],
    { cwd: workspace, encoding: "utf8" });
  expected[kind] = JSON.parse(ref);
  const url = new URL("engine.mjs", pathToFileURL(join(workspace, kind) + "/"));
  const createEngine = (await import(url)).default;
  const one = await createEngine();
  const two = await createEngine();
  assert.ok(Object.isFrozen(one.exports));
  assert.equal(Object.getPrototypeOf(one.exports), null);
  if (kind === "first") {
    const roots = ["Fixture.Entry.listRoundtrip", "Fixture.Alternate.listRoundtrip", "Fixture.Extra.label"];
    const names = ["add", "difference", "mix", "constant", "bytes", "floats", "flag", "character", "signed", "fixed", "rounded"];
    assert.deepEqual(Object.keys(one.exports), [...roots, ...names.map(n => "Fixture.Entry." + n)]);
    const f = name => one.exports["Fixture.Entry." + name];
    assert.deepEqual(typed(one.exports, decimals), native);
    assert.equal(f("constant")(), 2n ** 64n - 1n);
    assert.equal(f("signed")(-(2n ** 63n)), -(2n ** 63n));
    assert.equal(f("flag")(false), true);
    assert.equal(f("character")("🦋"), "🦋");
    assert.equal(f("character")("\0"), "\0");
    assert.equal(f("rounded")(1.1), Math.fround(1.1));
    const fixed = [255, 65535, 4294967295, 2n ** 64n - 1n, -128, -32768, -2147483648, -(2n ** 63n), 4294967295];
    assert.equal(f("fixed")(...fixed), fixed.join(","));
    for (const [i, v] of [256, -1, 4294967296, 2n ** 64n, -129, 32768, 2147483648, 2n ** 63n, -1].entries()) {
      assert.throws(() => f("fixed")(...fixed.with(i, v)), RangeError);
    }
    const bytes = f("bytes")(Uint8Array.of(1, 2, 3).subarray(1), 255);
    assert.deepEqual(f("floats")(Float64Array.of(-0, NaN, Infinity), 1.125), Float64Array.of(-0, NaN, Infinity, 1.125));
    assert.deepEqual(f("floats")(new Float64Array(), 42), Float64Array.of(42));
    assert.throws(() => f("add")(1n), TypeError);
    assert.throws(() => f("constant")(1), TypeError);
    assert.throws(() => f("add")(1, 2n), TypeError);
    assert.throws(() => f("add")(-1n, 2n), RangeError);
    assert.throws(() => f("character")("ab"), TypeError);
    assert.throws(() => f("character")("\ud800"), TypeError);
    assert.throws(() => f("flag")(0), TypeError);
    assert.throws(() => f("bytes")([], 0), TypeError);
    assert.throws(() => f("bytes")(bytes, 1.1), TypeError);
    assert.equal(one.run, one.exports[roots[0]]);
    const identity = one.exports[roots[1]];
    const label = one.exports[roots[2]];
    for (const text of cases) {
      assert.equal(identity(text), text);
      assert.equal(label(text), "extra:" + text);
    }
    // Force growth beyond the initial 16 MiB and read the new memory view.
    const large = "🦋".repeat(2 ** 21);
    assert.equal(identity(large), large);
    assert.equal(label("ok"), "extra:ok");
    assert.deepEqual(bytes, Uint8Array.of(2, 3, 255));
    assert.deepEqual(typed(one.exports, decimals), native);
    console.log(native.length + " typed cases match native Lean");
  } else {
    assert.deepEqual(Object.keys(one.exports), ["checkDocument"]);
    assert.equal(one.run, one.exports.checkDocument);
  }
  for (const bad of [null, 3, {}, new String("boxed"), "\ud800", "\udc00"]) {
    assert.throws(() => one.run(bad), TypeError);
  }
  for (const engine of [one, two]) {
    for (let round = 0; round < 12; round++) {
      for (const [i, value] of cases.entries()) {
        assert.deepEqual(Buffer.from(engine.run(value)), Buffer.from(expected[kind][i]));
        assert.strictEqual(typeof engine.run(value), "string");
      }
    }
  }
  const source = [
    'import { parentPort } from "node:worker_threads";',
    "const engine = await (await import(" + JSON.stringify(url.href) + ")).default();",
    typed.toString(),
    "parentPort.postMessage({ texts: " + JSON.stringify(cases) + ".map(text => engine.run(text)),",
    "  values: " + (kind === "first" ? "typed(engine.exports," + JSON.stringify(decimals) + ")" : "null") + " });",
  ].join("\n");
  const worker = new Worker(new URL("data:text/javascript," + encodeURIComponent(source)));
  await new Promise((resolve, reject) => {
    worker.once("error", reject);
    worker.once("message", output => {
      try {
        assert.deepEqual(output.texts.map(v => Buffer.from(v)), expected[kind].map(v => Buffer.from(v)));
        if (kind === "first") assert.deepEqual(output.values, native);
        resolve();
      } catch (e) {
        reject(e);
      }
    });
    worker.once("exit", code => {
      if (code !== 0) reject(new Error("module worker exited with " + code));
    });
  });
  console.log(kind + ": " + cases.length + " native/Node/module-worker cases match byte for byte");
}

if (mode === "--browser") {
  const html = '<!doctype html><meta charset="utf-8"><script type="module" src="/test.mjs"></script>';
  const main = [
    'import create from "/first/engine.mjs";',
    'const worker = new Worker("/worker.mjs", {type: "module"});',
    'const report = payload => fetch("/result", {method: "POST", body: JSON.stringify(payload)});',
    'worker.onmessage = async ({ data }) => {',
    '  try {',
    '    const engine = await create();',
    '    if (engine.exports["Fixture.Entry.add"](2n, 3n) !== 5n) throw new Error("main thread mismatch");',
    '    report(data);',
    '  } catch (e) { report({error: String(e)}); }',
    '};',
    'worker.onerror = e => report({error: e.message});',
    "worker.postMessage(" + JSON.stringify(cases) + ");",
  ].join("\n");
  const worker = [
    'import create from "/first/engine.mjs";',
    typed.toString(),
    "const decimals = " + JSON.stringify(decimals) + ";",
    'let engine;',
    'self.onmessage = async ({ data }) => {',
    '  try {',
    '    const { run, exports } = await (engine ??= create());',
    '    const identity = exports["Fixture.Alternate.listRoundtrip"];',
    '    if (data.some(text => identity(text) !== text)) throw new Error("identity mismatch");',
    '    self.postMessage({ output: data.map(text => run(text)), values: typed(exports, decimals) });',
    '  } catch (error) {',
    '    self.postMessage({ error: String(error?.stack ?? error) });',
    '  }',
    '};',
  ].join("\n");
  let complete;
  const result = new Promise(resolve => { complete = resolve; });
  const server = createServer(async (req, res) => {
    try {
      if (req.method === "POST" && req.url === "/result") {
        let data = "";
        req.setEncoding("utf8");
        for await (const chunk of req) data += chunk;
        complete(JSON.parse(data));
        res.end();
      } else if (req.url === "/") {
        res.setHeader("Content-Type", "text/html; charset=utf-8");
        res.end(html);
      } else if (req.url === "/test.mjs" || req.url === "/worker.mjs") {
        res.setHeader("Content-Type", "text/javascript; charset=utf-8");
        res.end(req.url === "/test.mjs" ? main : worker);
      } else if (/^\/first\/(?:engine\.mjs|runtime\.mjs|runtime\.wasm)$/.test(req.url)) {
        res.setHeader("Content-Type", req.url.endsWith(".wasm") ? "application/wasm" : "text/javascript");
        res.end(await readFile(join(workspace, req.url.slice(1))));
      } else {
        res.writeHead(404).end();
      }
    } catch {
      res.writeHead(500).end();
    }
  });
  await new Promise(resolve => server.listen(0, "127.0.0.1", resolve));
  const browser = spawn(process.env.CHROMIUM || "chromium", [
    "--headless", "--disable-gpu", "--no-first-run",
    "--user-data-dir=" + join(workspace, "browser-data"),
    "http://127.0.0.1:" + server.address().port,
  ], { stdio: ["ignore", "ignore", "inherit"] });
  let timer;
  try {
    const output = await Promise.race([
      result,
      new Promise((_, reject) => {
        browser.once("error", reject);
        browser.once("exit", code => reject(new Error("Chromium exited with " + code)));
        timer = setTimeout(() => reject(new Error("Timed out waiting for browser module Worker")), 30000);
      }),
    ]);
    if (output.error !== undefined) throw new Error("Browser module Worker failed: " + output.error);
    assert.deepEqual(output.output.map(v => Buffer.from(v)), expected.first.map(v => Buffer.from(v)));
    assert.deepEqual(output.values, native);
    console.log("Chromium browser module Worker matches native Lean");
  } finally {
    clearTimeout(timer);
    browser.kill();
    server.closeAllConnections();
    server.close();
  }
}
