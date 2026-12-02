import type {
  ArrowFunctionExpression,
  BindingPattern,
  CallExpression,
  Expression,
  Function as FunctionNode,
  ParamPattern,
  Statement,
  TSType,
} from "oxc-parser"
import { ProjectError } from "../scan.ts"

export interface FieldType {
  readonly key: string
  readonly lean: string
  readonly type: TsType
  readonly nat: boolean
  /** The Lean function from the field, whose items are `Nat`, to the value of the type. */
  readonly lift?: string | undefined
}

export interface VariantType {
  readonly name: string
  readonly fields: readonly FieldType[]
}

export type TsType =
  | { readonly k: "num" }
  | { readonly k: "big" }
  | { readonly k: "bool" }
  | { readonly k: "str" }
  | { readonly k: "list"; readonly item: TsType }
  | { readonly k: "tuple"; readonly items: readonly TsType[] }
  | { readonly k: "opt"; readonly item: TsType; readonly absent: "null" | "undefined" }
  | {
      readonly k: "struct"
      readonly lean: string
      readonly ts: string
      readonly fields: readonly FieldType[]
    }
  | {
      readonly k: "enum"
      readonly lean: string
      readonly ts: string
      readonly ctors: readonly string[]
    }
  | {
      readonly k: "ind"
      readonly lean: string
      readonly ts: string
      readonly tagKey: string
      readonly variants: readonly VariantType[]
    }

export const NUM: TsType = { k: "num" }
export const BIG: TsType = { k: "big" }
export const BOOL: TsType = { k: "bool" }
export const STR: TsType = { k: "str" }

export class TranslateError extends ProjectError {
  constructor(message: string) {
    super(message, 254)
    this.name = "TranslateError"
  }
}

export interface Param {
  readonly name: string
  readonly type: TsType
  readonly nat: boolean
}

export interface Located {
  readonly file: string
  readonly where: (offset: number) => string
  /** The names that the module declares or imports, and those that it assigns. */
  readonly declared: ReadonlySet<string>
  readonly assigned: ReadonlySet<string>
}

export interface TypeResolver {
  readonly reference: (
    name: string,
    qualifier: string | undefined,
    at: number,
  ) => TsType | undefined
  readonly model: (name: string, at: number) => TsType | undefined
}

export class Fn {
  readonly name: string
  readonly node: FunctionNode | ArrowFunctionExpression
  readonly params: readonly Param[]
  readonly ret: TsType
  readonly retNat: boolean
  readonly src: Located
  /** The model ends with an error for some arguments, or a `while` loop may run forever. */
  fails = false
  /** The error is a value of JavaScript that the model does not have: `undefined`, NaN, a rounded integer. */
  stuck = false
  /** An operation checks that its result is a safe integer. */
  checked = false
  /** The result is the mathematical one, which JavaScript rounds when it is not a safe integer. */
  loose = false

  constructor(
    name: string,
    node: FunctionNode | ArrowFunctionExpression,
    src: Located,
    types: TypeResolver,
  ) {
    this.name = name
    this.node = node
    this.src = src
    if (node.async || node.generator)
      throw new TranslateError(`${src.where(node.start)}: ${name} is async or a generator`)
    if (node.typeParameters !== null && node.typeParameters !== undefined)
      throw new TranslateError(`${src.where(node.start)}: ${name} has type parameters`)
    const params: Param[] = []
    for (const p of node.params) params.push(paramOf(p, src, types, name))
    this.params = params
    const r = node.returnType?.typeAnnotation
    if (r === undefined || r === null)
      throw new TranslateError(`${src.where(node.start)}: ${name} has no return type annotation`)
    this.ret = tsType(r, src, types)
    this.retNat = isNat(r, types)
    for (const t of [...params.map((x) => x.type), this.ret])
      if (!isPairs(t))
        throw new TranslateError(
          `${src.where(node.start)}: the tuples of the parameters and the result of ${name} must have two elements`,
        )
  }

  get state(): string {
    return [this.fails, this.stuck, this.checked, this.loose].join()
  }
}

function isPairs(t: TsType): boolean {
  if (t.k === "list" || t.k === "opt") return isPairs(t.item)
  return t.k !== "tuple" || (t.items.length === 2 && t.items.every(isPairs))
}

function paramOf(p: ParamPattern, src: Located, types: TypeResolver, fn: string): Param {
  if (p.type !== "Identifier")
    throw new TranslateError(`${src.where(p.start)}: the parameters of ${fn} must be plain names`)
  const optional: unknown = Reflect.get(p, "optional")
  if (optional === true)
    throw new TranslateError(
      `${src.where(p.start)}: the parameter ${p.name} of ${fn} is optional; write ${p.name}: T | undefined`,
    )
  const ann = p.typeAnnotation?.typeAnnotation
  if (ann === undefined || ann === null)
    throw new TranslateError(
      `${src.where(p.start)}: the parameter ${p.name} of ${fn} has no type annotation`,
    )
  return { name: p.name, type: tsType(ann, src, types), nat: isNat(ann, types) }
}

function isNat(t: TSType, types: TypeResolver): boolean {
  return (
    t.type === "TSTypeReference" &&
    t.typeName.type === "Identifier" &&
    t.typeName.name === "Nat" &&
    types.reference("Nat", undefined, t.start)?.k === "big"
  )
}

/** The types of zod, valibot, arktype and Standard Schema for the values that a schema returns. */
const OUTPUTS: ReadonlySet<string> = new Set(["infer", "output", "InferOutput"])

export function tsType(t: TSType, src: Located, types: TypeResolver): TsType {
  const bad = (): never => {
    throw new TranslateError(
      `${src.where(t.start)}: the type is outside the subset leanfran translates`,
    )
  }
  switch (t.type) {
    case "TSNumberKeyword":
      return NUM
    case "TSBigIntKeyword":
      return BIG
    case "TSBooleanKeyword":
      return BOOL
    case "TSStringKeyword":
      return STR
    case "TSParenthesizedType":
      return tsType(t.typeAnnotation, src, types)
    case "TSArrayType":
      return { k: "list", item: tsType(t.elementType, src, types) }
    case "TSTypeOperator":
      return t.operator === "readonly" ? tsType(t.typeAnnotation, src, types) : bad()
    case "TSTupleType":
      return {
        k: "tuple",
        items: t.elementTypes.map((e) =>
          e.type === "TSOptionalType" || e.type === "TSRestType" ? bad() : tsType(e, src, types),
        ),
      }
    case "TSUnionType": {
      const rest = t.types.filter(
        (x) => x.type !== "TSNullKeyword" && x.type !== "TSUndefinedKeyword",
      )
      const only = rest[0]
      if (rest.length !== 1 || t.types.length !== 2 || only === undefined) return bad()
      const item = tsType(only, src, types)
      if (item.k === "opt") return bad()
      return {
        k: "opt",
        item,
        absent: t.types.some((x) => x.type === "TSNullKeyword") ? "null" : "undefined",
      }
    }
    case "TSTypeQuery": {
      const q = t.exprName
      if (q.type !== "TSQualifiedName" || q.left.type !== "Identifier" || q.right.name !== "infer")
        return bad()
      return types.model(q.left.name, t.start) ?? bad()
    }
    case "TSTypeReference": {
      const n = t.typeName
      const args = t.typeArguments?.params ?? []
      const query = args[0]
      if (
        args.length === 1 &&
        query?.type === "TSTypeQuery" &&
        query.exprName.type === "Identifier"
      ) {
        const of =
          n.type === "TSQualifiedName" ? n.right.name : n.type === "Identifier" ? n.name : ""
        return OUTPUTS.has(of) ? (types.model(query.exprName.name, t.start) ?? bad()) : bad()
      }
      if (n.type === "Identifier") {
        const arg = args[0]
        if (
          (n.name === "Array" || n.name === "ReadonlyArray") &&
          !src.declared.has(n.name) &&
          args.length === 1 &&
          arg !== undefined
        )
          return { k: "list", item: tsType(arg, src, types) }
        if (args.length !== 0) return bad()
        return types.reference(n.name, undefined, t.start) ?? bad()
      }
      if (n.type === "TSQualifiedName" && n.left.type === "Identifier" && args.length === 0)
        return types.reference(n.right.name, n.left.name, t.start) ?? bad()
      return bad()
    }
    default:
      return bad()
  }
}

export function leanType(t: TsType): string {
  if (t.k === "num" || t.k === "big") return "Int"
  if (t.k === "bool") return "Bool"
  if (t.k === "str") return "String"
  if (t.k === "list") return `(List ${leanType(t.item)})`
  if (t.k === "tuple") return `(${t.items.map(leanType).join(" × ")})`
  if (t.k === "opt") return `(Option ${leanType(t.item)})`
  return `_root_.${t.lean}`
}

const LEAN_KEYWORDS = new Set([
  "at",
  "by",
  "do",
  "end",
  "else",
  "fun",
  "have",
  "if",
  "in",
  "let",
  "match",
  "mut",
  "then",
  "with",
  "return",
  "for",
  "from",
  "show",
  "where",
  "open",
  "namespace",
  "section",
  "def",
  "theorem",
  "structure",
  "inductive",
  "instance",
  "class",
  "abbrev",
  "import",
  "deriving",
  "unless",
  "break",
  "continue",
  "try",
  "catch",
  "finally",
  "local",
  "private",
  "protected",
  "partial",
  "variable",
  "universe",
  "macro",
  "syntax",
  "Type",
  "Prop",
  "Sort",
  "none",
  "some",
  "true",
  "false",
])

export function ident(name: string): string {
  return LEAN_KEYWORDS.has(name) || !/^[A-Za-z_][A-Za-z0-9_]*$/u.test(name) ? `«${name}»` : name
}

