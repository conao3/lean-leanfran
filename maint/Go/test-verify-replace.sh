#!/usr/bin/env bash
# The bridges of the generated Go: packages, types, ownership and the functions that replace nothing.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Go"

root=$PWD
cli="$root/../../.lake/build/bin/leanfran"
mkdir -p test-out
out=$(mktemp -d "$root/test-out/replace.XXXXXX")
trap 'rm -rf "$out"' EXIT
export LEANFRAN_RUNS='' LEANFRAN_SEED=1 LEANFRAN_AUTO_SYNC='' LEANFRAN_CLI=''
cp -R testdata/verify/replace "$out/project"
cd "$out/project"
go mod edit -replace "github.com/conao3/leanfran-go=$root"

fail() {
    printf 'test-verify-replace.sh: %s\n' "$*" >&2
    exit 1
}

program() {
    go run "./cmd/$1" > "$out/program.txt"
    diff -u - "$out/program.txt" || fail "$1 $2"
}

alone='55 110 20 165
{3 3} {2 3}'
both="$alone
true 3 2"
same='55 110 20 [1 3 6] 56
7 2 6
7 14
{4 3} {3 4} 1
hi, ルーン hi, hi, a
a ab
{2 1} 4
2 3
7 2
a b
true false 7 14 go gogo
a1 6 4
true true 5 5
5
true'

types='{2 [a]} <nil>
{4 []} <nil>
true true
0.5 0.25
a <nil>
ab <nil>'

snapshot() {
    rm -rf "$out/$1"
    mkdir "$out/$1"
    find . -path ./.leanfran -prune -o -type f -print | sort | xargs tar -cf - | tar -xf - -C "$out/$1"
}

"$cli" --lang go check --require proved
test -z "$(gofmt -l .)"
go vet ./cmd/... ./same ./spec ./host ./user ./types
for name in alone both same types; do
    program "$name" 'after a check' <<< "${!name}"
done
go test -count=1 -skip '/(SameHost|ScaledHost|WideHost|OptionalHost)$' ./same ./spec ./host ./user ./types
test -f host/leanfran_impl_gen.go
test ! -e loop/impl/leanfran_impl_gen.go
if grep -q LeanGoCsimp loop/*_gen.go; then fail 'the package of a block imports the one of a function that replaces a spec'; fi
for spec in same scaled wide optional; do
    if grep -q "\"spec\": \".*\.$spec\"" leanfran.lock; then fail "a function of other types than $spec replaces it"; fi
done
grep -q '"spec": ".*\.pick"' leanfran.lock
"$cli" --lang go status
snapshot proved

sed -i 's/return uint64(n)/return 1000 + uint64(n)/; s/Y: int64(k)/Y: int64(k) + 1000/' host/host.go
program alone 'with other functions' <<< "$alone"
program both 'with other functions' <<'OUT'
1055 2110 20 3165
{1003 1003} {1002 1003}
true 3 2
OUT
if go test -count=1 ./host > "$out/host.txt" 2>&1; then exit 1; fi
grep -Fq 'fixture.test/replace/host.sumTo [refines]: mismatch' "$out/host.txt"
grep -Fq 'fixture.test/replace/host.Swap [refines]: mismatch' "$out/host.txt"
"$cli" --lang go sync
test ! -e host/leanfran_impl_gen.go
go build ./...
program both 'after a sync with other functions' <<< "$both"
cp "$out/proved/host/host.go" host/host.go
"$cli" --lang go sync
snapshot again
diff -r "$out/proved" "$out/again"

sed -i 's/return n + 1, nil/return n, fmt.Errorf("not %d", n)/; s/^import .*/import (\n\t"fmt"\n\n\t"github.com\/conao3\/leanfran-go"\n)/' same/same.go
if go run ./cmd/same > "$out/program.txt" 2> "$out/program.err"; then exit 1; fi
grep -Fq 'not 1' "$out/program.err"
sed -i 's/fmt.Errorf("not %d", n)/nil/' same/same.go
sed -i 's/Notes: a.Notes/Notes: []string{"b"}/; s/return ColorGreen()/return ColorRed()/; s/return float64(x \/ 2)/return x/; s/return s$/return "c"/' types/types.go
program types 'with other functions' <<'OUT'
{2 [b]} <nil>
{4 [b]} <nil>
false false
1 1
a <nil>
ac <nil>
OUT
cp "$out/proved/types/types.go" types/types.go
sed -i 's|return n < 10$|return n < 100|; s|^\t"fmt"$|\t_ "fmt"|' same/same.go
sed -i 's/^\t\treturn a$/\t\treturn a + "!"/; s/return Point{X: p.Y, Y: p.X}/return Point{X: p.Y + 1, Y: p.X}/; s/return 7$/return 8/; s/return "go"/return "no"/' same/same.go
sed -i 's/return x$/return x + 500/' same/same.go
program same 'with other functions of the package' <<'OUT'
55 110 20 [1 3 6] 56
507 2 6
7 14
{5 3} {4 5} 2
hi, ルーン hi, hi, a
a! a!b
{2 1} 4
1 1
507 2
a b
true true 8 16 no nono
a1 6 4
true true 5 5
5
true
OUT
cp "$out/proved/same/same.go" same/same.go

sed -i '/loop\/impl"/d; /^func Direct/,/^}/d' loop/loop.go
sed -i 's/, loop.Direct(1)//' cmd/both/main.go
sed -i 's/_ "fixture.test\/replace\/host"/_ "fixture.test\/replace\/host"\n\t_ "fixture.test\/replace\/loop\/impl"/' cmd/both/main.go
"$cli" --lang go check --require proved
test -f loop/impl/leanfran_impl_gen.go
program both 'with a function of a package that the block does not import' <<'OUT'
55 110 20 165
{3 3} {2 3}
true 3
OUT
cp "$out/proved/loop/loop.go" loop/loop.go
cp "$out/proved/cmd/both/main.go" cmd/both/main.go
"$cli" --lang go sync
test ! -e loop/impl/leanfran_impl_gen.go
go build ./...
"$cli" --lang go check --require proved
snapshot again
diff -r "$out/proved" "$out/again"

sed -i '1s/^/\/\/go:build !plan9\n\n/' same/same.go
"$cli" --lang go check --require proved
if grep -q LeanGoCsimp same/*_gen.go; then fail 'a function that some builds do not have replaces a spec'; fi
cp "$out/proved/same/same.go" same/same.go
"$cli" --lang go check --require proved
snapshot again
diff -r "$out/proved" "$out/again"
sed -i 's/(uint64(n) + 1)/(uint64(n) + one)/' host/host.go
printf 'package host\n\nconst one = 1\n' > host/one.go
"$cli" --lang go check --require proved
grep -q LeanfranImplSumTo host/leanfran_impl_gen.go
sed -i '1s/^/\/\/go:build !plan9\n\n/' host/one.go
"$cli" --lang go check --require proved
if grep -q LeanfranImplSumTo host/leanfran_impl_gen.go; then fail 'a function with a constant that some builds do not have replaces a spec'; fi
grep -q LeanfranImplSwap host/leanfran_impl_gen.go
echo 'test-verify-replace.sh: passed'
