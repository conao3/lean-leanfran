package leanfrantest

import (
	"encoding/json"
	"fmt"
	"maps"
	"math"
	"math/rand/v2"
	"os"
	"reflect"
	"slices"
	"strconv"
	"strings"
	"testing"

	"github.com/conao3/leanfran-go"
	"github.com/conao3/leanfran-go/internal/block"
	"github.com/conao3/leanfran-go/rt"
	"github.com/conao3/leanfran-go/schema"
)

type Model struct {
	Name     string
	Spec     string
	Function any
	Params   []string
	Requires any
	Refines  any
	Order    []string
	Ensures  map[string]any
	Names    map[string]string
}

const (
	maxRuns = math.MaxInt32
	maxSeed = math.MaxInt64
)

type settings struct {
	runs *int
	seed *uint64
}

type Option func(*settings)

func Runs(n int) Option    { return func(s *settings) { s.runs = &n } }
func Seed(n uint64) Option { return func(s *settings) { s.seed = &n } }

func outOfRange(name string, least, most uint64, got any) error {
	return fmt.Errorf("leanfran: %s must be a decimal number between %d and %d (got %v)", name, least, most, got)
}

func environment(name string, fallback, least, most uint64) (uint64, error) {
	text := os.Getenv(name)
	if text == "" {
		return fallback, nil
	}
	n, err := strconv.ParseUint(text, 10, 64)
	if err != nil || n < least || n > most {
		return 0, outOfRange(name, least, most, strconv.Quote(text))
	}
	return n, nil
}

func (s settings) values() (int, uint64, error) {
	var runs, seed uint64
	var err error
	if s.runs == nil {
		if runs, err = environment("LEANFRAN_RUNS", 200, 1, maxRuns); err != nil {
			return 0, 0, err
		}
	} else if *s.runs < 1 || *s.runs > maxRuns {
		return 0, 0, outOfRange("Runs", 1, maxRuns, *s.runs)
	} else {
		runs = uint64(*s.runs)
	}
	if s.seed == nil {
		if seed, err = environment("LEANFRAN_SEED", 1, 0, maxSeed); err != nil {
			return 0, 0, err
		}
	} else if *s.seed > maxSeed {
		return 0, 0, outOfRange("Seed", 0, maxSeed, *s.seed)
	} else {
		seed = *s.seed
	}
	return int(runs), seed, nil
}

func Check(t *testing.T, m Model, opts ...Option) {
	t.Helper()
	var cfg settings
	for _, opt := range opts {
		opt(&cfg)
	}
	runs, seed, err := cfg.values()
	if err != nil {
		t.Fatal(err)
	}
	fn := reflect.ValueOf(m.Function)
	if fn.Kind() != reflect.Func || fn.IsNil() || fn.Type().IsVariadic() {
		t.Fatalf("%s: model must be a non-variadic function", m.Name)
	}
	if m.Refines == nil && len(m.Ensures) == 0 {
		t.Fatalf("%s: model needs a refines or ensures function", m.Name)
	}
	if err := m.checkOrder(); err != nil {
		t.Fatal(err)
	}
	if m.Spec != "" {
		if err := block.Require(m.Spec); err != nil {
			t.Fatal(err)
		}
	}
	if message := m.search(fn, runs, seed); message != "" {
		t.Error(message)
		return
	}
	t.Logf("%s: %d inputs passed (seed %d)", m.Name, runs, seed)
}

func (m Model) checkOrder() error {
	order, labels := slices.Sorted(slices.Values(m.Order)), slices.Sorted(maps.Keys(m.Ensures))
	if !slices.Equal(order, labels) {
		return fmt.Errorf("%s: Order must list each label of Ensures once", m.Name)
	}
	return nil
}

