#!/usr/bin/env python3
"""Check that every file that registers a target agrees with maint/targets.

    targets.py check [--dir <repo>]
    targets.py list [--dir <repo>] [--kind host|synthesis] [--field id|dir|lean_lib|...]

A target is a value of `leanfran --lang`. maint/targets/<id>.toml has these keys.

- `id`: the value of `--lang`. `dir`: the directory below langs/ and maint/.
- `kind`: `host` for a host language, `synthesis` for the others.
- `standalone`: a host with no package or embedded blocks.
- `owner`: the target whose directory and library a synthesis target shares.
- `order`: the position in every list of targets.
- `lean_lib`: the library in the root lakefile.toml.
- `shells`: the development shells of the checks. `make` enters the first one.
- `secondary`: the shells of `shells` in which `make check` runs `check-secondary`.
- `ci_depends`: files and directories (with a final slash) outside `dir` that select the checks of a host.
- `guide`: the guide of the users.
- `publish`: the job in publish.yml.
- `plain`: whether maint/version.py alone writes the version, without the tools of the language.
- `[generator_version]` and `[[version]]`: see maint/version.py.
"""

from __future__ import annotations

import argparse
import ast
import json
import re
import subprocess
import sys
from collections.abc import Callable, Iterable
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from typing import Any

if sys.version_info < (3, 11):  # noqa: UP036
    sys.exit("targets.py: Python 3.11 or later is required")

import tomllib

sys.dont_write_bytecode = True

from version import compile_pattern, load_registry

COMMON_KEYS = {
    "id": str,
    "dir": str,
    "kind": str,
    "order": int,
    "lean_lib": str,
    "shells": list,
    "guide": str,
    "generator_version": dict,
}
HOST_KEYS = {
    "secondary": list,
    "ci_depends": list,
    "publish": str,
    "plain": bool,
    "version": list,
}
VERSION_KEYS = {"pattern", "count", "replacement", "members", "optional"}
VERSION_SOURCES = {"file", "glob", "tracked"}
# Directories of maint/ that belong to no target.
SHARED_MAINT = {"cli-expect", "targets"}
# The jobs of ci.yml that run the checks with the build of the compiler, one or two checks each.
LANES = 16
# The jobs of ci.yml that build the Nix package from the sources, beside the lanes, with their needs.
NIX_JOBS = {"check-nix-package": [], "check-c-nix-install": ["changes"]}
# The jobs that a run of ci.yml has at a time. The account runs 20, and other runs need some of them.
PLACES = 18
# The job of ci.yml that reads the results of the checks of C, and the names of the results with the ids of their steps.
C_SUMMARY = "check-c-linux"
C_RESULTS = {
    "models": ["c-models", "c-publish"],
    "verification": ["c-verification"],
    "integration": ["c-integration", "c-wasm"],
}