export function stringLit(s: string): string {
  let out = '"'
  for (const ch of s) {
    const c = ch.codePointAt(0) ?? 0
    if (ch === '"') out += '\\"'
    else if (ch === "\\") out += "\\\\"
    else if (ch === "\n") out += "\\n"
    else if (ch === "\t") out += "\\t"
    else if (ch === "\r") out += "\\r"
    else if (c < 0x20) out += `\\x${c.toString(16).padStart(2, "0")}`
    else out += ch
  }
  return out + '"'
}

export function same(a: TsType, b: TsType): boolean {
  if (a.k === "list") return b.k === "list" && same(a.item, b.item)
  if (a.k === "opt") return b.k === "opt" && a.absent === b.absent && same(a.item, b.item)
  if (a.k === "tuple")
    return (
      b.k === "tuple" &&
      a.items.length === b.items.length &&
      a.items.every((x, i) => {
        const y = b.items[i]
        return y !== undefined && same(x, y)
      })
    )
  if (a.k === "struct" || a.k === "enum" || a.k === "ind") return a.k === b.k && a.lean === b.lean
  return a.k === b.k
}

/** `===` compares the values of the type, not references. */
function isValue(t: TsType): boolean {
  return t.k === "opt"
    ? isValue(t.item)
    : t.k === "num" || t.k === "big" || t.k === "bool" || t.k === "str" || t.k === "enum"
}

export function hasNum(t: TsType): boolean {
  if (t.k === "list" || t.k === "opt") return hasNum(t.item)
  if (t.k === "tuple") return t.items.some(hasNum)
  if (t.k === "struct") return t.fields.some((f) => hasNum(f.type))
  return t.k === "num"
}

/** The proposition that the numbers in the value `v` of the type `t` are safe integers. */
export function safeProp(t: TsType, v: string, depth = 0): string {
  if (t.k === "num") return `_root_.Ts.Safe ${v}`
  if (t.k === "list" || t.k === "opt") {
    const item = `«.${depth}»`
    return `(∀ ${item} ∈ ${v}, ${safeProp(t.item, item, depth + 1)})`
  }
  const parts =
    t.k === "tuple"
      ? t.items.map((x, i): [TsType, string] => [x, tupleProj(v, i, t.items.length)])
      : t.k === "struct"
        ? t.fields.map((f): [TsType, string] => [f.type, `${v}.${ident(f.lean)}`])
        : []
  const props = parts.filter(([x]) => hasNum(x)).map(([x, w]) => safeProp(x, w, depth))
  return `(${props.join(" ∧ ")})`
}

function isInt(t: TsType): boolean {
  return t.k === "num" || t.k === "big"
}

/** The integers from `lo` to `hi`, without an end that is undefined. */
interface Range {
  readonly lo: bigint | undefined
  readonly hi: bigint | undefined
}

interface Out {
  readonly c: string
  readonly t: TsType
  /** The code has a nested action. */
  readonly m?: boolean
  readonly r?: Range | undefined
}

interface Local {
  readonly t: TsType
  readonly mutable: boolean
  readonly local: boolean
  readonly r?: Range | undefined
}

type Scope = Map<string, Local>

const MAX_SAFE = BigInt(Number.MAX_SAFE_INTEGER)
const SAFE: Range = { lo: -MAX_SAFE, hi: MAX_SAFE }
const LENGTH: Range = { lo: 0n, hi: 2n ** 32n - 1n }

function rangeOf(o: { readonly t: TsType; readonly r?: Range | undefined }): Range {
  return o.r ?? (o.t.k === "num" ? SAFE : { lo: undefined, hi: undefined })
}

function isSafe(r: Range): boolean {
  return r.lo !== undefined && r.hi !== undefined && r.lo >= -MAX_SAFE && r.hi <= MAX_SAFE
}

function least(...xs: (bigint | undefined)[]): bigint | undefined {
  return xs.reduce((a, x) => (a === undefined || x === undefined ? undefined : x < a ? x : a))
}

function most(...xs: (bigint | undefined)[]): bigint | undefined {
  return xs.reduce((a, x) => (a === undefined || x === undefined ? undefined : x > a ? x : a))
}

function join(a: Range, b: Range): Range {
  return { lo: least(a.lo, b.lo), hi: most(a.hi, b.hi) }
}

function ends(
  x: bigint | undefined,
  y: bigint | undefined,
  op: (x: bigint, y: bigint) => bigint,
): bigint | undefined {
  return x === undefined || y === undefined ? undefined : op(x, y)
}

const PLUS = (x: bigint, y: bigint): bigint => x + y
const MINUS = (x: bigint, y: bigint): bigint => x - y
const TIMES = (x: bigint, y: bigint): bigint => x * y

function arithmetic(op: string, a: Range, b: Range): Range {
  if (op === "+") return { lo: ends(a.lo, b.lo, PLUS), hi: ends(a.hi, b.hi, PLUS) }
  if (op === "-") return { lo: ends(a.lo, b.hi, MINUS), hi: ends(a.hi, b.lo, MINUS) }
  if (a.lo !== undefined && a.lo >= 0n && b.lo !== undefined && b.lo >= 0n)
    return { lo: a.lo * b.lo, hi: ends(a.hi, b.hi, TIMES) }
  const products = [a.lo, a.hi].flatMap((x) => [b.lo, b.hi].map((y) => ends(x, y, TIMES)))
  return { lo: least(...products), hi: most(...products) }
}

function remainder(a: Range, t: TsType): Range {
  const all = rangeOf({ t })
  return a.lo !== undefined && a.lo >= 0n ? { lo: 0n, hi: a.hi } : all
}

const STRING_ORDER = { "<": "strLt", "<=": "strLe", ">": "strGt", ">=": "strGe" }

const ERRORS = new Set(["Error", "RangeError", "TypeError"])

function tupleProj(base: string, i: number, n: number): string {
  let s = base
  for (let k = 0; k < i; k++) s = `${s}.2`
  return i < n - 1 ? `${s}.1` : s
}

function terminates(stmts: readonly Statement[]): boolean {
  const last = stmts[stmts.length - 1]
  if (last === undefined) return false
  if (last.type === "ReturnStatement" || last.type === "ThrowStatement") return true
  if (last.type === "BlockStatement") return terminates(last.body)
  if (last.type === "IfStatement")
    return last.alternate !== null && terminates([last.consequent]) && terminates([last.alternate])
  return false
}

function isNil(x: Expression): boolean {
  return (
    (x.type === "Literal" && x.value === null && x.raw === "null") ||
    (x.type === "Identifier" && x.name === "undefined")
  )
}

function nil(x: Expression): "null" | "undefined" {
  return x.type === "Identifier" ? "undefined" : "null"
}

interface NullCheck {
  readonly name: string
  readonly isNull: boolean
  readonly absent: "null" | "undefined"
}

function nullCheck(e: Expression): NullCheck | undefined {
  if (e.type !== "BinaryExpression" || (e.operator !== "===" && e.operator !== "!=="))
    return undefined
  const name =
    e.left.type === "Identifier" && isNil(e.right)
      ? e.left.name
      : e.right.type === "Identifier" && isNil(e.left)
        ? e.right.name
        : undefined
  return name === undefined
    ? undefined
    : {
        name,
        isNull: e.operator === "===",
        absent: nil(e.left.type === "Identifier" && e.left.name === name ? e.right : e.left),
      }
}

export class Translator {
  readonly fns: ReadonlyMap<string, Fn>
  readonly types: TypeResolver

  constructor(fns: readonly Fn[], types: TypeResolver) {
    this.fns = new Map(fns.map((f) => [f.name, f]))
    this.types = types
  }

  definitions(): Map<string, string> {
    let out = new Map<string, string>()
    for (let round = 0; round <= this.fns.size + 1; round++) {
      const before = [...this.fns.values()].map((f) => f.state).join()
      out = new Map([...this.fns.values()].map((f) => [f.name, this.definition(f)]))
      if ([...this.fns.values()].map((f) => f.state).join() === before) return out
    }
    return out
  }

  private fail(fn: Fn, at: number, msg: string): never {
    throw new TranslateError(`${fn.src.where(at)}: ${fn.name}: ${msg}`)
  }

  private text(fn: Fn, at: number, s: string): string {
    if (/[\uD800-\uDFFF]/u.test(s))
      return this.fail(fn, at, "a string with a lone surrogate is no Lean String")
    return stringLit(s)
  }

  /** The global `name`, which nothing in the module may define. */
  private builtin(fn: Fn, at: number, scope: Scope, name: string): void {
    if (scope.has(name) || fn.src.declared.has(name) || fn.src.assigned.has(name))
      this.fail(fn, at, `the module defines ${name}`)
  }

  private fit(fn: Fn, at: number, o: Out, want: TsType): Out {
    if (same(o.t, want)) return o
    if (want.k === "opt" && same(o.t, want.item))
      return { c: `(_root_.Option.some ${o.c})`, t: want, m: o.m === true }
    return this.fail(fn, at, "the value has another type than its place")
  }

  private value(fn: Fn, e: Expression, scope: Scope, want: TsType, tail = false): Out {
    return this.fit(fn, e.start, this.expr(fn, e, scope, want, tail), want)
  }

  private stuck(fn: Fn, call: string): string {
    fn.stuck = true
    return this.lifted(fn, call)
  }

  /** The result `c` of an operation of `number` in the mathematical range `r`. */
  private num(fn: Fn, c: string, r: Range, m: boolean, tail: boolean): Out {
    if (isSafe(r)) return { c, t: NUM, m, r }
    if (tail) {
      fn.loose = true
      return { c, t: NUM, m }
    }
    fn.checked = true
    return { c: this.stuck(fn, `_root_.Ts.safe ${c}`), t: NUM, m: true }
  }

