package embed

import (
	"go/token"
	"go/types"
	"os"
	"path/filepath"
	"reflect"
	"strings"
	"testing"
	"unicode/utf8"
)

func scannerProject(t *testing.T, files map[string]string) *project {
	t.Helper()
	root, err := filepath.EvalSymlinks(t.TempDir())
	if err != nil {
		t.Fatal(err)
	}
	p := &project{
		root: root, moduleDir: root, paths: []string{root}, module: "example.com/test",
		blocks: make(map[string]*block), packages: make(map[string]*goPackage),
	}
	for name, data := range files {
		path := filepath.Join(p.root, name)
		if err := os.MkdirAll(filepath.Dir(path), 0o755); err != nil {
			t.Fatal(err)
		}
		if err := os.WriteFile(path, []byte(data), 0o600); err != nil {
			t.Fatal(err)
		}
	}
	return p
}

func locate(s source, row, column int) (int, int) {
	offset := 0
	for i := 1; i < row; i++ {
		offset += strings.IndexByte(s.text[offset:], '\n') + 1
	}
	for i := 0; i < column && offset < len(s.text) && s.text[offset] != '\n'; i++ {
		_, width := utf8.DecodeRuneInString(s.text[offset:])
		offset += width
	}
	var found [3]int
	for _, entry := range s.entries() {
		if entry[0] <= offset {
			found = entry
		}
	}
	return found[1], found[2] + offset - found[0]
}

func TestScan(t *testing.T) {
	const raw = "package raw\r\nimport lf \"github.com/conao3/leanfran-go\"\r\nvar _ = lf.Lean(`\r\ndef café := 2\r\n`, lf.Imports(\"Std.Data.HashMap\"))\r\n"
	const interpreted = "package text\nimport \"github.com/conao3/leanfran-go\"\nvar _ = leanfran.Lean(\"def x := 1\\ndef y := \\u732b\")\n"
	p := scannerProject(t, map[string]string{
		"raw/raw.go":      raw,
		"raw/helper.go":   "package raw\nvar X = 1\n",
		"raw/raw_test.go": raw,
		"text/text.go":    interpreted,
		"file/file.go":    "package file\nimport \"github.com/conao3/leanfran-go\"\nvar _ = leanfran.LeanFile(\"code.lean\")\n",
		"file/code.lean":  "def 漢 := ?\n",
		"other/other.go":  "package other\nimport leanfran \"example.org/other\"\nvar _ = leanfran.Lean(x + y)\n",
	})
	if err := p.scan(); err != nil {
		t.Fatal(err)
	}
	for _, tt := range []struct {
		name, file, text  string
		row, column       int
		wantLine, wantCol int
	}{
		{"raw", "raw.go", "\ndef café := 2\n", 2, 9, 4, 11},
		{"text", "text.go", "def x := 1\ndef y := 猫", 2, 9, 3, strings.Index(strings.Split(interpreted, "\n")[2], `\u732b`) + 1},
		{"file", "code.lean", "def 漢 := ?\n", 1, 9, 1, 12},
	} {
		t.Run(tt.name, func(t *testing.T) {
			b := p.blocks[p.module+"/"+tt.name]
			if b == nil || b.source.text != tt.text || filepath.Base(b.source.file) != tt.file {
				t.Fatalf("unexpected block: %+v", b)
			}
			line, col := locate(b.source, tt.row, tt.column)
			if line != tt.wantLine || col != tt.wantCol {
				t.Fatalf("mapped position %d:%d, expected %d:%d", line, col, tt.wantLine, tt.wantCol)
			}
		})
	}
	if len(p.blocks) != 3 || len(p.packages[p.module+"/raw"].files) != 2 {
		t.Fatalf("expected three blocks and two production files in raw")
	}
}

func TestScanErrors(t *testing.T) {
	const header = "package input\nimport \"github.com/conao3/leanfran-go\"\n"
	for _, tt := range []struct{ name, first, second, want string }{
		{"concat", "var _ = leanfran.Lean(\"def x := \" + \"1\")", "", "expected a string literal"},
		{"duplicate", "var _ = leanfran.Lean(\"\")", "var _ = leanfran.Lean(\"\")", "duplicate block"},
		{"missing-file", "var _ = leanfran.LeanFile(\"../elsewhere.lean\")", "", "requires a file in the package directory"},
	} {
		t.Run(tt.name, func(t *testing.T) {
			files := map[string]string{"first.go": header + tt.first}
			if tt.second != "" {
				files["second.go"] = header + tt.second
			}
			p := scannerProject(t, files)
			if err := p.scan(); err == nil || !strings.Contains(err.Error(), tt.want) {
				t.Fatalf("scan returned %v", err)
			}
		})
	}
}

func TestUses(t *testing.T) {
	p := &project{blocks: make(map[string]*block)}
	for _, name := range []string{"a", "b", "c"} {
		p.blocks[name] = &block{pkg: &goPackage{path: name}, pos: token.Position{Filename: name + ".go", Line: 1, Column: 1}}
	}
	p.blocks["a"].uses = []string{"b"}
	p.blocks["b"].uses = []string{"c"}
	p.blocks["c"].uses = []string{"a"}
	if _, err := p.order(); err == nil || !strings.Contains(err.Error(), "cycle in Uses") {
		t.Fatalf("order returned %v", err)
	}
	p.blocks["c"].uses = []string{"unknown"}
	if _, err := p.order(); err == nil || !strings.Contains(err.Error(), "has no Lean block") {
		t.Fatalf("order returned %v", err)
	}
	p.blocks["c"].uses = nil
	order, err := p.order()
	if err != nil || len(order) != 3 || len(order[2].deps) != 2 || order[2].pkg.path != "a" {
		t.Fatalf("order returned %v, %v", order, err)
	}
}

