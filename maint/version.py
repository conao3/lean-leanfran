#!/usr/bin/env python3
"""Check and write the release version in the files that maint/targets lists.

    version.py check [--dir <repo>] [X.Y.Z]
    version.py check-generators [--dir <repo>]
    version.py write --lang <Dir|core|plain|all> X.Y.Z

`check` compares every declaration with X.Y.Z, or with Leanfran/Version.lean when omitted, and then
compares the generator versions as `check-generators` does. `write` validates every file before the
first change, so that an error leaves all of them as they are. `plain` selects the targets whose
version is only text, and `all` selects the core files and every target.
It writes text only: maint/set-version.sh also runs the tools of the other languages, which update the
locks of the Go samples.

A `[[version]]` table of maint/targets/<id>.toml has these keys.

- One of `file` (a path), `glob` (the matching files that have a declaration, at least one) or
  `tracked` (all files of these Git pathspecs, at least one).
- `pattern`: a Python regular expression in multiline mode. `{version}` stands for the version.
- `count`: the exact number of matches in each file. Only `glob` goes without it.
- `replacement`: the text of the match with a new version. It can use the groups of the pattern.
- `members`: Cargo manifests. `{member}` in the pattern and the replacement stands for the name of
  each package that takes its version from the workspace.
- `optional`: `write` skips a missing file. `check` still requires it.

`[generator_version]` has the `file` and the `pattern` of the constant in the Lean sources (`lean`)
and in the language package (`host`). `{generator}` stands for the number.
"""

from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path
from typing import Any

if sys.version_info < (3, 11):  # noqa: UP036
    sys.exit("version.py: Python 3.11 or later is required")

import tomllib

MAINT = Path(__file__).resolve().parent
VERSION_RE = re.compile(r"[0-9]+\.[0-9]+\.[0-9]+")
# The text in the place of a version, so that `check` reports a malformed one.
ANY_VERSION = r"""[^\s"'<>]*"""


class VersionError(Exception):
    """Problems of the repository, one per line."""


def load_registry(directory: Path) -> tuple[dict[str, Any], list[dict[str, Any]]]:
    """The core table and the targets in their order."""
    core = tomllib.loads((directory / "_core.toml").read_text(encoding="utf-8"))
    targets = [
        tomllib.loads(path.read_text(encoding="utf-8"))
        for path in sorted(directory.glob("[!_]*.toml"))
    ]
    return core, sorted(targets, key=lambda target: target.get("order", 0))


def read(path: Path) -> str:
    return path.read_bytes().decode("utf-8")


def compile_pattern(
    pattern: str, member: str = "", version: str = VERSION_RE.pattern
) -> re.Pattern[str]:
    pattern = pattern.replace("{version}", f"(?P<version>{version})")
    pattern = pattern.replace("{generator}", "(?P<generator>[0-9]+)")
    return re.compile(pattern.replace("{member}", re.escape(member)), re.MULTILINE)


def workspace_members(repo: Path, globs: list[str]) -> list[str]:
    names = []
    for manifest in sorted(path for glob in globs for path in repo.glob(glob)):
        package = tomllib.loads(read(manifest))["package"]
        if package.get("version") == {"workspace": True}:
            names.append(package["name"])
    if not names:
        raise VersionError(f"{', '.join(globs)}: no package of the workspace")
    return names


def entry_files(repo: Path, entry: dict[str, Any]) -> list[str]:
    if "file" in entry:
        return [entry["file"]]
    if "glob" in entry:
        pattern = compile_pattern(entry["pattern"], version=ANY_VERSION)
        paths = sorted(repo.glob(entry["glob"]))
        files = [
            path.relative_to(repo).as_posix()
            for path in paths
            if pattern.search(read(path))
        ]
        where = entry["glob"]
    else:
        listed = subprocess.run(
            ["git", "-C", str(repo), "ls-files", "-z", "--", *entry["tracked"]],
            check=False,
            stdout=subprocess.PIPE,
        ).stdout.decode("utf-8")
        files = [name for name in listed.split("\0") if name]
        where = ", ".join(entry["tracked"])
    if not files:
        raise VersionError(f"{where}: no file with a version")
    return files


def declarations(
    repo: Path, entry: dict[str, Any], version: str = VERSION_RE.pattern
) -> list[tuple[str, re.Pattern[str], str]]:
    """The file, the pattern and the replacement of each declaration of a table."""
    members = workspace_members(repo, entry["members"]) if "members" in entry else [""]
    return [
        (
            file,
            compile_pattern(entry["pattern"], member, version),
            entry["replacement"].replace("{member}", member),
        )
        for file in entry_files(repo, entry)
        for member in members
    ]


def check_versions(
    repo: Path, entries: list[dict[str, Any]], version: str
) -> list[str]:
    problems = []
    for entry in entries:
        try:
            found = declarations(repo, entry, ANY_VERSION)
        except VersionError as error:
            problems.append(str(error))
            continue
        for file, pattern, _ in found:
            if not (repo / file).is_file():
                problems.append(f"{file}: missing file")
                continue
            versions = [
                match["version"] for match in pattern.finditer(read(repo / file))
            ]
            for actual in sorted(
                {v or "<missing>" for v in versions if v != version}
            ) or ([] if versions else ["<missing>"]):
                problems.append(f"{file}: expected version {version}, found {actual}")
            if versions and len(versions) != entry.get("count", len(versions)):
                problems.append(
                    f"{file}: expected {entry['count']} matches of {pattern.pattern!r}, found {len(versions)}"
                )
    return list(dict.fromkeys(problems))