  private nat(fn: Fn, o: Out): string {
    const { lo } = rangeOf(o)
    return lo !== undefined && lo >= 0n
      ? `(${o.c}).toNat`
      : this.stuck(fn, `_root_.Ts.toNat ${o.c}`)
  }

  /** A value that is computed only where the code evaluates it. */
  private lazy(o: Out): string {
    return `(do _root_.Pure.pure ${o.c})`
  }

  private branch(t: TsType, code: string): string {
    return `(← (${code} : _root_.Ts.M ${leanType(t)}))`
  }

  definition(fn: Fn): string {
    if (fn.src.assigned.has(fn.name))
      this.fail(fn, fn.node.start, "the module assigns to the function")
    const scope: Scope = new Map()
    const binders: string[] = []
    const prelude: string[] = []
    for (const p of fn.params) {
      const r = p.nat ? { lo: 0n, hi: undefined } : undefined
      scope.set(p.name, { t: p.type, mutable: false, local: false, r })
      if (p.nat) {
        binders.push(`(${ident(p.name)} : Nat)`)
        prelude.push(`  let ${ident(p.name)} : Int := ${ident(p.name)}`)
      } else binders.push(`(${ident(p.name)} : ${leanType(p.type)})`)
    }
    const body = fn.node.body
    if (body === null) this.fail(fn, fn.node.start, "has no body")
    const shared = sharedPush(body)
    if (shared !== undefined)
      this.fail(fn, shared.at, `${shared.name} may be another array of the program than this one`)
    const lines =
      body.type === "BlockStatement"
        ? this.block(fn, body.body, scope, 1)
        : [`  return ${this.value(fn, body, scope, fn.ret, true).c}`]
    const ret = leanType(fn.ret)
    const head = fn.fails ? `_root_.Ts.M ${ret} := do` : `${ret} := _root_.Id.run do`
    return [`def ${ident(fn.name)} ${binders.join(" ")} : ${head}`, ...prelude, ...lines].join("\n")
  }

  private block(
    fn: Fn,
    stmts: readonly Statement[],
    scope: Scope,
    indent: number,
    nested = false,
  ): string[] {
    const out: string[] = []
    const pad = "  ".repeat(indent)
    if (!nested) this.declaredFirst(fn, stmts)
    for (let i = 0; i < stmts.length; i++) {
      const s = stmts[i]
      if (s === undefined) continue
      if (s.type === "IfStatement") {
        const nc = nullCheck(s.test)
        const v = nc === undefined ? undefined : scope.get(nc.name)
        if (nc !== undefined && v !== undefined && v.t.k === "opt") {
          this.absent(fn, s.test.start, scope, v.t, nc.absent, nc.name)
          const inner = new Map(scope)
          inner.set(nc.name, { t: v.t.item, mutable: false, local: false })
          const someBranch = nc.isNull ? s.alternate : s.consequent
          const noneBranch = nc.isNull ? s.consequent : s.alternate
          const rest = stmts.slice(i + 1)
          const takeRest = nc.isNull && s.alternate === null && terminates([s.consequent])
          const someStmts = takeRest ? rest : someBranch === null ? [] : [someBranch]
          out.push(`${pad}match ${ident(nc.name)} with`)
          out.push(`${pad}| .some ${ident(nc.name)} =>`)
          out.push(
            ...this.nonEmpty(this.block(fn, someStmts, inner, indent + 1, takeRest), indent + 1),
          )
          out.push(`${pad}| .none =>`)
          out.push(
            ...this.nonEmpty(
              noneBranch === null ? [] : this.block(fn, [noneBranch], new Map(scope), indent + 1),
              indent + 1,
            ),
          )
          if (takeRest) return out
          continue
        }
      }
      out.push(...this.stmt(fn, s, scope, indent))
    }
    return out
  }

  private nonEmpty(lines: string[], indent: number): string[] {
    return lines.length === 0 ? [`${"  ".repeat(indent)}_root_.Pure.pure ()`] : lines
  }

  /** No statement reads a variable of the block before its declaration ends. */
  private declaredFirst(fn: Fn, stmts: readonly Statement[]): void {
    const later = new Set<string>()
    for (const s of stmts.toReversed()) {
      if (s.type === "VariableDeclaration")
        for (const d of s.declarations.toReversed()) {
          for (const n of bound(d.id)) later.add(n)
          this.notYet(fn, d.init, later)
        }
      else this.notYet(fn, s, later)
    }
  }

  private notYet(fn: Fn, node: Expression | Statement | null, later: ReadonlySet<string>): void {
    if (node === null) return
    for (const n of identifiers(node))
      if (later.has(n)) this.fail(fn, node.start, `${n} is read before its declaration`)
  }

  private absent(
    fn: Fn,
    at: number,
    scope: Scope,
    t: Extract<TsType, { k: "opt" }>,
    absent: "null" | "undefined",
    what: string,
  ): void {
    if (absent === "undefined") this.builtin(fn, at, scope, "undefined")
    if (t.absent !== absent) this.fail(fn, at, `${what} is never ${absent}`)
  }

  private stmt(fn: Fn, s: Statement, scope: Scope, indent: number): string[] {
    const pad = "  ".repeat(indent)
    switch (s.type) {
      case "ReturnStatement": {
        if (s.argument === null) return this.fail(fn, s.start, "a function must return a value")
        return [`${pad}return ${this.value(fn, s.argument, scope, fn.ret, true).c}`]
      }
      case "BlockStatement":
        return this.nonEmpty(this.block(fn, s.body, new Map(scope), indent), indent)
      case "EmptyStatement":
        return []
      case "VariableDeclaration": {
        if (s.kind !== "const" && s.kind !== "let")
          return this.fail(fn, s.start, `${s.kind} declarations are outside the subset`)
        return s.declarations.flatMap((d) => {
          if (d.init === null) return this.fail(fn, d.start, "a variable needs an initial value")
          return this.declareVar(fn, d.id, d.init, scope, pad, s.kind === "const")
        })
      }
      case "IfStatement": {
        const c = this.cond(fn, s.test, scope)
        const out = [`${pad}if ${c} then`]
        out.push(
          ...this.nonEmpty(this.block(fn, [s.consequent], new Map(scope), indent + 1), indent + 1),
        )
        if (s.alternate !== null) {
          out.push(`${pad}else`)
          out.push(
            ...this.nonEmpty(this.block(fn, [s.alternate], new Map(scope), indent + 1), indent + 1),
          )
        }
        return out
      }
      case "ForOfStatement": {
        if (s.await) return this.fail(fn, s.start, "for await is outside the subset")
        const l = s.left
        if (
          l.type !== "VariableDeclaration" ||
          (l.kind !== "const" && l.kind !== "let") ||
          l.declarations.length !== 1
        )
          return this.fail(fn, s.start, "only `for (const x of xs)` is in the subset")
        const id = l.declarations[0]?.id
        if (id === undefined || id.type !== "Identifier")
          return this.fail(fn, s.start, "only `for (const x of xs)` is in the subset")
        const xs = this.expr(fn, s.right, scope)
        if (xs.t.k !== "list")
          return this.fail(fn, s.right.start, "for ... of iterates over an array")
        this.notYet(fn, s.right, new Set([id.name]))
        const inner = new Map(scope)
        inner.set(id.name, { t: xs.t.item, mutable: false, local: false })
        return [
          `${pad}for ${ident(id.name)} in ${xs.c} do`,
          ...this.nonEmpty(this.block(fn, [s.body], inner, indent + 1), indent + 1),
        ]
      }
      case "ForStatement":
        return this.forRange(fn, s, scope, indent)
      case "WhileStatement": {
        fn.fails = true
        const c = this.cond(fn, s.test, scope)
        return [
          `${pad}while ${c} do`,
          ...this.nonEmpty(this.block(fn, [s.body], new Map(scope), indent + 1), indent + 1),
        ]
      }
      case "BreakStatement":
        if (s.label !== null) return this.fail(fn, s.start, "labelled break is outside the subset")
        return [`${pad}break`]
      case "ContinueStatement":
        if (s.label !== null)
          return this.fail(fn, s.start, "labelled continue is outside the subset")
        return [`${pad}continue`]
      case "ThrowStatement": {
        const a = s.argument
        if (a.type === "NewExpression" && a.callee.type === "Identifier")
          this.builtin(fn, a.start, scope, a.callee.name)
        if (
          a.type !== "NewExpression" ||
          a.callee.type !== "Identifier" ||
          !ERRORS.has(a.callee.name)
        )
          return this.fail(
            fn,
            s.start,
            "only `throw new Error(...)` (or a built-in Error) is in the subset",
          )
        const m = a.arguments[0]
        const msg =
          m === undefined
            ? '""'
            : m.type === "SpreadElement"
              ? this.fail(fn, m.start, "spread arguments are outside the subset")
              : this.value(fn, m, scope, STR).c
        fn.fails = true
        return [`${pad}throw (_root_.Ts.Exc.error ${stringLit(a.callee.name)} ${msg})`]
      }
      case "SwitchStatement":
        return this.switchStmt(fn, s, scope, indent)
      case "ExpressionStatement":
        return this.exprStmt(fn, s.expression, scope, pad)
      default:
        return this.fail(fn, s.start, `${s.type} is outside the subset`)
    }
  }

