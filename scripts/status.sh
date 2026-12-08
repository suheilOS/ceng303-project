#!/usr/bin/env bash
# Show status of Student Information System containers, network, and volume.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
ENV_FILE="${PROJECT_ROOT}/.env"

cleanup() {
    local exit_code=$?
    if [[ ${exit_code} -ne 0 ]]; then
        echo "[status.sh] Error encountered (exit code: ${exit_code})." >&2
    fi
}
trap cleanup EXIT

load_env() {
    if [[ ! -f "${ENV_FILE}" ]]; then
        echo "[status.sh] Missing ${ENV_FILE}. Copy .env.example to .env first." >&2
        exit 1
    fi

    set -a
    # shellcheck disable=SC1090
    source "${ENV_FILE}"
    set +a

    : "${POSTGRES_HOST:?POSTGRES_HOST must be set in .env}"
    : "${DOCKER_NETWORK:?DOCKER_NETWORK must be set in .env}"
    : "${POSTGRES_VOLUME:?POSTGRES_VOLUME must be set in .env}"
    : "${APP_CONTAINER:?APP_CONTAINER must be set in .env}"
}

show_containers() {
    echo "=== Containers ==="
    local output
    output="$(docker ps -a \
        --filter "name=^/${APP_CONTAINER}$" \
        --filter "name=^/${POSTGRES_HOST}$" \
        --format "table {{.Names}}\t{{.Image}}\t{{.Status}}\t{{.Networks}}")"
    echo "${output}"
}

show_network() {
    echo "=== Network ==="
    if docker network inspect "${DOCKER_NETWORK}" >/dev/null 2>&1; then
        echo "${DOCKER_NETWORK}: present"
    else
        echo "${DOCKER_NETWORK}: absent"
    fi
}

show_volume() {
    echo "=== Volume ==="
    if docker volume inspect "${POSTGRES_VOLUME}" >/dev/null 2>&1; then
        echo "${POSTGRES_VOLUME}: present"
    else
        echo "${POSTGRES_VOLUME}: absent"
    fi
}

main() {
    load_env
    show_containers
    show_network
    show_volume
}

main "$@"
