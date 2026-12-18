#!/usr/bin/env bash
# Show status of Student Information System containers, network, and volume.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
source "${SCRIPT_DIR}/common.sh"
setup_trap "status.sh"

main() {
    load_env "status.sh" POSTGRES_HOST DOCKER_NETWORK POSTGRES_VOLUME APP_CONTAINER

    echo "=== Containers ==="
    docker ps -a \
        --filter "name=^/${APP_CONTAINER}$" \
        --filter "name=^/${POSTGRES_HOST}$" \
        --format "table {{.Names}}\t{{.Image}}\t{{.Status}}\t{{.Networks}}"

    echo "=== Network ==="
    if docker network inspect "${DOCKER_NETWORK}" >/dev/null 2>&1; then
        echo "${DOCKER_NETWORK}: present"
    else
        echo "${DOCKER_NETWORK}: absent"
    fi

    echo "=== Volume ==="
    if docker volume inspect "${POSTGRES_VOLUME}" >/dev/null 2>&1; then
        echo "${POSTGRES_VOLUME}: present"
    else
        echo "${POSTGRES_VOLUME}: absent"
    fi
}

main "$@"
