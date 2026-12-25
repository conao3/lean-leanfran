#!/usr/bin/env python3
"""Check that every action of the workflows is a release tag listed in actions.lock."""

import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
WORKFLOWS = ROOT / ".github" / "workflows"
USES = re.compile(r"^\s*(?:-\s+)?uses:\s*(\S+)(?:\s+#\s*(\S+))?\s*$")
TAG = re.compile(r"^([\w.-]+/[\w.-]+)(?:/[\w./-]+)?@(v\d+\.\d+\.\d+)$")
ENTRY = re.compile(r"^        - '([^']+)'$")
KEY = re.compile(r"^    '([^']+)':$")
FIELD = re.compile(
    r"^        (ref|commit): '([^']+)'$|^        (owner_id|repo_id): (.+)$"
)
VERSION = re.compile(r"^v\d+\.\d+\.\d+$")
COMMIT = re.compile(r"^sha1-[0-9a-f]{40}$")
INTEGER = re.compile(r"^[0-9]+$")


def normalize(action: str, ref: str | None = None) -> str:
    """The `<owner>/<repo>@<ref>` of an action, ignoring a subpath."""
    name, sep, action_ref = action.rpartition("@")
    if not sep:
        name, action_ref = action, ""
    parts = name.split("/")
    if len(parts) >= 2:
        name = "/".join(parts[:2])
    version = ref or action_ref
    return f"{name.lower()}@{version}"


def used(path: pathlib.Path, errors: list[str]) -> set[str]:
    """The `<owner>/<repo>@<version>` of the actions of a workflow."""
    found: set[str] = set()
    for number, line in enumerate(path.read_text().splitlines(), 1):
        match = USES.match(line)
        if not match or match.group(1).startswith("./"):
            continue
        tagged = TAG.match(match.group(1))
        if not tagged:
            errors.append(
                f"{path.relative_to(ROOT)}:{number}: expected 'uses: <owner>/<repo>(/<subpath>)?@vX.Y.Z'"
            )
            continue
        found.add(f"{tagged.group(1).lower()}@{tagged.group(2)}")
    return found


def locked() -> tuple[dict[str, set[str]], dict[str, str], list[str]]:
    """The actions of each workflow in actions.lock, and the commit of each action."""
    errors: list[str] = []
    workflows: dict[str, set[str]] = {}
    commits: dict[str, str] = {}
    section = key = ""
    fields: dict[str, str] = {}

    def finish() -> None:
        if section != "dependencies" or not key:
            return
        ref = fields.get("ref", "")
        commit = fields.get("commit", "")
        if not VERSION.match(ref):
            errors.append(f"actions.lock: {key}: ref {ref!r} is not a release version")
        if not COMMIT.match(commit):
            errors.append(
                f"actions.lock: {key}: commit {commit!r} is not a 40-hex sha1 commit"
            )
        for name in ("owner_id", "repo_id"):
            value = fields.get(name, "")
            if not INTEGER.match(value):
                errors.append(
                    f"actions.lock: {key}: {name} {value!r} is not an integer"
                )
        commits[normalize(key, ref)] = commit

    for line in (WORKFLOWS / "actions.lock").read_text().splitlines():
        if line in ("workflows:", "dependencies:"):
            finish()
            section = line[:-1]
            key = ""
            fields = {}
        elif match := KEY.match(line):
            finish()
            key = match.group(1)
            fields = {}
            if section == "workflows":
                workflows[key] = set()
        elif section == "workflows" and (match := ENTRY.match(line)):
            workflows[key].add(normalize(match.group(1)))
        elif section == "dependencies" and (match := FIELD.match(line)):
            fields[match.group(1) or match.group(3)] = match.group(2) or match.group(4)
    finish()
    return workflows, commits, errors


def main() -> int:
    errors: list[str] = []
    workflows, commits, lock_errors = locked()
    errors.extend(lock_errors)
    versions: dict[str, set[str]] = {}
    names = set()
    for path in sorted(WORKFLOWS.glob("*.yml")):
        name = str(path.relative_to(ROOT))
        names.add(name)
        actions = used(path, errors)
        if actions != workflows.get(name, set()):
            differing = ", ".join(sorted(actions ^ workflows.get(name, set())))
            errors.append(f"{name}: actions.lock differs: {differing}")
        for action in actions:
            repo, version = action.split("@")
            versions.setdefault(repo, set()).add(version)
            commit = commits.get(action)
            if commit is None:
                errors.append(
                    f"{name}: {action} is missing from dependencies in actions.lock"
                )
            elif not COMMIT.match(commit):
                errors.append(
                    f"{name}: {action} has the invalid commit {commit} in actions.lock"
                )
    for name in sorted(set(workflows) - names):
        errors.append(f"{name}: actions.lock lists a workflow that does not exist")
    for repo, found in sorted(versions.items()):
        if len(found) > 1:
            errors.append(
                f"{repo}: the workflows use the versions {', '.join(sorted(found))}"
            )
    for error in errors:
        print(f"check-actions.py: {error}", file=sys.stderr)
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
