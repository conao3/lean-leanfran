#!/usr/bin/env python3
"""Validate Agent Skills and Claude Code plugin metadata against the leanfran binary.

Usage: python3 maint/check-skills.py <path to leanfran>
"""

from __future__ import annotations

import json
import os
import re
import shlex
import subprocess
import sys
import tempfile
import tomllib
from pathlib import Path

LANGUAGES = (
    "rust",
    "python",
    "typescript",
    "clojure",
    "php",
    "go",
    "c",
    "java",
    "ruby",
    "swift",
    "csharp",
    "elixir",
    "kotlin",
    "dart",
    "zig",
    "cpp",
)
CLI_ONLY_LANGUAGES = (
    "wasm",
    "verilog",
    "sql",
    "dynamodb",
    "elisp",
)
ALL_CLI_LANGUAGES = LANGUAGES + CLI_ONLY_LANGUAGES
WRAPPER_PREFIXES = ("uv run", "pnpm exec", "npx -y", "npx")
WRAPPER_COMMANDS = {"doctor", "setup", "mcp"}

FENCE_RE = re.compile(r"^\s*```(\S*)\s*$")
LINK_RE = re.compile(r"\[[^\]]+\]\(([^)#]+?)(?:#[^)]+)?\)")
INLINE_CODE_RE = re.compile(r"`([^`\n]+)`")
TOML_ERROR_RE = re.compile(r"leanfran\.toml:\d+:\d+:\s*error:")
LEAN_VERSION_RE = re.compile(r"\bLean\s+(\d+\.\d+\.\d+)\b")


def parse_help_commands(text: str) -> set[str]:
    commands: set[str] = set()
    in_commands = False
    for line in text.splitlines():
        if line.strip() == "commands:":
            in_commands = True
            continue
        if in_commands:
            if not line.strip():
                break
            m = re.match(r"^  ([a-z][a-z0-9-]*(?: [a-z][a-z0-9-]*)?)\s*$", line)
            if m:
                commands.add(m.group(1))
    return commands


def parse_help_options(text: str) -> dict[str, set[str] | None]:
    """Map each long flag (e.g. '--output') to allowed enum values or None."""
    options: dict[str, set[str] | None] = {}
    in_options = False
    for line in text.splitlines():
        if line.strip() == "options:":
            in_options = True
            continue
        if in_options:
            if not line.strip():
                break
            m = re.match(r"^  (--[a-z][a-z0-9-]*)(.*)$", line)
            if not m:
                continue
            flag, rest = m.group(1), m.group(2).strip()
            # Drop trailing '(default: ...)' or alias ', -h'
            rest = re.sub(r"\(default:[^)]*\)", "", rest).strip()
            if rest.startswith(","):
                options[flag] = None
                continue
            if not rest or rest.startswith("<"):
                options[flag] = None
                continue
            first_token = rest.split()[0]
            if "|" in first_token:
                options[flag] = set(first_token.split("|"))
            elif re.fullmatch(r"[a-z][a-z0-9-]*", first_token):
                options[flag] = {first_token}
            else:
                options[flag] = None
    return options


class HelpCache:
    def __init__(self, binary: Path) -> None:
        self.binary = str(binary)
        self._top_commands: set[str] | None = None
        self._lang_commands: dict[str, set[str]] = {}
        self._options: dict[
            tuple[str | None, tuple[str, ...]], dict[str, set[str] | None]
        ] = {}

    def _run(self, *args: str) -> str:
        res = subprocess.run(
            [self.binary, *args], capture_output=True, text=True, check=False
        )
        if res.returncode != 0:
            raise RuntimeError(
                f"{self.binary} {' '.join(args)} exited {res.returncode}: {res.stderr.strip()}"
            )
        return res.stdout

    def top_help_text(self) -> str:
        return self._run("--help")

    def top_commands(self) -> set[str]:
        if self._top_commands is None:
            self._top_commands = parse_help_commands(self.top_help_text())
        return self._top_commands

    def lang_commands(self, lang: str) -> set[str]:
        if lang not in self._lang_commands:
            self._lang_commands[lang] = parse_help_commands(
                self._run("--lang", lang, "--help")
            )
        return self._lang_commands[lang]

    def options(
        self, lang: str | None, cmd: tuple[str, ...]
    ) -> dict[str, set[str] | None]:
        key = (lang, cmd)
        if key not in self._options:
            args = (["--lang", lang] if lang else []) + list(cmd) + ["--help"]
            self._options[key] = parse_help_options(self._run(*args))
        return self._options[key]


