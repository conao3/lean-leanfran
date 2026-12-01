package block

import (
	"crypto/sha256"
	"encoding/hex"
	"encoding/json"
	"reflect"
	"slices"
	"strings"
)

// Content is what a Lean block says in its Go source.
type Content struct {
	File    string
	Source  string
	Imports []string
	Uses    []string
	Models  []string
}

// Key returns the hash that the generated Go of a block keeps.
func (c Content) Key() string {
	lists := [][]string{c.Imports, c.Uses, c.Models}
	for i, list := range lists {
		distinct := []string{}
		for _, item := range list {
			if !slices.Contains(distinct, item) {
				distinct = append(distinct, item)
			}
		}
		lists[i] = distinct
	}
	data, err := json.Marshal([]any{c.File, c.Source, lists})
	if err != nil {
		panic(err)
	}
	sum := sha256.Sum256(data)
	return hex.EncodeToString(sum[:])
}

// TypeName returns the name of a type in the key of a block in the package pkg.
func TypeName(pkg, path, name string) string {
	if path == "" || path == pkg {
		return name
	}
	return path + "." + name
}

// Field returns a struct field in the key of a block.
func Field(name, shape, tag string) string {
	constraint, _ := reflect.StructTag(tag).Lookup("leanfran")
	return name + " " + shape + " `" + constraint + "`"
}

// Struct returns a struct type in the key of a block.
func Struct(name string, fields []string) string {
	return name + "{" + strings.Join(fields, "; ") + "}"
}

func shape(pkg string, t reflect.Type, active []reflect.Type) string {
	name := t.Name()
	if name != "" {
		name = TypeName(pkg, t.PkgPath(), name)
	}
	switch {
	case t.Kind() == reflect.Struct && name != "math/big.Int" && !slices.Contains(active, t):
		active = append(active, t)
		fields := make([]string, t.NumField())
		for i := range fields {
			field := t.Field(i)
			fields[i] = Field(field.Name, shape(pkg, field.Type, active), string(field.Tag))
		}
		return Struct(name, fields)
	case name != "":
		return name
	case t.Kind() == reflect.Slice:
		return "[]" + shape(pkg, t.Elem(), active)
	case t.Kind() == reflect.Pointer:
		return "*" + shape(pkg, t.Elem(), active)
	default:
		return t.String()
	}
}
