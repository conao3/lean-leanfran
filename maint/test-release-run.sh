#!/usr/bin/env bash
# Test maint/check-release-run.sh with a gh that prints fixed runs and jobs.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cat >"$work/gh" <<'GH'
#!/usr/bin/env bash
case $2 in
    */release.yml/runs*) printf '12\n11\n' ;;
    */runs/12/jobs*) printf 'make check (Go)\n' ;;
    */runs/11/jobs*) printf 'make check (Go)\nChecks passed (v1.2.3)\n' ;;
    *) exit 1 ;;
esac
GH
chmod +x "$work/gh"
export PATH="$work:$PATH"
bash "$root/maint/check-release-run.sh" o/r v1.2.3 >/dev/null
for tag in v1.2.4 v1.2; do
    if bash "$root/maint/check-release-run.sh" o/r "$tag" 2>/dev/null; then
        echo "test-release-run.sh: $tag has no passed run" >&2
        exit 1
    fi
done
grep -Fq 'name: Checks passed (v${{ needs.version.outputs.version }})' "$root/.github/workflows/release.yml"
echo 'test-release-run.sh: passed'
