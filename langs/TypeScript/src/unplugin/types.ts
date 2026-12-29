// The declarations of leanfran/unplugin and of the bundler entries import neither unplugin nor a bundler, whose
// types refer to packages that a project with another bundler does not install.

export type LeanfranPattern = string | RegExp | readonly (string | RegExp)[]

export interface LeanfranPluginOptions {
  /** The Lean files to compile: absolute paths, globs relative to the working directory or regular expressions. */
  include?: LeanfranPattern
  /** The Lean files to leave to the other plugins. */
  exclude?: LeanfranPattern
  /** The definitions to export. The default is the public definitions of the module. */
  roots?: readonly string[]
  /** The namespace that the exported names leave out. The default is the module name. */
  namespace?: string
  /** The module specifier of the runtime. The default is `"leanfran/runtime"`. */
  runtimePath?: string
  /** The discriminant of the inductive types. The default is `"ctor"`. */
  tagKey?: string
  /** The value of `none`. The default is `"null"`. */
  option?: "null" | "undefined"
  /** Writes `<name>.d.lean.ts` next to each Lean file, for `allowArbitraryExtensions`. The default is `false`. */
  dts?: boolean
  /** Keeps the results in memory, and in a directory when it is a path. The default is `true`. */
  cache?: boolean | string
  /** Downloads the compiler of this release when it is missing. The default is `false`. */
  allowDownload?: boolean
}

/** A plugin of Vite, Rolldown, Rollup or Unloader. */
export interface RollupLikePlugin {
  name: string
}

/** A plugin of esbuild or Bun. */
export interface SetupPlugin {
  name: string
  setup(build: unknown): void | Promise<void>
}

/** A plugin of webpack or Rspack. */
export interface CompilerPlugin {
  apply(compiler: unknown): void
}

export type LeanfranPluginFactory<Plugin> = (options?: LeanfranPluginOptions) => Plugin

export interface LeanfranUnplugin {
  vite: LeanfranPluginFactory<RollupLikePlugin>
  rolldown: LeanfranPluginFactory<RollupLikePlugin>
  rollup: LeanfranPluginFactory<RollupLikePlugin>
  unloader: LeanfranPluginFactory<RollupLikePlugin>
  webpack: LeanfranPluginFactory<CompilerPlugin>
  rspack: LeanfranPluginFactory<CompilerPlugin>
  esbuild: LeanfranPluginFactory<SetupPlugin>
  bun: LeanfranPluginFactory<SetupPlugin>
}
