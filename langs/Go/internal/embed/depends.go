package embed

import (
	"bytes"
	"crypto/sha256"
	"encoding/hex"
	"encoding/json"
	"go/ast"
	"go/format"
	"go/token"
	"go/types"
	"path"

	"github.com/conao3/leanfran-go/internal/verify"
)

// scopes resolves the names of the scanned sources without the generated Go and the packages outside the project.
type scopes struct {
	p      *project
	info   *types.Info
	done   map[string]*types.Package
	active map[string]bool
	decls  map[types.Object]ast.Node
}

func newScopes(p *project) *scopes {
	return &scopes{
		p: p, done: make(map[string]*types.Package), active: make(map[string]bool), decls: make(map[types.Object]ast.Node),
		info: &types.Info{Defs: make(map[*ast.Ident]types.Object), Uses: make(map[*ast.Ident]types.Object)},
	}
}

func (s *scopes) Import(name string) (*types.Package, error) {
	if s.p.packages[name] == nil || s.active[name] {
		out := types.NewPackage(name, path.Base(name))
		out.MarkComplete()
		return out, nil
	}
	return s.check(name), nil
}

func (s *scopes) check(name string) *types.Package {
	if out := s.done[name]; out != nil {
		return out
	}
	s.active[name] = true
	defer delete(s.active, name)
	pkg := s.p.packages[name]
	conf := types.Config{Importer: s, Sizes: types.SizesFor("gc", "amd64"), FakeImportC: true, Error: func(error) {}}
	out, _ := conf.Check(name, pkg.fset, pkg.files, s.info)
	s.done[name] = out
	for _, file := range pkg.files {
		for _, decl := range file.Decls {
			switch d := decl.(type) {
			case *ast.FuncDecl:
				if d.Recv == nil {
					s.decls[s.info.Defs[d.Name]] = d
				}
			case *ast.GenDecl:
				for _, spec := range d.Specs {
					switch x := spec.(type) {
					case *ast.TypeSpec:
						s.decls[s.info.Defs[x.Name]] = x
					case *ast.ValueSpec:
						var node ast.Node = x
						if d.Tok == token.CONST {
							node = d
						}
						for _, id := range x.Names {
							s.decls[s.info.Defs[id]] = node
						}
					}
				}
			}
		}
	}
	delete(s.decls, nil)
	return out
}

// dependencies is what decides the translation of a function and its obligations, next to the inputs of the project.
type dependencies struct {
	Source   string
	Decls    map[string]string
	Packages map[string]bool
	Blocks   map[string]string
	// nodes are Decls with the paths of their packages.
	nodes map[ast.Node]string
}

func (s *scopes) block(d *dependencies, name string) {
	if b := s.p.blocks[name]; b != nil {
		d.Blocks[name] = b.hash
	}
}

// visit adds the declarations that a node of a package names.
func (s *scopes) visit(d *dependencies, pkg string, node ast.Node) error {
	s.check(pkg)
	var failed error
	add := func(obj types.Object) {
		owner := obj.Pkg()
		if failed != nil || owner == nil || obj.Parent() != owner.Scope() || s.decls[obj] == nil {
			return
		}
		key := owner.Path() + "." + obj.Name()
		if _, ok := d.Decls[key]; ok {
			return
		}
		decl := s.decls[obj]
		text, err := declaration(s.p.packages[owner.Path()].fset, decl)
		if err != nil {
			failed = err
			return
		}
		d.Decls[key] = text
		d.nodes[decl] = owner.Path()
		failed = s.visit(d, owner.Path(), decl)
	}
	ast.Inspect(node, func(n ast.Node) bool {
		if sel, ok := n.(*ast.SelectorExpr); ok {
			if id, ok := sel.X.(*ast.Ident); ok {
				if name, ok := s.info.Uses[id].(*types.PkgName); ok {
					imported := name.Imported()
					d.Packages[imported.Path()] = true
					if obj := imported.Scope().Lookup(sel.Sel.Name); obj != nil {
						add(obj)
					} else {
						s.block(d, imported.Path())
					}
					return false
				}
			}
		}
		id, ok := n.(*ast.Ident)
		if !ok || failed != nil {
			return failed == nil
		}
		if obj := s.info.Uses[id]; obj != nil {
			add(obj)
		} else if _, defined := s.info.Defs[id]; !defined {
			s.block(d, pkg)
		}
		return true
	})
	return failed
}

func declaration(files *token.FileSet, node ast.Node) (string, error) {
	var buf bytes.Buffer
	switch d := node.(type) {
	case *ast.FuncDecl:
		if d.Doc != nil {
			for _, c := range d.Doc.List {
				buf.WriteString(c.Text + "\n")
			}
		}
		bare := *d
		bare.Doc = nil
		node = &bare
	case *ast.GenDecl:
		bare := *d
		bare.Doc = nil
		node = &bare
	case *ast.TypeSpec:
		bare := *d
		bare.Doc, bare.Comment = nil, nil
		node = &bare
	case *ast.ValueSpec:
		bare := *d
		bare.Doc, bare.Comment = nil, nil
		node = &bare
	}
	err := format.Node(&buf, files, node)
	return buf.String(), err
}

func (s *scopes) dependencies(m *verify.Function) (*dependencies, error) {
	d := &dependencies{
		Decls: make(map[string]string), Packages: make(map[string]bool), Blocks: make(map[string]string),
		nodes: make(map[ast.Node]string),
	}
	var err error
	if d.Source, err = declaration(m.Files, m.Decl); err != nil {
		return nil, err
	}
	s.block(d, m.Spec)
	return d, s.visit(d, m.Package, m.Decl)
}

func (s *scopes) functionHash(m *verify.Function) (string, error) {
	d, err := s.dependencies(m)
	if err != nil {
		return "", err
	}
	data, err := json.Marshal(d)
	if err != nil {
		return "", err
	}
	sum := sha256.Sum256(data)
	return hex.EncodeToString(sum[:]), nil
}
