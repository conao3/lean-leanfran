package verify

import (
	"fmt"
	"go/ast"
	"go/token"
	"go/types"
	"slices"
	"strconv"
	"strings"
)

type Definition struct {
	Model       *Function
	Source      string
	Fallible    bool
	Imports     []string
	TypeImports []string
	// Host has the Go types of the parameters and the results, empty if generated code cannot call the function.
	Host      string
	Err       error
	errorPair bool
}

type translation struct {
	model   *Function
	def     *Definition
	resolve func(*types.Func, token.Pos) *Definition
	locals  map[types.Object]string
	fresh   map[types.Object]bool
	depth   int
	count   int
	effects int
	body    strings.Builder
	result  *types.Tuple
}

type unsupported struct{ error }

func (t *translation) reject(node ast.Node, format string, args ...any) {
	panic(unsupported{t.model.problem(node.Pos(), format, args...)})
}

func (d *Definition) Module() string {
	return ModelModule(d.Model.Package) + ".F_" + d.Model.Decl.Name.Name
}

func Definitions(models []*Function) []*Definition {
	byName := make(map[string]*Function)
	for _, m := range models {
		byName[m.Name()] = m
	}
	compiled := make(map[*Function]*Definition)
	active := make(map[*Function]bool)
	var ordered []*Definition
	var compile func(*Function) *Definition
	compile = func(m *Function) *Definition {
		if d := compiled[m]; d != nil {
			return d
		}
		active[m] = true
		d := &Definition{Model: m, Err: m.Err}
		if d.Err == nil {
			t := translation{model: m, def: d, locals: make(map[types.Object]string), fresh: make(map[types.Object]bool)}
			t.resolve = func(fn *types.Func, pos token.Pos) *Definition {
				callee := byName[ModelModule(fn.Pkg().Path())+"."+fn.Name()]
				if callee == nil || fn.Signature().Recv() != nil {
					panic(unsupported{m.problem(pos, "call to unmodeled function %s", fn.FullName())})
				}
				if active[callee] {
					panic(unsupported{m.problem(pos, "recursive model call to %s", fn.FullName())})
				}
				result := compile(callee)
				if result.Err != nil {
					panic(unsupported{m.problem(pos, "call to unextracted model %s", fn.FullName())})
				}
				return result
			}
			d.Err = t.translate()
		}
		delete(active, m)
		compiled[m] = d
		ordered = append(ordered, d)
		return d
	}
	for _, m := range models {
		compile(m)
	}
	return ordered
}