func (m Model) search(fn reflect.Value, runs int, seed uint64) string {
	rng := rand.New(rand.NewPCG(seed, 0))
	accepted, rejected := 0, int64(0)
	signature := fn.Type()
	for trial := uint64(0); accepted < runs; trial++ {
		values := sampler{rng: rng, trial: trial, used: make(map[reflect.Type][]reflect.Value)}
		if rejected > 100*int64(runs) {
			return fmt.Sprintf("%s: only %d of %d inputs satisfied requires (seed %d)", m.Name, accepted, runs, seed)
		}
		input := make([]reflect.Value, signature.NumIn())
		for i := range input {
			v, err := values.sample(signature.In(i), 0)
			if err != nil {
				return fmt.Sprintf("%s: argument %d: %v", m.Name, i+1, err)
			}
			input[i] = v
		}
		failure, discard := compare(m, fn, input)
		if discard {
			rejected++
			continue
		}
		if failure != nil {
			input, failure = m.shrink(fn, input, failure)
			return fmt.Sprintf("%s [%s]: %s (seed %d, run %d)\n  input: %s\n  %s",
				m.Name, failure.label, failure.what, seed, accepted, arguments(m.Params, input), failure.detail)
		}
		accepted++
	}
	return ""
}

type failure struct {
	label, what, detail string
}

func specFailed(label string, err error) *failure {
	return &failure{label, "the spec failed", "error: " + err.Error()}
}

func (m Model) broken(label, result string) *failure {
	name := m.Names[label]
	if name == "" {
		name = label
	}
	return &failure{label, name + " does not hold", "result: " + result}
}

func arguments(names []string, args []reflect.Value) string {
	out := make([]string, len(args))
	for i, arg := range args {
		out[i] = show(arg)
		if len(names) == len(args) && names[i] != "_" {
			out[i] = names[i] + "=" + out[i]
		}
	}
	return strings.Join(out, ", ")
}

func results(args []reflect.Value) string {
	if len(args) == 1 {
		return show(args[0])
	}
	return "(" + arguments(nil, args) + ")"
}

func resultTypes(args []reflect.Value) string {
	out := make([]string, len(args))
	for i, arg := range args {
		out[i] = arg.Type().String()
	}
	if len(out) == 1 {
		return out[0]
	}
	return "(" + strings.Join(out, ", ") + ")"
}

func show(v reflect.Value) string {
	if v.CanInterface() {
		if named, ok := v.Interface().(interface{ LeanfranDesc() *schema.Desc }); ok && named.LeanfranDesc().Kind == "enum" {
			var name string
			data, err := json.Marshal(v.Interface())
			if err == nil && json.Unmarshal(data, &name) == nil {
				return name
			}
		}
	}
	switch v.Kind() {
	case reflect.String:
		return strconv.Quote(v.String())
	case reflect.Slice:
		out := make([]string, v.Len())
		for i := range out {
			out[i] = show(v.Index(i))
		}
		return "[" + strings.Join(out, ", ") + "]"
	case reflect.Struct:
		out := make([]string, v.NumField())
		for i := range out {
			out[i] = v.Type().Field(i).Name + "=" + show(v.Field(i))
		}
		return v.Type().Name() + "{" + strings.Join(out, ", ") + "}"
	default:
		return fmt.Sprint(v)
	}
}

var errorType = reflect.TypeFor[error]()

func invoke(callable any, args []reflect.Value) (result []reflect.Value, err error) {
	f := reflect.ValueOf(callable)
	if f.Kind() != reflect.Func || f.IsNil() || f.Type().IsVariadic() {
		return nil, fmt.Errorf("the spec must be a non-variadic function")
	}
	if n := f.Type().NumIn(); n != len(args) {
		plural := "s"
		if n == 1 {
			plural = ""
		}
		return nil, fmt.Errorf("the spec takes %d argument%s, not %d", n, plural, len(args))
	}
	defer func() {
		if e := recover(); e != nil {
			err = fmt.Errorf("panic: %v", e)
		}
	}()
	in := make([]reflect.Value, len(args))
	for i, arg := range args {
		want := f.Type().In(i)
		adapted, ok := adapt(arg, want)
		if !ok {
			return nil, fmt.Errorf("argument %d has type %s, the spec expects %s", i+1, arg.Type(), want)
		}
		in[i] = adapted
	}
	result = f.Call(in)
	if n := len(result); n != 0 && result[n-1].Type() == errorType {
		e := result[n-1]
		result = result[:n-1]
		if !e.IsNil() {
			return result, e.Interface().(error)
		}
	}
	return result, nil
}

