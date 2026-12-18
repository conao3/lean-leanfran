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
    assert.deepEqual(Object.keys(one.exports), roots);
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
    "parentPort.postMessage(" + JSON.stringify(cases) + ".map(text => engine.run(text)));",
  ].join("\n");
  const worker = new Worker(new URL("data:text/javascript," + encodeURIComponent(source)));
  await new Promise((resolve, reject) => {
    worker.once("error", reject);
    worker.once("message", output => {
      try {
        assert.deepEqual(output.map(v => Buffer.from(v)), expected[kind].map(v => Buffer.from(v)));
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
    'const worker = new Worker("/worker.mjs", {type: "module"});',
    'const report = payload => fetch("/result", {method: "POST", body: JSON.stringify(payload)});',
    'worker.onmessage = ({ data }) => report(data);',
    'worker.onerror = e => report({error: e.message});',
    "worker.postMessage(" + JSON.stringify(cases) + ");",
  ].join("\n");
  const worker = [
    'import create from "/first/engine.mjs";',
    'let engine;',
    'self.onmessage = async ({ data }) => {',
    '  try {',
    '    const { run, exports } = await (engine ??= create());',
    '    const identity = exports["Fixture.Alternate.listRoundtrip"];',
    '    if (data.some(text => identity(text) !== text)) throw new Error("identity mismatch");',
    '    self.postMessage({ output: data.map(text => run(text)) });',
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
    console.log("Chromium browser module Worker matches native Lean");
  } finally {
    clearTimeout(timer);
    browser.kill();
    server.closeAllConnections();
    server.close();
  }
}
