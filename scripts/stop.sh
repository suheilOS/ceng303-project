#!/usr/bin/env bash
# Stop and remove Student Information System containers and network (preserving volume).
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
ENV_FILE="${PROJECT_ROOT}/.env"

cleanup() {
    local exit_code=$?
    if [[ ${exit_code} -ne 0 ]]; then
        echo "[stop.sh] Error encountered (exit code: ${exit_code})." >&2
    fi
}
trap cleanup EXIT

load_env() {
    if [[ ! -f "${ENV_FILE}" ]]; then
        echo "[stop.sh] Missing ${ENV_FILE}. Copy .env.example to .env first." >&2
        exit 1
    fi

    set -a
    # shellcheck disable=SC1090
    source "${ENV_FILE}"
    set +a

    : "${POSTGRES_HOST:?POSTGRES_HOST must be set in .env}"
    : "${DOCKER_NETWORK:?DOCKER_NETWORK must be set in .env}"
    : "${APP_CONTAINER:?APP_CONTAINER must be set in .env}"
}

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
    load_env
    remove_container "${APP_CONTAINER}"
    remove_container "${POSTGRES_HOST}"
    remove_network

    echo "[stop.sh] Shutdown complete (volume preserved)."
}

main "$@"