func adapt(v reflect.Value, want reflect.Type) (reflect.Value, bool) {
	switch {
	case v.Type().AssignableTo(want):
		return v, true
	case sameWidth(v.Type(), want) && v.CanConvert(want):
		return v.Convert(want), true
	case v.Kind() == reflect.Slice && want.Kind() == reflect.Slice:
		out := reflect.MakeSlice(want, v.Len(), v.Len())
		for i := 0; i < v.Len(); i++ {
			x, ok := adapt(v.Index(i), want.Elem())
			if !ok {
				return reflect.Value{}, false
			}
			out.Index(i).Set(x)
		}
		return out, true
	default:
		return reflect.Value{}, false
	}
}

func specification(oracle any, inputs []reflect.Value) (result []reflect.Value, err error) {
	rt.RaisingPanics(func() { result, err = invoke(oracle, cloneAll(inputs)) })
	return result, err
}

func predicate(oracle any, inputs []reflect.Value) (bool, error) {
	out, err := specification(oracle, inputs)
	if err != nil {
		return false, err
	}
	if len(out) != 1 || out[0].Kind() != reflect.Bool {
		return false, fmt.Errorf("the predicate returns %s, not bool", resultTypes(out))
	}
	return out[0].Bool(), nil
}

func compare(m Model, fn reflect.Value, inputs []reflect.Value) (*failure, bool) {
	if m.Requires != nil {
		ok, err := predicate(m.Requires, inputs)
		if err != nil {
			if _, invalid := err.(*leanfran.ValidationError); invalid {
				return nil, true
			}
			return specFailed("requires", err), false
		}
		if !ok {
			return nil, true
		}
	}
	var expected []reflect.Value
	if m.Refines != nil {
		result, err := specification(m.Refines, inputs)
		if err != nil {
			if _, invalid := err.(*leanfran.ValidationError); invalid {
				return nil, true
			}
			return specFailed("refines", err), false
		}
		expected = result
	}
	actual, err := invoke(fn.Interface(), cloneAll(inputs))
	if err != nil {
		got := "failed: " + err.Error()
		if m.Refines != nil {
			return &failure{"refines", "mismatch", "expected: " + results(expected) + ", got: " + got}, false
		}
		return m.broken(m.Order[0], got), false
	}
	if m.Refines != nil && !equalResults(actual, expected) {
		want, got := results(expected), results(actual)
		if a, b := resultTypes(expected), resultTypes(actual); want == got && a != b {
			want, got = want+" ("+a+")", got+" ("+b+")"
		}
		return &failure{"refines", "mismatch", "expected: " + want + ", got: " + got}, false
	}
	for _, label := range m.Order {
		oracle := m.Ensures[label]
		args := slices.Concat(inputs, actual)
		if len(actual) > 1 {
			f := reflect.TypeOf(oracle)
			if f != nil && f.Kind() == reflect.Func && f.NumIn() == len(inputs)+1 {
				pair, ok := makeProduct(f.In(len(inputs)), actual)
				if ok {
					args = append(slices.Clone(inputs), pair)
				}
			}
		}
		if len(actual) == 0 {
			args = append(slices.Clone(inputs), reflect.ValueOf(struct{}{}))
		}
		ok, err := predicate(oracle, args)
		if err != nil {
			return specFailed(label, err), false
		}
		if !ok {
			return m.broken(label, results(actual)), false
		}
	}
	return nil, false
}

func equalResults(actual, expected []reflect.Value) bool {
	if len(expected) == 1 && len(actual) > 1 {
		pair, ok := makeProduct(expected[0].Type(), actual)
		return ok && equal(pair, expected[0])
	}
	if len(actual) != len(expected) {
		return false
	}
	for i := range actual {
		if !equal(actual[i], expected[i]) {
			return false
		}
	}
	return true
}

