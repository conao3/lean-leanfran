import { type AstNode, childNodes, isNode, isTypeOnly, nodes, parseTypeScript } from "./erase.ts"

interface Declaration {
  names: string[]
  text: string
  exported: boolean
  references: Set<string>
}

/** The children of a type that name a property, a parameter or a label instead of a declaration. */
const LABELS: Readonly<Record<string, string>> = {
  TSPropertySignature: "key",
  TSMethodSignature: "key",
  TSQualifiedName: "right",
  TSTypeParameter: "name",
  TSNamedTupleMember: "label",
}

/** Adds the names that the type syntax below a node refers to. */
function collect(node: AstNode, names: Set<string>): void {
  const label = node["computed"] === true ? undefined : node[LABELS[node.type] ?? ""]
  const children = childNodes(node).filter((child) => child !== label)
  // An identifier with a type annotation is a parameter.
  if (node.type === "Identifier" && !children.length) names.add(String(node["name"]))
  for (const child of children) collect(child, names)
}

function references(...values: unknown[]): Set<string> {
  const names = new Set<string>()
  for (const node of values.flatMap(nodes)) collect(node, names)
  return names
}

function nameOf(node: unknown): string {
  return isNode(node) ? String(node["name"]) : ""
}

/** The declaration file of a generated module, whose exports have explicit types. */
export function declarationFile(code: string): string {
  const { program, comments } = parseTypeScript(code)
  const docs = comments.filter((c) => c.type === "Block" && c.value.startsWith("*"))
  const slice = (from: AstNode, to: AstNode = from) => code.slice(from.start, to.end)
  const declarations: Declaration[] = []
  let previous = 0
  for (const statement of nodes(program.body)) {
    const doc = docs
      .filter((c) => c.start >= previous && c.end <= statement.start)
      .map((c) => code.slice(c.start, c.end) + "\n")
      .join("")
    previous = statement.end
    const exported = statement.type.startsWith("Export")
    const node = exported ? statement["declaration"] : statement
    const add = (names: string[], text: string, used: Set<string>) =>
      declarations.push({
        names,
        text: doc + (exported ? "export " : "") + text,
        exported,
        references: used,
      })
    if (!isNode(node)) {
      const used = references(statement["specifiers"])
      declarations.push({ names: [], text: slice(statement), exported, references: used })
    } else if (node.type === "ImportDeclaration") {
      const names = nodes(node["specifiers"]).map((specifier) => nameOf(specifier["local"]))
      add(names, slice(node), new Set())
    } else if (isTypeOnly(node)) add([nameOf(node["id"])], slice(node), references(node))
    else if (node.type === "FunctionDeclaration") {
      const { id, typeParameters, params, returnType } = node
      if (!isNode(returnType)) throw new Error(`The function ${nameOf(id)} has no return type`)
      const text = `declare ${slice(node, returnType)}`
      add([nameOf(id)], text, references(typeParameters, params, returnType))
    } else if (node.type === "VariableDeclaration") {
      for (const { id } of nodes(node["declarations"])) {
        if (!isNode(id)) continue
        const type = id["typeAnnotation"]
        if (isNode(type)) add([nameOf(id)], `declare const ${slice(id)}`, references(type))
        else if (exported) throw new Error(`The constant ${nameOf(id)} has no type`)
      }
    } else if (exported) throw new Error(`Cannot declare ${node.type}`)
  }
  const kept = new Set(declarations.filter(({ exported }) => exported))
  // A set visits the declarations that the loop adds to it.
  for (const { references: used } of kept)
    for (const declaration of declarations)
      if (declaration.names.some((name) => used.has(name))) kept.add(declaration)
  const header = /^\/\/.*\n/.exec(code)?.[0] ?? ""
  const body = declarations.filter((declaration) => kept.has(declaration))
  const trailer = body.some(({ exported }) => exported) ? "" : "export {}\n"
  return `${header}${body.map(({ text }) => text + "\n").join("")}${trailer}`
}
