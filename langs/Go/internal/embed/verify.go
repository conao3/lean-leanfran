package embed

import (
	"crypto/sha256"
	"encoding/hex"
	"encoding/json"
	"fmt"
	"go/ast"
	"go/build"
	"go/parser"
	"go/token"
	"go/types"
	"iter"
	"os"
	"path/filepath"
	"regexp"
	"strings"

	"github.com/conao3/leanfran-go/internal/verify"
	leanlib "github.com/conao3/leanfran-go/lean"
)

var goToolDirective = regexp.MustCompile(`(?m)^([ \t]*(?:tool[ \t]+)?"?)github\.com/conao3/leanfran-go/cmd/leanfran-go([" \t]*(?://[^\r\n]*)?\r?)$`)

func (p *project) functions() []*verify.Function {
	var models []*verify.Function
	for _, name := range sortedKeys(p.packages) {
		pkg := p.packages[name]
		models = append(models, verify.Discover(name, pkg.fset, pkg.files)...)
	}
	return models
}

func (p *project) typeModels(models []*verify.Function) error {
	i := &modelImporter{p: p, strict: true, errors: make(map[string]error), cache: make(map[string]*types.Package), info: make(map[string]*types.Info), active: make(map[string]bool)}
	for _, path := range sortedKeys(p.blocks) {
		b := p.blocks[path]
		for _, name := range generatedNames {
			file := filepath.Join(b.pkg.dir, name)
			f, err := parser.ParseFile(b.pkg.fset, file, nil, parser.SkipObjectResolution)
			if err != nil {
				return err
			}
			b.pkg.files = append(b.pkg.files, f)
		}
	}
	named := make(map[string]verify.NamedType)
	for _, path := range sortedKeys(p.blocks) {
		for _, item := range p.blocks[path].verifyTypes {
			key := item.Path + "." + item.Name
			if !named[key].Plain || item.Plain {
				named[key] = item
			}
		}
	}
	checkErrors := make(map[string]error)
	intBytes := hostIntBytes()
	for _, m := range models {
		if m.Err != nil {
			continue
		}
		if intBytes != 8 {
			m.Err = fmt.Errorf("%s: model verification requires a 64-bit Go target", m.Files.Position(m.Decl.Pos()))
			continue
		}
		if p.blocks[m.Spec] == nil {
			m.Err = fmt.Errorf("%s: no Lean block at %q", m.Files.Position(m.Decl.Pos()), m.Spec)
			continue
		}
		pkg := p.packages[m.Package]
		i.initBinary(pkg.fset)
		if _, ok := checkErrors[m.Package]; !ok {
			_, _, checkErrors[m.Package] = i.check(pkg)
		}
		if err := checkErrors[m.Package]; err != nil {
			m.Err = fmt.Errorf("%s: type checking %s: %w", m.Files.Position(m.Decl.Pos()), pkg.path, err)
		}
		m.Info = i.info[m.Package]
		if m.Err == nil {
			m.Err = i.checkTargets(m)
		}
		m.Named = named
	}
	return nil
}

// targetConstants are the constants of the standard library that depend on the target or on the Go version.
var targetConstants = regexp.MustCompile(`^(syscall\..*|runtime\.(Compiler|GOARCH|GOOS)|os\.(DevNull|O_.*|Path.*Separator)|path/filepath\..*Separator|unicode\.Version)$`)

// checkTargets rejects a function with a constant or a type that another build of it may define otherwise.
func (i *modelImporter) checkTargets(m *verify.Function) error {
	seen := make(map[types.Object]bool)
	for id, obj := range i.uses(m.Package, m.Decl) {
		if name := i.varying(obj, seen); name != "" {
			return fmt.Errorf("%s: %s may differ in another build", m.Files.PositionFor(id.Pos(), false), name)
		}
	}
	return nil
}

func (i *modelImporter) uses(pkg string, node ast.Node) iter.Seq2[*ast.Ident, types.Object] {
	return func(yield func(*ast.Ident, types.Object) bool) {
		for n := range ast.Preorder(node) {
			id, ok := n.(*ast.Ident)
			if !ok {
				continue
			}
			obj := i.info[pkg].Uses[id]
			switch obj.(type) {
			case *types.Const, *types.TypeName:
				if obj.Pkg() != nil && !yield(id, obj) {
					return
				}
			}
		}
	}
}

// varying is the name of the constant or the type outside the project that decides obj, empty without one.
func (i *modelImporter) varying(obj types.Object, seen map[types.Object]bool) string {
	path := obj.Pkg().Path()
	name := path + "." + obj.Name()
	pkg := i.p.packages[path]
	if pkg == nil {
		if path == "unsafe" || path == runtimePath || strings.HasPrefix(path, runtimePath+"/") ||
			!targetConstants.MatchString(name) && i.standard(path) {
			return ""
		}
		return name
	}
	if seen[obj] || obj.Parent() != obj.Pkg().Scope() {
		return ""
	}
	seen[obj] = true
	for _, used := range i.uses(path, declarationAt(pkg.files, obj.Pos())) {
		if name := i.varying(used, seen); name != "" {
			return name
		}
	}
	return ""
}

func (i *modelImporter) standard(path string) bool {
	if known, ok := i.std[path]; ok {
		return known
	}
	out, err := command(i.p.moduleDir, "go", "list", "-f", "{{.Standard}}", path).Output()
	if i.std == nil {
		i.std = make(map[string]bool)
	}
	i.std[path] = err == nil && strings.TrimSpace(string(out)) == "true"
	return i.std[path]
}

// declarationAt is the specification that defines the constant or the type at pos. A constant without values has those of
// the specification before it.
func declarationAt(files []*ast.File, pos token.Pos) ast.Node {
	for _, file := range files {
		if pos < file.FileStart || pos >= file.FileEnd {
			continue
		}
		for _, decl := range file.Decls {
			group, ok := decl.(*ast.GenDecl)
			if !ok || pos < group.Pos() || pos >= group.End() {
				continue
			}
			var values ast.Spec
			for _, spec := range group.Specs {
				if v, ok := spec.(*ast.ValueSpec); !ok || len(v.Values) > 0 {
					values = spec
				}
				if pos < spec.End() {
					return values
				}
			}
		}
	}
	return &ast.BadDecl{}
}

func hostIntBytes() int64 {
	if sizes := types.SizesFor("gc", build.Default.GOARCH); sizes != nil {
		return sizes.Sizeof(types.Typ[types.Int])
	}
	return 0
}

func (p *project) proofInputs() (string, error) {
	h := sha256.New()
	w := json.NewEncoder(h)
	if err := w.Encode([]any{leanlib.Source, hostIntBytes()}); err != nil {
		return "", err
	}
	for _, name := range []string{"go.mod", "go.sum"} {
		data, err := readRegular(filepath.Join(p.moduleDir, name))
		if err != nil && !os.IsNotExist(err) {
			return "", err
		}
		if name == "go.mod" {
			data = goToolDirective.ReplaceAll(data, []byte("${1}github.com/conao3/leanfran-go/cmd/leanfran${2}"))
		}
		if err := w.Encode(data); err != nil {
			return "", err
		}
	}
	return hex.EncodeToString(h.Sum(nil)), nil
}
