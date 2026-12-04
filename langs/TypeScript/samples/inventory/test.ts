import assert from "node:assert/strict"
import { execFileSync } from "node:child_process"
import { independentSpec } from "leanfran/verify"
import { checkInventory, commands } from "./src/oracle.ts"
import { spec } from "./src/stock.ts"
import type { Cmd } from "./src/_lean/stock.ts"

const report = await checkInventory()
assert.equal(report.calibrations, 2)
assert.equal(report.histories.fixed, 1)
assert.equal(report.histories.generated, 50)
for (const name of ["same-name", "food-only", "empty"])
  assert.equal(report.reach[name]?.nonRandom, 1)
console.log(
  "inventory oracle: 1 fixed history, 50 generated histories, 2 calibrations, 3 required states",
)

function histories(depth: number): Cmd[][] {
  if (depth === 0) return [[]]
  const tails = histories(depth - 1)
  return [[], ...commands.flatMap((command) => tails.map((tail) => [command, ...tail]))]
}

const lean = execFileSync("lake", ["env", "lean", "--run", "../../../lean/Trace.lean"], {
  cwd: new URL("./.leanfran/typescript/workspace/", import.meta.url),
  encoding: "utf8",
})
const init = independentSpec(spec.init)
const trace = independentSpec(spec.trace)
const bounded = histories(3)
const generated = bounded.map((history) =>
  trace(init(), history)
    .map(
      ({ totalQty, items }) =>
        `${totalQty} [${items.map(({ name, kind, qty }) => `${name}:${kind}:${qty}`).join(",")}]`,
    )
    .join(";"),
)
assert.equal(lean, `${generated.join("\n")}\n`)
console.log(`inventory trace: ${bounded.length} histories match Lean`)
