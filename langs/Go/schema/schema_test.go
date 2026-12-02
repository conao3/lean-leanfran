package schema

import (
	"encoding/json"
	"regexp"
	"strconv"
	"testing"

	"github.com/conao3/leanfran-go/rt"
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

const full = `^([0-9]|[1-9][0-9]|[1-9][0-9]{2}|[1-9][0-9]{3}|[1-9][0-9]{4}|[1-9][0-9]{5}|[1-9][0-9]{6}|[1-9][0-9]{7}|[1-9][0-9]{8}|[1-9][0-9]{9}|[1-9][0-9]{10}|[1-9][0-9]{11}|[1-9][0-9]{12}|[1-9][0-9]{13}|[1-9][0-9]{14}|[1-9][0-9]{15}|[1-9][0-9]{16}|[1-9][0-9]{17}|[1-9][0-9]{18}|1([0-7][0-9]{18}|8([0-3][0-9]{17}|4([0-3][0-9]{16}|4([0-5][0-9]{15}|6([0-6][0-9]{14}|7([0-3][0-9]{13}|4([0-3][0-9]{12}|40([0-6][0-9]{10}|7([0-2][0-9]{9}|3([0-6][0-9]{8}|70([0-8][0-9]{6}|9([0-4][0-9]{5}|5([0-4][0-9]{4}|5(0[0-9]{3}|1([0-5][0-9]{2}|6(0[0-9]|1[0-5])))))))))))))))))$`

func TestDecimalStrings(t *testing.T) {
	for _, tc := range []struct {
		bounds map[string]string
		want   string
	}{
		{nil, full},
		{map[string]string{"maximum": "1250", "exclusiveMinimum": "7"}, `^([8-9]|[1-9][0-9]|[1-9][0-9]{2}|1([0-1][0-9]{2}|2([0-4][0-9]|50)))$`},
		{map[string]string{"exclusiveMaximum": "0"}, "x^"},
	} {
		d := Desc{Kind: "subtype", First: &Desc{Kind: "uint", Bits: 64}, Bounds: tc.bounds}
		s, err := JSONSchema(&d, "draft-2020-12")
		if err != nil || s["pattern"] != tc.want || s["type"] != "string" {
			t.Errorf("%v: %v, %v", tc.bounds, s, err)
		}
	}
	pattern := regexp.MustCompile(full)
	for _, tc := range []struct {
		value any
		ok    bool
	}{
		{"18446744073709551615", true},
		{"0", true},
		{"18446744073709551616", false},
		{"007", false},
		{"1_000", false},
		{"-0", false},
		{"+1", false},
		{json.Number("7"), false},
	} {
		failed := false
		Parse(&Desc{Kind: "uint", Bits: 64}, tc.value, func(string, ...any) { failed = true })
		text, isString := tc.value.(string)
		if !failed != tc.ok || (isString && pattern.MatchString(text)) != tc.ok {
			t.Errorf("%#v: decoded %v, pattern %v", tc.value, !failed, isString && pattern.MatchString(text))
		}
	}
}

func TestIntegralNumbers(t *testing.T) {
	for _, tc := range []struct {
		desc  Desc
		value string
		want  string
	}{
		{Desc{Kind: "nat"}, "1.0", "1"},
		{Desc{Kind: "nat"}, "1e2", "100"},
		{Desc{Kind: "nat"}, "-0", "0"},
		{Desc{Kind: "nat"}, "10e-1", "1"},
		{Desc{Kind: "nat"}, "1.5", ""},
		{Desc{Kind: "nat"}, "123456789012345678901.0", "123456789012345678901"},
		{Desc{Kind: "nat"}, "1e20", "100000000000000000000"},
		{Desc{Kind: "uint", Bits: 8}, "2.55e2", "255"},
		{Desc{Kind: "uint", Bits: 8}, "2.56e2", ""},
		{Desc{Kind: "sint", Bits: 8}, "-1.28e2", "-128"},
		{Desc{Kind: "sint", Bits: 64}, "-9223372036854775808.0", "-9223372036854775808"},
		{Desc{Kind: "sint", Bits: 64}, "9223372036854775808", ""},
	} {
		failed := false
		v := Parse(&tc.desc, json.Number(tc.value), func(string, ...any) { failed = true })
		got := ""
		if !failed {
			switch tc.desc.Kind {
			case "nat":
				got = rt.NatString(v)
			case "uint":
				got = strconv.FormatUint(rt.Lean_unbox(v), 10)
			default:
				got = strconv.FormatInt(signed(rt.Lean_unbox(v), tc.desc.Bits), 10)
			}
		}
		if got != tc.want {
			t.Errorf("%s %s: %q, want %q", tc.desc.Kind, tc.value, got, tc.want)
		}
	}
}