def check_generators(
    repo: Path, targets: list[dict[str, Any]]
) -> tuple[int, list[str]]:
    """The number of compared pairs and the problems."""
    tables = [(t["id"], t["generator_version"]) for t in targets]
    # The trees of maint/test-push-release.sh have versioned files only, without any Lean source.
    if not any((repo / table["lean"]["file"]).is_file() for _, table in tables):
        return 0, []
    pairs = 0
    problems = []
    for name, table in tables:
        values = {}
        for side in ("lean", "host"):
            if side not in table:
                continue
            file = table[side]["file"]
            if not (repo / file).is_file():
                problems.append(f"{file}: missing file")
                continue
            found = [
                match["generator"]
                for match in compile_pattern(table[side]["pattern"]).finditer(
                    read(repo / file)
                )
            ]
            if len(found) != 1:
                problems.append(
                    f"{file}: expected one generator version of {name}, found {len(found)}"
                )
                continue
            values[side] = found[0]
        if len(values) == 2:
            pairs += 1
            if values["lean"] != values["host"]:
                problems.append(
                    f"{table['host']['file']}: expected generator version {values['lean']} "
                    f"of {table['lean']['file']}, found {values['host']}"
                )
    return pairs, problems


def write_versions(repo: Path, entries: list[dict[str, Any]], version: str) -> None:
    original: dict[str, str] = {}
    texts: dict[str, str] = {}
    problems = []
    for entry in entries:
        if entry.get("optional") and not (repo / entry["file"]).exists():
            continue
        try:
            found = declarations(repo, entry)
        except VersionError as error:
            problems.append(str(error))
            continue
        for file, pattern, replacement in found:
            if file not in texts:
                if not (repo / file).is_file():
                    problems.append(f"{file}: missing file")
                    continue
                original[file] = texts[file] = read(repo / file)
            template = replacement.replace("{version}", version)
            text, count = pattern.subn(template, texts[file])
            expected = entry.get("count")
            if expected is None:
                loose = compile_pattern(entry["pattern"], version=ANY_VERSION)
                expected = len(loose.findall(texts[file]))
            if count != expected:
                problems.append(
                    f"{file}: expected {expected} matches of {pattern.pattern!r}, found {count}"
                )
                continue
            written = [match["version"] for match in pattern.finditer(text)]
            if written != [version] * count:
                problems.append(
                    f"{file}: the replacement does not match {pattern.pattern!r}"
                )
            texts[file] = text
    if problems:
        raise VersionError("\n".join(dict.fromkeys(problems)))
    for file, text in texts.items():
        if text != original[file]:
            (repo / file).write_bytes(text.encode("utf-8"))


def core_version(repo: Path, core: dict[str, Any]) -> str | None:
    entry = core["version"][0]
    path = repo / entry["file"]
    if not path.is_file():
        return None
    match = compile_pattern(entry["pattern"]).search(read(path))
    return match["version"] if match else None


def version_argument(text: str) -> str:
    if not VERSION_RE.fullmatch(text):
        raise argparse.ArgumentTypeError(f"invalid version {text!r} (expected X.Y.Z)")
    return text


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(
        prog="version.py",
        description=__doc__,
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    commands = parser.add_subparsers(dest="command", required=True)
    check = commands.add_parser("check", help="compare the versions of the repository")
    generators = commands.add_parser(
        "check-generators", help="compare the generator versions only"
    )
    write = commands.add_parser("write", help="write a version")
    for command in (check, generators):
        command.add_argument("--dir", type=Path, default=MAINT.parent)
    check.add_argument("version", nargs="?", type=version_argument)
    write.add_argument("--lang", required=True, metavar="<Dir|core|plain|all>")
    write.add_argument("version", type=version_argument)
    args = parser.parse_args(argv)

    core, targets = load_registry(MAINT / "targets")
    versioned = {t["dir"]: t for t in targets if "version" in t}
    try:
        if args.command == "write":
            groups = {
                "core": [core],
                "plain": [t for t in versioned.values() if t["plain"]],
                "all": [core, *versioned.values()],
            } | {name: [target] for name, target in versioned.items()}
            if args.lang not in groups:
                write.error(f"unknown target: {args.lang}")
            entries = [e for table in groups[args.lang] for e in table["version"]]
            write_versions(MAINT.parent, entries, args.version)
            return 0
        problems = []
        summary = []
        if args.command == "check":
            version = args.version or core_version(args.dir, core)
            if version is None:
                check.error(f"{core['version'][0]['file']} has no version X.Y.Z")
            tables = [core, *versioned.values()]
            entries = [entry for table in tables for entry in table["version"]]
            problems += check_versions(args.dir, entries, version)
            summary.append(f"version {version} in {len(entries)} tables")
        pairs, generator_problems = check_generators(args.dir, targets)
        problems += generator_problems
        summary.append(f"{pairs} pairs of generator versions")
        if problems:
            raise VersionError("\n".join(problems))
    except VersionError as error:
        for line in str(error).splitlines():
            print(f"version.py: {line}", file=sys.stderr)
        return 1
    print(f"version.py: {', '.join(summary)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
