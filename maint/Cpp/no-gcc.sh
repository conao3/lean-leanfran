# Sourced by scripts that `make check-secondary` leaves out when its Clang is that of `make check`: they start no
# compiler of GCC, so a second GCC changes nothing in them. Every run checks this with stand-ins, as test-scan.sh does.

# no_gcc <new directory>: puts stand-ins for g++, gcc, c++ and cc first on PATH. They fail and leave a mark. Lake and
# the build tools take a compiler from the variables, which can hold the path of a real one.
no_gcc() {
    local tool
    no_gcc_mark=$1/started
    mkdir "$1"
    for tool in g++ gcc c++ cc; do
        printf '#!/bin/sh\nprintf "%%s\\n" "%s $*" >>%q\necho "no-gcc.sh: %s must not run here" >&2\nexit 1\n' \
            "$tool" "$no_gcc_mark" "$tool" >"$1/$tool"
        chmod +x "$1/$tool"
    done
    export PATH="$1:$PATH" CC=cc CXX=c++
    if [[ -n ${LEAN_CC:-} ]]; then export LEAN_CC=cc; fi
}

# no_gcc_started: whether a stand-in ran, also when its caller ignored the failure. Prints the commands.
no_gcc_started() {
    [[ -e $no_gcc_mark ]] || return 1
    echo 'no-gcc.sh: the script started a compiler of GCC, so `make check-secondary` must run it with its own GCC:' >&2
    cat "$no_gcc_mark" >&2
}
