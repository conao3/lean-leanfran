package verify

import (
	"go/ast"
	"go/token"
	"go/types"
	"slices"
)

func isFloat(typ types.Type) bool {
	b := basic(typ)
	return b != nil && b.Info()&types.IsFloat != 0
}

// floats has the values that each local variable of a function holds, nil for a value of no expression.
type floats struct {
	t      *translation
	values map[types.Object][]ast.Expr
	seen   map[types.Object]bool
}

// checkFloats rejects the float operations that Go may fuse with another operation, of the function or of its caller:
// a product outside float64(...), and a sum of a value that may be a product.
func (t *translation) checkFloats() {
	info := t.model.Info
	f := floats{t: t, values: make(map[types.Object][]ast.Expr), seen: make(map[types.Object]bool)}
	ast.Inspect(t.model.Decl, func(n ast.Node) bool {
		f.record(n)
		return true
	})
	var stack []ast.Node
	ast.Inspect(t.model.Decl.Body, func(n ast.Node) bool {
		if n == nil {
			stack = stack[:len(stack)-1]
			return false
		}
		switch x := n.(type) {
		case *ast.BinaryExpr:
			if !isFloat(info.TypeOf(x)) || info.Types[x].Value != nil {
				break
			}
			switch x.Op {
			case token.MUL, token.QUO:
				if !exactParent(info, stack) {
					t.reject(x, "float64 %s outside float64(...)", x.Op)
				}
			case token.ADD, token.SUB:
				f.sum(x.Op, x.X, x.Y)
			}
		case *ast.AssignStmt:
			if len(x.Lhs) != 1 || !isFloat(info.TypeOf(x.Lhs[0])) {
				break
			}
			switch x.Tok {
			case token.MUL_ASSIGN, token.QUO_ASSIGN:
				t.reject(x, "float64 %s outside float64(...)", x.Tok)
			case token.ADD_ASSIGN, token.SUB_ASSIGN:
				f.sum(x.Tok, x.Lhs[0], x.Rhs[0])
			}
		}
		stack = append(stack, n)
		return true
	})
}

// exactParent reports whether the parent of a product cannot be fused with it.
func exactParent(info *types.Info, stack []ast.Node) bool {
	for i := len(stack) - 1; i >= 0; i-- {
		switch x := stack[i].(type) {
		case *ast.ParenExpr:
			continue
		case *ast.CallExpr:
			return info.Types[x.Fun].IsType()
		case *ast.BinaryExpr:
			return x.Op != token.ADD && x.Op != token.SUB
		}
		return false
	}
	return false
}

func (f *floats) sum(op token.Token, operands ...ast.Expr) {
	for _, x := range operands {
		if !f.rounded(x) {
			f.t.reject(x, "operand of float64 %s outside float64(...)", op)
		}
	}
}

func (f *floats) record(n ast.Node) {
	info := f.t.model.Info
	add := func(target, value ast.Expr) {
		if id, ok := ast.Unparen(target).(*ast.Ident); ok {
			obj := info.Defs[id]
			if obj == nil {
				obj = info.Uses[id]
			}
			f.values[obj] = append(f.values[obj], value)
		}
	}
	pairs := func(targets, values []ast.Expr) {
		for i, target := range targets {
			if len(values) == len(targets) {
				add(target, values[i])
			} else {
				add(target, nil)
			}
		}
	}
	switch x := n.(type) {
	case *ast.AssignStmt:
		if x.Tok == token.ASSIGN || x.Tok == token.DEFINE {
			pairs(x.Lhs, x.Rhs)
		}
	case *ast.ValueSpec:
		if len(x.Values) > 0 {
			for i, id := range x.Names {
				if len(x.Values) == len(x.Names) {
					add(id, x.Values[i])
				} else {
					add(id, nil)
				}
			}
		}
	case *ast.RangeStmt:
		pairs([]ast.Expr{x.Key, x.Value}, nil)
	case *ast.FuncType:
		for _, field := range x.Params.List {
			for _, id := range field.Names {
				add(id, nil)
			}
		}
	}
}

// rounded reports whether a value is none that Go may compute as a part of another operation.
func (f *floats) rounded(node ast.Expr) bool {
	info := f.t.model.Info
	if info.Types[node].Value != nil {
		return true
	}
	switch x := ast.Unparen(node).(type) {
	case *ast.BinaryExpr:
		return x.Op == token.ADD || x.Op == token.SUB
	case *ast.UnaryExpr:
		return f.rounded(x.X)
	case *ast.CallExpr:
		id, ok := ast.Unparen(x.Fun).(*ast.Ident)
		if _, builtin := info.Uses[id].(*types.Builtin); ok && builtin {
			return !slices.ContainsFunc(x.Args, func(arg ast.Expr) bool { return !f.rounded(arg) })
		}
		return info.Types[x.Fun].IsType()
	case *ast.Ident:
		obj := info.Uses[x]
		if f.seen[obj] {
			return true
		}
		f.seen[obj] = true
		defer delete(f.seen, obj)
		for _, value := range f.values[obj] {
			if value == nil || !f.rounded(value) {
				return false
			}
		}
		return true
	}
	return false
}