func makeProduct(typ reflect.Type, terms []reflect.Value) (reflect.Value, bool) {
	if len(terms) == 1 {
		arg := terms[0]
		if arg.Type() == typ {
			return arg, true
		}
		if sameWidth(typ, arg.Type()) && arg.CanConvert(typ) {
			return arg.Convert(typ), true
		}
		return reflect.Value{}, false
	}
	if len(terms) < 2 || typ.Kind() != reflect.Struct {
		return reflect.Value{}, false
	}
	prod := reflect.New(typ).Elem()
	a, b := prod.FieldByName("Fst"), prod.FieldByName("Snd")
	if !a.IsValid() || !b.IsValid() || !a.CanSet() || !b.CanSet() || prod.NumField() != 2 {
		return reflect.Value{}, false
	}
	x, ok := makeProduct(a.Type(), terms[:1])
	if !ok {
		return reflect.Value{}, false
	}
	y, ok := makeProduct(b.Type(), terms[1:])
	if !ok {
		return reflect.Value{}, false
	}
	a.Set(x)
	b.Set(y)
	return prod, true
}

func sameWidth(a, b reflect.Type) bool {
	x, y := a.Kind(), b.Kind()
	if x == y && x >= reflect.Bool && x <= reflect.Float64 || x == reflect.String && y == x {
		return true
	}
	return x == reflect.Int && y == reflect.Int64 || x == reflect.Int64 && y == reflect.Int ||
		x == reflect.Uint && y == reflect.Uint64 || x == reflect.Uint64 && y == reflect.Uint
}

func equal(a, b reflect.Value) bool {
	if a.Kind() == reflect.Slice && b.Kind() == reflect.Slice {
		if a.Len() != b.Len() {
			return false
		}
		for i := 0; i < a.Len(); i++ {
			if !equal(a.Index(i), b.Index(i)) {
				return false
			}
		}
		return true
	}
	if a.Type() != b.Type() {
		if !sameWidth(a.Type(), b.Type()) || !b.CanConvert(a.Type()) {
			return false
		}
		b = b.Convert(a.Type())
	}
	switch a.Kind() {
	case reflect.Float64:
		x, y := a.Float(), b.Float()
		return math.Float64bits(x) == math.Float64bits(y) || math.IsNaN(x) && math.IsNaN(y)
	case reflect.Struct:
		if a.CanInterface() {
			if named, ok := a.Interface().(interface{ LeanfranDesc() *schema.Desc }); ok && named.LeanfranDesc().Kind == "enum" {
				return a.Equal(b)
			}
		}
		for i := range a.NumField() {
			if !equal(a.Field(i), b.Field(i)) {
				return false
			}
		}
		return true
	default:
		return a.CanInterface() && b.CanInterface() && reflect.DeepEqual(a.Interface(), b.Interface())
	}
}

type sampler struct {
	rng   *rand.Rand
	trial uint64
	used  map[reflect.Type][]reflect.Value
}

const firstTrials = 6

func (s *sampler) sample(typ reflect.Type, depth int) (reflect.Value, error) {
	if s.trial < firstTrials {
		return s.fresh(typ, depth)
	}
	if used := s.used[typ]; len(used) > 0 && s.rng.IntN(6) == 0 {
		return clone(used[s.rng.IntN(len(used))]), nil
	}
	v, err := s.fresh(typ, depth)
	s.used[typ] = append(s.used[typ], v)
	return v, err
}

func edge[T any](s *sampler, edges []T, other func() T) T {
	if s.trial < firstTrials {
		return edges[s.trial]
	}
	if s.rng.IntN(4) == 0 {
		return edges[s.rng.IntN(len(edges))]
	}
	return other()
}

