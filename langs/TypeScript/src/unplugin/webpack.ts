import { unplugin } from "../unplugin.ts"
import type { CompilerPlugin, LeanfranPluginFactory } from "./types.ts"

export type { CompilerPlugin, LeanfranPluginFactory, LeanfranPluginOptions } from "./types.ts"

export const leanfran: LeanfranPluginFactory<CompilerPlugin> = unplugin.webpack

export default leanfran
