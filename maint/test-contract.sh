# Sourced by test-generate.sh in the fixture's Lake project.
roots=(record variant containers finite widths nested refined checked)
args=()
case $lang in
    rust) path=rust/src/contract ;;
    python) path=python/contract ;;
    typescript) path=typescript/contract ;;
    php) path=php/contract; args=(--facade Api) ;;
    go) path=go/contract; args=(--go-package contract) ;;
    clojure) path=clojure/src/compare/contract ;;
    c) path=c/contract; args=(--prefix contract) ;;
    swift) path=swift/contract ;;
    ruby) path=ruby/contract ;;
    csharp) path=csharp/contract ;;
    cpp) path=cpp/contract ;;
    elixir) path=elixir/contract ;;
    kotlin) path=kotlin/contract; args=(--kotlin-package contract --facade Api) ;;
    dart) path=dart/contract ;;
    zig) path=zig/contract ;;
    java) path=java/contract; args=(--java-package contract --facade Api) ;;
esac

if [[ $lang == python || $lang == java || $lang == ruby || $lang == swift || $lang == csharp || $lang == elixir || $lang == kotlin || $lang == dart || $lang == zig || $lang == cpp ]]; then roots+=(aliasResult patchValue optionalUnit); fi
if [[ $lang == c ]]; then
    for name in higher undecidable; do
        status=0
        module_generate Contract compare/rejected --roots "Contract.$name" || status=$?
        [[ $status == 254 ]] || fail "Contract.$name: expected status 254"
        reason='unsupported type'
        if [[ $name == undecidable ]]; then reason='no Decidable instance'; fi
        grep -Fq "$reason" compare/rejected.json || fail "$(cat compare/rejected.json)"
    done
elif [[ $lang == clojure ]]; then
    roots=(record variant containers finite widths refined checked binary basic)
    module_generate Contract compare/discovered
    for name in undecidable envelope evidence unbounded higher nested; do
        expected=Decidable
        if [[ $name == higher || $name == nested ]]; then expected='unsupported Clojure public type'; fi
        grep -Eq "\"name\":\"Contract\.$name\",\"reason\":\"[^\"]*$expected" compare/discovered.json ||
            fail "Contract.$name: expected a skipped root in $(cat compare/discovered.json)"
        status=0
        module_generate Contract compare/rejected --roots Contract.record "Contract.$name" || status=$?
        [[ $status == 254 ]] || fail "Contract.$name: expected status 254"
        grep -Fq "$expected" compare/rejected.json || fail "$(cat compare/rejected.json)"
    done
elif [[ $lang == java || $lang == ruby || $lang == swift || $lang == csharp || $lang == elixir || $lang == kotlin || $lang == dart || $lang == zig || $lang == cpp ]]; then
    roots+=(higher undecidable envelope evidence unbounded binary basic)
else
    roots+=(higher undecidable binary basic)
fi
module_generate Contract "$path" "${args[@]}" --roots "${roots[@]/#/Contract.}"
exports=public
if [[ $lang == c ]]; then exports=functions; fi
for name in "${roots[@]}"; do
    case "$lang:$name" in
        python:nested|python:aliasResult|python:patchValue|python:optionalUnit|typescript:nested|php:nested) reason=Option ;;
        clojure:*) reason='' ;;
        *:higher) reason='function type' ;;
        *:undecidable|java:envelope|java:evidence|java:unbounded|ruby:envelope|ruby:evidence|ruby:unbounded|swift:envelope|swift:evidence|swift:unbounded|csharp:envelope|csharp:evidence|csharp:unbounded|elixir:envelope|elixir:evidence|elixir:unbounded|kotlin:envelope|kotlin:evidence|kotlin:unbounded|dart:envelope|dart:evidence|dart:unbounded|zig:envelope|zig:evidence|zig:unbounded|cpp:envelope|cpp:evidence|cpp:unbounded) reason=Decidable ;;
        *) reason='' ;;
    esac
    if [[ -n $reason ]]; then
        grep -Eq "\"name\":\"Contract\.$name\",\"reason\":\"[^\"]*$reason" "$path.json" ||
            fail "Contract.$name: expected $reason in $(cat "$path.json")"
    else
        grep -Eq "\"$exports\":\\[[^]]*\"lean\":\"Contract\\.$name\"" "$path.json" || fail "missing Contract.$name"
    fi
done

