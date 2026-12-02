package schema

import (
	"encoding/json"
	"math/big"
	"regexp"
	"strconv"
	"strings"
)

var canonical = regexp.MustCompile(`^(0|[1-9][0-9]*)$`)

// integerOf is the integer of a JSON number with no fraction, as the Lean decoders read it.
func integerOf(n json.Number) (*big.Int, bool) {
	text := string(n)
	exponent := 0
	if i := strings.IndexAny(text, "eE"); i >= 0 {
		e, err := strconv.Atoi(text[i+1:])
		if err != nil {
			return nil, false
		}
		text, exponent = text[:i], e
	}
	if whole, fraction, ok := strings.Cut(text, "."); ok {
		text, exponent = whole+fraction, exponent-len(fraction)
	}
	mantissa, ok := new(big.Int).SetString(text, 10)
	if !ok {
		return nil, false
	}
	if mantissa.Sign() == 0 {
		return mantissa, true
	}
	if exponent > 10000 {
		return nil, false
	}
	if exponent >= 0 {
		return mantissa.Mul(mantissa, new(big.Int).Exp(big.NewInt(10), big.NewInt(int64(exponent)), nil)), true
	}
	if -exponent >= len(strings.TrimLeft(text, "-")) {
		return nil, false
	}
	quotient, remainder := new(big.Int).QuoRem(mantissa, new(big.Int).Exp(big.NewInt(10), big.NewInt(int64(-exponent)), nil), new(big.Int))
	return quotient, remainder.Sign() == 0
}

func digitRange(low, high byte) string {
	if low == high {
		return string(low)
	}
	return "[" + string(low) + "-" + string(high) + "]"
}

func anyDigits(n int) string {
	switch n {
	case 0:
		return ""
	case 1:
		return "[0-9]"
	default:
		return "[0-9]{" + strconv.Itoa(n) + "}"
	}
}

func alternatives(patterns []string) string {
	if len(patterns) == 1 {
		return patterns[0]
	}
	return "(" + strings.Join(patterns, "|") + ")"
}

// sameLength is the pattern of the decimals from low to high, which have the same number of digits.
func sameLength(low, high string) string {
	if low == "" {
		return ""
	}
	a, b := low[0], high[0]
	if a == b {
		return string(a) + sameLength(low[1:], high[1:])
	}
	rest := len(low) - 1
	zeros, nines := strings.Repeat("0", rest), strings.Repeat("9", rest)
	var patterns []string
	first, last := a, b
	if low[1:] != zeros {
		first = a + 1
		patterns = append(patterns, string(a)+sameLength(low[1:], nines))
	}
	if high[1:] != nines {
		last = b - 1
	}
	if first <= last {
		patterns = append(patterns, digitRange(first, last)+anyDigits(rest))
	}
	if high[1:] != nines {
		patterns = append(patterns, string(b)+sameLength(zeros, high[1:]))
	}
	return alternatives(patterns)
}

// decimals is the pattern of the decimals from low to high, which a decimal string of a Lean decoder matches.
func decimals(low, high *big.Int) string {
	if low.Sign() < 0 {
		low = new(big.Int)
	}
	if low.Cmp(high) > 0 {
		return "x^"
	}
	var patterns []string
	for n := len(low.String()); n <= len(high.String()); n++ {
		least := new(big.Int)
		if n > 1 {
			least.Exp(big.NewInt(10), big.NewInt(int64(n-1)), nil)
		}
		most := new(big.Int).Sub(new(big.Int).Exp(big.NewInt(10), big.NewInt(int64(n)), nil), big.NewInt(1))
		if least.Cmp(low) < 0 {
			least = low
		}
		if most.Cmp(high) > 0 {
			most = high
		}
		patterns = append(patterns, sameLength(least.String(), most.String()))
	}
	return "^" + alternatives(patterns) + "$"
}

// decimalString is the schema of a UInt64 or a USize, which JSON writes as a decimal string, within the bounds.
func decimalString(bounds map[string]string) document {
	low, high := new(big.Int), new(big.Int).SetUint64(^uint64(0))
	for key, value := range bounds {
		n, ok := new(big.Int).SetString(value, 10)
		if !ok {
			continue
		}
		switch key {
		case "minimum":
			if n.Cmp(low) > 0 {
				low = n
			}
		case "exclusiveMinimum":
			if n.Add(n, big.NewInt(1)); n.Cmp(low) > 0 {
				low = n
			}
		case "maximum":
			if n.Cmp(high) < 0 {
				high = n
			}
		case "exclusiveMaximum":
			if n.Sub(n, big.NewInt(1)); n.Cmp(high) < 0 {
				high = n
			}
		}
	}
	return document{"type": "string", "pattern": decimals(low, high)}
}
