package verify

import (
	"fmt"
	"go/ast"
	"go/types"
	"slices"
	"strings"
)

// fieldReads converts the fields of the Lean types that the Go type of the field holds in another way.
var fieldReads = map[string]string{
	"Char":  "(_root_.UInt32.toInt32 (_root_.Char.val (%s)))",
	"Fin":   "(_root_.UInt64.ofNat (_root_.Fin.val (%s)))",
	"ISize": "(_root_.ISize.toInt64 (%s))",
	"USize": "(_root_.USize.toUInt64 (%s))",
}

// field is the value of a field of the Lean type of NamedType.Types as a value of the model of its Go type.
func (t *translation) field(node ast.Node, lean, value string, typ types.Type) string {
	name, alias := strings.CutPrefix(lean, "=")
	read := fieldReads[name]
	if read == "" && (name == "" || modelType(name) != t.leanType(node, typ)) {
		t.reject(node, "field of another Lean type than %v", typ)
	}
	if alias {
		value = "(@_root_.id " + modelType(name) + " (" + value + "))"
	}
	if read != "" {
		return fmt.Sprintf(read, value)
	}
	return value
}

func (t *translation) structure(node ast.Node, typ types.Type, init map[int]string) string {
	desc, ok := t.namedType(typ)
	shape, structure := typ.Underlying().(*types.Struct)
	if !ok || !structure || desc.Invariants {
		t.reject(node, "unsupported construction of %v", typ)
	}
	fields := make([]string, shape.NumFields())
	for i := range shape.NumFields() {
		field := shape.Field(i)
		name, ok := desc.Fields[field.Name()]
		if !ok {
			t.reject(node, "missing Lean field for %s.%s", typ, field.Name())
		}
		if modelType(strings.TrimPrefix(desc.Types[field.Name()], "=")) != t.leanType(node, field.Type()) {
			t.reject(node, "construction of %v with the field %s of another Lean type than %v", typ, field.Name(), field.Type())
		}
		value, exists := init[i]
		if !exists {
			value = t.zero(node, field.Type())
		}
		fields[i] = leanName(name) + " := " + value
	}
	return "({ " + strings.Join(fields, ", ") + " } : " + t.leanType(node, typ) + ")"
}

func (t *translation) structLiteral(x *ast.CompositeLit, typ types.Type, shape *types.Struct) string {
	if desc, ok := t.namedType(typ); ok && desc.ZeroCase != "" && len(x.Elts) == 0 {
		return t.zero(x, typ)
	}
	values := make(map[int]string)
	var binds strings.Builder
	for i, item := range x.Elts {
		index, value := i, item
		if kv, ok := item.(*ast.KeyValueExpr); ok {
			key := kv.Key.(*ast.Ident).Name
			value = kv.Value
			for j := range shape.NumFields() {
				if shape.Field(j).Name() == key {
					index = j
					break
				}
			}
		}
		tmp := t.next()
		fmt.Fprintf(&binds, "let %s := %s; ", tmp, t.value(value, shape.Field(index).Type()))
		values[index] = tmp
	}
	return "(" + binds.String() + t.structure(x, typ, values) + ")"
}

func (t *translation) equal(node ast.Node, a, b string, typ types.Type) string {
	desc, named := t.namedType(typ)
	if named && desc.Cases != nil {
		return operate("BEq.beq", root+"String", enumString(desc, a), enumString(desc, b))
	}
	if base := basic(typ); base != nil && basicTypes[base.Kind()] != "" {
		return operate("BEq.beq", t.leanType(node, typ), a, b)
	}
	shape, ok := typ.Underlying().(*types.Struct)
	if !ok || !named {
		t.reject(node, "unsupported Go equality of %v", typ)
	}
	x, y := t.next(), t.next()
	parts := make([]string, shape.NumFields())
	for i := range shape.NumFields() {
		field := shape.Field(i)
		key := "." + leanName(desc.Fields[field.Name()])
		lean, typ := desc.Types[field.Name()], field.Type()
		parts[i] = t.equal(node, t.field(node, lean, x+key, typ), t.field(node, lean, y+key, typ), typ)
	}
	conjunction := "_root_.Bool.true"
	for i, part := range parts {
		if i == 0 {
			conjunction = part
		} else {
			conjunction = apply("_root_.Bool.and", conjunction, part)
		}
	}
	return "(let " + x + " := " + a + "; let " + y + " := " + b + "; " + conjunction + ")"
}

func enumString(desc NamedType, val string) string {
	values := make([]string, 0, len(desc.Cases))
	for value := range desc.Cases {
		values = append(values, value)
	}
	slices.Sort(values)
	var match strings.Builder
	fmt.Fprintf(&match, "(match %s with", val)
	for _, value := range values {
		fmt.Fprintf(&match, " | %s%s.%s => %s", root, leanName(desc.Lean), leanName(desc.Cases[value]), leanString(value))
	}
	match.WriteByte(')')
	return match.String()
}
