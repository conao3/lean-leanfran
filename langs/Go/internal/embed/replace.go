package embed

import (
	"go/ast"
	"go/build"
	"go/parser"
	"go/token"
	"path/filepath"
	"regexp"
	"slices"
	"strconv"
	"strings"

	"github.com/conao3/leanfran-go/internal/verify"
)

// replacesSpec reports whether the source lets the generated code call the function instead of the spec of its refines.
func (p *project) replacesSpec(m *verify.Function) bool {
	name := m.Decl.Name.Name
	return m.Err == nil && m.Needs == "" && m.Refines() != "" && p.blocks[m.Spec] != nil &&
		name != "_" && name != "init" && (name != "main" || p.packages[m.Package].name != "main") && p.everyBuild(m)
}

func hostID(m *verify.Function) string {
	return m.Package + "#" + m.Decl.Name.Name
}

var hostOnly = regexp.MustCompile(`=[^,)]*|,?\berror$`)

// sameTypes reports whether the function has the types of its spec. The obligation also elaborates with a coercion
// between them, with default arguments, and at an instance of a polymorphic spec.
func sameTypes(signature, host string) bool {
	return signature != "" && signature == hostOnly.ReplaceAllString(host, "")
}

// everyBuild reports whether the function and the declarations that it names are a part of every build.
func (p *project) everyBuild(m *verify.Function) bool {
	if p.names == nil {
		p.names = newScopes(p)
	}
	d, err := p.names.dependencies(m)
	if err != nil || !p.everyTarget(m.Package, m.Decl.Pos()) {
		return false
	}
	for node, pkg := range d.nodes {
		if !p.everyTarget(pkg, node.Pos()) {
			return false
		}
	}
	return true
}

// everyTarget reports whether the file of a declaration is a part of every build of its package.
func (p *project) everyTarget(pkg string, pos token.Pos) bool {
	path := p.packages[pkg].fset.PositionFor(pos, false).Filename
	ctx := build.Default
	ctx.GOOS, ctx.GOARCH, ctx.BuildTags = "leanfran", "leanfran", nil
	if match, err := ctx.MatchFile(filepath.Dir(path), filepath.Base(path)); err != nil || !match {
		return false
	}
	for _, file := range p.packages[pkg].files {
		if pos < file.FileStart || pos >= file.FileEnd {
			continue
		}
		for _, spec := range file.Imports {
			if spec.Path.Value == `"C"` {
				return false
			}
		}
		for _, group := range file.Comments {
			for _, c := range group.List {
				if c.Pos() < file.Package && strings.HasPrefix(c.Text, "//go:build ") {
					return false
				}
			}
		}
	}
	return true
}

// importGraph has the imports of the packages of the module.
type importGraph map[string]map[string]bool

func (g importGraph) add(from, to string) {
	if g[from] == nil {
		g[from] = make(map[string]bool)
	}
	g[from][to] = true
}

func (g importGraph) reaches(from, to string) bool {
	seen := map[string]bool{from: true}
	stack := []string{from}
	for len(stack) > 0 {
		name := stack[len(stack)-1]
		stack = stack[:len(stack)-1]
		if name == to {
			return true
		}
		for next := range g[name] {
			if !seen[next] {
				seen[next] = true
				stack = append(stack, next)
			}
		}
	}
	return false
}

// link adds the import of a generated file, and reports whether Go accepts it.
func (g importGraph) link(p *project, from, to string) bool {
	b := p.blocks[to]
	if b == nil || b.pkg.name == "main" || !visible(to, from) || g.reaches(to, from) {
		return false
	}
	g.add(from, to)
	return true
}

func visible(to, from string) bool {
	parts := strings.Split(to, "/")
	for i := len(parts) - 1; i >= 0; i-- {
		if parts[i] == "internal" {
			parent := strings.Join(parts[:i], "/")
			return from == parent || strings.HasPrefix(from, parent+"/")
		}
	}
	return true
}

func (p *project) imports() (importGraph, error) {
	graph := make(importGraph)
	add := func(path string, files []*ast.File) {
		for _, file := range files {
			for _, spec := range file.Imports {
				if name, err := strconv.Unquote(spec.Path.Value); err == nil {
					graph.add(path, name)
				}
			}
		}
	}
	for _, dir := range p.dirs {
		path, err := p.packagePath(dir)
		if err != nil {
			return nil, err
		}
		if pkg := p.packages[path]; pkg != nil {
			add(path, pkg.files)
			continue
		}
		names, err := filepath.Glob(filepath.Join(globEscape(dir), "*.go"))
		if err != nil {
			return nil, err
		}
		for _, name := range names {
			if strings.HasSuffix(name, "_test.go") {
				continue
			}
			if match, err := build.Default.MatchFile(dir, filepath.Base(name)); err != nil || !match {
				continue
			}
			if file, err := parser.ParseFile(token.NewFileSet(), name, nil, parser.ImportsOnly); err == nil {
				add(path, []*ast.File{file})
			}
		}
	}
	return graph, nil
}

func globEscape(path string) string {
	return strings.NewReplacer(`\`, `\\`, `*`, `\*`, `?`, `\?`, `[`, `\[`).Replace(path)
}

// replacements fills the jobs with the functions that the generated packages can call instead of specs,
// and with the specs that the generated tests call.
func (p *project) replacements(blocks []*block, models []*verify.Function, jobs map[string]*batchJob) error {
	graph, err := p.imports()
	if err != nil {
		return err
	}
	used := make(map[string][]string)
	for _, b := range blocks {
		for _, dep := range b.deps {
			if graph.link(p, b.pkg.path, dep.pkg.path) {
				used[b.pkg.path] = append(used[b.pkg.path], dep.pkg.path)
			}
		}
	}
	registered := make(map[[2]string]bool)
	hosts := make(map[string][]string)
	for _, m := range models {
		if !p.replacesSpec(m) {
			continue
		}
		pair := [2]string{m.Package, m.Spec}
		ok, known := registered[pair]
		if !known {
			ok = m.Package == m.Spec || graph.link(p, m.Package, m.Spec)
			registered[pair] = ok
		}
		if ok {
			hosts[m.Spec] = append(hosts[m.Spec], hostID(m))
		}
	}
	for path, deps := range used {
		for _, dep := range deps {
			jobs[path].Hosts = append(jobs[path].Hosts, hosts[dep]...)
			jobs[dep].Shared = true
		}
	}
	for _, b := range blocks {
		job := jobs[b.pkg.path]
		job.Hosts = append(job.Hosts, hosts[b.pkg.path]...)
		slices.Sort(job.Hosts)
	}
	for _, m := range models {
		job := jobs[m.Spec]
		if m.Err != nil || job == nil {
			continue
		}
		names := &job.Specs
		if m.Package != m.Spec {
			names = &job.ExportedSpecs
		}
		if m.Needs != "" {
			*names = append(*names, m.Needs)
		}
		for _, pred := range m.Checks {
			*names = append(*names, pred.Name)
		}
	}
	for _, job := range jobs {
		for _, names := range []*[]string{&job.Specs, &job.ExportedSpecs} {
			slices.Sort(*names)
			*names = slices.Compact(*names)
		}
	}
	return nil
}
