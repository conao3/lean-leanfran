#!/usr/bin/env bash
set -euo pipefail

if [ "$(id -u)" -eq 0 ]; then
    echo "maint/SQL/with-postgres.sh requires a non-root user" >&2
    exit 1
fi

if [ "$#" -eq 0 ]; then
    echo "usage: $0 <command> [args...]" >&2
    exit 2
fi

umask 077
data_parent="${TMPDIR:-/tmp}"
base=$(mktemp -d "${data_parent%/}/lfsql.XXXXXX")
sock_dir="$base"
# Linux sun_path limit is 108 bytes (107 + NUL); '.s.PGSQL.5432' takes 14 bytes including '/'.
if [ "${#sock_dir}" -gt 90 ]; then
    sock_dir=$(mktemp -d "/tmp/lfsql.XXXXXX")
fi

cleanup() {
    local rc=$?
    if [ -f "$base/data/postmaster.pid" ]; then
        if ! pg_ctl -D "$base/data" -m immediate -w stop >/dev/null 2>&1; then
            echo "with-postgres.sh: failed to stop postmaster; keeping $base" >&2
            return 1
        fi
    fi
    rm -rf "$base"
    if [ "$sock_dir" != "$base" ]; then
        rm -rf "$sock_dir"
    fi
    return "$rc"
}
trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

# Isolate PG* environment variables while intentionally using ICU en-US default collation
# to catch missing COLLATE pg_catalog."C" in generated SQL.
env -i PATH="$PATH" HOME="$HOME" LC_ALL=C \
    initdb -D "$base/data" -U leanfran -A trust --encoding=UTF8 \
    --locale-provider=icu --icu-locale=en-US --no-sync >/dev/null 2>"$base/initdb.err" || {
    cat "$base/initdb.err" >&2
    exit 1
}

env -i PATH="$PATH" HOME="$HOME" LC_ALL=C \
    pg_ctl -D "$base/data" -l "$base/log" -w start \
    -o "-c listen_addresses='' -c unix_socket_directories='$sock_dir' -c fsync=off -c full_page_writes=off" >/dev/null || {
    cat "$base/log" >&2
    exit 1
}

unset PGHOST PGHOSTADDR PGPORT PGDATABASE PGUSER PGPASSWORD PGPASSFILE PGSERVICE PGSERVICEFILE PGOPTIONS PGSSLMODE
export PGHOST="$sock_dir"
export PGUSER=leanfran
export PGDATABASE=postgres

"$@"
