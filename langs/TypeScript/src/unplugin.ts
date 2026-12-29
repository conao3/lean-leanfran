import { dirname, isAbsolute, join, resolve, win32 } from "node:path"
import { fileURLToPath } from "node:url"
import { createUnplugin } from "unplugin"
import {
  CompileError,
  type Compiled,
  LeanCompiler,
  type Located,
  writeAtomic,
} from "./unplugin/compile.ts"
import { createFilter } from "./unplugin/filter.ts"
import type { LeanfranPluginOptions, LeanfranUnplugin } from "./unplugin/types.ts"

export type {
  CompilerPlugin,
  LeanfranPattern,
  LeanfranPluginFactory,
  LeanfranPluginOptions,
  LeanfranUnplugin,
  RollupLikePlugin,
  SetupPlugin,
} from "./unplugin/types.ts"

// esbuild passes the filter to Go, which rejects the flag "u".
const LEAN_ID = /\.lean(?:[?#].*)?$/

/** The absolute path of a local file id, or null for virtual and remote ids. */
function localPath(raw: string): string | null {
  if (raw.startsWith("file://")) return fileURLToPath(raw)
  return isAbsolute(raw) || win32.isAbsolute(raw) ? resolve(raw) : null
}

/** The absolute path of a Lean module id, or null for another module or for the text or the URL of the file. */
function leanFile(id: string): string | null {
  if (id.startsWith("\0")) return null
  const match = /^(.*?\.lean)(?:[?#](.*))?$/su.exec(id)
  if (!match?.[1] || /(?:^|[?&])(?:raw|url)(?:[&#=]|$)/u.test(match[2] ?? "")) return null
  return localPath(match[1])
}

/** The absolute path of a watched file id, including Lake configuration files. */
function watchedFile(id: string): string | null {
  if (id.startsWith("\0")) return null
  const raw = /^([^?#]*)/su.exec(id)?.[1] ?? ""
  return raw ? localPath(raw) : null
}

function report({ message, file, line, column }: Located) {
  return { message, id: file, loc: { file, line, column } }
}

/** The plugin factories of the supported bundlers. */
export const unplugin: LeanfranUnplugin = createUnplugin<LeanfranPluginOptions | undefined, false>(
  (options = {}) => {
    const accepts = createFilter(options.include, options.exclude)
    const compiler = new LeanCompiler(options)
    return {
      name: "leanfran",
      load: {
        filter: { id: LEAN_ID },
        async handler(id) {
          const file = leanFile(id)
          if (!file || !accepts(file)) return null
          this.addWatchFile(file)
          let compiled: Compiled
          try {
            compiled = await compiler.compile(file, (path) => this.addWatchFile(path))
            if (compiled.declarations !== null) {
              const name = file.slice(dirname(file).length + 1, -".lean".length)
              writeAtomic(join(dirname(file), `${name}.d.lean.ts`), compiled.declarations)
            }
          } catch (error) {
            if (!(error instanceof CompileError)) throw error
            for (const warning of error.warnings) this.warn(report(warning))
            const [first, ...rest] = error.errors
            if (first) {
              const more = rest.map((e) => `\n${e.file}:${e.line}:${e.column + 1}: ${e.message}`)
              this.error(report({ ...first, message: first.message + more.join("") }))
            }
            // webpack and Rspack record the error and continue with this module.
            return "export {}\n"
          }
          for (const warning of compiled.warnings) this.warn(report(warning))
          return { code: compiled.code, map: compiled.map }
        },
      },
      watchChange(id) {
        const file = watchedFile(id)
        if (file) compiler.evict(file)
      },
      esbuild: { onLoadFilter: LEAN_ID, loader: "js" },
      bun: { loader: "js" },
    }
  },
)

export default unplugin
