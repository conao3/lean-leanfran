package schematest

import (
	"encoding/json"
	"os"
	"reflect"
	"testing"
)

func withoutPatterns(value any) any {
	switch value := value.(type) {
	case map[string]any:
		for key, item := range value {
			if pattern, ok := item.(string); key == "pattern" && ok && pattern != "" {
				delete(value, key)
			} else {
				withoutPatterns(item)
			}
		}
	case []any:
		for _, item := range value {
			withoutPatterns(item)
		}
	}
	return value
}

func TestSchemas(t *testing.T) {
	tests := []struct {
		name string
		typ  interface {
			JSONSchema(string) (map[string]any, error)
		}
	}{
		{"schema", SchemaRecord{}},
		{"range", CheckedRange{}},
		{"mixed", TypedMixedNat{}},
	}
	decode := func(t *testing.T, data []byte) any {
		t.Helper()
		var doc any
		if err := json.Unmarshal(data, &doc); err != nil {
			t.Fatal(err)
		}
		return doc
	}
	for _, test := range tests {
		t.Run(test.name, func(t *testing.T) {
			want, err := test.typ.JSONSchema("draft-2020-12")
			if err != nil {
				t.Fatal(err)
			}
			data, err := json.Marshal(want)
			if err != nil {
				t.Fatal(err)
			}
			path := test.name + "/" + test.name + ".schema.json"
			got, err := os.ReadFile(path)
			if err != nil {
				t.Fatal(err)
			}
			if !reflect.DeepEqual(withoutPatterns(decode(t, got)), withoutPatterns(decode(t, data))) {
				t.Errorf("C and Go schemas differ\nC:  %s\nGo: %s", got, data)
			}
		})
	}
}
