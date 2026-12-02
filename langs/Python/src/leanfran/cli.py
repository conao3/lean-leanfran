"""The commands ``scan`` and ``translate`` that ``leanfran --lang python sync|check|status`` runs.

``scan`` reads ``{"format", "root", "config", "require"}`` on standard input, where ``config`` is the
``[embed.python]`` table of ``leanfran.toml``, and prints the Lean blocks, models and ``@model`` functions of
the packages as JSON; ``translate`` reads the request of ``check`` with ``root`` and ``config``
and prints the Lean translation of the functions. Neither writes a file. Errors of the project
with a position are printed as ``<file>:<line>:<column>: error: ...``, other errors as ``leanfran: ...``.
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

COMMANDS = {
    "scan": (
        "Print the Lean blocks, models and @model functions of a project as JSON.",
        'The standard input is a JSON object with the project root as "root" and [embed.python] as "config".',
    ),
    "translate": (
        "Print the Lean translation of the functions of a project as JSON.",
        'The standard input is the object of scan with the result of scan as "scan".',
    ),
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
    summary, details = COMMANDS[command]
    return (
        f"usage: {PLACE} {command} [options]\n\n{summary}\n\noptions:\n"
        f"  --help, -h\n      Print this help.\n\n{details}\n\n{CODES}\n"
    )


class InputError(Exception):
    pass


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


def read_input(command, stream):
    """The JSON object of the standard input, with the fields that the command reads checked."""
    try:
        request = json.load(stream)
    except (ValueError, RecursionError) as e:
        raise InputError(f"is not JSON: {e}") from None
    if not isinstance(request, dict) or not isinstance(request.get("root"), str) or not request["root"]:
        raise InputError('must be an object with the string "root"')
    config = request.get("config")
    if not isinstance(config, dict):
        raise InputError('must be an object with the object "config"')
    paths = config.get("paths")
    if "paths" in config and (not isinstance(paths, list) or not paths or not all(isinstance(p, str) for p in paths)):
        raise InputError('must have an array of strings as "paths" of "config"')
    if command == "translate":
        scan = request.get("scan")
        functions = scan.get("functions") if isinstance(scan, dict) else None
        if not isinstance(functions, list) or not all(
            isinstance(f, dict) and isinstance(f.get("id"), str) for f in functions
        ):
            raise InputError('must be an object with the result of scan as "scan"')
    return request


def run(command):
    from leanfran import models, scan, translation

    out = sys.stdout
    sys.stdout = sys.stderr
    sys.set_int_max_str_digits(0)
    try:
        request = read_input(command, sys.stdin)
        if command == "scan":
            result = scan.scan(request["root"], request["config"])
        else:
            result = translation.translate_project(request["root"], request)
    except InputError as e:
        message(f"the input of {command} {e}")
        return USAGE
    except scan.ProjectError as e:
        message(e)
        return CONTENT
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
    error = check_versions(os.environ)
    if error is not None:
        message(error)
        return ENVIRONMENT
    if args:
        return usage_error(f"{PLACE} {command}", f"unknown option '{args[0]}' for {command}")
    return run(command)


if __name__ == "__main__":
    sys.exit(main())