def iter_fences(lines: list[str]):
    i = 0
    while i < len(lines):
        m = FENCE_RE.match(lines[i])
        if not m:
            i += 1
            continue
        start = i
        info = m.group(1)
        j = i + 1
        while j < len(lines) and not re.match(r"^\s*```\s*$", lines[j]):
            j += 1
        yield start, info, lines[start + 1 : j]
        i = j + 1


class Checker:
    def __init__(self, binary: Path, repo: Path) -> None:
        self.binary = binary.resolve()
        self.repo = repo.resolve()
        self.help = HelpCache(self.binary)
        self.failures: list[str] = []
        self.counts = {
            "files": 0,
            "toml_blocks": 0,
            "command_refs": 0,
            "links": 0,
        }

    def fail(self, where: str, message: str) -> None:
        self.failures.append(f"{where}: {message}")

    def read_core_version(self) -> str:
        path = self.repo / "Leanfran" / "Version.lean"
        text = path.read_text(encoding="utf-8")
        m = re.search(r'^def version : String := "([^"]+)"$', text, re.MULTILINE)
        if not m:
            raise RuntimeError(f"cannot read version from {path}")
        return m.group(1)

    def read_lean_version(self) -> str:
        path = self.repo / "lean-toolchain"
        text = path.read_text(encoding="utf-8").strip()
        m = re.search(r":v?(\d+\.\d+\.\d+)$", text)
        if not m:
            raise RuntimeError(f"cannot read Lean version from {path}: {text!r}")
        return m.group(1)

    def check_plugin_manifests(self, core_version: str) -> None:
        plugin_dir = self.repo / ".claude-plugin"
        plugin_path = plugin_dir / "plugin.json"
        marketplace_path = plugin_dir / "marketplace.json"

        for path in (plugin_path, marketplace_path):
            if not path.is_file():
                self.fail(str(path.relative_to(self.repo)), "missing manifest file")
                continue
            raw_text = path.read_text(encoding="utf-8")
            rel_path = str(path.relative_to(self.repo))
            data = json.loads(raw_text)
            actual = data.get("version")
            if actual != core_version:
                self.fail(
                    rel_path,
                    f"version {actual!r} does not match Leanfran/Version.lean ({core_version!r})",
                )
            for count_match in re.finditer(
                r"\b(\d+)\s+languages\b", raw_text, re.IGNORECASE
            ):
                mentioned_count = int(count_match.group(1))
                if mentioned_count != len(LANGUAGES):
                    self.fail(
                        rel_path,
                        f"stale language count '{count_match.group(0)}' (expected {len(LANGUAGES)} languages or count-neutral wording)",
                    )
            if "Rust, Python, TypeScript, Clojure, PHP, Go, and C code" in raw_text:
                self.fail(
                    rel_path,
                    "stale 7-language description list in plugin manifest",
                )

        if plugin_path.is_file():
            plugin_data = json.loads(plugin_path.read_text(encoding="utf-8"))
            listed = set()
            for entry in plugin_data.get("skills", []):
                skill_dir = (self.repo / entry).resolve()
                if not (skill_dir / "SKILL.md").is_file():
                    self.fail(
                        ".claude-plugin/plugin.json",
                        f"skill entry {entry!r} has no SKILL.md",
                    )
                else:
                    listed.add(skill_dir)
            actual_dirs = {
                p.parent.resolve() for p in (self.repo / "skills").glob("*/SKILL.md")
            }
            for missing in sorted(actual_dirs - listed):
                rel = missing.relative_to(self.repo)
                self.fail(
                    ".claude-plugin/plugin.json",
                    f"skill directory {rel} is not listed in skills[]",
                )

    def check_language_sync(self) -> None:
        # 1. Verify ALL_CLI_LANGUAGES against `leanfran --help` synopsis (includes `wasm`).
        help_text = self.help.top_help_text()
        m_cli = re.search(r"leanfran\s+--lang\s+<([^>]+)>", help_text)
        if not m_cli:
            self.fail(
                "Main.lean", "cannot parse --lang <...> synopsis from `leanfran --help`"
            )
        else:
            binary_cli_langs = tuple(m_cli.group(1).split("|"))
            if set(binary_cli_langs) != set(ALL_CLI_LANGUAGES):
                self.fail(
                    "maint/check-skills.py",
                    f"ALL_CLI_LANGUAGES {sorted(ALL_CLI_LANGUAGES)} != binary --lang list {sorted(binary_cli_langs)}",
                )
            if "wasm" not in binary_cli_langs:
                self.fail(
                    "Main.lean", "'wasm' missing from `leanfran --help` --lang synopsis"
                )

        # 2. Verify LANGUAGES against `Leanfran/Config.lean` `def languages : Array Language`.
        config_path = self.repo / "Leanfran" / "Config.lean"
        config_text = config_path.read_text(encoding="utf-8")
        m_cfg = re.search(
            r"def languages : Array Language := #\[(.*?)\]\nwhere",
            config_text,
            re.DOTALL,
        )
        if not m_cfg:
            self.fail(
                "Leanfran/Config.lean", "cannot parse `def languages : Array Language`"
            )
        else:
            config_langs = tuple(
                re.findall(r'^  \{name := "([a-z0-9-]+)"', m_cfg.group(1), re.MULTILINE)
            )
            if config_langs != LANGUAGES:
                self.fail(
                    "maint/check-skills.py",
                    f"LANGUAGES {LANGUAGES} != Leanfran/Config.lean {config_langs}",
                )

        # 3. Verify `langs/TypeScript/src/mcp.ts` language set & test runners match LANGUAGES.
        mcp_path = self.repo / "langs" / "TypeScript" / "src" / "mcp.ts"
        if not mcp_path.is_file():
            self.fail("langs/TypeScript/src/mcp.ts", "missing MCP server source file")
            return
        mcp_text = mcp_path.read_text(encoding="utf-8")
        m_mcp = re.search(
            r"(?:SUPPORTED_LANGS|VALID_LANGS)[^=\n]*=\s*(?:new Set\(\s*)?\[(.*?)\]",
            mcp_text,
            re.DOTALL,
        )
        if not m_mcp:
            self.fail(
                "langs/TypeScript/src/mcp.ts",
                "cannot parse SUPPORTED_LANGS / VALID_LANGS",
            )
        else:
            mcp_langs = tuple(re.findall(r'"([a-z0-9-]+)"', m_mcp.group(1)))
            if mcp_langs != LANGUAGES:
                self.fail(
                    "langs/TypeScript/src/mcp.ts",
                    f"MCP languages {mcp_langs} != Leanfran/Config.lean {LANGUAGES}",
                )
        runner_block = re.search(
            r"function testRunnerForLang\b.*?\n\}",
            mcp_text,
            re.DOTALL,
        )
        if not runner_block:
            self.fail("langs/TypeScript/src/mcp.ts", "cannot locate testRunnerForLang")
        else:
            runner_cases = set(
                re.findall(r'case\s+"([a-z0-9-]+)":', runner_block.group(0))
            )
            if runner_cases != set(LANGUAGES):
                self.fail(
                    "langs/TypeScript/src/mcp.ts",
                    f"testRunnerForLang cases {sorted(runner_cases)} != {sorted(LANGUAGES)}",
                )

    def check_frontmatter(self, path: Path, lines: list[str]) -> None:
        rel = str(path.relative_to(self.repo))
        if not lines or lines[0].strip() != "---":
            self.fail(rel, "missing YAML frontmatter")
            return
        try:
            end = lines.index("---", 1)
        except ValueError:
            self.fail(rel, "unterminated YAML frontmatter")
            return
        fields: dict[str, str] = {}
        for line in lines[1:end]:
            if ":" in line:
                k, v = line.split(":", 1)
                fields[k.strip()] = v.strip()
        expected_name = path.parent.name
        if fields.get("name") != expected_name:
            self.fail(
                rel,
                f"frontmatter name {fields.get('name')!r} != directory name {expected_name!r}",
            )
        if not fields.get("description"):
            self.fail(rel, "frontmatter missing description")

    def check_toml_block(self, where: str, body: list[str]) -> None:
        self.counts["toml_blocks"] += 1
        text = "\n".join(body) + "\n"
        try:
            data = tomllib.loads(text)
        except tomllib.TOMLDecodeError as exc:
            self.fail(where, f"invalid TOML: {exc}")
            return

        # Examples for other tools share TOML syntax but have their own schemas.
        if body and body[0].strip() in {"# leankeel.toml", "# lakefile.toml"}:
            return

        with tempfile.TemporaryDirectory(prefix="leanfran-skill-") as tmpdir:
            toml_path = Path(tmpdir) / "leanfran.toml"
            toml_path.write_text(text, encoding="utf-8")

            # Always validate top-level leanfran.toml schema via `leanfran status`.
            status_res = subprocess.run(
                [str(self.binary), "status", "--dir", tmpdir],
                capture_output=True,
                text=True,
                check=False,
            )
            combined = status_res.stdout + "\n" + status_res.stderr
            for line in combined.splitlines():
                if TOML_ERROR_RE.search(line):
                    self.fail(
                        where, f"leanfran status rejected leanfran.toml: {line.strip()}"
                    )

            # Validate [[generate]] tables via `leanfran generate`.
            if "generate" in data:
                gen_res = subprocess.run(
                    [str(self.binary), "generate", "--dir", tmpdir],
                    capture_output=True,
                    text=True,
                    check=False,
                )
                gen_combined = gen_res.stdout + "\n" + gen_res.stderr
                for line in gen_combined.splitlines():
                    if TOML_ERROR_RE.search(line):
                        self.fail(
                            where,
                            f"leanfran generate rejected leanfran.toml: {line.strip()}",
                        )

    def _expand_command_variants(self, snippet: str) -> list[list[str]]:
        """Parse a leanfran command reference, expanding 'a | b | c' subcommand lists."""
        stripped = snippet.strip()
        if stripped.startswith("$ "):
            stripped = stripped[2:].strip()

        # Wrapper commands (e.g. `uv run leanfran doctor`, `pnpm exec leanfran doctor`)
        for prefix in WRAPPER_PREFIXES:
            if stripped.startswith(prefix + " leanfran "):
                rest = stripped[len(prefix) + 1 :]
                tokens = shlex.split(rest)
                if len(tokens) >= 2 and tokens[1] in WRAPPER_COMMANDS:
                    return []
                stripped = rest
                break

        if not (stripped == "leanfran" or stripped.startswith("leanfran ")):
            return []

        # Handle shorthand like `leanfran sync | check | status`
        if " | " in stripped:
            m = re.match(
                r"^(leanfran(?:\s+--lang\s+\S+)?)\s+([a-z0-9-]+(?:\s+\|\s+[a-z0-9-]+)+)(.*)$",
                stripped,
            )
            if m:
                head, alts, tail = m.group(1), m.group(2), m.group(3)
                variants: list[list[str]] = []
                for alt in alts.split(" | "):
                    variants.append(shlex.split(f"{head} {alt.strip()} {tail}"))
                return variants

        try:
            return [shlex.split(stripped)]
        except ValueError:
            return []

    def check_command_ref(self, where: str, snippet: str) -> None:
        variants = self._expand_command_variants(snippet)
        for tokens in variants:
            if len(tokens) < 2:
                continue
            self.counts["command_refs"] += 1
            self._validate_tokens(where, snippet, tokens)

    def _validate_tokens(self, where: str, snippet: str, tokens: list[str]) -> None:
        args = tokens[1:]
        if args == ["--version"] or args == ["--help"] or args == ["-h"]:
            return

        lang_values: list[str | None] = [None]
        filtered: list[str] = []
        i = 0
        while i < len(args):
            if args[i] == "--lang":
                if i + 1 >= len(args):
                    self.fail(where, f"missing value after --lang in `{snippet}`")
                    return
                val = args[i + 1]
                if val.startswith("<") and val.endswith(">"):
                    lang_values = list(LANGUAGES)
                elif val in ALL_CLI_LANGUAGES:
                    lang_values = [val]
                else:
                    self.fail(where, f"unknown language {val!r} in `{snippet}`")
                    return
                i += 2
            else:
                filtered.append(args[i])
                i += 1

        if not filtered:
            return
        if filtered in (["--version"], ["--generator-version"], ["--help"], ["-h"]):
            return

        for lang in lang_values:
            valid_cmds = (
                self.help.lang_commands(lang) if lang else self.help.top_commands()
            )
            cmd_tuple: tuple[str, ...] | None = None
            rest_idx = 0
            if len(filtered) >= 2 and f"{filtered[0]} {filtered[1]}" in valid_cmds:
                cmd_tuple = (filtered[0], filtered[1])
                rest_idx = 2
            elif filtered[0] in valid_cmds:
                cmd_tuple = (filtered[0],)
                rest_idx = 1
            else:
                scope = f"--lang {lang}" if lang else "top-level"
                self.fail(
                    where,
                    f"unknown {scope} command {filtered[0]!r} in `{snippet}` "
                    f"(valid: {', '.join(sorted(valid_cmds))})",
                )
                return

            opts = self.help.options(lang, cmd_tuple)
            j = rest_idx
            while j < len(filtered):
                tok = filtered[j]
                if tok.startswith("--"):
                    if tok not in opts:
                        self.fail(
                            where,
                            f"unknown flag {tok!r} for `{' '.join(cmd_tuple)}` in `{snippet}`",
                        )
                        return
                    allowed = opts[tok]
                    if allowed is not None:
                        if j + 1 >= len(filtered):
                            self.fail(
                                where, f"missing value for {tok!r} in `{snippet}`"
                            )
                            return
                        val = filtered[j + 1]
                        if (
                            not (val.startswith("<") and val.endswith(">"))
                            and val not in allowed
                        ):
                            self.fail(
                                where,
                                f"invalid value {val!r} for {tok!r} in `{snippet}` "
                                f"(allowed: {', '.join(sorted(allowed))})",
                            )
                            return
                        j += 2
                        continue
                j += 1

    def check_file(self, path: Path, lean_version: str) -> None:
        self.counts["files"] += 1
        rel = str(path.relative_to(self.repo))
        lines = path.read_text(encoding="utf-8").splitlines()

        if path.name == "SKILL.md":
            self.check_frontmatter(path, lines)

        in_fence: set[int] = set()
        for start, info, body in iter_fences(lines):
            in_fence.update(range(start, start + len(body) + 2))
            where = f"{rel}:{start + 1}"
            if info == "toml":
                self.check_toml_block(where, body)
            elif info in ("sh", "bash", "console", "shell"):
                for offset, line in enumerate(body, start + 2):
                    self.check_command_ref(f"{rel}:{offset}", line)

        for lineno, line in enumerate(lines, 1):
            if lineno - 1 in in_fence:
                continue
            where = f"{rel}:{lineno}"

            for m in LINK_RE.finditer(line):
                target = m.group(1).strip()
                if target.startswith(("http://", "https://", "mailto:")):
                    continue
                self.counts["links"] += 1
                resolved = (path.parent / target).resolve()
                if not resolved.exists():
                    self.fail(where, f"broken relative link {target!r}")

            for m in LEAN_VERSION_RE.finditer(line):
                mentioned = m.group(1)
                if mentioned != lean_version:
                    self.fail(
                        where,
                        f"Lean version {mentioned} does not match lean-toolchain ({lean_version})",
                    )

            for span in INLINE_CODE_RE.findall(line):
                self.check_command_ref(where, span)

    def run(self) -> int:
        core_version = self.read_core_version()
        lean_version = self.read_lean_version()
        self.check_plugin_manifests(core_version)
        self.check_language_sync()

        skills_dir = self.repo / "skills"
        md_files = sorted(skills_dir.rglob("*.md"))
        for md in md_files:
            self.check_file(md, lean_version)

        if self.counts["files"] == 0:
            self.fail("skills/", "no Markdown files found")
        if self.counts["toml_blocks"] == 0:
            self.fail("skills/", "no toml blocks found")
        if self.counts["command_refs"] == 0:
            self.fail("skills/", "no leanfran command references found")

        for msg in self.failures:
            print(msg, file=sys.stderr)

        c = self.counts
        print(
            f"check-skills: {c['files']} files, {c['toml_blocks']} toml blocks, "
            f"{c['command_refs']} command refs, {c['links']} links; "
            f"{len(self.failures)} failures"
        )
        return 1 if self.failures else 0


def main(argv: list[str]) -> int:
    if len(argv) != 2:
        print(
            "usage: python3 maint/check-skills.py <path to leanfran>", file=sys.stderr
        )
        return 2
    binary = Path(argv[1])
    if not binary.is_file() or not os.access(binary, os.X_OK):
        print(f"check-skills: not an executable: {binary}", file=sys.stderr)
        return 2
    repo = Path(__file__).resolve().parent.parent
    return Checker(binary, repo).run()


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
