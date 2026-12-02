package leanfran

import (
	"slices"

	"github.com/conao3/leanfran-go/internal/block"
)

type Block struct{}

type BlockOption struct {
	imports, uses []string
	models        []any
}

// LeanBlockStale reports a Lean block that changed since sync generated its Go.
type LeanBlockStale = block.Stale

func Lean(source string, options ...BlockOption) Block {
	record(block.Content{Source: source}, options)
	return Block{}
}

func LeanFile(file string, options ...BlockOption) Block {
	record(block.Content{File: file}, options)
	return Block{}
}

func Imports(modules ...string) BlockOption { return BlockOption{imports: modules} }
func Uses(packages ...string) BlockOption   { return BlockOption{uses: packages} }
func Models(models ...any) BlockOption      { return BlockOption{models: models} }

func record(content block.Content, options []BlockOption) {
	var models []any
	for _, option := range options {
		content.Imports = slices.Concat(content.Imports, option.imports)
		content.Uses = slices.Concat(content.Uses, option.uses)
		models = slices.Concat(models, option.models)
	}
	block.Record(content, models)
}

// CheckBlock is called by the generated Go of a Lean block. It panics with *LeanBlockStale when the package holds
// another block. text is the content of the file that LeanFile names.
func CheckBlock(name, key, text string) {
	block.Check(name, key, text)
}