  private switchStmt(
    fn: Fn,
    s: Extract<Statement, { type: "SwitchStatement" }>,
    scope: Scope,
    indent: number,
  ): string[] {
    const pad = "  ".repeat(indent)
    const d = s.discriminant
    let subject: Out
    let tagged: { readonly name: string; readonly t: Extract<TsType, { k: "ind" }> } | undefined
    if (
      d.type === "MemberExpression" &&
      !d.computed &&
      d.object.type === "Identifier" &&
      scope.get(d.object.name)?.t.k === "ind"
    ) {
      const t = scope.get(d.object.name)?.t
      if (t?.k !== "ind" || d.property.name !== t.tagKey)
        return this.fail(fn, d.start, "switch on an inductive value reads its tag key")
      tagged = { name: d.object.name, t }
      subject = { c: ident(d.object.name), t }
    } else subject = this.expr(fn, d, scope)
    const out = [`${pad}match ${subject.c} with`]
    let hasDefault = false
    const seen = new Set<string>()
    for (const c of s.cases) {
      if (hasDefault) return this.fail(fn, c.start, "default must be the last case")
      const declared = new Set(
        c.consequent.flatMap((x) =>
          x.type === "VariableDeclaration" ? x.declarations.flatMap((y) => bound(y.id)) : [],
        ),
      )
      for (const other of s.cases)
        if (other !== c)
          for (const x of [other.test, ...other.consequent]) this.notYet(fn, x, declared)
      const body = c.consequent.filter((x) => !(x.type === "BreakStatement" && x.label === null))
      const last = c.consequent[c.consequent.length - 1]
      if (
        c.consequent.length !== 0 &&
        !terminates(c.consequent) &&
        !(last?.type === "BreakStatement" && last.label === null)
      )
        return this.fail(fn, c.start, "each case must end with return, throw or break")
      if (c.consequent.length === 0)
        return this.fail(fn, c.start, "fall-through cases are outside the subset")
      if (body.some(breaks))
        return this.fail(fn, c.start, "break inside a case is only allowed at its end")
      const inner = new Map(scope)
      let pat: string
      const rest = tagged?.t.variants.filter((v) => !seen.has(v.name)) ?? []
      const only = rest[0]
      if (c.test === null && tagged !== undefined && rest.length === 1 && only !== undefined) {
        hasDefault = true
        const names = only.fields.map((f) => `${tagged.name}.${f.key}`)
        pat = `.${ident(only.name)}${names.map((n) => ` ${ident(n)}`).join("")}`
        inner.set(tagged.name, {
          t: { ...tagged.t, variants: [only] },
          mutable: false,
          local: false,
        })
      } else if (c.test === null) {
        hasDefault = true
        pat = "_"
      } else if (c.test.type !== "Literal" || typeof c.test.value !== "string")
        return this.fail(fn, c.test.start, "case labels must be string literals")
      else {
        const label = c.test.value
        seen.add(label)
        if (tagged !== undefined) {
          const v = tagged.t.variants.find((x) => x.name === label)
          if (v === undefined)
            return this.fail(fn, c.test.start, `${tagged.t.ts} has no constructor ${label}`)
          const names = v.fields.map((f) => `${tagged.name}.${f.key}`)
          pat = `.${ident(label)}${names.map((n) => ` ${ident(n)}`).join("")}`
          inner.set(tagged.name, {
            t: { ...tagged.t, variants: [v] },
            mutable: false,
            local: false,
          })
        } else if (subject.t.k === "enum") {
          if (!subject.t.ctors.includes(label))
            return this.fail(fn, c.test.start, `${subject.t.ts} has no constructor ${label}`)
          pat = `.${ident(label)}`
        } else if (subject.t.k === "str") pat = this.text(fn, c.test.start, label)
        else
          return this.fail(
            fn,
            d.start,
            "switch is on a string, an enum or the tag of an inductive value",
          )
      }
      out.push(`${pad}| ${pat} =>`)
      out.push(...this.nonEmpty(this.block(fn, body, inner, indent + 1), indent + 1))
    }
    const total =
      tagged !== undefined
        ? tagged.t.variants.every((v) => seen.has(v.name))
        : subject.t.k === "enum" && subject.t.ctors.every((x) => seen.has(x))
    if (!hasDefault && !total) out.push(`${pad}| _ => _root_.Pure.pure ()`)
    return out
  }

  private forRange(
    fn: Fn,
    s: Extract<Statement, { type: "ForStatement" }>,
    scope: Scope,
    indent: number,
  ): string[] {
    const pad = "  ".repeat(indent)
    const bad = (): never =>
      this.fail(fn, s.start, "only `for (let i = a; i < b; i++)` (or `i <= b`) is in the subset")
    const init = s.init
    if (
      init === null ||
      init.type !== "VariableDeclaration" ||
      init.kind !== "let" ||
      init.declarations.length !== 1
    )
      return bad()
    const d = init.declarations[0]
    if (d === undefined || d.id.type !== "Identifier" || d.init === null) return bad()
    const i = d.id.name
    const t = s.test
    if (
      t === null ||
      t.type !== "BinaryExpression" ||
      (t.operator !== "<" && t.operator !== "<=") ||
      t.left.type !== "Identifier" ||
      t.left.name !== i
    )
      return bad()
    const u = s.update
    const step =
      u !== null &&
      ((u.type === "UpdateExpression" &&
        u.operator === "++" &&
        u.argument.type === "Identifier" &&
        u.argument.name === i) ||
        (u.type === "AssignmentExpression" &&
          u.operator === "+=" &&
          u.left.type === "Identifier" &&
          u.left.name === i &&
          u.right.type === "Literal" &&
          (u.right.value === 1 || u.right.value === 1n)))
    if (!step) return bad()
    this.notYet(fn, d.init, new Set([i]))
    this.notYet(fn, t.right, new Set([i]))
    const a = this.expr(fn, d.init, scope)
    if (!isInt(a.t)) return bad()
    if (
      u?.type === "AssignmentExpression" &&
      u.right.type === "Literal" &&
      (typeof u.right.value === "bigint") !== (a.t.k === "big")
    )
      return bad()
    const b = this.expr(fn, t.right, scope)
    if (!isInt(b.t)) return bad()
    const assigned = assignedNames(s.body)
    if (assigned.has(i))
      return this.fail(fn, s.body.start, `the loop variable ${i} is assigned in the body`)
    for (const n of identifiers(t.right))
      if (assigned.has(n))
        return this.fail(fn, t.right.start, `the bound reads ${n}, which the body assigns`)
    const hi = t.operator === "<=" ? `(${b.c} + 1)` : b.c
    const inner = new Map(scope)
    inner.set(i, {
      t: a.t,
      mutable: false,
      local: false,
      r: { lo: rangeOf(a).lo, hi: rangeOf(b).hi },
    })
    return [
      `${pad}for ${ident(i)} in _root_.Ts.range ${a.c} ${hi} do`,
      ...this.nonEmpty(this.block(fn, [s.body], inner, indent + 1), indent + 1),
    ]
  }

  private declareVar(
    fn: Fn,
    id: BindingPattern,
    init: Expression,
    scope: Scope,
    pad: string,
    constant: boolean,
  ): string[] {
    if (id.type === "Identifier") {
      const ann = id.typeAnnotation?.typeAnnotation
      const t = ann === undefined || ann === null ? undefined : tsType(ann, fn.src, this.types)
      const v = t === undefined ? this.expr(fn, init, scope) : this.value(fn, init, scope, t)
      const ty = t ?? v.t
      scope.set(id.name, { t: ty, mutable: true, local: true, r: constant ? v.r : undefined })
      return [`${pad}let mut ${ident(id.name)} : ${leanType(ty)} := ${v.c}`]
    }
    if (id.type === "ArrayPattern") {
      const v = this.expr(fn, init, scope)
      if (v.t.k !== "tuple") return this.fail(fn, id.start, "array destructuring is for tuples")
      const items = v.t.items
      const tmp = ident(`.${id.start}`)
      const out = [`${pad}let ${tmp} := ${v.c}`]
      id.elements.forEach((e, k) => {
        if (e === null) return
        if (e.type !== "Identifier")
          this.fail(fn, e.start, "only names are allowed in destructuring")
        const it = items[k]
        if (it === undefined) this.fail(fn, e.start, "the tuple has no such element")
        scope.set(e.name, { t: it, mutable: true, local: true })
        out.push(
          `${pad}let mut ${ident(e.name)} : ${leanType(it)} := ${tupleProj(tmp, k, items.length)}`,
        )
      })
      return out
    }
    if (id.type === "ObjectPattern") {
      const v = this.expr(fn, init, scope)
      if (v.t.k !== "struct")
        return this.fail(fn, id.start, "object destructuring is for structures")
      const st = v.t
      const tmp = ident(`.${id.start}`)
      const out = [`${pad}let ${tmp} := ${v.c}`]
      for (const p of id.properties) {
        if (
          p.type !== "Property" ||
          p.computed ||
          p.key.type !== "Identifier" ||
          p.value.type !== "Identifier"
        )
          return this.fail(fn, p.start, "only `{ a, b: c }` is allowed in destructuring")
        const keyName = p.key.name
        const f = st.fields.find((x) => x.key === keyName)
        if (f === undefined) return this.fail(fn, p.start, `${st.ts} has no field ${keyName}`)
        scope.set(p.value.name, { t: f.type, mutable: true, local: true })
        const read = `${tmp}.${ident(f.lean)}`
        const value = f.nat
          ? `(${read} : Int)`
          : f.lift === undefined
            ? read
            : `(${f.lift} ${read})`
        out.push(`${pad}let mut ${ident(p.value.name)} : ${leanType(f.type)} := ${value}`)
      }
      return out
    }
    return this.fail(fn, id.start, "this declaration is outside the subset")
  }

