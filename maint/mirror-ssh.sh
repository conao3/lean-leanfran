#!/usr/bin/env bash
# Run a command that pushes to a mirror on GitHub over SSH: mirror-ssh.sh <variable> <command...>
# The environment variable holds the private deploy key. The command gets GIT_SSH_COMMAND, which uses only that key and
# the pinned host key of github.com, and does not get the variable. The key file is removed when the command ends.
set -euo pipefail

if [[ $# -lt 2 || ! $1 =~ ^[A-Z][A-Z0-9_]*$ ]]; then
    echo 'usage: maint/mirror-ssh.sh <variable> <command...>' >&2
    exit 2
fi
variable=$1
shift
if [[ -z ${!variable:-} ]]; then
    echo "mirror-ssh.sh: $variable is required" >&2
    exit 1
fi

ssh_dir=$(mktemp -d "${RUNNER_TEMP:-${TMPDIR:-/tmp}}/mirror-ssh.XXXXXXXX")
trap 'rm -rf -- "$ssh_dir"' EXIT
trap 'exit 130' INT
trap 'exit 143' TERM
(umask 077; printf '%s\n' "${!variable}" > "$ssh_dir/deploy-key")
unset "$variable"
ssh-keygen -y -P '' -f "$ssh_dir/deploy-key" > /dev/null
cat > "$ssh_dir/known_hosts" <<'KEY'
github.com ssh-ed25519 AAAAC3NzaC1lZDI1NTE5AAAAIOMqqnkVzrm0SdG6UOoqKLsabgH5C9okWi0dh2l9GKJl
KEY
export GIT_SSH_COMMAND="ssh -F /dev/null -i \"$ssh_dir/deploy-key\" -o BatchMode=yes -o IdentitiesOnly=yes -o StrictHostKeyChecking=yes -o GlobalKnownHostsFile=/dev/null -o UserKnownHostsFile=\"$ssh_dir/known_hosts\" -o HostKeyAlgorithms=ssh-ed25519"
"$@"
