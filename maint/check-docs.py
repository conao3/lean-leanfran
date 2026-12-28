#!/usr/bin/env python3
"""Validate documentation structure, absolute links, and Config/Embed parity.

Checks:
1. Every host-language `langs/<Backend>/README.md` has the exact 3 `##` sections
   (`Install`, `First Lean block`, `Next steps`) and uses only `https://` links.
2. Every host-language `docs/<lang>-guide.md` has the exact 9 `##` sections in order.
3. Relative Markdown links in `README.md`, `CONTRIBUTING.md`, `AGENTS.md`, and `docs/*.md`
   point to existing repository paths.
4. `docs/generate-guide.md` documents every `[embed.<lang>]` key declared in
   `Leanfran/Config.lean` and every `projectFile?` declared in `langs/*/Lean*/Embed.lean`.
5. Stale `v0.16.0` and `7 languages` strings do not reappear in docs or plugin metadata.

Usage: python3 maint/check-docs.py [--dir <repo>]
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

EXPECTED_README_SECTIONS = [
    "## Install",
    "## First Lean block",
    "## Next steps",
]
EXPECTED_VERILOG_README_SECTIONS = [
    "## Install",
    "## First Lean module",
    "## Next steps",
]
EXPECTED_SQL_README_SECTIONS = [
    "## Install",
    "## First Lean module",
    "## Next steps",
]
CLI_ONLY_READMES = {
    "Verilog": EXPECTED_VERILOG_README_SECTIONS,
    "SQL": EXPECTED_SQL_README_SECTIONS,
    "Elisp": ["## Install", "## First Lean module", "## Next steps"],
    "DynamoDB": ["## Install", "## First Lean module", "## Next steps"],
}
EXPECTED_GUIDE_SECTIONS = [
    "## Install",
    "## Quick start",
    "## Lean blocks",
    "## Types",
    "## Generated code",
    "## Commands",
    "## Configuration",
    "## Verifying functions",
    "## Limits",
]
NON_HOST_GUIDES = {
    "dynamodb-guide.md",
    "generate-guide.md",
    "sql-guide.md",
    "elisp-guide.md",
    "verilog-guide.md",
    "wasm-guide.md",
}
LANG_TO_DIR = {
    "rust": "Rust",
    "python": "Python",
    "typescript": "TypeScript",
    "clojure": "Clojure",
    "php": "PHP",
    "go": "Go",
    "c": "C",
    "java": "Java",
    "ruby": "Ruby",
    "swift": "Swift",
    "csharp": "CSharp",
    "elixir": "Elixir",
    "kotlin": "Kotlin",
    "dart": "Dart",
    "zig": "Zig",
    "cpp": "Cpp",
}

FENCE_RE = re.compile(r"^\s*(`{3,}|~{3,})")
H2_RE = re.compile(r"^(##\s+\S.*)$")
H3_RE = re.compile(r"^(###\s+\S.*)$")
MD_LINK_RE = re.compile(r"!?\[[^\]]*\]\(([^)\s]+)(?:\s+\"[^\"]*\")?\)")
INLINE_CODE_RE = re.compile(r"`[^`]*`")


def iter_non_fenced_lines(text: str):
    fence_marker: str | None = None
    for lineno, line in enumerate(text.splitlines(), 1):
        m = FENCE_RE.match(line)
        if m:
            tok = m.group(1)
            if fence_marker is None:
                fence_marker = tok[0] * len(tok)
            elif line.lstrip().startswith(fence_marker):
                fence_marker = None
            continue
        if fence_marker is None:
            yield lineno, line


def strip_inline_code(line: str) -> str:
    return INLINE_CODE_RE.sub("", line)


class DocChecker:
    def __init__(self, repo: Path) -> None:
        self.repo = repo.resolve()
        self.failures: list[str] = []
        self.checked_readmes = 0
        self.checked_guides = 0
        self.checked_links = 0

    def fail(self, where: str, message: str) -> None:
        self.failures.append(f"{where}: {message}")

    def parse_config_languages(self) -> dict[str, list[str]]:
        cfg_path = self.repo / "Leanfran" / "Config.lean"
        if not cfg_path.is_file():
            self.fail("Leanfran/Config.lean", "missing file")
            return {}
        text = cfg_path.read_text(encoding="utf-8")
        m = re.search(
            r"def languages : Array Language := #\[(.*?)\]\nwhere",
            text,
            re.DOTALL,
        )
        if not m:
            self.fail(
                "Leanfran/Config.lean", "cannot parse `def languages : Array Language`"
            )
            return {}
        body = m.group(1)
        entries = re.split(r"\n  \{name := ", "\n  " + body.strip())
        result: dict[str, list[str]] = {}
        for entry in entries[1:]:
            m_name = re.match(r'"([a-z0-9-]+)"', entry)
            if not m_name:
                continue
            lang = m_name.group(1)
            m_keys = re.search(r"keys := #\[(.*?)\]", entry, re.DOTALL)
            keys = (
                re.findall(r'\{name := "([a-z0-9-]+)"', m_keys.group(1))
                if m_keys
                else []
            )
            result[lang] = keys
        return result

    def parse_project_files(self) -> dict[str, str | None]:
        found: dict[str, str | None] = {}
        candidates = sorted((self.repo / "langs").glob("*/Lean*/Embed.lean")) + [
            self.repo / "langs" / "C" / "LeanC" / "Embed" / "Backend.lean"
        ]
        for path in candidates:
            if not path.is_file():
                continue
            backend_dir = path.relative_to(self.repo / "langs").parts[0]
            text = path.read_text(encoding="utf-8")
            m_some = re.search(r'projectFile\?\s*:=\s*some\s+"([^"]+)"', text)
            m_none = re.search(r"projectFile\?\s*:=\s*none\b", text)
            if m_some:
                found[backend_dir] = m_some.group(1)
            elif m_none:
                found[backend_dir] = None
        return found

    def check_language_readmes(self, config_langs: dict[str, list[str]]) -> None:
        langs_dir = self.repo / "langs"
        expected_dirs = {
            LANG_TO_DIR[lang] for lang in config_langs if lang in LANG_TO_DIR
        }
        actual_dirs = {
            p.parent.name for p in langs_dir.glob("*/README.md") if p.is_file()
        }
        unexpected = actual_dirs - expected_dirs - set(CLI_ONLY_READMES)
        for d in sorted(unexpected):
            self.fail(f"langs/{d}/README.md", f"unmapped backend directory {d!r}")

        for lang in config_langs:
            dir_name = LANG_TO_DIR.get(lang)
            if not dir_name:
                self.fail("maint/check-docs.py", f"LANG_TO_DIR missing {lang!r}")
                continue
            readme = langs_dir / dir_name / "README.md"
            self._check_single_lang_readme(readme, EXPECTED_README_SECTIONS)

        for dir_name, expected_sections in CLI_ONLY_READMES.items():
            readme = langs_dir / dir_name / "README.md"
            if readme.is_file():
                self._check_single_lang_readme(readme, expected_sections)

    def _check_single_lang_readme(
        self, path: Path, expected_sections: list[str]
    ) -> None:
        rel = str(path.relative_to(self.repo))
        if not path.is_file():
            self.fail(rel, "missing README.md")
            return
        self.checked_readmes += 1
        text = path.read_text(encoding="utf-8")
        sections: list[str] = []
        for lineno, line in iter_non_fenced_lines(text):
            m_h2 = H2_RE.match(line)
            if m_h2:
                sections.append(m_h2.group(1).strip())
            clean = strip_inline_code(line)
            for m_link in MD_LINK_RE.finditer(clean):
                target = m_link.group(1).strip()
                self.checked_links += 1
                if not target.startswith("https://"):
                    self.fail(
                        f"{rel}:{lineno}",
                        f"non-https link {target!r} (language READMEs must use absolute https:// URLs)",
                    )
        if sections != expected_sections:
            self.fail(
                rel,
                f"expected sections {expected_sections}, found {sections}",
            )

    def check_language_guides(self, config_langs: dict[str, list[str]]) -> None:
        docs_dir = self.repo / "docs"
        expected_guides = {f"{lang}-guide.md" for lang in config_langs}
        actual_guides = {p.name for p in docs_dir.glob("*-guide.md") if p.is_file()}
        unknown_guides = actual_guides - expected_guides - NON_HOST_GUIDES
        for g in sorted(unknown_guides):
            self.fail(f"docs/{g}", "unmapped guide file")

        for guide_name in sorted(expected_guides):
            path = docs_dir / guide_name
            rel = str(path.relative_to(self.repo))
            if not path.is_file():
                self.fail(rel, "missing language guide")
                continue
            self.checked_guides += 1
            text = path.read_text(encoding="utf-8")
            sections = [
                m.group(1).strip()
                for _, line in iter_non_fenced_lines(text)
                if (m := H2_RE.match(line))
            ]
            if sections != EXPECTED_GUIDE_SECTIONS:
                self.fail(
                    rel,
                    f"expected 9 guide sections {EXPECTED_GUIDE_SECTIONS}, found {sections}",
                )

    def check_relative_links_in_repo_docs(self) -> None:
        doc_files = [
            self.repo / "README.md",
            self.repo / "CONTRIBUTING.md",
            self.repo / "AGENTS.md",
            *sorted((self.repo / "docs").glob("*.md")),
        ]
        for path in doc_files:
            if not path.is_file():
                continue
            rel = str(path.relative_to(self.repo))
            text = path.read_text(encoding="utf-8")
            for lineno, line in iter_non_fenced_lines(text):
                clean = strip_inline_code(line)
                for m_link in MD_LINK_RE.finditer(clean):
                    raw_target = m_link.group(1).strip()
                    if raw_target.startswith(("http://", "https://", "mailto:", "#")):
                        continue
                    target_path = raw_target.split("#", 1)[0]
                    if not target_path:
                        continue
                    self.checked_links += 1
                    resolved = (path.parent / target_path).resolve()
                    if not resolved.exists():
                        self.fail(
                            f"{rel}:{lineno}",
                            f"broken relative link {raw_target!r}",
                        )

    def check_generate_guide_parity(
        self,
        config_langs: dict[str, list[str]],
        project_files: dict[str, str | None],
    ) -> None:
        gen_path = self.repo / "docs" / "generate-guide.md"
        if not gen_path.is_file():
            self.fail("docs/generate-guide.md", "missing file")
            return
        text = gen_path.read_text(encoding="utf-8")

        if "not the Java methods around them" in text:
            self.fail(
                "docs/generate-guide.md",
                "contains outdated statement claiming Java check does not verify Java methods",
            )

        # Split sections for targeted checks.
        m_the_file = re.search(
            r"^## The file\b(.*?)^## Names and files\b",
            text,
            re.DOTALL | re.MULTILINE,
        )
        if not m_the_file:
            self.fail("docs/generate-guide.md", "cannot locate `## The file` section")
        else:
            the_file_sec = m_the_file.group(1)
            for lang in config_langs:
                if f"`{lang}`" not in the_file_sec:
                    self.fail(
                        "docs/generate-guide.md",
                        f"`[[generate]]` `lang` table in `## The file` omits `{lang}`",
                    )

        m_settings = re.search(
            r"^## Settings of sync, check and status\b(.*?)^### Lake packages\b",
            text,
            re.DOTALL | re.MULTILINE,
        )
        if not m_settings:
            self.fail(
                "docs/generate-guide.md",
                "cannot locate `## Settings of sync, check and status` table",
            )
        else:
            settings_sec = m_settings.group(1)
            table_rows = [
                line
                for line in settings_sec.splitlines()
                if line.strip().startswith("|")
            ]
            for lang, keys in config_langs.items():
                lang_rows = [row for row in table_rows if f"[embed.{lang}]" in row]
                if not lang_rows:
                    self.fail(
                        "docs/generate-guide.md",
                        f"settings table has no rows for `[embed.{lang}]`",
                    )
                    continue
                combined_rows = "\n".join(lang_rows)
                for key in keys:
                    if f"`{key}`" not in combined_rows:
                        self.fail(
                            "docs/generate-guide.md",
                            f"settings table for `[embed.{lang}]` omits key `{key}` (from Leanfran/Config.lean)",
                        )

        m_root = re.search(
            r"^### The project root\b(.*?)(?:^### |\Z)",
            text,
            re.DOTALL | re.MULTILINE,
        )
        if not m_root:
            self.fail(
                "docs/generate-guide.md",
                "cannot locate `### The project root` section",
            )
        else:
            root_sec = m_root.group(1)
            if len(project_files) < len(config_langs):
                self.fail(
                    "maint/check-docs.py",
                    f"found projectFile? in only {len(project_files)} backends (expected {len(config_langs)})",
                )
            for backend_dir, proj_file in sorted(project_files.items()):
                if proj_file is None:
                    continue
                token = proj_file.lstrip("*")
                if f"`{token}`" not in root_sec:
                    self.fail(
                        "docs/generate-guide.md",
                        f"`### The project root` omits `{token}` (declared by langs/{backend_dir} `projectFile?`)",
                    )

    def check_stale_markers(self) -> None:
        scan_paths = [
            self.repo / "README.md",
            self.repo / "CONTRIBUTING.md",
            self.repo / "AGENTS.md",
            *sorted((self.repo / ".claude-plugin").glob("*.json")),
            *sorted((self.repo / "docs").rglob("*.md")),
            *sorted((self.repo / "skills").rglob("*.md")),
            *sorted((self.repo / "langs").glob("*/README.md")),
        ]
        for path in scan_paths:
            if not path.is_file():
                continue
            rel = str(path.relative_to(self.repo))
            text = path.read_text(encoding="utf-8")
            if "v0.16.0" in text or "0.16.0" in text:
                self.fail(rel, "contains stale version reference `0.16.0`")
            if re.search(r"\b7\s+languages\b", text, re.IGNORECASE):
                self.fail(rel, "contains stale `7 languages` wording")

    def run(self) -> int:
        config_langs = self.parse_config_languages()
        project_files = self.parse_project_files()
        if config_langs:
            self.check_language_readmes(config_langs)
            self.check_language_guides(config_langs)
            self.check_generate_guide_parity(config_langs, project_files)
        self.check_relative_links_in_repo_docs()
        self.check_stale_markers()

        for msg in self.failures:
            print(f"check-docs: {msg}", file=sys.stderr)

        print(
            f"check-docs: {self.checked_readmes} language READMEs, "
            f"{self.checked_guides} language guides, "
            f"{len(config_langs)} Config.lean languages, "
            f"{self.checked_links} links; "
            f"{len(self.failures)} failures"
        )
        return 1 if self.failures else 0


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--dir",
        type=Path,
        default=Path(__file__).resolve().parent.parent,
        help="Repository root directory",
    )
    args = parser.parse_args(argv[1:])
    return DocChecker(args.dir).run()


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
