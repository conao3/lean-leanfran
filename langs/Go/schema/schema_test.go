package schema

import (
	"encoding/json"
	"testing"
)

func TestBoundsOfTheTypeAndOfTheConditions(t *testing.T) {
	for _, tc := range []struct {
		desc   Desc
		bounds map[string]string
		draft  string
		open   string
	}{
		{
			Desc{Kind: "nat"},
			map[string]string{"minimum": "-5"},
			`{"minimum":0,"type":"integer"}`, `{"minimum":0,"type":"integer"}`,
		},
		{
			Desc{Kind: "uint", Bits: 8},
			map[string]string{"maximum": "300", "exclusiveMinimum": "3", "minimum": "2"},
			`{"exclusiveMinimum":3,"maximum":255,"minimum":2,"type":"integer"}`,
			`{"exclusiveMinimum":true,"maximum":255,"minimum":3,"type":"integer"}`,
		},
		{
			Desc{Kind: "fin", Bound: "10"},
			map[string]string{"maximum": "2"},
			`{"exclusiveMaximum":10,"maximum":2,"minimum":0,"type":"integer"}`, `{"maximum":2,"minimum":0,"type":"integer"}`,
		},
		{
			Desc{Kind: "fin", Bound: "10"},
			map[string]string{"exclusiveMaximum": "20", "minimum": "1"},
			`{"exclusiveMaximum":10,"minimum":1,"type":"integer"}`,
			`{"exclusiveMaximum":true,"maximum":10,"minimum":1,"type":"integer"}`,
		},
		{
			Desc{Kind: "int"},
			map[string]string{"minimum": "9007199254740993", "maximum": "18446744073709551617"},
			`{"maximum":18446744073709551617,"minimum":9007199254740993,"type":"integer"}`,
			`{"maximum":18446744073709551617,"minimum":9007199254740993,"type":"integer"}`,
		},
	} {
		d := Desc{Kind: "subtype", First: &tc.desc, Bounds: tc.bounds}
		for target, want := range map[string]string{"draft-2020-12": tc.draft, "openapi-3.0": tc.open} {
			s, err := JSONSchema(&d, target)
			if err != nil {
				t.Fatal(err)
			}
			delete(s, "$schema")
			if got, err := json.Marshal(s); err != nil || string(got) != want {
				t.Errorf("%s %s %v: %s, want %s (%v)", target, tc.desc.Kind, tc.bounds, got, want, err)
			}
		}
	}
}