func (t *translation) translate() (err error) {
	defer func() {
		if caught := recover(); caught != nil {
			if rejected, ok := caught.(unsupported); ok {
				err = rejected.error
				return
			}
			panic(caught)
		}
	}()
	fn := t.model.Decl
	if t.model.Info == nil || fn.Body == nil || fn.Type.TypeParams != nil || !dotted.MatchString(fn.Name.Name) {
		t.reject(fn, "expected a typed, non-generic Go function with a body and an ASCII name")
	}
	obj, ok := t.model.Info.Defs[fn.Name].(*types.Func)
	if !ok {
		t.reject(fn, "cannot resolve Go function")
	}
	sig := obj.Signature()
	if sig.Variadic() {
		t.reject(fn, "variadic function")
	}
	t.result = sig.Results()
	n := t.result.Len()
	if n == 2 && types.Identical(t.result.At(1).Type(), types.Universe.Lookup("error").Type()) {
		t.def.Fallible = true
		t.def.errorPair = true
		n--
	}
	var resultTypes []string
	for i := range n {
		resultTypes = append(resultTypes, t.leanType(fn.Type.Results, t.result.At(i).Type()))
	}
	typ := "_root_.Unit"
	if n > 0 {
		typ = strings.Join(resultTypes, " × ")
	}
	var binders, args []string
	for i := range sig.Params().Len() {
		param := sig.Params().At(i)
		name := t.variable(param)
		binders = append(binders, "("+name+" : "+t.leanType(fn.Type.Params, param.Type())+")")
		args = append(args, name)
	}
	t.checkFloats()
	t.depth = 1
	for _, param := range args {
		t.line("let mut %s := %s", param, param)
	}
	for i := range n {
		ret := t.result.At(i)
		if ret.Name() != "" {
			name := t.variable(ret)
			t.line("let mut %s : %s := %s", name, resultTypes[i], t.zero(fn.Type.Results, ret.Type()))
		}
	}
	if t.def.errorPair && t.result.At(1).Name() != "" {
		t.reject(fn.Type.Results, "named error result")
	}
	t.block(fn.Body.List)
	if n == 0 {
		t.line("return ()")
	}
	if t.body.Len() == 0 {
		t.reject(fn, "empty function body")
	}
	mode := "_root_.Id.run do"
	if t.def.Fallible {
		mode = "do"
		typ = "_root_.Go.M (" + typ + ")"
	}
	name, model := leanName(t.model.Name()), root+leanName(t.model.Name())
	binder := strings.Join(binders, " ")
	var out strings.Builder
	fmt.Fprintf(&out, "def %s %s : %s := %s\n%s\n", name, binder, typ, mode, t.body.String())
	for _, check := range t.model.Checks {
		predicate := root + embedName(t.model.Spec) + "." + leanName(check.Name)
		requires := ""
		if t.model.Needs != "" {
			requires = apply(root+embedName(t.model.Spec)+"."+leanName(t.model.Needs), args...) + holds + " → "
		}
		quantified := ""
		if binder != "" {
			quantified = "∀ " + binder + ", "
		}
		call := apply(model, args...)
		var proposition string
		switch {
		case check.Label == "refines":
			want := apply(predicate, args...)
			if t.def.Fallible {
				want = "_root_.Except.ok " + want
			}
			proposition = call + " = " + want
		case t.def.Fallible:
			proposition = "∀ r, " + call + " = _root_.Except.ok r → " + apply(predicate, append(args, "r")...) + holds
		default:
			proposition = apply(predicate, append(args, call)...) + holds
		}
		fmt.Fprintf(&out, "abbrev %s.obligation.%s : Prop := %s%s%s\n", name, leanName(check.Label), quantified, requires, proposition)
	}
	t.def.Source = out.String()
	t.def.Host = t.host(sig, n)
	return nil
}

// root starts every constant that a model names. The namespace of the model holds the functions of the package, which
// may have the name of the constant.
const root = "_root_."

// holds writes the proposition of a Bool, which a block could coerce to another one.
const holds = " = _root_.Bool.true"

func embedName(path string) string {
	return strings.Replace(ModelModule(path), "LeanGoModel", "LeanGoEmbed", 1)
}

func leanName(name string) string {
	parts := strings.Split(name, ".")
	for i, part := range parts {
		parts[i] = "«" + part + "»"
	}
	return strings.Join(parts, ".")
}

func apply(fn string, args ...string) string {
	if len(args) == 0 {
		return fn
	}
	return "(" + fn + " " + strings.Join(args, " ") + ")"
}

func (t *translation) line(format string, args ...any) {
	t.body.WriteString(strings.Repeat("  ", t.depth))
	fmt.Fprintf(&t.body, format, args...)
	t.body.WriteByte('\n')
}

func (t *translation) next() string {
	t.count++
	return "_v" + strconv.Itoa(t.count)
}

func (t *translation) variable(obj types.Object) string {
	if name := t.locals[obj]; name != "" {
		return name
	}
	name := t.next()
	t.locals[obj] = name
	return name
}

func (t *translation) action(fn string, args ...string) string {
	t.def.Fallible = true
	t.effects++
	return "(← " + apply(root+fn, args...) + ")"
}

var basicTypes = map[types.BasicKind]string{
	types.Int: "Int64", types.Int8: "Int8", types.Int16: "Int16", types.Int32: "Int32", types.Int64: "Int64",
	types.Uint: "UInt64", types.Uint8: "UInt8", types.Uint16: "UInt16", types.Uint32: "UInt32", types.Uint64: "UInt64",
	types.Bool: "Bool", types.String: "String", types.Float64: "Float",
	types.UntypedInt: "Int64", types.UntypedBool: "Bool", types.UntypedString: "String", types.UntypedFloat: "Float",
	types.UntypedRune: "Int32",
}

