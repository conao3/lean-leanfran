#!/usr/bin/env bash
# Print the commands that a target of a backend runs, sorted, one per line: check-make-commands.sh <Backend> [<target>...]
# The default target is `check`. The output for two versions of a Makefile is equal when both run the same commands the
# same number of times, in whatever order and grouping.
# A call of maint/run-parallel.sh is the list of its arguments, without --jobs. A chain of `&&` is the list of its
# commands, and a `cd` of the chain stays in front of those that follow it. `nice`, `time` and the variables JOBS and
# LEANFRAN_COMPILER_BUILT are left out, and $ROOT stands for the repository. The commands do not depend on the files that a build has left.
set -euo pipefail

usage='usage: maint/check-make-commands.sh <Backend> [<target>...]'
[[ $# -gt 0 && $1 != -* ]] || { echo "$usage" >&2; exit 2; }
root=$(cd "$(dirname "$0")/.." && pwd)
backend=$1
shift
[[ -f $root/langs/$backend/Makefile ]] || { echo "check-make-commands.sh: no langs/$backend/Makefile" >&2; exit 2; }
[[ $# -gt 0 ]] || set -- check

unset JOBS LEANFRAN_COMPILER_BUILT MAKEFLAGS MFLAGS MAKELEVEL
commands=$(make -C "$root/langs/$backend" --no-print-directory -n -B "$@") || {
    echo "check-make-commands.sh: make -n $* fails in langs/$backend" >&2
    exit 1
}
ROOT=$root python3 -c '
import os
import re
import shlex
import sys

PREFIX = re.compile(r"(?:(?:nice(?:\s+-n\s*\S+|\s+-\d+)?|time(?:\s+-p)?|(?:JOBS|LEANFRAN_COMPILER_BUILT)=\S*)\s+)+")
ASSIGNMENT = re.compile(r"[A-Za-z_]\w*=")
COMPOUND = re.compile(r"(?:if|for|while|until|case|function|set)\b|[({\[]")


def chain(text):
    """The parts of a chain of &&, or the text itself when it has another operator outside quotes and parentheses."""
    parts, start, depth, quote, i = [], 0, 0, "", 0
    while i < len(text):
        c = text[i]
        if c == "\\" and quote != chr(39):
            i += 1
        elif quote:
            if c == quote:
                quote = ""
        elif c in "\"`" + chr(39):
            quote = c
        elif c in "({":
            depth += 1
        elif c in ")}":
            depth -= 1
        elif depth == 0:
            if text.startswith("&&", i):
                parts.append(text[start:i])
                start = i = i + 2
                continue
            if c == ";" or text.startswith("||", i):
                return [text]
        i += 1
    return [*parts, text[start:]]


def leaves(text):
    """The commands of a line of make -n or of an argument of run-parallel.sh."""
    text = PREFIX.sub("", " ".join(text.split("\n")).strip() + " ", count=1).strip()
    if not text:
        return
    parts = [text] if COMPOUND.match(text) else chain(text)
    if len(parts) > 1:
        directory = ""
        for part in map(str.strip, parts):
            if re.match(r"cd\s", part):
                directory += f"{part} && "
            else:
                for leaf in leaves(part):
                    yield directory + leaf
        return
    if "run-parallel.sh" in text:
        words = shlex.split(text)
        at = next((i for i, w in enumerate(words) if w.endswith("run-parallel.sh")), None)
        if at is not None and all(ASSIGNMENT.match(w) for w in words[:at]):
            variables = "".join(f"{w} " for w in words[:at])
            arguments = words[at + 1 :]
            if arguments[:1] == ["--jobs"]:
                arguments = arguments[2:]
            elif arguments and arguments[0].startswith("--jobs="):
                arguments = arguments[1:]
            for argument in arguments:
                for leaf in leaves(argument):
                    yield variables + leaf
            return
    yield re.sub(r"\s+", " ", text)


text = sys.stdin.read().replace(os.environ["ROOT"], "$ROOT").replace("\\\n", " ")
for line in text.split("\n"):
    if not re.match(r"make(\[\d+\])?: ", line):
        for leaf in leaves(line):
            print(leaf)
' <<<"$commands" | LC_ALL=C sort
