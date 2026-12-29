import { unplugin } from "../unplugin.ts"
import type { SetupPlugin, LeanfranPluginFactory } from "./types.ts"

export type { SetupPlugin, LeanfranPluginFactory, LeanfranPluginOptions } from "./types.ts"

export const leanfran: LeanfranPluginFactory<SetupPlugin> = unplugin.esbuild

export default leanfran