  private exprStmt(fn: Fn, e: Expression, scope: Scope, pad: string): string[] {
    if (e.type === "AssignmentExpression") {
      if (e.left.type !== "Identifier")
        return this.fail(fn, e.start, "only assignments to local variables are in the subset")
      const name = e.left.name
      const v = scope.get(name)
      if (v === undefined || !v.local)
        return this.fail(fn, e.start, `${name} is not a local variable`)
      const x = ident(name)
      if (e.operator === "=") return [`${pad}${x} := ${this.value(fn, e.right, scope, v.t).c}`]
      const op = e.operator.slice(0, -1)
      const r = this.binary(fn, op, { c: x, t: v.t }, e.right, scope, e.start)
      return [`${pad}${x} := ${this.fit(fn, e.start, r, v.t).c}`]
    }
    if (e.type === "UpdateExpression") {
      if (e.argument.type !== "Identifier")
        return this.fail(fn, e.start, "++ and -- apply to local variables")
      const name = e.argument.name
      const v = scope.get(name)
      if (v === undefined || !v.local || !isInt(v.t))
        return this.fail(fn, e.start, `${name} is not a local number`)
      const op = e.operator === "++" ? "+" : "-"
      const c = `(${ident(name)} ${op} 1)`
      const r = arithmetic(op, rangeOf(v), { lo: 1n, hi: 1n })
      return [`${pad}${ident(name)} := ${v.t.k === "big" ? c : this.num(fn, c, r, false, false).c}`]
    }
    if (
      e.type === "CallExpression" &&
      e.callee.type === "MemberExpression" &&
      !e.callee.computed &&
      e.callee.property.type === "Identifier" &&
      e.callee.property.name === "push"
    ) {
      const target = e.callee.object
      const v = target.type === "Identifier" ? scope.get(target.name) : undefined
      if (target.type !== "Identifier" || v === undefined || !v.local || v.t.k !== "list")
        return this.fail(fn, e.start, "push only to an array created in the function")
      const { item } = v.t
      const items = e.arguments.map((a) =>
        a.type === "SpreadElement"
          ? this.fail(fn, a.start, "spread arguments are outside the subset")
          : this.value(fn, a, scope, item).c,
      )
      return [`${pad}${ident(target.name)} := ${ident(target.name)} ++ [${items.join(", ")}]`]
    }
    return this.fail(fn, e.start, "this expression statement is outside the subset")
  }

  private cond(fn: Fn, e: Expression, scope: Scope): string {
    const c = this.expr(fn, e, scope, BOOL)
    if (c.t.k !== "bool") return this.fail(fn, e.start, "a condition must be a boolean")
    return c.c
  }

  private lifted(fn: Fn, call: string): string {
    fn.fails = true
    return `(← ${call})`
  }

  private stringOf(fn: Fn, at: number, o: Out): string {
    if (o.t.k === "str") return o.c
    if (isInt(o.t)) return `(_root_.Ts.strInt ${o.c})`
    if (o.t.k === "bool") return `(_root_.Ts.strBool ${o.c})`
    return this.fail(fn, at, "only a string, a number, a bigint or a boolean becomes a string")
  }

  private binary(
    fn: Fn,
    op: string,
    a: Out,
    rightNode: Expression,
    scope: Scope,
    at: number,
    tail = false,
  ): Out {
    const b = this.expr(fn, rightNode, scope, a.t)
    const m = a.m === true || b.m === true
    if (op === "+" && (a.t.k === "str" || b.t.k === "str"))
      return { c: `(${this.stringOf(fn, at, a)} ++ ${this.stringOf(fn, at, b)})`, t: STR, m }
    if (op === "+" || op === "-" || op === "*") {
      if (!isInt(a.t) || !isInt(b.t)) return this.fail(fn, at, `${op} needs numbers`)
      if (a.t.k !== b.t.k) return this.fail(fn, at, "number and bigint do not mix")
      const c = `(${a.c} ${op} ${b.c})`
      const r = arithmetic(op, rangeOf(a), rangeOf(b))
      return a.t.k === "big" ? { c, t: BIG, m, r } : this.num(fn, c, r, m, tail)
    }
    if (op === "%") {
      if (!isInt(a.t) || a.t.k !== b.t.k)
        return this.fail(fn, at, "% needs two numbers or two bigints")
      const r = remainder(rangeOf(a), a.t)
      return a.t.k === "big"
        ? { c: this.lifted(fn, `_root_.Ts.bigRem ${a.c} ${b.c}`), t: BIG, m: true, r }
        : { c: this.stuck(fn, `_root_.Ts.rem ${a.c} ${b.c}`), t: NUM, m: true, r }
    }
    if (op === "/") {
      if (a.t.k === "big" && b.t.k === "big")
        return { c: this.lifted(fn, `_root_.Ts.bigDiv ${a.c} ${b.c}`), t: BIG, m: true }
      return this.fail(fn, at, "number division is only in Math.floor(a / b) or Math.trunc(a / b)")
    }
    if (op === "<" || op === "<=" || op === ">" || op === ">=") {
      if (a.t.k === "str" && b.t.k === "str")
        return { c: `(_root_.Ts.${STRING_ORDER[op]} ${a.c} ${b.c})`, t: BOOL, m }
      if (!isInt(a.t) || !isInt(b.t))
        return this.fail(fn, at, `${op} compares two numbers, two bigints or two strings`)
      const sym = op === "<=" ? "≤" : op === ">=" ? "≥" : op
      return { c: `(_root_.Decidable.decide (${a.c} ${sym} ${b.c}))`, t: BOOL, m }
    }
    if (op === "===" || op === "!==") {
      if (!same(a.t, b.t)) return this.fail(fn, at, `${op} compares values of the same type`)
      if (!isValue(a.t)) return this.fail(fn, at, `${op} compares the references of two objects`)
      if (isEnum(a.t)) {
        const c = `(_root_.Decidable.decide (${a.c} = ${b.c}))`
        return { c: op === "===" ? c : `(!${c})`, t: BOOL, m }
      }
      return { c: `(${a.c} ${op === "===" ? "==" : "!="} ${b.c})`, t: BOOL, m }
    }
    return this.fail(fn, at, `the operator ${op} is outside the subset`)
  }