expect_contract() {
    local file=$1
    shift
    for token in "$@"; do
        grep -Fq "$token" "$file" || fail "$file lacks $token"
    done
}
case $lang in
    rust) expect_contract "$path.rs" 'Return the row unchanged.' 'Vec<Vec<Option<u8>>>' 'Option<Option<rt::Nat>>' 'fin_to_lean(x, 256)' ;;
    python) expect_contract "$path.py" 'Return the row unchanged.' 'list[list[UInt8 | None]]' 'Gt(0), Le(7)' 'MaxLen(3)' ;;
    typescript) expect_contract "$path.ts" 'Return the row unchanged.' 'readonly (number | null)[]' 'L.finDesc(256n)' 'exclusiveMinimum: 0, maximum: 7' 'maxLength: 3' ;;
    clojure) expect_contract "$path.clj" 'Return the row unchanged.' '[:list [:array [:option :u8]]]' '[:fin 256]' '[:subtype :nat' ':bytes' ;;
    php)
        expect_contract "$path/Api.php" 'Return the row unchanged.'
        expect_contract "$path/Internal/LeanContract.php" '"exclusiveMinimum" => "0"' '"maximum" => "7"' '"maxLength" => "3"'
        ;;
    go)
        expect_contract "$path/leanfran_funcs_gen.go" 'Return the row unchanged.' 'Containers(a0 [][]*uint8)' 'Nested(a0 ***big.Int)'
        expect_contract "$path/leanfran_types_gen.go" '"exclusiveMinimum": "0"' '"maximum": "7"' '"maxLength": "3"'
        ;;
    swift)
        swiftc "${swift_flags[@]}" "$path.swift" swift/Check.swift -lLeanfran -o swift/check
        swift/check | tee swift/contract.out
        expect_contract swift/contract.out '"exclusiveMinimum":0' '"maximum":7' '"maxLength":3'
        ;;
    cpp)
        cpp_compile cpp/objects/contract "$path.cpp" cpp/check.cpp
        "${CXX:-c++}" cpp/objects/contract/*.o cpp/runtime/*.o -o cpp/check
        cpp/check | tee cpp/contract.out
        python3 cpp/schemas.py < cpp/contract.out
        expect_contract cpp/contract.out '"exclusiveMinimum":0' '"maximum":7' '"maxLength":3'
        expect_contract "$path.hpp" '::std::vector<::std::vector<::std::optional<::std::uint8_t>>> containers(' \
            '::std::optional<::std::optional<::leanfran::Nat>> nested('
        ;;
    csharp)
        csharp_run Check | tee csharp/contract.out
        expect_contract csharp/contract.out '"exclusiveMinimum":0' '"maximum":7' '"maxLength":3'
        ;;
    elixir)
        elixir_run check "$path.ex" | tee elixir/contract.out
        expect_contract elixir/contract.out '"exclusiveMinimum":0' '"maximum":7' '"maxLength":3'
        ;;
    ruby)
        ruby --disable-gems -I"$root/langs/Ruby/lib" ruby/check.rb | tee ruby/contract.out
        expect_contract ruby/contract.out '"exclusiveMinimum":0' '"maximum":7' '"maxLength":3'
        ;;
    kotlin)
        kotlin_run Check "$path" | tee kotlin/contract.out
        expect_contract kotlin/contract.out '"exclusiveMinimum":0' '"maximum":7' '"maxLength":3'
        ;;
    dart)
        dart_run check "$path.dart" | tee dart/contract.out
        expect_contract dart/contract.out '"exclusiveMinimum":0' '"maximum":7' '"maxLength":3'
        ;;
    zig)
        zig_build check zig/Check.zig
        zig/check | tee zig/contract.out
        expect_contract zig/contract.out '"exclusiveMinimum":0' '"maximum":7' '"maxLength":3'
        ;;
    java)
        java_contract_sources=()
        mapfile -d '' -t java_contract_sources < <(find "$root/langs/Java/src/main/java" "$path" -type f -name '*.java' -print0 | sort -z)
        "${JAVAC:-javac}" --release 21 -encoding UTF-8 -Xlint:all -Werror \
            -d java/contract-classes "${java_contract_sources[@]}" java/Check.java
        "${JAVA:-java}" -Dfile.encoding=UTF-8 -cp java/contract-classes Check | tee java/contract.out
        expect_contract java/contract.out '"exclusiveMinimum":0' '"maximum":7' '"maxLength":3'
        ;;
    c)
        expect_contract "$path/contract.h" 'uint8_t a0, int8_t a1, uint64_t a2, int64_t a3' 'contract_fin_256'
        expect_contract "$path/contract.schema.json" '"exclusiveMaximum":256' '"exclusiveMinimum":0' '"maximum":7' '"maxLength":3' '"maximum":127,"minimum":-128'
        ;;
esac
