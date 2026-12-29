import { parseSync, visitorKeys } from "oxc-parser"

export interface AstNode extends Record<string, unknown> {
  type: string
  start: number
  end: number
}

export function isNode(value: unknown): value is AstNode {
  return (
    typeof value === "object" &&
    value !== null &&
    "type" in value &&
    typeof value.type === "string" &&
    "start" in value &&
    typeof value.start === "number" &&
    "end" in value &&
    typeof value.end === "number"
  )
}

export function nodes(value: unknown): AstNode[] {
  return (Array.isArray(value) ? value : [value]).filter(isNode)
}

export function childNodes(node: AstNode): AstNode[] {
  return (visitorKeys[node.type] ?? []).flatMap((key) => nodes(node[key]))
}

/** A declaration without a value at run time. */
export function isTypeOnly(node: AstNode): boolean {
  return (
    node.type === "TSTypeAliasDeclaration" ||
    node.type === "TSInterfaceDeclaration" ||
    node.type === "TSDeclareFunction" ||
    node["declare"] === true
  )
}

export function parseTypeScript(code: string): ReturnType<typeof parseSync> {
  const parsed = parseSync("module.ts", code, { sourceType: "module" })
  const error = parsed.errors[0]
  if (error) throw new Error(`The generated TypeScript does not parse: ${error.message}`)
  return parsed
}

/**
 * Replaces the type syntax of a module with spaces, so that each remaining token keeps its line and column.
 * Syntax with a meaning at run time, such as an enum, is an error.
 */
export function eraseTypes(code: string): string {
  let result = ""
  let copied = 0
  const blank = (start: number, end: number, first = " ") => {
    result +=
      code.slice(copied, start) + first + code.slice(start + 1, end).replace(/[^\r\n]/g, " ")
    copied = end
  }
  let erasedStatements = 0
  // A semicolon keeps the statements around an erased one apart.
  const blankStatement = (node: AstNode) => {
    erasedStatements++
    blank(node.start, node.end, ";")
  }
  const blankSpecifiers = (node: AstNode, kind: "importKind" | "exportKind") => {
    for (const specifier of nodes(node["specifiers"])) {
      if (specifier[kind] !== "type") continue
      const comma = /^\s*,/.exec(code.slice(specifier.end, node.end))?.[0].length ?? 0
      blank(specifier.start, specifier.end + comma)
    }
  }
  const blankMark = (mark: string, from: number, end: number) => {
    const at = code.indexOf(mark, from)
    if (at >= 0 && at < end) blank(at, at + 1)
  }
  const checkPostfix = (end: number) => {
    if (/^[ \t]*(?:\/\/[^\r\n]*)?[\r\n]\s*[([`]/u.test(code.slice(end))) {
      const line = code.slice(0, end).split("\n").length
      throw new Error(
        `Cannot erase type syntax before a newline and '(', '[' or '\`' at line ${line}`,
      )
    }
  }
  const visit = (node: AstNode): void => {
    switch (node.type) {
      case "ImportDeclaration":
        if (node["importKind"] === "type") blankStatement(node)
        else blankSpecifiers(node, "importKind")
        return
      case "ExportAllDeclaration":
        if (node["exportKind"] === "type") blankStatement(node)
        return
      case "ExportNamedDeclaration": {
        const declaration = node["declaration"]
        if (node["exportKind"] === "type" || (isNode(declaration) && isTypeOnly(declaration)))
          blankStatement(node)
        else if (isNode(declaration)) visit(declaration)
        else blankSpecifiers(node, "exportKind")
        return
      }
      case "TSTypeAnnotation":
      case "TSTypeParameterDeclaration":
      case "TSTypeParameterInstantiation":
        checkPostfix(node.end)
        blank(node.start, node.end)
        return
      case "TSAsExpression":
      case "TSSatisfiesExpression":
      case "TSNonNullExpression":
      case "TSInstantiationExpression":
        checkPostfix(node.end)
        for (const expression of nodes(node["expression"])) {
          visit(expression)
          blank(expression.end, node.end)
        }
        return
      case "TSTypeAssertion":
        for (const expression of nodes(node["expression"])) {
          blank(node.start, expression.start)
          visit(expression)
        }
        return
      case "Identifier":
        // The span of a binding includes its marks and its type annotation.
        if (node["optional"] === true)
          blankMark("?", node.start + String(node["name"]).length, node.end)
        break
      case "VariableDeclarator":
        if (node["definite"] === true)
          for (const id of nodes(node["id"]))
            blankMark("!", id.start + String(id["name"]).length, id.end)
        break
    }
    if (isTypeOnly(node)) blankStatement(node)
    else if (node.type.startsWith("TS")) {
      const line = code.slice(0, node.start).split("\n").length
      throw new Error(`Cannot erase ${node.type} at line ${line} of the generated TypeScript`)
    } else for (const child of childNodes(node).toSorted((a, b) => a.start - b.start)) visit(child)
  }
  const tsStatements = nodes(parseTypeScript(code).program.body)
  for (const statement of tsStatements) visit(statement)
  result += code.slice(copied)
  const parsedJs = parseSync("module.js", result, { sourceType: "module" })
  const error = parsedJs.errors[0]
  if (error) throw new Error(`The erased module does not parse as JavaScript: ${error.message}`)
  const expectedKept =
    tsStatements.filter((s) => s.type !== "EmptyStatement").length - erasedStatements
  const actualKept = nodes(parsedJs.program.body).filter((s) => s.type !== "EmptyStatement").length
  if (actualKept !== expectedKept)
    throw new Error("Erasing type syntax changed the statement boundaries of the module")
  return result
}