  expr(fn: Fn, e: Expression, scope: Scope, want?: TsType, tail = false): Out {
    switch (e.type) {
      case "ParenthesizedExpression":
        return this.expr(fn, e.expression, scope, want, tail)
      case "Literal": {
        const v = e.value
        if (typeof v === "boolean") return { c: v ? "true" : "false", t: BOOL }
        if (typeof v === "bigint") return { c: `(${v} : Int)`, t: BIG, r: { lo: v, hi: v } }
        if (typeof v === "number") {
          if (!Number.isSafeInteger(v))
            return this.fail(fn, e.start, "only safe integers are in the subset")
          return { c: `(${v} : Int)`, t: NUM, r: { lo: BigInt(v), hi: BigInt(v) } }
        }
        if (typeof v === "string") return { c: this.text(fn, e.start, v), t: STR }
        if (isNil(e) && want?.k === "opt") {
          this.absent(fn, e.start, scope, want, "null", "the value")
          return { c: "_root_.Option.none", t: want }
        }
        return this.fail(fn, e.start, "this literal is outside the subset")
      }
      case "Identifier": {
        const v = scope.get(e.name)
        if (v !== undefined) return { c: ident(e.name), t: v.t, r: v.r }
        if (e.name === "undefined" && want?.k === "opt") {
          this.absent(fn, e.start, scope, want, "undefined", "the value")
          return { c: "_root_.Option.none", t: want }
        }
        return this.fail(fn, e.start, `unknown name ${e.name}`)
      }
      case "TemplateLiteral": {
        const parts: string[] = []
        let m = false
        e.quasis.forEach((q, i) => {
          const text = q.value.cooked ?? this.fail(fn, q.start, "invalid escape in the template")
          if (text !== "") parts.push(this.text(fn, q.start, text))
          const x = e.expressions[i]
          if (x !== undefined) {
            const o = this.expr(fn, x, scope)
            m ||= o.m === true
            parts.push(this.stringOf(fn, x.start, o))
          }
        })
        return { c: parts.length === 0 ? '""' : `(${parts.join(" ++ ")})`, t: STR, m }
      }
      case "UnaryExpression": {
        const a = this.expr(fn, e.argument, scope, want)
        if (e.operator === "-" && isInt(a.t))
          return {
            ...a,
            c: `(-${a.c})`,
            r: arithmetic("-", { lo: 0n, hi: 0n }, rangeOf(a)),
          }
        if (e.operator === "!" && a.t.k === "bool") return { ...a, c: `(!${a.c})` }
        return this.fail(fn, e.start, `the operator ${e.operator} is outside the subset`)
      }
      case "BinaryExpression": {
        if (e.left.type === "PrivateIdentifier") return this.fail(fn, e.start, "outside the subset")
        if (e.operator === "==" || e.operator === "!=")
          return this.fail(fn, e.start, `${e.operator} is outside the subset; use ${e.operator}=`)
        const nc = nullCheck(e)
        if (nc !== undefined) {
          const v = scope.get(nc.name)
          if (v === undefined || v.t.k !== "opt")
            return this.fail(fn, e.start, `${nc.name} is not optional`)
          this.absent(fn, e.start, scope, v.t, nc.absent, nc.name)
          return { c: `${ident(nc.name)}.${nc.isNull ? "isNone" : "isSome"}`, t: BOOL }
        }
        if ((e.operator === "===" || e.operator === "!==") && (isNil(e.left) || isNil(e.right))) {
          const rightNil = isNil(e.right)
          const o = this.expr(fn, rightNil ? e.left : e.right, scope)
          if (o.t.k !== "opt")
            return this.fail(
              fn,
              e.start,
              "only optional values are compared with null or undefined",
            )
          this.absent(fn, e.start, scope, o.t, nil(rightNil ? e.right : e.left), "the value")
          return { ...o, c: `${o.c}.${e.operator === "===" ? "isNone" : "isSome"}`, t: BOOL }
        }
        const a = this.expr(fn, e.left, scope)
        return this.binary(fn, e.operator, a, e.right, scope, e.start, tail)
      }
      case "LogicalExpression": {
        if (e.operator === "??") {
          const a = this.expr(fn, e.left, scope)
          if (a.t.k !== "opt")
            return this.fail(fn, e.start, "?? needs an optional value on its left")
          if (isNil(e.right)) {
            const absent = nil(e.right)
            if (absent === "undefined") this.builtin(fn, e.start, scope, absent)
            return { ...a, t: { ...a.t, absent } }
          }
          const b = this.value(fn, e.right, scope, a.t.item, tail)
          const r = join(rangeOf({ t: a.t.item }), rangeOf(b))
          if (b.m !== true) return { c: `(${a.c}.getD ${b.c})`, t: a.t.item, m: a.m === true, r }
          const some = `| .some «.v» => ${this.lazy({ c: "«.v»", t: a.t.item })}`
          return {
            c: this.branch(a.t.item, `match ${a.c} with ${some} | .none => ${this.lazy(b)}`),
            t: a.t.item,
            m: true,
            r,
          }
        }
        const a = this.value(fn, e.left, scope, BOOL)
        const b = this.value(fn, e.right, scope, BOOL)
        if (b.m !== true) return { c: `(${a.c} ${e.operator} ${b.c})`, t: BOOL, m: a.m === true }
        const [yes, no] =
          e.operator === "&&"
            ? [this.lazy(b), "_root_.Pure.pure false"]
            : ["_root_.Pure.pure true", this.lazy(b)]
        return { c: this.branch(BOOL, `if ${a.c} then ${yes} else ${no}`), t: BOOL, m: true }
      }
      case "ConditionalExpression": {
        const c = this.value(fn, e.test, scope, BOOL)
        const x = this.expr(fn, e.consequent, scope, want, tail)
        const a = want === undefined ? x : this.fit(fn, e.consequent.start, x, want)
        const b = this.value(fn, e.alternate, scope, a.t, tail)
        const r = join(rangeOf(a), rangeOf(b))
        if (a.m !== true && b.m !== true)
          return { c: `(if ${c.c} then ${a.c} else ${b.c})`, t: a.t, m: c.m === true, r }
        return {
          c: this.branch(a.t, `if ${c.c} then ${this.lazy(a)} else ${this.lazy(b)}`),
          t: a.t,
          m: true,
          r,
        }
      }
      case "TSNonNullExpression": {
        const x = e.expression
        if (x.type === "MemberExpression" && x.computed) {
          const xs = this.expr(fn, x.object, scope)
          if (xs.t.k === "list") {
            const i = this.expr(fn, x.property, scope)
            if (!isInt(i.t)) return this.fail(fn, e.start, "an array index is a number")
            return { c: this.stuck(fn, `_root_.Ts.get ${xs.c} ${i.c}`), t: xs.t.item, m: true }
          }
        }
        const o = this.expr(fn, x, scope)
        if (o.t.k !== "opt")
          return this.fail(fn, e.start, "! applies to an optional value or xs[i]")
        return { c: this.stuck(fn, `_root_.Ts.unwrap ${o.c}`), t: o.t.item, m: true }
      }
      case "MemberExpression":
        return this.member(fn, e, scope)
      case "ArrayExpression": {
        const items = e.elements.map((x) =>
          x === null || x.type === "SpreadElement"
            ? this.fail(fn, e.start, "holes and spreads are outside the subset")
            : x,
        )
        if (want?.k === "tuple") {
          if (items.length !== want.items.length || items.length < 2)
            return this.fail(fn, e.start, "the value has another type than its place")
          const ps = items.map((x, k) => {
            const t = want.items[k]
            return t === undefined
              ? this.fail(fn, x.start, "the tuple has no such element")
              : this.value(fn, x, scope, t, tail)
          })
          return {
            c: `(${ps.map((p) => p.c).join(", ")})`,
            t: want,
            m: ps.some((p) => p.m === true),
          }
        }
        const first = items[0]
        const item =
          want?.k === "list"
            ? want.item
            : first === undefined
              ? undefined
              : this.expr(fn, first, scope).t
        if (item === undefined) return this.fail(fn, e.start, "annotate the type of an empty array")
        const parts = items.map((x) => this.value(fn, x, scope, item, tail))
        return {
          c: `[${parts.map((p) => p.c).join(", ")}]`,
          t: { k: "list", item },
          m: parts.some((p) => p.m === true),
        }
      }
      case "ObjectExpression":
        return this.object(fn, e, scope, want, tail)
      case "CallExpression":
        return this.call(fn, e, scope, want, tail)
      default:
        return this.fail(fn, e.start, `${e.type} is outside the subset`)
    }
  }

  private object(
    fn: Fn,
    e: Extract<Expression, { type: "ObjectExpression" }>,
    scope: Scope,
    want: TsType | undefined,
    tail: boolean,
  ): Out {
    const entries = new Map<string, Expression>()
    for (const p of e.properties) {
      if (p.type !== "Property" || p.kind !== "init" || p.method || p.computed)
        return this.fail(fn, p.start, "only plain properties are in the subset")
      const k =
        p.key.type === "Identifier"
          ? p.key.name
          : p.key.type === "Literal" && typeof p.key.value === "string"
            ? p.key.value
            : this.fail(fn, p.start, "property keys must be names")
      if (k === "__proto__" || entries.has(k))
        return this.fail(fn, p.start, `the property ${k} is not a field of its own`)
      entries.set(k, p.value)
    }
    let m = false
    const fieldOf = (f: FieldType): string => {
      const x = entries.get(f.key)
      if (x === undefined) return this.fail(fn, e.start, `the field ${f.key} is missing`)
      if (f.lift !== undefined) return this.fail(fn, x.start, `the field ${f.key} has a Nat inside`)
      const o = this.value(fn, x, scope, f.type, tail)
      const c = f.nat ? this.nat(fn, o) : o.c
      m ||= o.m === true || c.startsWith("(←")
      return c
    }
    const only = (fields: readonly FieldType[], tag: string | undefined, ts: string): void => {
      for (const k of entries.keys())
        if (k !== tag && !fields.some((f) => f.key === k))
          this.fail(fn, e.start, `${ts} has no field ${k}`)
    }
    if (want?.k === "struct") {
      only(want.fields, undefined, want.ts)
      const fields = want.fields.map((f) => `${ident(f.lean)} := ${fieldOf(f)}`).join(", ")
      return { c: `({ ${fields} } : ${leanType(want)})`, t: want, m }
    }
    if (want?.k === "ind") {
      const tag = entries.get(want.tagKey)
      if (tag === undefined || tag.type !== "Literal" || typeof tag.value !== "string")
        return this.fail(
          fn,
          e.start,
          `the ${want.tagKey} of an inductive value must be a string literal`,
        )
      const name = tag.value
      const v = want.variants.find((x) => x.name === name)
      if (v === undefined) return this.fail(fn, e.start, `${want.ts} has no constructor ${name}`)
      only(v.fields, want.tagKey, `the constructor ${name} of ${want.ts}`)
      const args = v.fields.map((f) => ` ${fieldOf(f)}`).join("")
      return { c: `(${leanType(want)}.${ident(name)}${args})`, t: want, m }
    }
    return this.fail(
      fn,
      e.start,
      "an object literal needs a structure or inductive type from its context",
    )
  }

  private member(fn: Fn, e: Extract<Expression, { type: "MemberExpression" }>, scope: Scope): Out {
    if (e.optional) return this.fail(fn, e.start, "?. is outside the subset")
    const o = this.expr(fn, e.object, scope)
    const m = o.m === true
    const read = (c: string, f: FieldType): Out =>
      f.nat
        ? { c: `(${c} : Int)`, t: f.type, m, r: { lo: 0n, hi: rangeOf({ t: f.type }).hi } }
        : { c: f.lift === undefined ? c : `(${f.lift} ${c})`, t: f.type, m }
    if (e.computed) {
      if (o.t.k === "tuple") {
        const p = e.property
        if (p.type !== "Literal" || typeof p.value !== "number")
          return this.fail(fn, e.start, "a tuple is indexed by a number literal")
        const t = o.t.items[p.value]
        if (t === undefined) return this.fail(fn, e.start, "the tuple has no such element")
        return { c: tupleProj(o.c, p.value, o.t.items.length), t, m }
      }
      if (o.t.k === "list") {
        const i = this.expr(fn, e.property, scope)
        if (!isInt(i.t)) return this.fail(fn, e.start, "an array index is a number")
        if (o.t.item.k === "opt")
          return this.fail(fn, e.start, "an element that may be absent is not read by its index")
        return {
          c: `(_root_.Ts.index ${o.c} ${i.c})`,
          t: { k: "opt", item: o.t.item, absent: "undefined" },
          m: m || i.m === true,
        }
      }
      return this.fail(fn, e.start, "only arrays and tuples are indexed")
    }
    if (e.property.type !== "Identifier") return this.fail(fn, e.start, "outside the subset")
    const name = e.property.name
    if (name === "length") {
      if (o.t.k === "list") return { c: `(_root_.Ts.length ${o.c})`, t: NUM, m, r: LENGTH }
      if (o.t.k === "str") return { c: `(_root_.Ts.strLength ${o.c})`, t: NUM, m, r: LENGTH }
    }
    if (o.t.k === "struct") {
      const f = o.t.fields.find((x) => x.key === name)
      if (f === undefined) return this.fail(fn, e.start, `${o.t.ts} has no field ${name}`)
      return read(`${o.c}.${ident(f.lean)}`, f)
    }
    if (o.t.k === "ind" && o.t.variants.length === 1) {
      const v = o.t.variants[0]
      const f = v?.fields.find((x) => x.key === name)
      if (f !== undefined && e.object.type === "Identifier")
        return read(ident(`${e.object.name}.${f.key}`), f)
    }
    return this.fail(fn, e.start, `the property ${name} is outside the subset`)
  }

