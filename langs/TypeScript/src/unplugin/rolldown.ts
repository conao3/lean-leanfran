import { unplugin } from "../unplugin.ts"
import type { RollupLikePlugin, LeanfranPluginFactory } from "./types.ts"

export type { RollupLikePlugin, LeanfranPluginFactory, LeanfranPluginOptions } from "./types.ts"

export const leanfran: LeanfranPluginFactory<RollupLikePlugin> = unplugin.rolldown

export default leanfran
