# Run the lines of an expectation file. Sourced by maint/test-cli.sh and maint/test-host.sh.
#
# A line has the fields <where> <args> <stream> <status> <first line> [<stdin>], separated by tabs.
# <where> is `leanfran` (test-cli.sh) or `host` (test-host.sh); each script runs the lines of its own kind.
# <args> is split on spaces and may be empty. Leading `NAME=VALUE` and `-u NAME` set and unset environment
# variables, as with env(1).
# <stream> is `stdout` or `stderr`: the stream that holds the first line. The other stream must be empty.
# <first line> is compared with the first line of that stream. `{version}` stands for the release version,
# `{lean}` for the Lean version, `{int}` for a decimal number and `{any}` for any text.
# <stdin> is the text on the standard input; without it the standard input is empty.
# Empty lines and lines that start with # are skipped.

cli_expect_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
cli_expect_version=$(sed -n 's/^def version : String := "\(.*\)"$/\1/p' "$cli_expect_root/Leanfran/Version.lean")
cli_expect_lean=$(sed -n 's|^leanprover/lean4:v||p' "$cli_expect_root/lean-toolchain")
cli_expect_failures=0
cli_expect_count=0

cli_expect_regex() {
    local text=${1//"{version}"/$cli_expect_version}
    text=${text//"{lean}"/$cli_expect_lean}
    text=${text//"{int}"/$'\x01'}
    text=${text//"{any}"/$'\x02'}
    text=$(printf '%s' "$text" | sed -e 's#[][\.*^$+?(){}|]#\\&#g' -e $'s#\x01#[0-9]+#g' -e $'s#\x02#.*#g')
    printf '^%s$' "$text"
}

cli_expect_fail() {
    printf '%s: %s\n' "$cli_expect_name" "$*" >&2
    cli_expect_failures=$((cli_expect_failures + 1))
}

# cli_expect_cases <expectation file> <where>: the number of lines that cli_expect_run runs.
cli_expect_cases() {
    awk -F '\t' -v where="$2" '$1 == where { count++ } END { print count + 0 }' "$1"
}

# cli_expect_run <expectation file> <where> <command...>
cli_expect_run() {
    local file=$1 where=$2 line kind args stream status first input rest
    shift 2
    local work
    work=$(mktemp -d)
    mkdir "$work/cwd"
    while IFS= read -r line || [[ -n $line ]]; do
        [[ -z $line || $line == \#* ]] && continue
        kind=${line%%$'\t'*}; rest=${line#*$'\t'}
        args=${rest%%$'\t'*}; rest=${rest#*$'\t'}
        stream=${rest%%$'\t'*}; rest=${rest#*$'\t'}
        status=${rest%%$'\t'*}; rest=${rest#*$'\t'}
        first=${rest%%$'\t'*}
        input=
        [[ $rest == *$'\t'* ]] && input=${rest#*$'\t'}
        [[ $kind == "$where" ]] || continue
        if [[ $stream != stdout && $stream != stderr ]]; then
            cli_expect_fail "$file: '$line': the stream must be stdout or stderr"
            continue
        fi
        local -a words=() env=() argv=()
        read -ra words <<<"$args"
        while [[ ${#words[@]} -gt 0 ]]; do
            if [[ ${words[0]} == -u && ${#words[@]} -gt 1 ]]; then
                env+=(-u "${words[1]}")
                words=("${words[@]:2}")
            elif [[ ${words[0]} =~ ^[A-Z_][A-Z0-9_]*= ]]; then
                env+=("${words[0]}")
                words=("${words[@]:1}")
            else
                break
            fi
        done
        argv=(${words[@]+"${words[@]}"})
        local code=0
        (cd "$work/cwd" && printf '%s' "$input" | env ${env[@]+"${env[@]}"} "$@" ${argv[@]+"${argv[@]}"} >"$work/.out" 2>"$work/.err") || code=$?
        cli_expect_count=$((cli_expect_count + 1))
        local shown
        shown=$(echo "$(basename "$1")" ${2+"${@:2}"} $args)
        local main=$work/.out other=$work/.err
        if [[ $stream == stderr ]]; then main=$work/.err other=$work/.out; fi
        local got
        got=$(head -n 1 "$main")
        if [[ $code != "$status" ]]; then
            cli_expect_fail "$shown: expected status $status, found $code"
        fi
        if ! [[ $got =~ $(cli_expect_regex "$first") ]]; then
            cli_expect_fail "$shown: expected '$first' on $stream, found '$got'"
        fi
        if [[ -s $other ]]; then
            cli_expect_fail "$shown: expected nothing on the other stream, found '$(head -n 1 "$other")'"
        fi
    done <"$file"
    rm -rf "$work"
}
