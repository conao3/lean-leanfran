"""The commands ``scan`` and ``translate`` that ``leanfran --lang python sync|check|status`` runs.

``scan --root <root> --dir <package>`` prints the Lean blocks, models and ``@model`` functions of the
package as JSON; ``translate --root <root>`` reads the request of ``check`` on standard input and
prints the Lean translation of the functions. Neither writes a file. Errors of the project with a
position are printed as ``<file>:<line>:<column>: error: ...``, other errors as ``leanfran: ...``.
"""

import importlib.metadata
import json
import os
import sys

from leanfran import embed

PLACE = "python3 -m leanfran.cli"

OK, USAGE, CONTENT, ENVIRONMENT = 0, 252, 254, 255

CODES = (
    "exit codes: 0 success, 1 out-of-date output or unmet obligations (status, check), "
    "252 invalid parameters, 254 input that cannot be converted, 255 other errors"
)

ROOT = ("--root", "<root>", "The project root.")

COMMANDS = {
    "scan": (
        "Print the Lean blocks, models and @model functions of a package as JSON.",
        (ROOT, ("--dir", "<dir>", "The package directory.")),
    ),
    "translate": ("Print the Lean translation of the functions of the request on the standard input.", (ROOT,)),
}

INSTALL = "use the leanfran Python package and the leanfran compiler of the same release"


def package_version():
    try:
        return importlib.metadata.version("leanfran")
    except importlib.metadata.PackageNotFoundError:
        return "unknown"


def message(text):
    print(f"leanfran: {text}", file=sys.stderr)


def usage_error(place, text):
    message(text)
    message(f"see '{place} --help'")
    return USAGE


def program_usage():
    commands = "".join(f"  {name}\n      {summary}\n" for name, (summary, _) in COMMANDS.items())
    return (
        f"usage: {PLACE} <command> [options]\n\ncommands:\n{commands}\n"
        "leanfran --lang python sync, check and status run these commands.\n\n"
        f"`{PLACE} <command> --help` prints the options of a command.\n\n{CODES}\n"
    )


def command_usage(command):
    summary, options = COMMANDS[command]
    lines = "".join(f"  {name} {metavar} (required)\n      {text}\n" for name, metavar, text in options)
    return (
        f"usage: {PLACE} {command} [options]\n\n{summary}\n\noptions:\n{lines}"
        f"  --help, -h\n      Print this help.\n\n{CODES}\n"
    )


class UsageError(Exception):
    pass


class InputError(Exception):
    pass


def parse(command, args):
    names = [name for name, _, _ in COMMANDS[command][1]]
    values = {}
    rest = list(args)
    while rest:
        key = rest.pop(0)
        if key not in names:
            raise UsageError(f"unknown option '{key}' for {command}")
        if key in values:
            raise UsageError(f"duplicate option '{key}'")
        if not rest or not rest[0] or rest[0].startswith("--"):
            raise UsageError(f"missing value for '{key}'")
        values[key] = rest.pop(0)
    for name in names:
        if name not in values:
            raise UsageError(f"{name} is required")
    return values


def check_versions(env):
    for name, var, expected in (
        ("release version", "LEANFRAN_VERSION", package_version()),
        ("generator version", "LEANFRAN_GENERATOR_VERSION", embed.GENERATOR_VERSION),
        ("Lean version", "LEANFRAN_LEAN_VERSION", embed.LEAN_VERSION),
    ):
        got = env.get(var)
        if got is None:
            return "run leanfran --lang python sync, check or status in the Python project"
        if got != expected:
            return f'compiler {name} "{got}", expected {expected}; {INSTALL}'
    return None


def read_request(stream):
    """The request of ``translate``: the fields that ``translate`` reads, checked."""
    try:
        request = json.load(stream)
    except (ValueError, RecursionError) as e:
        raise InputError(str(e)) from None
    if not isinstance(request, dict):
        raise InputError("expected an object")
    scan = request.get("scan")
    if not isinstance(scan, dict):
        raise InputError("'scan' must be an object")
    scope = scan.get("scope")
    if not isinstance(scope, list) or not scope or not all(isinstance(s, str) for s in scope):
        raise InputError("'scan.scope' must be a non-empty array of strings")
    functions = scan.get("functions")
    if not isinstance(functions, list) or not all(
        isinstance(f, dict) and isinstance(f.get("id"), str) for f in functions
    ):
        raise InputError("'scan.functions' must be an array of objects with a string 'id'")
    return request


def run(command, values):
    from leanfran import models, scan, translation

    out = sys.stdout
    sys.stdout = sys.stderr
    try:
        if command == "scan":
            result = scan.scan(values["--root"], values["--dir"])
        else:
            result = translation.translate_package(values["--root"], read_request(sys.stdin))
    except InputError as e:
        message(f"standard input: {e}")
        return USAGE
    except scan.ScanError as e:
        print(e, file=sys.stderr)
        return CONTENT
    except models.ModelError as e:
        message(e)
        return CONTENT
    except Exception as e:  # noqa: BLE001
        message(f"{type(e).__name__}: {e}")
        return ENVIRONMENT
    finally:
        sys.stdout = out
    json.dump(result, out, ensure_ascii=False)
    out.write("\n")
    return OK


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    if not argv:
        print(program_usage(), end="", file=sys.stderr)
        return USAGE
    command, *args = argv
    if command in ("sync", "check", "status"):
        release = package_version()
        message(
            f"the leanfran compiler that ran this package is older than the Python package leanfran {release}; "
            f"install the compiler of this release with nix profile install 'github:conao3/lean-leanfran/v{release}#leanfran'"
        )
        return ENVIRONMENT
    if command in ("--help", "-h"):
        print(program_usage(), end="")
        return OK
    if command not in COMMANDS:
        return usage_error(PLACE, f"unknown command '{command}'")
    if "--help" in args or "-h" in args:
        print(command_usage(command), end="")
        return OK
    try:
        values = parse(command, args)
    except UsageError as e:
        return usage_error(f"{PLACE} {command}", e)
    error = check_versions(os.environ)
    if error is not None:
        message(error)
        return ENVIRONMENT
    return run(command, values)


if __name__ == "__main__":
    sys.exit(main())
