# TypeScript

[leanfran](https://github.com/conao3/lean-leanfran/blob/master/README.md) for TypeScript: embed Lean 4 blocks with `lean(...)`, import `.lean` files in Vite, Vitest, esbuild, webpack, and other bundlers via `unplugin` (`leanfran/vite`, etc.) and TypeScript 7.1 Content Mappers, turn Zod and Standard Schema constraints into Lean proof assumptions, verify TypeScript functions and state machines against Lean models, and run generated code in Node, Bun, or browsers.

## Install

```sh
pnpm add leanfran
```

The npm package ships a `leanfran` CLI wrapper that resolves a matching compiler on `PATH` or downloads the verified prebuilt binary on first run (or run `pnpm exec leanfran setup` / `pnpm exec leanfran doctor`; set `LEANFRAN_NO_AUTO_INSTALL=1` to disable automatic downloads). It also exposes an MCP server via `npx -y leanfran mcp`.

You can also install the compiler directly (Linux and macOS):

```sh
curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
```

Or with Nix (`nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'`). Generation requires Lean 4.37.1 (`lean` and `lake`) on `PATH`. Generated code runs in Node 22.18+, Bun, and browsers with only the npm package, without Lean.

## First Lean block

Put this in `src/pricing.ts`:

```ts
import { lean } from "leanfran"
import { model } from "leanfran/verify"
import * as pricing from "./_lean/pricing.ts"

export const pricingBlock = lean(
  "pricing",
  String.raw`
structure Discount where
  percent : Nat
  ok : percent ≤ 100

def applyDiscount (price : Nat) (d : Discount) : Nat :=
  price - price * d.percent / 100

theorem applyDiscount_le (price : Nat) (d : Discount) :
    applyDiscount price d ≤ price := by
  unfold applyDiscount; omega
`,
)

export function fastApplyDiscount(price: bigint, d: pricing.Discount): bigint {
  return price - (price * d.percent) / 100n
}

model(fastApplyDiscount, { refines: pricing.applyDiscount })
```

Generate the TypeScript module and Standard Schema validator, then verify the model:

```sh
pnpm exec leanfran --lang typescript sync
pnpm exec leanfran --lang typescript check --require proved
```

Once `refines` is proved in `lean/Proofs/`, generated code calls `fastApplyDiscount` directly (`csimp`). The proof field `ok : percent ≤ 100` compiles into a Standard Schema validator that rejects `percent > 100` at your API boundary (for example with Hono and Zod).

Commit `src/_lean/`, `leanfran.manifest.json`, `leanfran.lock`, and `.leanfran/.gitignore` (the workspace lives in `.leanfran/typescript/workspace`). Configure options in the project file `leanfran.toml`, and run `pnpm exec leanfran --lang typescript status` in CI without Lean.

## Next steps

- [Full TypeScript guide](https://github.com/conao3/lean-leanfran/blob/master/docs/typescript-guide.md): Standard Schema, Zod models, [bundler plugins (`unplugin`)](https://github.com/conao3/lean-leanfran/blob/master/docs/typescript-guide.md#bundler-plugin-unplugin), [TypeScript 7.1 Content Mappers](https://github.com/conao3/lean-leanfran/blob/master/docs/typescript-guide.md#typescript-71-content-mappers), stateful Lean oracles, verification, commands, configuration and limits.
- [Samples](https://github.com/conao3/lean-leanfran/blob/master/langs/TypeScript/samples/README.md), including Hono pricing API, inventory state machine and step-by-step examples, plus [sample-leanfran-unplugin](https://github.com/conao3/sample-leanfran-unplugin) for Vite and Vitest `.lean` imports.
- [Development](https://github.com/conao3/lean-leanfran/blob/master/CONTRIBUTING.md) and [implementation notes](https://github.com/conao3/lean-leanfran/blob/master/docs/typescript-development.md).
