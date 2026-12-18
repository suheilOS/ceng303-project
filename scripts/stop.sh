#!/usr/bin/env bash
# Stop and remove Student Information System containers and network (preserving volume).
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
source "${SCRIPT_DIR}/common.sh"
setup_trap "stop.sh"

remove_container() {
    local name="$1"
    if docker ps -a --filter "name=^/${name}$" -q | grep -q .; then
        echo "[stop.sh] Removing container '${name}'..."
        docker rm -f "${name}" >/dev/null
    else
        echo "[stop.sh] Container '${name}' does not exist."
    fi
}

remove_network() {
    if docker network inspect "${DOCKER_NETWORK}" >/dev/null 2>&1; then
        echo "[stop.sh] Removing network '${DOCKER_NETWORK}'..."
        docker network rm "${DOCKER_NETWORK}" >/dev/null
    else
        echo "[stop.sh] Network '${DOCKER_NETWORK}' does not exist."
    fi
}

main() {
    load_env "stop.sh" POSTGRES_HOST DOCKER_NETWORK APP_CONTAINER
    remove_container "${APP_CONTAINER}"
    remove_container "${POSTGRES_HOST}"
    remove_network
    echo "[stop.sh] Shutdown complete (volume preserved)."
}

main "$@"