  private arrow(
    fn: Fn,
    a: Expression | undefined,
    scope: Scope,
    params: readonly TsType[],
    ret: TsType | undefined,
    tail: boolean,
  ): Out & { readonly ps: string } {
    if (a === undefined || a.type !== "ArrowFunctionExpression" || a.async)
      return this.fail(fn, a?.start ?? 0, "the argument must be an arrow function")
    if (a.params.length !== params.length)
      return this.fail(fn, a.start, `the arrow function takes ${params.length} parameters`)
    const inner = new Map(scope)
    const names = a.params.map((p, k) => {
      if (p.type !== "Identifier") return this.fail(fn, p.start, "arrow parameters must be names")
      const t = params[k]
      if (t === undefined) return this.fail(fn, p.start, "outside the subset")
      inner.set(p.name, { t, mutable: false, local: false })
      return `(${ident(p.name)} : ${leanType(t)})`
    })
    let body: Expression
    if (a.body.type === "BlockStatement") {
      const only = a.body.body[0]
      if (a.body.body.length !== 1 || only?.type !== "ReturnStatement" || only.argument === null)
        return this.fail(
          fn,
          a.start,
          "the arrow function body must be one expression or one return",
        )
      body = only.argument
    } else body = a.body
    const out =
      ret === undefined
        ? this.expr(fn, body, inner, undefined, tail)
        : this.value(fn, body, inner, ret, tail)
    return { ...out, ps: names.join(" ") }
  }

  /** The call of `pure`, or of the function `monadic` when the arrow function `a` has a nested action. */
  private each(
    fn: Fn,
    xs: Out,
    a: Out & { readonly ps: string },
    pure: string,
    monadic: string,
    t: TsType,
    init?: Out,
  ): Out {
    const from = init === undefined ? "" : ` ${init.c}`
    if (a.m !== true)
      return {
        c:
          init === undefined
            ? `(${xs.c}.${pure} fun ${a.ps} => ${a.c})`
            : `(${xs.c}.${pure} (fun ${a.ps} => ${a.c})${from})`,
        t,
        m: xs.m === true || init?.m === true,
      }
    const f = `(fun ${a.ps} => (${this.lazy(a)} : _root_.Ts.M ${leanType(a.t)}))`
    return {
      c: this.lifted(fn, `_root_.List.${monadic} ${f}${from} ${xs.c}`),
      t,
      m: true,
    }
  }

  private args(fn: Fn, c: CallExpression): Expression[] {
    return c.arguments.map((a) =>
      a.type === "SpreadElement"
        ? this.fail(fn, a.start, "spread arguments are outside the subset")
        : a,
    )
  }

  private call(
    fn: Fn,
    c: CallExpression,
    scope: Scope,
    want: TsType | undefined,
    tail: boolean,
  ): Out {
    if (c.optional) return this.fail(fn, c.start, "?. is outside the subset")
    const f = c.callee
    const args = this.args(fn, c)
    if (f.type === "Identifier") {
      if (f.name === "BigInt" || f.name === "Number") {
        this.builtin(fn, c.start, scope, f.name)
        const x = args[0]
        if (args.length !== 1 || x === undefined)
          return this.fail(fn, c.start, `${f.name} takes one argument`)
        const o = this.expr(fn, x, scope)
        if (!isInt(o.t)) return this.fail(fn, c.start, `${f.name} converts a number or a bigint`)
        const r = rangeOf(o)
        return f.name === "BigInt" ? { ...o, t: BIG, r } : this.num(fn, o.c, r, o.m === true, tail)
      }
      if (f.name === "String") {
        this.builtin(fn, c.start, scope, f.name)
        const x = args[0]
        if (args.length !== 1 || x === undefined)
          return this.fail(fn, c.start, "String takes one argument")
        const o = this.expr(fn, x, scope)
        return { c: this.stringOf(fn, c.start, o), t: STR, m: o.m === true }
      }
      const target = this.fns.get(f.name)
      if (target === undefined)
        return this.fail(fn, c.start, `${f.name} is not a model function of this module`)
      if (scope.has(f.name))
        return this.fail(fn, c.start, `${f.name} is a variable of the function`)
      if (args.length !== target.params.length)
        return this.fail(fn, c.start, `${f.name} takes ${target.params.length} arguments`)
      let m = target.fails
      const parts = args.map((a, k) => {
        const p = target.params[k]
        if (p === undefined) return this.fail(fn, c.start, "outside the subset")
        const x = this.value(fn, a, scope, p.type)
        const code = p.nat ? this.nat(fn, x) : x.c
        m ||= x.m === true || code.startsWith("(←")
        return code
      })
      const call = `${ident(target.name)}${parts.map((p) => ` ${p}`).join("")}`
      if (target.stuck) fn.stuck = true
      if (target.checked) fn.checked = true
      const result = target.fails ? this.lifted(fn, call) : `(${call})`
      if (!target.loose) return { c: result, t: target.ret, m }
      if (tail && target.ret.k === "num")
        return this.num(fn, result, { lo: undefined, hi: undefined }, m, tail)
      fn.checked = true
      const p = `fun «.v» => ${safeProp(target.ret, "«.v»")}`
      return { c: this.stuck(fn, `_root_.Ts.checked (${p}) ${result}`), t: target.ret, m: true }
    }
    if (f.type !== "MemberExpression" || f.computed || f.property.type !== "Identifier")
      return this.fail(fn, c.start, "this call is outside the subset")
    const m = f.property.name
    if (f.object.type === "Identifier" && f.object.name === "Math" && !scope.has("Math")) {
      this.builtin(fn, c.start, scope, "Math")
      if ((m === "floor" || m === "trunc") && args.length === 1) {
        const d = args[0]
        if (d?.type === "BinaryExpression" && d.operator === "/") {
          const a = this.value(fn, d.left, scope, NUM)
          const b = this.value(fn, d.right, scope, NUM)
          const [x, y] = [rangeOf(a), rangeOf(b)]
          const positive = x.lo !== undefined && x.lo >= 0n && y.lo !== undefined && y.lo >= 0n
          const op = m === "floor" ? "floorDiv" : "truncDiv"
          return {
            c: this.stuck(fn, `_root_.Ts.${op} ${a.c} ${b.c}`),
            t: NUM,
            m: true,
            r: positive ? { lo: 0n, hi: x.hi } : SAFE,
          }
        }
        return this.fail(fn, c.start, `Math.${m} is only in the form Math.${m}(a / b)`)
      }
      if ((m === "max" || m === "min") && args.length === 2) {
        const [x, y] = args
        if (x === undefined || y === undefined) return this.fail(fn, c.start, "outside the subset")
        const a = this.value(fn, x, scope, NUM)
        const b = this.value(fn, y, scope, NUM)
        const [p, q] = [rangeOf(a), rangeOf(b)]
        return {
          c: m === "max" ? `(_root_.Max.max ${a.c} ${b.c})` : `(_root_.Min.min ${a.c} ${b.c})`,
          t: NUM,
          m: a.m === true || b.m === true,
          r:
            m === "max"
              ? { lo: most(p.lo, q.lo), hi: most(p.hi, q.hi) }
              : { lo: least(p.lo, q.lo), hi: least(p.hi, q.hi) },
        }
      }
      if (m === "abs" && args.length === 1 && args[0] !== undefined) {
        const a = this.value(fn, args[0], scope, NUM)
        return {
          c: `(_root_.Ts.abs ${a.c})`,
          t: NUM,
          m: a.m === true,
          r: { lo: 0n, hi: rangeOf(a).lo === 0n ? rangeOf(a).hi : MAX_SAFE },
        }
      }
      return this.fail(fn, c.start, `Math.${m} is outside the subset`)
    }
    const o = this.expr(fn, f.object, scope)
    if (
      o.t.k === "str" &&
      (m === "startsWith" || m === "endsWith" || m === "includes") &&
      args.length === 1
    ) {
      const x = args[0]
      if (x === undefined) return this.fail(fn, c.start, "outside the subset")
      const a = this.value(fn, x, scope, STR)
      return {
        c: `(_root_.Ts.${m} ${o.c} ${a.c})`,
        t: BOOL,
        m: o.m === true || a.m === true,
      }
    }
    if (o.t.k !== "list") return this.fail(fn, c.start, `the method ${m} is outside the subset`)
    const item = o.t.item
    if (m === "includes" && args.length === 1 && args[0] !== undefined) {
      const a = this.value(fn, args[0], scope, item)
      if (!isValue(item))
        return this.fail(fn, c.start, "includes compares the references of two objects")
      return {
        c: isEnum(item) ? `(_root_.Ts.mem ${o.c} ${a.c})` : `(${o.c}.contains ${a.c})`,
        t: BOOL,
        m: o.m === true || a.m === true,
      }
    }
    if (m === "map" && args.length === 1) {
      const ret = want?.k === "list" ? want.item : undefined
      const a = this.arrow(fn, args[0], scope, [item], ret, tail)
      return this.each(fn, o, a, "map", "mapM", { k: "list", item: a.t })
    }
    if ((m === "filter" || m === "some" || m === "every") && args.length === 1) {
      const a = this.arrow(fn, args[0], scope, [item], BOOL, false)
      if (m === "filter") return this.each(fn, o, a, "filter", "filterM", o.t)
      return m === "some"
        ? this.each(fn, o, a, "any", "anyM", BOOL)
        : this.each(fn, o, a, "all", "allM", BOOL)
    }
    if (m === "reduce" && args.length === 2 && args[1] !== undefined) {
      const init = this.expr(fn, args[1], scope, want)
      const a = this.arrow(fn, args[0], scope, [init.t, item], init.t, false)
      return this.each(fn, o, a, "foldl", "foldlM", init.t, init)
    }
    return this.fail(fn, c.start, `the method ${m} is outside the subset`)
  }
}

