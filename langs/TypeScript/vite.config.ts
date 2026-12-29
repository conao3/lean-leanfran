import { defineConfig, type ViteUserConfig } from "vite-plus"

const config: ViteUserConfig = defineConfig({
  fmt: {
    semi: false,
    singleQuote: false,
    trailingComma: "all",
    sortPackageJson: false,
    ignorePatterns: [
      "lake-manifest.json",
      "**/_lean/**",
      "**/.leanfran/**",
      "**/leanfran.manifest.json",
      "**/leanfran.lock",
    ],
  },
  lint: {
    categories: { correctness: "error", suspicious: "warn" },
    ignorePatterns: ["node_modules", "dist", ".direnv", ".lake"],
    // `__blk` is the block variable of the dispatch loops in the generated modules.
    rules: { "no-underscore-dangle": ["warn", { allow: ["__blk"] }] },
    options: { typeAware: true, typeCheck: true },
  },
  test: {
    include: ["test/**/*.test.ts"],
    exclude: ["test/embed/**", "test/verify/app/**", "node_modules/**"],
    testTimeout: 30_000,
  },
  pack: [
    {
      entry: {
        index: "src/index.ts",
        runtime: "src/runtime/index.ts",
        "runtime/node": "src/runtime/node.ts",
        schema: "src/schema/index.ts",
        verify: "src/verify/index.ts",
        oracle: "src/oracle/index.ts",
        unplugin: "src/unplugin.ts",
        vite: "src/unplugin/vite.ts",
        rolldown: "src/unplugin/rolldown.ts",
        rollup: "src/unplugin/rollup.ts",
        webpack: "src/unplugin/webpack.ts",
        rspack: "src/unplugin/rspack.ts",
        esbuild: "src/unplugin/esbuild.ts",
        bun: "src/unplugin/bun.ts",
        cli: "src/cli.ts",
        bootstrap: "src/bootstrap.ts",
      },
      platform: "neutral",
      format: "esm",
      dts: true,
      deps: { neverBundle: [/^node:/u, /^unplugin(?:\/|$)/u] },
    },
  ],
  run: {
    tasks: {
      check: { command: "vp check && vp test", cache: { env: ["TSRS_BINARY"] } },
    },
  },
})

export default config
