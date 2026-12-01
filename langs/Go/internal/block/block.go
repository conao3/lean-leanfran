// Package block compares the Lean blocks of a program with the blocks that its generated Go came from.
package block

import (
	"fmt"
	"net/url"
	"os"
	"os/exec"
	"path/filepath"
	"reflect"
	"runtime"
	"strings"
	"sync"
)

// Stale reports a Lean block whose generated Go came from other content.
type Stale struct {
	Message string
}

func (e *Stale) Error() string { return e.Message }

func stale(format string, args ...any) *Stale {
	return &Stale{Message: "leanfran: " + fmt.Sprintf(format, args...)}
}

func outOfDate(name string) *Stale {
	return stale("the Lean block %s is out of date; run 'leanfran --lang go sync'", name)
}

type state int

const (
	current state = iota + 1
	replaced
)

type recorded struct {
	content Content
	models  []any
	file    string
}

var registry = struct {
	sync.Mutex
	recorded map[string][]recorded
	states   map[string]state
	synced   map[string]bool
}{recorded: make(map[string][]recorded), states: make(map[string]state), synced: make(map[string]bool)}

// caller returns the import path (main for a command) and the file of the code that called the function depth calls
// above the caller of this one.
func caller(depth int) (pkg, file string) {
	var pcs [1]uintptr
	runtime.Callers(depth+2, pcs[:])
	frame, _ := runtime.CallersFrames(pcs[:]).Next()
	slash := strings.LastIndexByte(frame.Function, '/') + 1
	name, _, _ := strings.Cut(frame.Function[slash:], ".")
	pkg = frame.Function[:slash] + name
	if path, err := url.PathUnescape(pkg); err == nil {
		pkg = path
	}
	return pkg, frame.File
}

// Record keeps the block of a package until Check, which runs after all the variables of the package have values.
func Record(content Content, models []any) {
	pkg, file := caller(3)
	registry.Lock()
	defer registry.Unlock()
	registry.recorded[pkg] = append(registry.recorded[pkg], recorded{content, models, file})
}

func (r recorded) key(pkg, text string) string {
	content := r.content
	if content.File != "" {
		content.Source = text
	}
	for _, m := range r.models {
		if t := reflect.TypeOf(m); t != nil {
			content.Models = append(content.Models, shape(pkg, t, nil))
		}
	}
	return content.Key()
}

// Check compares the blocks that a package recorded with the key in its generated Go. text is the content of the
// file that LeanFile names.
func Check(name, key, text string) {
	pkg, _ := caller(2)
	registry.Lock()
	defer registry.Unlock()
	blocks := registry.recorded[pkg]
	for _, b := range blocks {
		if b.key(pkg, text) == key {
			registry.states[name] = current
			return
		}
	}
	if len(blocks) == 0 {
		return
	}
	if os.Getenv("LEANFRAN_AUTO_SYNC") != "1" {
		panic(outOfDate(name))
	}
	if err := regenerate(name, blocks[0].file); err != nil {
		panic(err)
	}
	registry.states[name] = replaced
}

// Require returns an error unless the generated Go of a block came from the block of the program.
func Require(name string) error {
	registry.Lock()
	defer registry.Unlock()
	switch registry.states[name] {
	case current:
		return nil
	case replaced:
		return stale("the generated package of the Lean block %s takes effect when the program is built again", name)
	default:
		return outOfDate(name)
	}
}

func projectRoot(file string) (string, *Stale) {
	if !filepath.IsAbs(file) {
		return "", stale("LEANFRAN_AUTO_SYNC=1 needs a program built without -trimpath")
	}
	start := filepath.Dir(file)
	for _, name := range []string{"leanfran.toml", "go.mod"} {
		for dir := start; ; dir = filepath.Dir(dir) {
			if info, err := os.Stat(filepath.Join(dir, name)); err == nil && !info.IsDir() {
				return dir, nil
			}
			if dir == filepath.Dir(dir) {
				break
			}
		}
	}
	return "", stale("no leanfran.toml or go.mod in %s or a directory above it", start)
}

func regenerate(name, file string) error {
	root, failure := projectRoot(file)
	if failure != nil {
		return failure
	}
	if !registry.synced[root] {
		cli := os.Getenv("LEANFRAN_CLI")
		if cli == "" {
			path, err := exec.LookPath("leanfran")
			if err != nil {
				return stale("LEANFRAN_AUTO_SYNC=1 needs the compiler `leanfran` on PATH (or set LEANFRAN_CLI)")
			}
			cli = path
		}
		cmd := exec.Command(cli, "--lang", "go", "sync", "--dir", root)
		cmd.Env = append(os.Environ(), "LEANFRAN_AUTO_SYNC=0")
		cmd.Stdout, cmd.Stderr = os.Stderr, os.Stderr
		if err := cmd.Run(); err != nil {
			reason := err.Error()
			if cmd.ProcessState != nil {
				reason = fmt.Sprintf("exit %d", cmd.ProcessState.ExitCode())
			}
			return stale("`leanfran --lang go sync --dir %s` failed (%s)", root, reason)
		}
		registry.synced[root] = true
	}
	fmt.Fprintf(os.Stderr, "leanfran: regenerated the Lean block %s of %s; the generated package takes effect when the program is built again\n", name, root)
	return nil
}