func TestVerificationRejectsInvalidImportedPackage(t *testing.T) {
	p := scannerProject(t, map[string]string{
		"broken/broken.go": "package broken\nvar Err int = absent\n",
		"caller/caller.go": "package caller\nimport \"example.com/test/broken\"\nfunc F() int { return broken.Err }\n",
	})
	if err := p.scan(); err != nil {
		t.Fatal(err)
	}
	i := &modelImporter{
		p: p, strict: true,
		cache: make(map[string]*types.Package), errors: make(map[string]error),
		active: make(map[string]bool), info: make(map[string]*types.Info),
	}
	if _, _, err := i.check(p.packages["example.com/test/broken"]); err == nil {
		t.Fatal("expected the dependency to be invalid")
	}
	if _, _, err := i.check(p.packages["example.com/test/caller"]); err == nil {
		t.Fatal("a partially checked dependency must still report its error")
	}
}

func TestReplacements(t *testing.T) {
	p := scannerProject(t, map[string]string{
		"a/a.go": "package a\n\nimport \"github.com/conao3/leanfran-go\"\n\nvar _ = leanfran.Lean(`def f (x : Int64) := x`)\n\n" +
			"//leanfran:model refines=f\nfunc fHost(x int64) int64 { return x }\n\n" +
			"//leanfran:model refines=f requires=ok ensures=e:small\nfunc G(x int64) int64 { return x }\n",
		"a/a_linux.go": "package a\n\n//leanfran:model refines=f\nfunc L(x int64) int64 { return x }\n",
		"a/tags.go":    "//go:build !plan9\n\npackage a\n\n//leanfran:model refines=f\nfunc T(x int64) int64 { return x }\n",
		"h/h.go":       "package h\n\n//leanfran:model spec=example.com/test/a refines=f\nfunc F(x int64) int64 { return x }\n",
		"i/i.go":       "package i\n\n//leanfran:model spec=example.com/test/b refines=g\nfunc F(x int64) int64 { return x }\n",
		"j/j.go":       "package j\n\nimport _ \"example.com/test/i\"\n",
		"b/b.go": "package b\n\nimport (\n\t_ \"example.com/test/j\"\n\t\"github.com/conao3/leanfran-go\"\n)\n\n" +
			"var _ = leanfran.Lean(`def g (x : Int64) := f x`, leanfran.Uses(\"example.com/test/a\"))\n",
		"b/internal/c/c.go": "package c\n\nimport \"github.com/conao3/leanfran-go\"\n\nvar _ = leanfran.Lean(`def k (x : Int64) := x`)\n",
		"k/k.go":            "package k\n\n//leanfran:model spec=example.com/test/b/internal/c refines=k\nfunc F(x int64) int64 { return x }\n",
		"b/k/k.go":          "package k\n\n//leanfran:model spec=example.com/test/b/internal/c refines=k\nfunc F(x int64) int64 { return x }\n",
	})
	if err := p.scan(); err != nil {
		t.Fatal(err)
	}
	blocks, err := p.order()
	if err != nil {
		t.Fatal(err)
	}
	jobs := make(map[string]*batchJob)
	for _, b := range blocks {
		jobs[b.pkg.path] = &batchJob{}
	}
	if err := p.replacements(blocks, p.functions(), jobs); err != nil {
		t.Fatal(err)
	}
	want := map[string]batchJob{
		"example.com/test/a": {
			Hosts: []string{"example.com/test/a#fHost", "example.com/test/h#F"}, Shared: true,
			Specs: []string{"f", "ok", "small"}, ExportedSpecs: []string{"f"},
		},
		"example.com/test/b":            {Hosts: []string{"example.com/test/a#fHost", "example.com/test/h#F"}, ExportedSpecs: []string{"g"}},
		"example.com/test/b/internal/c": {Hosts: []string{"example.com/test/b/k#F"}, ExportedSpecs: []string{"k"}},
	}
	for name, job := range jobs {
		if got := *job; !reflect.DeepEqual(got, want[name]) {
			t.Errorf("%s: %+v, want %+v", name, got, want[name])
		}
	}
}

func TestSameTypes(t *testing.T) {
	for _, c := range []struct {
		signature, host string
		want            bool
	}{
		{"(uint64,[]int64)string", "(uint64,[]int64=int)string=example.com/a.Name", true},
		{"(int64)int64", "(int64)int64,error", true},
		{"()", "()", true},
		{"(example.com/a.T@M.T)", "(example.com/a.T@M.U)", false},
		{"(int64,int64)int64", "(int64)int64", false},
		{"", "()", false},
	} {
		if got := sameTypes(c.signature, c.host); got != c.want {
			t.Errorf("%s, %s: %v", c.signature, c.host, got)
		}
	}
}
