#!/usr/bin/env bash
# Remove all containers, the private network, and the PostgreSQL data volume.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
source "${SCRIPT_DIR}/common.sh"
setup_trap "reset.sh"

remove_volume() {
    if docker volume inspect "${POSTGRES_VOLUME}" >/dev/null 2>&1; then
        echo "[reset.sh] Removing volume '${POSTGRES_VOLUME}'..."
        docker volume rm "${POSTGRES_VOLUME}" >/dev/null
    else
        echo "[reset.sh] Volume '${POSTGRES_VOLUME}' does not exist."
    fi
}

main() {
    load_env "reset.sh" POSTGRES_HOST DOCKER_NETWORK POSTGRES_VOLUME APP_CONTAINER
    "${SCRIPT_DIR}/stop.sh"
    remove_volume
    echo "[reset.sh] Full reset complete."
}

main "$@"