func basic(typ types.Type) *types.Basic {
	if typ == nil {
		return nil
	}
	b, _ := typ.Underlying().(*types.Basic)
	return b
}

func (t *translation) namedType(typ types.Type) (NamedType, bool) {
	if typ != nil {
		if n, ok := types.Unalias(typ).(*types.Named); ok && n.Obj().Pkg() != nil {
			v, exists := t.model.Named[n.Obj().Pkg().Path()+"."+n.Obj().Name()]
			return v, exists
		}
	}
	return NamedType{}, false
}

// modelType is the text of a type of NamedType.Types in a model.
func modelType(name string) string {
	if item, ok := strings.CutPrefix(name, "Array "); ok {
		return "(_root_.Array " + modelType(item) + ")"
	}
	for _, lean := range basicTypes {
		if name == lean {
			return root + name
		}
	}
	return root + leanName(name)
}

func (t *translation) leanType(node ast.Node, typ types.Type) string {
	if named, ok := t.namedType(typ); ok {
		if !slices.Contains(t.def.TypeImports, named.Module) && named.Module != embedName(t.model.Spec) {
			t.def.TypeImports = append(t.def.TypeImports, named.Module)
		}
		if shape, ok := typ.Underlying().(*types.Struct); ok && named.Cases == nil {
			for field := range shape.Fields() {
				if _, exists := named.Fields[field.Name()]; !exists {
					t.reject(node, "no Lean field for %s.%s", typ, field.Name())
				}
				t.leanType(node, field.Type())
			}
		}
		return root + leanName(named.Lean)
	}
	if b := basic(typ); b != nil && basicTypes[b.Kind()] != "" {
		if _, named := types.Unalias(typ).(*types.Named); !named || b.Kind() == types.String {
			return root + basicTypes[b.Kind()]
		}
	}
	if typ != nil {
		if s, ok := types.Unalias(typ).(*types.Slice); ok {
			return "(_root_.Array " + t.leanType(node, s.Elem()) + ")"
		}
	}
	t.reject(node, "unsupported Go type %v", typ)
	return ""
}

// host is the signature that the emitter of the Go code reads: a type is the Go type that the generated code has
// for the Lean type, with `@<Lean name>` for a type with a name, and `=<type>` follows where the function has
// another one.
func (t *translation) host(sig *types.Signature, results int) string {
	var params, rets []string
	for i := range sig.Params().Len() {
		params = append(params, t.hostType(sig.Params().At(i).Type()))
	}
	for i := range results {
		rets = append(rets, t.hostType(sig.Results().At(i).Type()))
	}
	if slices.Contains(params, "") || slices.Contains(rets, "") {
		return ""
	}
	if t.def.errorPair {
		rets = append(rets, "error")
	}
	return "(" + strings.Join(params, ",") + ")" + strings.Join(rets, ",")
}

var hostTypes = map[types.BasicKind]string{
	types.Int: "int64=int", types.Uint: "uint64=uint", types.Uint8: "uint8", types.Int32: "int32",
}

func (t *translation) hostType(typ types.Type) string {
	typ = types.Unalias(typ)
	if s, ok := typ.(*types.Slice); ok {
		if elem := t.hostType(s.Elem()); elem != "" {
			return "[]" + elem
		}
		return ""
	}
	if n, ok := typ.(*types.Named); ok {
		obj := n.Obj()
		pkg := obj.Pkg()
		if pkg == nil || obj.Parent() != pkg.Scope() || n.TypeArgs().Len() > 0 ||
			!obj.Exported() && pkg.Path() != t.model.Package {
			return ""
		}
		name := pkg.Path() + "." + obj.Name()
		if named, ok := t.namedType(typ); ok {
			return name + "@" + named.Lean
		}
		return "string=" + name
	}
	b, ok := typ.(*types.Basic)
	if !ok {
		return ""
	}
	if name := hostTypes[b.Kind()]; name != "" {
		return name
	}
	return b.Name()
}

func tuple(values []string) string {
	switch len(values) {
	case 0:
		return "()"
	case 1:
		return values[0]
	default:
		return "(" + strings.Join(values, ", ") + ")"
	}
}
