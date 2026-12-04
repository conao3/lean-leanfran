import { checkOracle, defineOracle, equalValues } from "leanfran/oracle"
import type { OracleDriver, OracleLaw, OracleReport } from "leanfran/oracle"
import { discard, restock, spec, total } from "./stock.ts"
import type { Cmd, Item, StepObs } from "./_lean/stock.ts"

const seedItems: readonly Item[] = [
  { name: "kit", kind: "tool", qty: 2n },
  { name: "kit", kind: "food", qty: 3n },
  { name: "saw", kind: "tool", qty: 1n },
]

interface Fixture {
  items: readonly Item[]
}

function driver(add: typeof restock, remove: typeof discard): OracleDriver<Cmd, StepObs, Fixture> {
  return {
    setup: () => ({ items: seedItems }),
    execute(fixture, command, ctx) {
      fixture.items =
        command.ctor === "restock"
          ? add(fixture.items, command.name, command.n)
          : remove(fixture.items, command.kind)
      if (fixture.items.length === 0) ctx.reach("empty")
      if (fixture.items.length > 0 && fixture.items.every((i) => i.kind === "food"))
        ctx.reach("food-only")
      if (fixture.items.filter((i) => i.name === "kit").length === 2) ctx.reach("same-name")
      return { items: [...fixture.items], totalQty: total(fixture.items) }
    },
  }
}

const laws: readonly OracleLaw<Cmd, StepObs, StepObs>[] = [
  {
    id: "without",
    statement: "Discard removes every item of the requested kind.",
    authority: "Inventory discard contract",
    limits: "Checks the observed items after discard.",
    check({ command, actual }) {
      if (command.ctor === "discard" && actual.items.some((item) => item.kind === command.kind))
        return {
          checkpoint: "after-discard",
          message: "discarded kind remains",
          actual: actual.items,
        }
      return undefined
    },
  },
  {
    id: "total",
    statement: "The total quantity agrees with the Lean model.",
    authority: "Inventory state machine",
    limits: "Checks the sum after each operation.",
    check({ expected, actual }) {
      if (actual.totalQty !== expected.totalQty)
        return {
          checkpoint: "after-command",
          message: "total differs",
          expected: expected.totalQty,
          actual: actual.totalQty,
        }
      return undefined
    },
  },
  {
    id: "items",
    statement: "Items and quantities agree with the Lean model.",
    authority: "Inventory state machine",
    limits: "Checks the ordered list exposed by the inventory.",
    check({ expected, actual }) {
      if (!equalValues(actual.items, expected.items))
        return {
          checkpoint: "after-command",
          message: "items differ",
          expected: expected.items,
          actual: actual.items,
        }
      return undefined
    },
  },
]

export const commands: readonly Cmd[] = [
  { ctor: "restock", name: "kit", n: 0n },
  { ctor: "restock", name: "kit", n: 2n },
  { ctor: "restock", name: "missing", n: 3n },
  { ctor: "discard", kind: "tool" },
  { ctor: "discard", kind: "food" },
]

const regression: readonly Cmd[] = [
  { ctor: "restock", name: "kit", n: 2n },
  { ctor: "discard", kind: "tool" },
  { ctor: "discard", kind: "food" },
  { ctor: "restock", name: "kit", n: 1n },
]

export function checkInventory(): Promise<OracleReport> {
  return checkOracle(
    defineOracle({
      id: "inventory",
      model: { init: spec.init, step: spec.step },
      driver: driver(restock, discard),
      laws,
      histories: {
        fixed: [
          {
            name: "mixed-stock-to-empty",
            commands: regression,
            enters: ["same-name", "food-only", "empty"],
          },
        ],
        generated: {
          maxCommands: 8,
          arbitrary: (fc) => fc.array(fc.constantFrom(...commands), { maxLength: 8 }),
        },
      },
      reach: { states: [{ id: "same-name" }, { id: "food-only" }, { id: "empty" }] },
      calibrations: [
        {
          name: "ignore restock quantity",
          history: { source: "fixed", name: "mixed-stock-to-empty" },
          law: "total",
          checkpoint: "after-command",
          driver: driver((items) => [...items], discard),
        },
        {
          name: "remove first matching item",
          history: { source: "fixed", name: "mixed-stock-to-empty" },
          law: "without",
          checkpoint: "after-discard",
          driver: driver(restock, (items, kind) => {
            const first = items.findIndex((item) => item.kind === kind)
            return items.filter((_, index) => index !== first)
          }),
        },
      ],
    }),
    { seed: 1, numRuns: 50 },
  )
}
