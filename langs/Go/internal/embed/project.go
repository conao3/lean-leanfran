package embed

import (
	"crypto/sha256"
	"encoding/hex"
	"encoding/json"
	"fmt"
	"go/ast"
	"go/token"
	"os"
	"os/exec"
	"path/filepath"
	"slices"
	"strings"

	content "github.com/conao3/leanfran-go/internal/block"
	"github.com/conao3/leanfran-go/internal/verify"
)

const LeanVersion = "4.35.0"

const (
	runtimePath  = "github.com/conao3/leanfran-go"
	settingsName = "leanfran.toml"
	oldSettings  = "leanfran.config.json"
)

type project struct {
	root, module string
	moduleDir    string
	generator    string
	lean         string
	paths        []string
	blocks       map[string]*block
	packages     map[string]*goPackage
	dirs         []string
	names        *scopes
}

type goPackage struct {
	dir, name, path string
	fset            *token.FileSet
	files           []*ast.File
}

type block struct {
	pkg           *goPackage
	module        string
	pos           token.Position
	source        source
	imports, uses []string
	verifyTypes   []verify.NamedType
	modelExprs    []ast.Expr
	models        []*model
	deps          []*block
	hash          string
	content       content.Content
}

func (b *block) errorf(format string, args ...any) error {
	return fmt.Errorf("%s: %s", b.pos, fmt.Sprintf(format, args...))
}

func command(dir, name string, args ...string) *exec.Cmd {
	cmd := exec.Command(name, args...)
	cmd.Dir = dir
	return cmd
}

func pathError(format string, args ...any) error {
	return fmt.Errorf("%s [embed.go] paths: %s", settingsName, fmt.Sprintf(format, args...))
}

func moduleRoot(dir string) string {
	for {
		if info, err := os.Stat(filepath.Join(dir, "go.mod")); err == nil && !info.IsDir() {
			return dir
		}
		parent := filepath.Dir(dir)
		if parent == dir {
			return ""
		}
		dir = parent
	}
}

func loadProject(input Input, versions Versions) (*project, error) {
	root, err := filepath.EvalSymlinks(input.Root)
	if err != nil {
		return nil, err
	}
	names := input.Config.Paths
	if len(names) == 0 {
		names = []string{"."}
	}
	var paths []string
	for _, name := range names {
		dir, err := resolveWithin(root, name)
		if err != nil {
			return nil, pathError("%v", err)
		}
		if info, err := os.Stat(dir); err != nil || !info.IsDir() {
			return nil, pathError("expected a directory: %s", name)
		}
		paths = append(paths, dir)
	}
	cmd := command(paths[0], "go", "list", "-m", "-json")
	cmd.Env = append(os.Environ(), "GOWORK=off")
	data, err := cmd.Output()
	if err != nil {
		return nil, fmt.Errorf("find Go module at %s: %w", paths[0], processError(err))
	}
	var module struct{ Path, Dir string }
	if err := json.Unmarshal(data, &module); err != nil {
		return nil, err
	}
	if module.Path == "" || module.Dir == "" {
		return nil, fmt.Errorf("%s is outside a Go module", paths[0])
	}
	moduleDir, err := filepath.EvalSymlinks(module.Dir)
	if err != nil {
		return nil, err
	}
	for i, dir := range paths {
		if moduleRoot(dir) != moduleDir {
			return nil, pathError("%s and %s are in different Go modules", names[0], names[i])
		}
	}
	p := &project{
		root: root, module: module.Path, moduleDir: moduleDir, paths: paths, generator: versions.Generator, lean: versions.Lean,
		blocks: make(map[string]*block), packages: make(map[string]*goPackage),
	}
	for _, dir := range []string{root, moduleDir} {
		path := filepath.Join(dir, oldSettings)
		if _, err := os.Lstat(path); err == nil {
			return nil, fmt.Errorf("%s: move the leanfran settings to %s ([embed.go])", p.relative(path), settingsName)
		} else if !os.IsNotExist(err) {
			return nil, err
		}
	}
	return p, nil
}

func moduleName(path string) string {
	return "LeanGoEmbed.B" + hex.EncodeToString([]byte(path))
}

func processError(err error) error {
	if exit, ok := err.(*exec.ExitError); ok && len(exit.Stderr) > 0 {
		return fmt.Errorf("%w: %s", err, strings.TrimSpace(string(exit.Stderr)))
	}
	return err
}

func sortedKeys[V any](m map[string]V) []string {
	keys := make([]string, 0, len(m))
	for k := range m {
		keys = append(keys, k)
	}
	slices.Sort(keys)
	return keys
}

func (p *project) order() ([]*block, error) {
	var ordered []*block
	active := make(map[string]bool)
	var visit func(*block) error
	visit = func(b *block) error {
		name := b.pkg.path
		if active[name] {
			return b.errorf("cycle in Uses at %s", name)
		}
		if b.hash != "" {
			return nil
		}
		active[name] = true
		var dependencies []string
		for _, use := range b.uses {
			dep := p.blocks[use]
			if dep == nil {
				return b.errorf("Uses %q has no Lean block", use)
			}
			if dep.pkg.name == "main" {
				return b.errorf("Uses %q refers to a command package", use)
			}
			if err := visit(dep); err != nil {
				return err
			}
			dependencies = append(dependencies, dep.hash)
			for _, candidate := range append([]*block{dep}, dep.deps...) {
				if !slices.Contains(b.deps, candidate) {
					b.deps = append(b.deps, candidate)
				}
			}
		}
		modelSources := make([]string, 0, len(b.models))
		for _, m := range b.models {
			modelSources = append(modelSources, m.Source)
		}
		values := []any{
			b.pkg.path, b.pkg.name, b.source.text, b.imports, b.uses, dependencies,
			b.models, modelSources, p.lean, p.generator,
		}
		data, err := json.Marshal(values)
		if err != nil {
			return err
		}
		b.hash = fmt.Sprintf("%x", sha256.Sum256(data))
		delete(active, name)
		ordered = append(ordered, b)
		return nil
	}
	for _, name := range sortedKeys(p.blocks) {
		if err := visit(p.blocks[name]); err != nil {
			return nil, err
		}
	}
	return ordered, nil
}
