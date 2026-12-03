#!/usr/bin/env bash
# Skeleton script to stop and remove Student Information System containers and network.
set -euo pipefail

cleanup() {
    local exit_code=$?
    if [[ ${exit_code} -ne 0 ]]; then
        echo "[stop.sh] Error encountered (exit code: ${exit_code})." >&2
    fi
}
trap cleanup EXIT

main() {
    echo "[stop.sh] Stopping Student Information System..."

    # TODO(issue #6): Stop and remove application and PostgreSQL containers
    # TODO(issue #6): Remove private Docker network (preserve named volume)

    echo "[stop.sh] Skeleton execution complete."
}

main "$@"