function isEnum(t: TsType): boolean {
  return t.k === "enum" || (t.k === "opt" && isEnum(t.item))
}

type AnyNode = { readonly type: string } & Readonly<Record<string, unknown>>

function isAnyNode(x: unknown): x is AnyNode {
  return typeof x === "object" && x !== null && typeof Reflect.get(x, "type") === "string"
}

function walk(node: unknown, visit: (n: AnyNode) => void): void {
  if (Array.isArray(node)) {
    for (const x of node) walk(x, visit)
    return
  }
  if (typeof node !== "object" || node === null) return
  if (isAnyNode(node)) visit(node)
  for (const [k, v] of Object.entries(node)) if (k !== "parent") walk(v, visit)
}

/** The names that the code assigns to, and the arrays it pushes to. */
export function assignedNames(node: unknown): Set<string> {
  const out = new Set<string>()
  walk(node, (n) => {
    const target =
      n.type === "AssignmentExpression"
        ? n["left"]
        : n.type === "UpdateExpression"
          ? n["argument"]
          : null
    for (const name of target === null ? [] : assignedIn(target)) out.add(name)
    const pushed = pushTarget(n)
    if (pushed !== undefined) out.add(pushed)
  })
  return out
}

function assignedIn(target: unknown): string[] {
  return isAnyNode(target) && target.type === "MemberExpression"
    ? assignedIn(target["object"])
    : bound(target)
}

type Name = AnyNode & { readonly name: string }

function isName(n: unknown): n is Name {
  return isAnyNode(n) && n.type === "Identifier" && typeof n["name"] === "string"
}

/** The variables that an expression or a statement reads or assigns. */
function identifiers(node: unknown): Set<string> {
  const out = new Set<string>()
  const visit = (n: unknown): void => {
    if (Array.isArray(n)) return n.forEach(visit)
    if (!isAnyNode(n)) return
    if (isName(n)) {
      out.add(n.name)
      return
    }
    for (const [k, v] of Object.entries(n)) {
      if (k === "parent" || k === "typeAnnotation" || k === "returnType") continue
      if (k === "property" && n.type === "MemberExpression" && n["computed"] !== true) continue
      if (k === "key" && n.type === "Property" && n["computed"] !== true) continue
      visit(v)
    }
  }
  visit(node)
  return out
}

/** The names that a pattern binds. */
export function bound(id: unknown): string[] {
  if (!isAnyNode(id)) return []
  if (isName(id)) return [id.name]
  if (id.type === "ArrayPattern" && Array.isArray(id["elements"]))
    return id["elements"].flatMap(bound)
  if (id.type === "ObjectPattern" && Array.isArray(id["properties"]))
    return id["properties"].flatMap((p: unknown) =>
      isAnyNode(p) ? bound(p.type === "Property" ? p["value"] : p["argument"]) : [],
    )
  if (id.type === "AssignmentPattern") return bound(id["left"])
  if (id.type === "RestElement") return bound(id["argument"])
  return []
}

/** The names of the declarations and the imports anywhere in a program. */
export function declaredNames(program: unknown): Set<string> {
  const out = new Set<string>()
  walk(program, (n) => {
    if (n.type === "VariableDeclarator") for (const name of bound(n["id"])) out.add(name)
    else if (n.type.startsWith("Import") && n.type.endsWith("Specifier"))
      for (const name of bound(n["local"])) out.add(name)
    else if (n.type.endsWith("Declaration") && isName(n["id"])) out.add(n["id"].name)
  })
  return out
}

/** The globals that a translation gives their meaning in JavaScript. */
export const BUILTINS: readonly string[] = [
  ...ERRORS,
  "BigInt",
  "Math",
  "Number",
  "String",
  "undefined",
]

const LOOPS: ReadonlySet<string> = new Set(["ForStatement", "ForOfStatement", "WhileStatement"])

/** A `break` that leaves the `switch` around the statement. */
function breaks(node: unknown): boolean {
  if (Array.isArray(node)) return node.some(breaks)
  if (!isAnyNode(node)) return false
  if (node.type === "BreakStatement") return true
  if (LOOPS.has(node.type) || node.type === "SwitchStatement") return false
  return Object.entries(node).some(([k, v]) => k !== "parent" && breaks(v))
}

/** The name of the array that a call pushes to. */
function pushTarget(n: AnyNode): string | undefined {
  const callee = n.type === "CallExpression" ? n["callee"] : undefined
  if (!isAnyNode(callee) || callee.type !== "MemberExpression" || callee["computed"] === true)
    return undefined
  const { object, property } = callee
  return isName(object) && isName(property) && property.name === "push" ? object.name : undefined
}

/** An expression whose value is an array that nothing else refers to. */
function isFresh(e: unknown): boolean {
  if (!isAnyNode(e)) return false
  if (e.type === "ArrayExpression") return true
  if (e.type === "ConditionalExpression") return isFresh(e["consequent"]) && isFresh(e["alternate"])
  const callee = e.type === "CallExpression" ? e["callee"] : undefined
  if (!isAnyNode(callee) || callee.type !== "MemberExpression") return false
  const { property } = callee
  return isName(property) && (property.name === "map" || property.name === "filter")
}

interface Use {
  readonly at: number
  readonly path: readonly AnyNode[]
}

function start(n: AnyNode): number {
  return Number(n["start"])
}

/** The outermost loop of `path` inside the innermost block that declares the variable. */
function loopOf(
  path: readonly AnyNode[],
  declared: readonly (readonly AnyNode[])[],
): AnyNode | undefined {
  const scopes = declared.map((p) => p.findLastIndex((n, i) => path[i] === n))
  const depth = declared.length === 1 ? (scopes[0] ?? -1) : -1
  return path.find((n, i) => i > depth && LOOPS.has(n.type))
}

/** A `push` to an array that another variable, array or object of the function may refer to. */
function sharedPush(body: unknown): { readonly name: string; readonly at: number } | undefined {
  const pushes = new Map<string, number[]>()
  walk(body, (n) => {
    const name = pushTarget(n)
    if (name !== undefined) pushes.set(name, [...(pushes.get(name) ?? []), start(n)])
  })
  if (pushes.size === 0) return undefined
  const declared = new Map<string, (readonly AnyNode[])[]>()
  const uses = new Map<string, Use[]>()
  const stale = new Set<string>()
  const visit = (n: unknown, path: readonly AnyNode[], key: string): void => {
    if (Array.isArray(n)) {
      for (const x of n) visit(x, path, key)
      return
    }
    if (!isAnyNode(n)) return
    const parent = path[path.length - 1]
    if (isName(n)) {
      if (pushes.has(n.name) && parent !== undefined && escapes(n.name, path, key))
        uses.set(n.name, [...(uses.get(n.name) ?? []), { at: start(n), path }])
      return
    }
    if (n.type === "VariableDeclarator")
      for (const name of bound(n["id"]))
        if (pushes.has(name)) {
          declared.set(name, [...(declared.get(name) ?? []), path])
          if (!isName(n["id"]) || !isFresh(n["init"])) stale.add(name)
        }
    if (n.type === "AssignmentExpression" && isName(n["left"]) && !isFresh(n["right"]))
      stale.add(n["left"].name)
    for (const [k, v] of Object.entries(n)) {
      if (k === "parent" || k === "typeAnnotation" || k === "returnType") continue
      if (k === "property" && n.type === "MemberExpression" && n["computed"] !== true) continue
      if (k === "key" && n.type === "Property" && n["computed"] !== true) continue
      if (k === "id" && n.type === "VariableDeclarator") continue
      visit(v, [...path, n], k)
    }
  }
  visit(body, [], "")
  for (const [name, at] of pushes) {
    const first = at[0] ?? 0
    if (stale.has(name)) return { name, at: first }
    for (const use of uses.get(name) ?? []) {
      const loop = loopOf(use.path, declared.get(name) ?? [])
      const later = at.find(
        (p) => p > use.at || (loop !== undefined && p >= start(loop) && p < Number(loop["end"])),
      )
      if (later !== undefined && !replaced(name, use.path)) return { name, at: later }
    }
  }
  return undefined
}

/** The use at the end of `path` stores the array in another value, or a loop over it runs at the same time. */
function escapes(name: string, path: readonly AnyNode[], key: string): boolean {
  const parent = path[path.length - 1]
  if (parent === undefined) return false
  if (parent.type === "MemberExpression" && key === "object") return false
  if (parent.type === "AssignmentExpression" && key === "left") return false
  if (parent.type === "ForOfStatement" && key === "right")
    return assignedNames(parent["body"]).has(name)
  return (
    path.some((n) => n.type === "ArrowFunctionExpression") ||
    !path.some((n) => n.type === "ReturnStatement")
  )
}

/** The statement after the one of `path` assigns another array to the variable. */
function replaced(name: string, path: readonly AnyNode[]): boolean {
  const i = path.findLastIndex((n) => n.type === "ExpressionStatement")
  const block = path[i - 1]
  const statements: unknown = block?.type === "BlockStatement" ? block["body"] : undefined
  if (!Array.isArray(statements) || path[i] === undefined) return false
  const next: unknown = statements[statements.indexOf(path[i]) + 1]
  if (!isAnyNode(next) || next.type !== "ExpressionStatement") return false
  const e = next["expression"]
  return (
    isAnyNode(e) &&
    e.type === "AssignmentExpression" &&
    e["operator"] === "=" &&
    isName(e["left"]) &&
    e["left"].name === name
  )
}

export function astHash(node: unknown): string {
  return JSON.stringify(node, (k, v: unknown) =>
    k === "start" || k === "end" || k === "parent" || k === "range" || k === "loc"
      ? undefined
      : typeof v === "bigint"
        ? `${v}n`
        : v,
  )
}
