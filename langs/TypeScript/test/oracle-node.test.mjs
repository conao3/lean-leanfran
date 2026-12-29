import assert from "node:assert/strict"
import { execFileSync } from "node:child_process"
import {
  cpSync,
  existsSync,
  mkdirSync,
  mkdtempSync,
  readdirSync,
  rmSync,
  symlinkSync,
  writeFileSync,
} from "node:fs"
import { join } from "node:path"
import { test } from "node:test"
import { fileURLToPath } from "node:url"
import { checkOracle, OracleFailure } from "../dist/oracle.js"
import { independentSpec, PropertyFailure } from "../dist/verify.js"
import { checkInventory } from "../samples/inventory/src/oracle.ts"
import { spec, total } from "../samples/inventory/src/stock.ts"

test("built oracle and verify work together under node:test", async () => {
  assert.equal(independentSpec(spec.total)(spec.init()), 6n)
  assert.throws(() => independentSpec(total), TypeError)
  const report = await checkInventory()
  assert.equal(report.histories.fixed, 1)
  assert.equal(report.histories.generated, 50)
  assert.equal(report.calibrations, 2)
  await assert.rejects(
    checkOracle(
      {
        id: "inventory-node",
        model: { init: spec.init, step: spec.step },
        driver: { setup: () => {}, execute: () => null },
        laws: [
          {
            id: "observation",
            statement: "The actual observation matches the model.",
            authority: "Lean state machine",
            limits: "One step",
            check: () => ({ checkpoint: "step", message: "missing observation" }),
          },
        ],
        histories: { fixed: [] },
      },
      { replay: { commands: [{ ctor: "discard", kind: "tool" }] } },
    ),
    (error) =>
      error instanceof OracleFailure &&
      error instanceof PropertyFailure &&
      error.kind === "law" &&
      error.source === "replay" &&
      error.checkpoint === "step",
  )
})

test("pnpm pack exports a standalone oracle without loading its optional peers", () => {
  const root = fileURLToPath(new URL("..", import.meta.url))
  const output = join(root, "test-out")
  mkdirSync(output, { recursive: true })
  const dir = mkdtempSync(join(output, "oracle-pack-"))
  try {
    execFileSync("pnpm", ["pack", "--pack-destination", dir], { cwd: root })
    const files = readdirSync(dir).filter((name) => name.endsWith(".tgz"))
    assert.equal(files.length, 1)
    const modules = join(dir, "node_modules")
    const pkg = join(modules, "leanfran")
    mkdirSync(pkg, { recursive: true })
    execFileSync("tar", ["-xzf", join(dir, files[0]), "-C", pkg, "--strip-components=1"])
    symlinkSync(join(root, "node_modules", "oxc-parser"), join(modules, "oxc-parser"), "dir")
    const bundlers = ["vite", "rolldown", "rollup", "webpack", "rspack", "esbuild", "bun"]
    for (const name of ["oracle", "verify", "unplugin", ...bundlers])
      for (const extension of ["js", "d.ts"])
        assert.ok(existsSync(join(pkg, "dist", `${name}.${extension}`)), `${name}.${extension}`)
    cpSync(join(root, "samples", "inventory", "src", "_lean"), join(dir, "src", "_lean"), {
      recursive: true,
    })
    cpSync(join(root, "samples", "inventory", "src", "stock.ts"), join(dir, "src", "stock.ts"))
    writeFileSync(join(dir, "package.json"), '{"type":"module"}')
    writeFileSync(
      join(dir, "test.mjs"),
      `
      import assert from "node:assert/strict"
      import { registerHooks } from "node:module"
      registerHooks({ resolve(specifier, context, next) {
        if (/^(?:fast-check|unplugin)(?:\\/|$)/.test(specifier))
          throw new Error(specifier + " must remain optional")
        return next(specifier, context)
      } })
      for (const name of ["leanfran", "leanfran/runtime", "leanfran/schema"]) await import(name)
      await assert.rejects(import("leanfran/vite"), /unplugin must remain optional/)
      const { checkOracle } = await import("leanfran/oracle")
      const { independentSpec } = await import("leanfran/verify")
      const { discard, spec, total } = await import("./src/stock.ts")
      const init = independentSpec(spec.init)
      const command = { ctor: "discard", kind: "tool" }
      const report = await checkOracle({
        id: "packed-inventory",
        model: { init: spec.init, step: spec.step },
        driver: {
          setup: () => init(),
          execute(stock, cmd) { return total(discard(stock, cmd.kind)) },
        },
        laws: [{
          id: "total",
          statement: "Totals match.",
          authority: "Lean inventory",
          limits: "A single discard",
          check({ expected, actual }) {
            if (expected.totalQty !== actual)
              return { checkpoint: "after-discard", message: "unexpected total" }
          },
        }],
        histories: { fixed: [{ name: "discard-tools", commands: [command] }] },
        calibrations: [{
          name: "knows incorrect total",
          law: "total",
          checkpoint: "after-discard",
          history: { source: "fixed", index: 0 },
          corrupt: (actual) => actual + 1n,
        }],
      })
      assert.equal(report.histories.fixed, 1)
      assert.equal(report.calibrations, 1)
    `,
    )
    execFileSync(process.execPath, [join(dir, "test.mjs")], { cwd: dir, stdio: "pipe" })
  } finally {
    rmSync(dir, { recursive: true, force: true })
  }
})
