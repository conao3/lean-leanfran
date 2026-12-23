#!/usr/bin/env bash
set -euo pipefail

command=$1
if [[ $# != 1 ]]; then
    echo "unexpected argument $2" >&2
    exit 252
fi
fake="$PWD/fake"
expected=${LEANFRAN_FAKE_GENERATOR_VERSION:-1}
if [[ ${LEANFRAN_GENERATOR_VERSION:-} != "$expected" ]]; then
    echo "compiler generator version \"${LEANFRAN_GENERATOR_VERSION:-}\", expected $expected; install the matching leanfran" >&2
    exit 255
fi
case $command in
    scan)
        if [[ -f $fake/flood-stderr ]]; then
            head -c 1024 >/dev/null
            printf 'src/alpha.fake:1:1: error: ' >&2
            dd if=/dev/zero bs=1024 count=128 2>/dev/null | tr '\0' 'e' >&2
            printf '\n' >&2
            exit 254
        fi
        cat >"${LEANFRAN_FAKE_SCAN_INPUT:-/dev/null}"
        if [[ -f $fake/slow ]]; then
            echo "start $$" >>"$LEANFRAN_FAKE_LOG"
            sleep 3
            echo "end $$" >>"$LEANFRAN_FAKE_LOG"
        fi
        if [[ -f $fake/scan.exit ]]; then
            cat "$fake/scan.err" >&2
            exit "$(cat "$fake/scan.exit")"
        fi
        if [[ -f $fake/ungenerated.json && ! -d gen ]]; then
            cat "$fake/ungenerated.json"
        else
            cat "$fake/scan.json"
        fi
        ;;
    translate)
        cat >"${LEANFRAN_FAKE_INPUT:-/dev/null}"
        echo "translate$(find gen -type f 2>/dev/null | sort | sed 's/^/ /' | tr -d '\n')" >>"${LEANFRAN_FAKE_TRANSLATE_LOG:-/dev/null}"
        if [[ -f $fake/translate.hook ]]; then bash "$fake/translate.hook"; fi
        cat "$fake/translate.json"
        ;;
    *)
        echo "unknown command $command" >&2
        exit 252
        ;;
esac
