package main

import (
	"encoding/json"
	"fmt"
	"io"
	"os"
	"slices"
	"strconv"

	"github.com/conao3/leanfran-go"
	"github.com/conao3/leanfran-go/internal/embed"
)

const install = "install the compiler of this release with nix profile install 'github:conao3/lean-leanfran/v" + leanfran.Version + "#leanfran'"

const codes = "exit codes: 0 success, 252 invalid parameters, 254 input that cannot be converted, 255 other errors"

const usage = "usage: leanfran-go <command>\n\ncommands:\n  scan\n      " + scanSummary + "\n  translate\n      " + translateSummary +
	"\n\nThe leanfran compiler runs these commands with JSON on the standard input.\n\n" + codes + "\n"

const (
	scanSummary      = "Print the Lean blocks and the modeled functions of a Go module as JSON."
	translateSummary = "Print the Lean models of the modeled functions as JSON."
)

var summaries = map[string]string{
	"scan":      scanSummary,
	"translate": translateSummary,
}

func main() {
	os.Exit(run(os.Args[1:]))
}

func versions() (embed.Versions, bool) {
	v := embed.Versions{
		Release: os.Getenv("LEANFRAN_VERSION"), Generator: os.Getenv("LEANFRAN_GENERATOR_VERSION"),
		Lean: os.Getenv("LEANFRAN_LEAN_VERSION"),
	}
	for _, check := range []struct {
		name, got, want, fix string
	}{
		{"release version", v.Release, leanfran.Version, "use a compiler from the Go module's release or update the Go module to the compiler's release"},
		{"generator version", v.Generator, strconv.Itoa(leanfran.GeneratorVersion), "rebuild the compiler from the Go module's source revision"},
		{"Lean version", v.Lean, embed.LeanVersion, "use a compiler built with the Lean version of the Go module's release"},
	} {
		if check.got == "" {
			fmt.Fprintln(os.Stderr, "leanfran: run leanfran --lang go sync, check or status in the Go project")
			return v, false
		}
		if check.got != check.want {
			fmt.Fprintf(os.Stderr, "leanfran: compiler %s %q, expected %s; %s, or %s\n", check.name, check.got, check.want, check.fix, install)
			return v, false
		}
	}
	return v, true
}

func run(args []string) int {
	if len(args) > 0 && slices.Contains([]string{"sync", "check", "status"}, args[0]) {
		fmt.Fprintf(os.Stderr, "leanfran: the leanfran compiler that ran this module tool is older than github.com/conao3/leanfran-go %s; %s\n", leanfran.Version, install)
		return 255
	}
	if len(args) == 0 {
		fmt.Fprint(os.Stderr, usage)
		return 252
	}
	if isHelp(args[0]) {
		fmt.Print(usage)
		return 0
	}
	command := args[0]
	summary, ok := summaries[command]
	if !ok {
		return usageError("leanfran-go", fmt.Sprintf("unknown command '%s'", command))
	}
	if slices.ContainsFunc(args[1:], isHelp) {
		fmt.Printf("usage: leanfran-go %s\n\n%s\n\n%s\n", command, summary, codes)
		return 0
	}
	v, ok := versions()
	if !ok {
		return 255
	}
	if len(args) > 1 {
		return usageError("leanfran-go "+command, fmt.Sprintf("unknown option '%s' for %s", args[1], command))
	}
	var input embed.Input
	data, err := io.ReadAll(os.Stdin)
	if err != nil {
		return fail(255, fmt.Sprintf("%s: %v", command, err))
	}
	if !json.Valid(data) {
		return fail(252, fmt.Sprintf("the input of %s is not JSON: %v", command, json.Unmarshal(data, &input)))
	}
	if err := json.Unmarshal(data, &input); err != nil || input.Root == "" {
		return fail(252, fmt.Sprintf("the input of %s must be an object with the string \"root\"", command))
	}
	var result any
	if command == "scan" {
		result, err = embed.Scan(input.Root, v)
	} else {
		result, err = embed.Translate(input.Root, v, input)
	}
	if err != nil {
		fmt.Fprintln(os.Stderr, embed.Diagnostic(input.Root, err))
		return 254
	}
	if err := json.NewEncoder(os.Stdout).Encode(result); err != nil {
		return fail(255, fmt.Sprintf("%s: %v", command, err))
	}
	return 0
}

func isHelp(arg string) bool {
	return arg == "--help" || arg == "-h"
}

func fail(code int, message string) int {
	fmt.Fprintln(os.Stderr, "leanfran: "+message)
	return code
}

func usageError(place, message string) int {
	code := fail(252, message)
	fmt.Fprintf(os.Stderr, "leanfran: see '%s --help'\n", place)
	return code
}