func (s *sampler) fresh(typ reflect.Type, depth int) (reflect.Value, error) {
	rng, trial := s.rng, s.trial
	val := reflect.New(typ).Elem()
	if named, ok := val.Interface().(interface{ LeanfranDesc() *schema.Desc }); ok {
		if cases := named.LeanfranDesc().Cases; len(cases) > 0 {
			idx := trial
			if idx >= uint64(len(cases)) {
				idx = uint64(rng.IntN(len(cases)))
			}
			data, err := json.Marshal(cases[idx])
			if err == nil {
				err = json.Unmarshal(data, val.Addr().Interface())
			}
			return val, err
		}
	}
	switch typ.Kind() {
	case reflect.Bool:
		val.SetBool(trial%2 != 0)
		if trial >= firstTrials {
			val.SetBool(rng.Uint64()%2 != 0)
		}
	case reflect.Int, reflect.Int8, reflect.Int16, reflect.Int32, reflect.Int64:
		limit := int64(1) << (typ.Bits() - 1)
		edges := []int64{0, 1, -1, -limit, limit - 1, 2, -limit + 1, limit - 2}
		for bits := 8; bits < typ.Bits(); bits *= 2 {
			small := int64(1) << (bits - 1)
			edges = append(edges, small-1, small, -small, -small-1, 2*small-1, 2*small)
		}
		if typ.Bits() == 64 {
			edges = append(edges, 1<<53-1, 1<<53, 1<<53+1, -1<<53-1)
		}
		val.SetInt(edge(s, edges, func() int64 {
			if trial%2 == 0 {
				shift := 64 - typ.Bits()
				return int64(rng.Uint64()<<shift) >> shift
			}
			return rng.Int64N(33) - 16
		}))
	case reflect.Uint, reflect.Uint8, reflect.Uint16, reflect.Uint32, reflect.Uint64:
		half := uint64(1) << (typ.Bits() - 1)
		most := half - 1 + half
		edges := []uint64{0, 1, most, most - 1, 2, 3, half, half - 1, uint64(typ.Bits()), uint64(typ.Bits()) - 1}
		for bits := 8; bits < typ.Bits(); bits *= 2 {
			edges = append(edges, 1<<bits-1, 1<<bits)
		}
		if typ.Bits() == 64 {
			edges = append(edges, 1<<53-1, 1<<53, 1<<53+1)
		}
		val.SetUint(edge(s, edges, func() uint64 {
			if trial%2 == 0 {
				return rng.Uint64() & most
			}
			return rng.Uint64N(33)
		}))
	case reflect.Float64:
		edges := []float64{
			0, math.Copysign(0, -1), 1, -1, math.SmallestNonzeroFloat64, math.MaxFloat64, math.NaN(), math.Inf(1), math.Inf(-1),
			-math.SmallestNonzeroFloat64, -math.MaxFloat64, 0x1p-1022, 0.1, 0.5, 1 << 53, 1<<53 + 2, 1<<53 - 1, 1 << 63,
		}
		val.SetFloat(edge(s, edges, func() float64 {
			if trial%2 == 0 {
				return math.Float64frombits(rng.Uint64())
			}
			return rng.Float64()*32 - 16
		}))
	case reflect.String:
		edges := []string{"", "a", "é", "\x00", "界", "🙂"}
		val.SetString(edge(s, edges, func() string {
			chars := []rune("abcABC012é界🙂\x00")
			out := make([]rune, rng.IntN(9))
			for i := range out {
				out[i] = chars[rng.IntN(len(chars))]
			}
			return string(out)
		}))
	case reflect.Slice:
		if depth >= 4 || trial == 0 {
			return val, nil
		}
		length := 1
		if trial >= firstTrials {
			length = rng.IntN(9)
		}
		val.Set(reflect.MakeSlice(typ, length, length))
		for i := range length {
			v, err := s.sample(typ.Elem(), depth+1)
			if err != nil {
				return reflect.Value{}, err
			}
			val.Index(i).Set(v)
		}
	case reflect.Struct:
		for i := range typ.NumField() {
			if !val.Field(i).CanSet() {
				return reflect.Value{}, fmt.Errorf("inaccessible field %s.%s", typ, typ.Field(i).Name)
			}
			v, err := s.sample(typ.Field(i).Type, depth+1)
			if err != nil {
				return reflect.Value{}, err
			}
			val.Field(i).Set(v)
		}
	default:
		return reflect.Value{}, fmt.Errorf("unsupported type %s", typ)
	}
	return val, nil
}