class Checker:
    def __init__(self, repo: Path) -> None:
        self.repo = repo
        self.failures: list[str] = []
        self.files: set[str] = set()
        self.core, self.targets = load_registry(repo / "maint/targets")
        self.hosts = [t for t in self.targets if t.get("kind") == "host"]
        self.packages = [t for t in self.hosts if not t.get("standalone")]
        self.synthesis = [t for t in self.targets if t.get("kind") == "synthesis"]
        self.cli_only = self.synthesis + [t for t in self.hosts if t.get("standalone")]

    def fail(self, where: str, message: str) -> None:
        self.failures.append(f"{where}: {message}")

    def text(self, file: str) -> str:
        self.files.add(file)
        path = self.repo / file
        if not path.is_file():
            self.fail(file, "missing file")
            return ""
        return path.read_text(encoding="utf-8")

    def exists(self, file: str) -> None:
        if not (self.repo / file).exists():
            self.fail(file, "missing file")

    def same(
        self, file: str, what: str, found: Iterable[str], expected: Iterable[str]
    ) -> None:
        """Compare two lists, or two sets when `found` is a set."""
        if isinstance(found, set):
            found, expected = sorted(found), sorted(set(expected))
        found, expected = list(found), list(expected)
        if found == expected:
            return
        missing = [x for x in expected if x not in found]
        extra = [x for x in found if x not in expected]
        if missing or extra:
            detail = f"missing {missing}, unregistered {extra}"
        else:
            detail = f"expected the order {expected}, found {found}"
        self.fail(file, f"{what}: {detail}")

    def words(self, file: str, what: str, pattern: str, split: str = r"\s+") -> list:
        """The words of the first group of the only match of the pattern."""
        found = re.findall(pattern, self.text(file), re.MULTILINE | re.DOTALL)
        if len(found) != 1:
            self.fail(file, f"{what}: expected one list, found {len(found)}")
            return []
        return [w for w in re.split(split, found[0].strip()) if w]

    # The registry itself

    def check_keys(self) -> None:
        for target in self.targets:
            where = f"maint/targets/{target.get('id')}.toml"
            self.exists(where)
            host = target.get("kind") == "host"
            if target.get("kind") not in ("host", "synthesis"):
                self.fail(where, f"unknown kind {target.get('kind')!r}")
            keys = COMMON_KEYS | (HOST_KEYS if host else {"owner": str})
            if host and target.get("standalone"):
                keys = COMMON_KEYS | {
                    "secondary": list,
                    "ci_depends": list,
                    "standalone": bool,
                }
            for key, value in target.items():
                if key not in keys:
                    self.fail(where, f"unknown key {key!r}")
                elif type(value) is not keys[key]:
                    self.fail(where, f"{key!r} is not a {keys[key].__name__}")
            for key in keys.keys() - target.keys() - {"owner"}:
                self.fail(where, f"missing key {key!r}")

    def check_registry(self) -> None:
        orders: dict[int, str] = {}
        by_id = {t["id"]: t for t in self.targets}
        for target in self.targets:
            name = target["id"]
            where = f"maint/targets/{name}.toml"
            if target["order"] in orders:
                self.fail(where, f"has the order of {orders[target['order']]}")
            orders[target["order"]] = name
            if not set(target.get("secondary", [])) <= set(target["shells"][1:]):
                self.fail(where, "'secondary' is not a part of the further 'shells'")
            if "owner" in target:
                owner = by_id.get(target["owner"], {})
                for key in ("dir", "lean_lib"):
                    if owner.get(key) != target[key]:
                        self.fail(where, f"{key!r} differs from that of the owner")
            self.exists(f"langs/{target['dir']}")
            self.exists(f"maint/{target['dir']}")
            self.exists(target["guide"])
            for path in target.get("ci_depends", []):
                self.exists(path)
            for side, table in target["generator_version"].items():
                if side not in ("lean", "host") or table.keys() != {"file", "pattern"}:
                    self.fail(where, f"malformed generator_version.{side}")
        for where, table in [
            ("_core", self.core),
            *((t["id"], t) for t in self.targets),
        ]:
            for entry in table.get("version", []):
                self.check_entry(f"maint/targets/{where}.toml", entry)

    def check_entry(self, where: str, entry: dict[str, Any]) -> None:
        sources = entry.keys() & VERSION_SOURCES
        unknown = entry.keys() - VERSION_KEYS - VERSION_SOURCES
        needed = {"pattern", "replacement"} | (set() if "glob" in entry else {"count"})
        if len(sources) != 1 or unknown or not needed <= entry.keys():
            self.fail(where, f"malformed [[version]] table {entry}")
            return
        for key in ("pattern", "replacement"):
            if entry[key].count("{version}") != 1:
                self.fail(where, f"{key} without one {{version}}: {entry[key]!r}")
        try:
            compile_pattern(entry["pattern"])
        except re.error as error:
            self.fail(where, f"invalid pattern {entry['pattern']!r}: {error}")

    def check_directories(self) -> None:
        dirs = {t["dir"] for t in self.targets}
        for parent, shared in (("langs", set()), ("maint", SHARED_MAINT)):
            # Git does not track the directories that only hold ignored build outputs.
            listed = subprocess.run(
                ["git", "-C", str(self.repo), "ls-files", "-z", "--", parent],
                check=True,
                stdout=subprocess.PIPE,
            ).stdout.decode("utf-8")
            parts = [name.split("/") for name in listed.split("\0")]
            found = {p[1] for p in parts if len(p) > 2} - shared
            self.same(f"{parent}/", "directories", found, dirs)

    # The compiler

    def check_lakefile(self) -> None:
        lakefile = tomllib.loads(self.text("lakefile.toml"))
        found = {
            f"{lib['name']} in {lib['srcDir']}"
            for lib in lakefile.get("lean_lib", [])
            if lib.get("srcDir", "").startswith("langs/")
        }
        expected = {f"{t['lean_lib']} in langs/{t['dir']}" for t in self.targets}
        self.same("lakefile.toml", "lean_lib", found, expected)

    def check_main(self) -> None:
        file = "Main.lean"
        ids = [t["id"] for t in self.targets]
        found = self.words(
            file, "languages", r"^def languages : List String := \[(.*?)\]", r"[\s,]+"
        )
        self.same(file, "languages", [w.strip('"') for w in found], ids)
        text = self.text(file)
        arms = set(re.findall(r'^  \| "([^"]+)" => (\w+)\.', text, re.MULTILINE))
        self.same(
            file,
            "runLanguage",
            {f"{name} in {lib}" for name, lib in arms},
            {f"{t['id']} in {t['lean_lib']}" for t in self.targets},
        )
        imports = set(re.findall(r"^import (Lean\w+)\.", text, re.MULTILINE))
        libraries = {t["lean_lib"] for t in self.targets}
        self.same(file, "imports", imports - {"Leanfran"}, libraries)

        block = re.search(
            r"^def generateBackends\b[^[]*\[(.*?)\]", text, re.MULTILINE | re.DOTALL
        )
        if not block:
            self.fail(file, "missing generateBackends")
            return
        by_lib = {t["lean_lib"]: t["id"] for t in self.targets if "owner" not in t}
        backends = {
            by_lib.get(lib, lib)
            for lib in re.findall(r"(\w+)\.Cli\.generateBackend\b", block[1])
        }
        guide = "docs/generate-guide.md"
        doc = self.text(guide)
        row = re.search(r"^\| `lang` \|[^|]*\|([^|]*)\|", doc, re.MULTILINE)
        langs = set(re.findall(r"`([^`]+)`", row[1])) if row else set()
        self.same(guide, "lang row", langs, backends)
        names = doc.partition("## Names and files\n")[2].partition("\n\n")
        labels = {"c#": "csharp", "c++": "cpp", "emacs lisp": "elisp"}
        rows = re.findall(r"^\| ([^|]+) \|", names[0].lower(), re.MULTILINE)
        self.same(
            guide, "Names and files", {labels.get(r, r) for r in rows[1:]}, backends
        )

    def check_config(self) -> None:
        file = "Leanfran/Config.lean"
        table = re.search(
            r"^def languages : Array Language := #\[\n(.*?)^where",
            self.text(file),
            re.MULTILINE | re.DOTALL,
        )
        found = re.findall(
            r'^  \{name := "([^"]+)"', table[1] if table else "", re.MULTILINE
        )
        self.same(file, "languages", found, [t["id"] for t in self.packages])

    # The build and the tests

    def check_makefile(self) -> None:
        file = "Makefile"
        dirs = [t["dir"] for t in self.hosts]
        backends = self.words(file, "BACKENDS", r"^BACKENDS \?= (.*?)$")
        self.same(file, "BACKENDS", backends, dirs)
        case = self.words(
            file, "known backends", r'case "\$\$backend" in ([\w|]+)\) ;;', r"\|"
        )
        self.same(file, "known backends", case, dirs)
        text = self.text(file)
        shells = {name: [name.lower()] for name in dirs}
        # A condition on the backend alone holds for `check` too. The last one that holds decides.
        for name, value in re.findall(
            r'if \[ "\$\$backend(?::\$@)?" = (\w+)(?::check)? \]; then shells="([^"]*)"',
            text,
        ):
            shells[name] = value.split()
        for target in self.hosts:
            self.same(
                file,
                f"shells of {target['dir']}",
                shells[target["dir"]],
                [target["shells"][0], *target["secondary"]],
            )
        for target in self.synthesis:
            if not re.search(rf"^test-{target['id']}:", text, re.MULTILINE):
                self.fail(file, f"no target test-{target['id']}")

    def check_flake(self) -> None:
        file = "flake.nix"
        shells = re.findall(
            r"^\s+([\w-]+) = pkgs\.mkShell\b", self.text(file), re.MULTILINE
        )
        for target in self.targets:
            for shell in target["shells"]:
                if shell not in shells:
                    self.fail(file, f"no devShell {shell} of {target['id']}")

    def check_ci_backends(self) -> None:
        file = "maint/ci-backends.sh"
        self.text(file)

        def run(*args: str, path: str = "") -> str:
            return subprocess.run(
                ["bash", str(self.repo / file), *args],
                check=False,
                input=f"{path}\0".encode() if path else b"",
                stdout=subprocess.PIPE,
            ).stdout.decode("utf-8")

        def selection(paths: Iterable[str]) -> str:
            names = [
                f'"{t["dir"]}"'
                for t in self.hosts
                if any(p.startswith((*own(t), *t["ci_depends"])) for p in paths)
            ]
            return f"[{','.join(names)}]\n"

        def own(target: dict[str, Any]) -> list[str]:
            return [
                f"langs/{target['dir']}/",
                f"maint/{target['dir']}/",
                target["guide"],
                f"docs/{target['id']}-development.md",
            ]

        # Targets with their own directory. The files of the others select everything.
        separate = [t for t in self.synthesis if "owner" not in t]
        probes: dict[str, None] = {}
        for target in [*self.hosts, *separate]:
            for path in [*own(target), *target.get("ci_depends", [])]:
                probes[path + "probe" if path.endswith("/") else path] = None

        def check(path: str) -> list[tuple[str, str, str]]:
            rows = [(f"hosts of {path}", run(path=path), selection([path]))]
            for target in separate:
                expected = (
                    "true\n" if path.startswith(tuple(own(target))) else "false\n"
                )
                found = run(f"--{target['id']}", path=path)
                rows.append((f"{target['id']} of {path}", found, expected))
            return rows

        everything = f"[{','.join(json_name(t) for t in self.hosts)}]\n"
        secondary = [t for t in self.hosts if t["secondary"]]
        rows = [
            ("--all", run("--all"), everything),
            (
                "--secondary --all",
                run("--secondary", "--all"),
                f"[{','.join(json_name(t) for t in secondary)}]\n",
            ),
        ]
        for target in self.hosts:
            for path in own(target):
                found = json.loads(
                    run("--secondary", path=path + "probe" * path.endswith("/"))
                )
                if (target["dir"] in found) != bool(target["secondary"]):
                    self.fail(file, f"--secondary of {path}: got {found}")
        with ThreadPoolExecutor(8) as pool:
            for result in pool.map(check, probes):
                rows += result
        for what, found, expected in rows:
            if found != expected:
                self.fail(
                    file, f"{what}: expected {expected.strip()}, got {found.strip()}"
                )

    def check_set_version(self) -> None:
        file = "maint/set-version.sh"
        dirs = [t["dir"] for t in self.packages]
        default = self.words(
            file, "default", r"^\[\[ \$# -gt 0 \]\] \|\| set -- (.*?)$"
        )
        self.same(file, "default", default, dirs)
        arms = re.findall(r"^    ([\w| ]+)\) ", self.text(file), re.MULTILINE)
        found = {name.strip() for arm in arms for name in arm.split("|")}
        self.same(file, "backends", found, dirs)
        for target in self.packages:
            if not target["plain"]:
                continue
            script = f"maint/{target['dir']}/bump-version.sh"
            if f'version.py" write --lang {target["dir"]} ' not in self.text(script):
                self.fail(script, "does not run maint/version.py")

    def check_test_scripts(self) -> None:
        file = "maint/test-all-languages.sh"
        hosts = [t["id"] for t in self.packages]
        for name, expected in (("languages", hosts), ("reverse", hosts[::-1])):
            found = self.words(file, name, rf"^{name}=\((.*?)\)$")
            self.same(file, name, found, expected)

        file = "maint/test-cli.sh"
        ids = [t["id"] for t in self.targets]
        self.same(
            file,
            "all_langs",
            self.words(file, "all_langs", r'^all_langs="(.*?)"$'),
            ids,
        )
        # The groups of the plan: the flags of every language, and the lines of the languages of --help.
        for line in (
            r'for lang in \$all_langs; do echo "2 flags-\$lang" >>"\$work/plan"; done',
            r"    help_langs=\$all_langs",
            r"for lang in \$help_langs; do",
        ):
            found = re.findall(rf"^{line}$", self.text(file), re.MULTILINE)
            if len(found) != 1:
                self.fail(
                    file, f"expected one line {line!r} of the plan, found {len(found)}"
                )
        found = {p.stem for p in (self.repo / "maint/cli-expect").glob("*.txt")}
        self.same("maint/cli-expect/", "files", found - {"leanfran"}, ids)

    # The packages and the documents

    def check_mcp(self) -> None:
        file = "langs/TypeScript/src/mcp.ts"
        found = self.words(
            file,
            "SUPPORTED_LANGS",
            r"^export const SUPPORTED_LANGS = \[(.*?)\]",
            r"[\s,]+",
        )
        hosts = [t["id"] for t in self.packages]
        self.same(file, "SUPPORTED_LANGS", [w.strip('"') for w in found], hosts)

    def constants(self, file: str) -> dict[str, Any]:
        """The literal values and the keys of the dictionaries of a Python module."""
        values: dict[str, Any] = {}
        for node in ast.parse(self.text(file)).body:
            if isinstance(node, ast.Assign) and isinstance(node.targets[0], ast.Name):
                try:
                    values[node.targets[0].id] = ast.literal_eval(node.value)
                except ValueError:
                    if isinstance(node.value, ast.Dict):
                        keys = [ast.literal_eval(k) for k in node.value.keys if k]
                        values[node.targets[0].id] = keys
        return values

    def check_document_scripts(self) -> None:
        file = "maint/check-docs.py"
        values = self.constants(file)
        self.same(
            file,
            "LANG_TO_DIR",
            [f"{k}: {v}" for k, v in values.get("LANG_TO_DIR", {}).items()],
            [f"{t['id']}: {t['dir']}" for t in self.packages],
        )
        self.same(
            file,
            "CLI_ONLY_READMES",
            set(values.get("CLI_ONLY_READMES", [])),
            {t["dir"] for t in self.cli_only if "owner" not in t},
        )
        self.same(
            file,
            "NON_HOST_GUIDES",
            set(values.get("NON_HOST_GUIDES", [])) - {"generate-guide.md"},
            {t["guide"].removeprefix("docs/") for t in self.cli_only},
        )
        file = "maint/check-skills.py"
        values = self.constants(file)
        for name, targets in (
            ("LANGUAGES", self.packages),
            ("CLI_ONLY_LANGUAGES", self.cli_only),
        ):
            self.same(file, name, values.get(name, []), [t["id"] for t in targets])

    # The workflows

    def parts(self, directory: str, target: str) -> set[str]:
        """The targets that `target` of a Makefile only groups, as those that a check can run on its own."""
        text = self.text(f"langs/{directory}/Makefile")
        # `check-secondary` of C++ sets a variable and runs `secondary`, and its parts are named in the same way.
        for name, prefix in ((target, ""), (target.removeprefix("check-"), "check-")):
            found = re.search(rf"^{name}: (.+)\n(?!\t)", text, re.MULTILINE)
            if found:
                return {prefix + word for word in found[1].split()}
        return set()

    def covers(self, directory: str, found: set[str], target: str) -> bool:
        """Whether `found` is `target`, or its parts, or the parts of these, each of them once."""

        def used(whole: str) -> list[str] | None:
            if whole in found:
                return [whole]
            lists = [used(part) for part in sorted(self.parts(directory, whole))]
            if not lists or None in lists:
                return None
            return [name for names in lists for name in names or []]

        return sorted(used(target) or []) == sorted(found)

    def check_rows(
        self, file: str, rows: list[tuple[str, str, str, str]], ungrouped: set[str]
    ) -> None:
        """The checks of the hosts, as (name, directory, target, shell). A check without a target enters every shell."""
        names = [name for name, *_ in rows]
        for name in sorted({n for n in names if names.count(n) > 1}):
            self.fail(file, f"two checks have the name {name}")
        expected = {t["dir"] for t in self.hosts} - ungrouped
        self.same(file, "checks", {row[1] for row in rows}, expected)
        for host in self.hosts:
            if host["dir"] in ungrouped:
                continue
            found: dict[str, set[str]] = {}
            for _, directory, target, shell in rows:
                if directory == host["dir"]:
                    found.setdefault(shell, set()).add(target)
            if found.pop("", None):
                if found:
                    self.fail(file, f"{host['dir']}: a check runs in every shell")
                continue
            wanted = {host["shells"][0]: "check"}
            wanted |= dict.fromkeys(host["secondary"], "check-secondary")
            self.same(file, f"shells of {host['dir']}", set(found), wanted)
            for shell in found.keys() & wanted.keys():
                whole = wanted[shell]
                if not self.covers(host["dir"], found[shell], whole):
                    self.fail(
                        file,
                        f"{host['dir']} in {shell}: {sorted(found[shell])} is not {whole}",
                    )

    def steps(self, file: str, body: str) -> list[str]:
        """The steps of a job, with the text of the anchor in the place of an alias."""

        def split(text: str) -> list[str]:
            return [
                f"        {step}"
                for step in re.split(r"^      - ", text, flags=re.MULTILINE)[1:]
            ]

        anchors = {}
        for job in self.jobs(file).values():
            for step in split(job):
                if found := re.match(r"        &([\w-]+)\n", step):
                    anchors[found[1]] = step[found.end() :]
        found = []
        for step in split(body):
            alias = re.match(r"        \*([\w-]+)\n", step)
            step = anchors.get(alias[1], "") if alias else step
            found.append(re.sub(r"^        &[\w-]+\n", "", step))
        return found

    def check_job_graph(self, file: str, jobs: dict[str, str]) -> None:
        """No check waits for another one, so a run asks for all of its places at once and has at most PLACES jobs."""
        gate = ["changes", "build-compiler-linux"]
        lanes = [f"lane-{number:02}" for number in range(1, LANES + 1)]
        self.same(file, "jobs", set(jobs), {*gate, *NIX_JOBS, *lanes, C_SUMMARY})
        if len(lanes) + len(NIX_JOBS) > PLACES:
            self.fail(file, f"the checks are more than {PLACES} jobs")
        for job, wanted in [
            *((lane, gate) for lane in lanes),
            *NIX_JOBS.items(),
            ("changes", []),
            ("build-compiler-linux", []),
        ]:
            found = self.needs(file, jobs, job)
            if found != wanted:
                self.fail(file, f"{job}: expected the needs {wanted}, found {found}")
        text = self.text(file)
        if re.search(r"^ +(- )?continue-on-error:", text, re.MULTILINE):
            self.fail(file, "continue-on-error hides a failure")
        if re.search(r"^ +LEANFRAN_GENERATE_SEED:", text, re.MULTILINE):
            self.fail(file, "sets LEANFRAN_GENERATE_SEED, which ci-run-backend.sh does")

    def needs(self, file: str, jobs: dict[str, str], job: str) -> list[str]:
        lines = re.findall(r"^    needs:(.*)$", jobs.get(job, ""), re.MULTILINE)
        if not lines:
            return []
        found = re.fullmatch(r" \[(.*)\]", lines[0])
        if len(lines) != 1 or found is None:
            self.fail(file, f"{job}: malformed needs")
            return []
        return re.split(r"[\s,]+", found[1])

    def check_lane(
        self, file: str, job: str, body: str, expected: dict[str, str]
    ) -> list[tuple[str, dict[str, str]]]:
        """Compare the conditions and the order of the steps of a lane, and return its checks, as (step, env)."""
        steps = self.steps(file, body)
        checks: list[tuple[str, dict[str, str]]] = []
        selections: list[str] = []
        # The backend and the shell of the last check, and whether the outputs in langs/*/test-out are still there.
        last = None
        shells: dict[str, list[str]] = {}
        dirty = False
        for step in steps:
            name = re.search(r"^        name: (.*)$", step, re.MULTILINE)
            run = re.search(r"^        run: ([^|\n].*)$", step, re.MULTILINE)
            command = run[1] if run else ""
            found = re.findall(r"^        if: (.*)$", step, re.MULTILINE)
            condition = found[0] if found else ""
            env = dict(re.findall(r"^          ([A-Z_]+): (.+)$", step, re.MULTILINE))
            if command == "maint/ci-run-backend.sh":
                shell = env.get("NIX_SHELL", "")
                secondary = {s for t in self.hosts for s in t["secondary"]}
                output = "secondary" if shell in secondary else "backends"
                selection = selected(env.get("BACKEND", ""), output)
                key = (env.get("BACKEND", ""), shell)
                shells.setdefault(key[0], []).append(shell)
            elif command in expected:
                selection = expected[command]
                key = (selection, "")
            else:
                if re.search(r"\bmake |maint/ci-run-backend|/test-", command):
                    self.fail(file, f"{job}: unknown check {command!r}")
                if "rm -rf -- langs/*/test-out" in step:
                    if condition != "${{ !cancelled() }}":
                        self.fail(
                            file, f"{job}: does not free the disk after a failure"
                        )
                    dirty = False
                elif re.search(r"uses: actions/cache@.*", step) and "/test-out" in step:
                    self.fail(
                        file, f"{job}: saves a cache of test-out after its removal"
                    )
                elif (
                    last is not None
                    and "github.ref == 'refs/heads/master'" not in condition
                ) and not condition.startswith("${{ !cancelled() && "):
                    self.fail(file, f"{job}: a failure skips a step between the checks")
                continue
            label = name[1] if name else command
            wanted = (
                "${{ !cancelled()" + (f" && {selection}" if selection else "") + " }}"
            )
            if condition != wanted:
                self.fail(file, f"{job}: {label}: expected the condition {wanted}")
            if last not in (None, key) and dirty:
                self.fail(
                    file, f"{job}: {label}: runs beside the outputs of another check"
                )
            last, dirty = key, True
            selections.append(selection)
            checks.append((step, env))
        for host in self.hosts:
            order = shells.get(host["dir"], [])
            first = [shell not in host["secondary"] for shell in order]
            if first != sorted(first, reverse=True):
                self.fail(
                    file,
                    f"{job}: a second version of {host['dir']} precedes the first one",
                )
        found = re.findall(r"^    if: (.*)$", body, re.MULTILINE)
        # A lane with a check that always runs has no condition.
        always = "" in selections
        wanted_job = [] if always else [" || ".join(dict.fromkeys(selections))]
        if found != wanted_job:
            self.fail(
                file, f"{job}: expected the condition {wanted_job}, found {found}"
            )
        if not checks:
            self.fail(file, f"{job}: no check")
        return checks

    def check_c_summary(self, file: str, jobs: dict[str, str]) -> None:
        """`make check (C)` fails unless each step with a check of C has succeeded in its lane."""
        body = jobs.get(C_SUMMARY, "")
        waits = {"changes", "build-compiler-linux", "check-c-nix-install"}
        reads = {"NIX_INSTALL_RESULT": "${{ needs.check-c-nix-install.result }}"}
        for result, ids in C_RESULTS.items():
            outcomes = " && ".join(f"steps.{name}.outcome == 'success'" for name in ids)
            output = (
                f"      {result}: ${{{{ {outcomes} && 'success' || 'failure' }}}}\n"
            )
            lanes = [job for job, text in jobs.items() if output in text]
            if len(lanes) != 1:
                self.fail(file, f"expected one job with the output {output.strip()}")
                continue
            for name in ids:
                if (
                    len(
                        re.findall(
                            rf"^        id: {name}$", jobs[lanes[0]], re.MULTILINE
                        )
                    )
                    != 1
                ):
                    self.fail(file, f"{lanes[0]}: no step {name}")
            waits.add(lanes[0])
            reads[f"{result.upper()}_RESULT"] = (
                f"${{{{ needs.{lanes[0]}.outputs.{result} }}}}"
            )
        self.same(
            file, f"needs of {C_SUMMARY}", set(self.needs(file, jobs, C_SUMMARY)), waits
        )
        condition = f"    if: ${{{{ !cancelled() && {selected('C')} }}}}\n"
        if condition not in body:
            self.fail(file, f"{C_SUMMARY}: expected{condition.rstrip()[3:]}")
        for variable, value in reads.items():
            wanted = (
                '"$NIX_INSTALL_EXPECTED"'
                if variable == "NIX_INSTALL_RESULT"
                else "success"
            )
            if (
                f"          {variable}: {value}\n" not in body
                or f'test "${variable}" = {wanted}\n' not in body
            ):
                self.fail(file, f"{C_SUMMARY}: does not check {variable}")

    def check_ci(self) -> None:
        file = ".github/workflows/ci.yml"
        jobs = self.jobs(file)
        self.check_job_graph(file, jobs)
        # The checks that are not those of a backend in maint/ci-run-backend.sh, with their selections and their ids.
        c = selected("C")
        ids = {
            "nix develop .#c -c make -C langs/C check-models": "c-models",
            "nix develop .#c -c maint/C/test-publish.sh --via lake": "c-publish",
            "nix develop .#c -c make -C langs/C check-verify": "c-verification",
            "nix develop .#c -c make -C langs/C check-integration test-generate": "c-integration",
            "nix develop .#wasm -c make test-wasm-browser CHROMIUM=google-chrome": "c-wasm",
        }
        expected = dict.fromkeys(ids, c)
        expected["nix develop .#compiler -c bash maint/test-embed.sh"] = ""
        for target in self.synthesis:
            if "owner" not in target:
                name = target["id"]
                expected[f"make test-{name}"] = (
                    f"needs.changes.outputs.{name} == 'true'"
                )
            elif not any(
                f"make test-{target['id']}" in command for command in expected
            ):
                self.fail(file, f"no check of {target['id']}")
        rows = []
        commands = []
        for job, body in jobs.items():
            if not job.startswith("lane-"):
                if "maint/ci-run-backend.sh" in body:
                    self.fail(
                        file, f"{job}: runs maint/ci-run-backend.sh outside the lanes"
                    )
                continue
            for step, env in self.check_lane(file, job, body, expected):
                command = re.search(r"^        run: (.*)$", step, re.MULTILINE)[1]
                if command in expected:
                    commands.append(command)
                    if command in ids and f"        id: {ids[command]}\n" not in step:
                        self.fail(
                            file, f"{job}: {command}: expected the id {ids[command]}"
                        )
                    continue
                name = re.search(
                    r"^        name: make check \((.*)\)$", step, re.MULTILINE
                )
                target, shell = env.get("TARGET", ""), env.get("NIX_SHELL", "")
                # Without a target, the event and SECONDARY decide which shells the check enters.
                whole = env.get("SECONDARY") == "${{ needs.changes.outputs.secondary }}"
                jobs_at_a_time = re.fullmatch(r"[1-4]", env.get("JOBS", ""))
                if (
                    name is None
                    or bool(target) != bool(shell)
                    or bool(target) == whole
                    or not jobs_at_a_time
                ):
                    self.fail(file, f"{job}: malformed check of {env.get('BACKEND')}")
                    continue
                rows.append((name[1], env.get("BACKEND", ""), target, shell))
        self.same(file, "commands of the lanes", sorted(commands), sorted(expected))
        self.check_rows(file, rows, {"C"})
        self.check_c_summary(file, jobs)
        for job, command in [
            (
                "check-c-nix-install",
                "nix develop .#c -c maint/C/test-publish.sh --via nix",
            ),
            ("check-nix-package", "maint/check-compiler-integration.sh --skip-embed"),
        ]:
            if f"      - run: {command}\n" not in jobs.get(job, ""):
                self.fail(file, f"{job}: no {command}")

    def jobs(self, file: str) -> dict[str, str]:
        text = self.text(file).partition("\njobs:\n")[2]
        return dict(
            re.findall(r"^  ([\w-]+):\n((?:    [^\n]*\n|\n)*)", text, re.MULTILINE)
        )

    def check_matrix(self, file: str, job: str) -> None:
        body = self.jobs(file).get(job, "")
        if "    name: make check (${{ matrix.dir }}${{ matrix.suffix }})\n" not in body:
            self.fail(file, f"the job {job} does not have the name of its row")
        rows = []
        for _, name, rest in re.findall(
            r"^( +)- dir: (\w+)\n((?:\1  [^\n]*\n)*)", body, re.MULTILINE
        ):
            row = dict(re.findall(r"^\s+([\w-]+): (.*?)$", rest, re.MULTILINE))
            label = name + row.get("suffix", "").strip("'")
            rows.append((label, name, row.get("target", ""), row.get("nix-shell", "")))
        self.check_rows(file, rows, set())

    def check_release(self) -> None:
        file = ".github/workflows/release.yml"
        self.check_matrix(file, "check")
        tools = self.words(file, "set", r"^ +dir: \[([\w, ]+)\]$", r"[\s,]+")
        self.same(
            file, "set", tools, [t["dir"] for t in self.packages if not t["plain"]]
        )
        plain = self.words(
            file, "set-plain", r'maint/set-version\.sh "\$VERSION" ([A-Z][\w ]*)$'
        )
        self.same(
            file, "set-plain", plain, [t["dir"] for t in self.packages if t["plain"]]
        )
        for target in self.synthesis:
            if not re.search(rf"\btest-{target['id']}\b", self.text(file)):
                self.fail(file, f"no make test-{target['id']}")

    def check_publish(self) -> None:
        file = ".github/workflows/publish.yml"
        jobs = re.findall(r"^  ([\w-]+):$", self.text(file), re.MULTILINE)
        for target in self.packages:
            if target["publish"] not in jobs:
                self.fail(file, f"no job {target['publish']} of {target['id']}")
        # The last job must wait for every registry, directly or through other jobs.
        needs = {
            job: re.split(r"[\s,]+", names.strip())
            for job, names in re.findall(
                r"^  ([\w-]+):\n(?:    [^\n]*\n)*?    needs: \[(.*?)\]",
                self.text(file),
                re.MULTILINE,
            )
        }
        waits: set[str] = set()
        pending = ["release"]
        while pending:
            for job in needs.get(pending.pop(), []):
                if job not in waits:
                    waits.add(job)
                    pending.append(job)
        for target in self.packages:
            if target["publish"] not in waits:
                self.fail(file, f"release does not wait for {target['publish']}")

    def run(self) -> int:
        checks: list[Callable[[], None]] = [
            self.check_registry,
            self.check_directories,
            self.check_lakefile,
            self.check_main,
            self.check_config,
            self.check_makefile,
            self.check_flake,
            self.check_ci_backends,
            self.check_set_version,
            self.check_test_scripts,
            self.check_mcp,
            self.check_document_scripts,
            self.check_ci,
            self.check_release,
            self.check_publish,
        ]
        self.check_keys()
        # The other checks read the keys.
        for check in [] if self.failures else checks:
            check()
        failures = list(dict.fromkeys(self.failures))
        for failure in failures:
            print(f"targets.py: {failure}", file=sys.stderr)
        print(
            f"targets.py: {len(self.hosts)} hosts and {len(self.synthesis)} synthesis targets "
            f"in {len(self.files)} files; {len(failures)} failures"
        )
        return 1 if failures else 0


def selected(directory: str, output: str = "backends") -> str:
    """The condition of ci.yml that selects the checks of a backend."""
    return f"contains(fromJSON(needs.changes.outputs.{output}), '{directory}')"


def json_name(target: dict[str, Any]) -> str:
    return f'"{target["dir"]}"'


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(
        prog="targets.py",
        description=__doc__,
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    commands = parser.add_subparsers(dest="command", required=True)
    check = commands.add_parser("check", help="compare the registrations")
    listing = commands.add_parser("list", help="print one field of each target")
    for command in (check, listing):
        command.add_argument(
            "--dir", type=Path, default=Path(__file__).resolve().parent.parent
        )
    listing.add_argument("--kind", choices=("host", "synthesis"))
    listing.add_argument(
        "--field",
        default="id",
        choices=sorted(COMMON_KEYS.keys() - {"generator_version"}),
    )
    args = parser.parse_args(argv)
    if args.command == "check":
        return Checker(args.dir).run()
    _, targets = load_registry(args.dir / "maint/targets")
    for target in targets:
        if args.kind in (None, target["kind"]):
            value = target[args.field]
            print(" ".join(value) if isinstance(value, list) else value)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
