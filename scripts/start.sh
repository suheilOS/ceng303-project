#!/usr/bin/env bash
# Start the Student Information System (PostgreSQL + C++ CLI).
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
ENV_FILE="${PROJECT_ROOT}/.env"

cleanup() {
    local exit_code=$?
    if [[ ${exit_code} -ne 0 ]]; then
        echo "[start.sh] Error encountered (exit code: ${exit_code})." >&2
    fi
}
trap cleanup EXIT

load_env() {
    if [[ ! -f "${ENV_FILE}" ]]; then
        echo "[start.sh] Missing ${ENV_FILE}. Copy .env.example to .env first." >&2
        exit 1
    fi

    set -a
    # shellcheck disable=SC1090
    source "${ENV_FILE}"
    set +a

    : "${POSTGRES_DB:?POSTGRES_DB must be set in .env}"
    : "${POSTGRES_USER:?POSTGRES_USER must be set in .env}"
    : "${POSTGRES_PASSWORD:?POSTGRES_PASSWORD must be set in .env}"
    : "${POSTGRES_HOST:?POSTGRES_HOST must be set in .env}"
    : "${POSTGRES_PORT:?POSTGRES_PORT must be set in .env}"
    : "${DOCKER_NETWORK:?DOCKER_NETWORK must be set in .env}"
    : "${POSTGRES_VOLUME:?POSTGRES_VOLUME must be set in .env}"
    : "${APP_CONTAINER:?APP_CONTAINER must be set in .env}"
    : "${DOCKER_IMAGE:?DOCKER_IMAGE must be set in .env}"
}

ensure_network() {
    if docker network inspect "${DOCKER_NETWORK}" >/dev/null 2>&1; then
        echo "[start.sh] Network '${DOCKER_NETWORK}' already exists."
    else
        echo "[start.sh] Creating network '${DOCKER_NETWORK}'..."
        docker network create --driver bridge "${DOCKER_NETWORK}" >/dev/null
    fi
}

ensure_volume() {
    if docker volume inspect "${POSTGRES_VOLUME}" >/dev/null 2>&1; then
        echo "[start.sh] Volume '${POSTGRES_VOLUME}' already exists."
    else
        echo "[start.sh] Creating volume '${POSTGRES_VOLUME}'..."
        docker volume create "${POSTGRES_VOLUME}" >/dev/null
    fi
}

start_postgres() {
    if docker ps --filter "name=^/${POSTGRES_HOST}$" --filter "status=running" -q | grep -q .; then
        echo "[start.sh] PostgreSQL container '${POSTGRES_HOST}' is already running."
        return
    fi

    if docker ps -a --filter "name=^/${POSTGRES_HOST}$" -q | grep -q .; then
        echo "[start.sh] Starting existing PostgreSQL container '${POSTGRES_HOST}'..."
        docker start "${POSTGRES_HOST}" >/dev/null
    else
        echo "[start.sh] Launching PostgreSQL container '${POSTGRES_HOST}'..."
        docker run -d \
            --name "${POSTGRES_HOST}" \
            --network "${DOCKER_NETWORK}" \
            -v "${POSTGRES_VOLUME}:/var/lib/postgresql" \
            -e "POSTGRES_DB=${POSTGRES_DB}" \
            -e "POSTGRES_USER=${POSTGRES_USER}" \
            -e "POSTGRES_PASSWORD=${POSTGRES_PASSWORD}" \
            postgres:latest >/dev/null
    fi
}

wait_for_postgres() {
    local max_attempts=30
    local attempt=1

    echo "[start.sh] Waiting for PostgreSQL to be ready..."
    until docker exec "${POSTGRES_HOST}" pg_isready -U "${POSTGRES_USER}" -d "${POSTGRES_DB}" >/dev/null 2>&1; do
        if [[ ${attempt} -ge ${max_attempts} ]]; then
            echo "[start.sh] PostgreSQL did not become ready in time." >&2
            exit 1
        fi
        attempt=$((attempt + 1))
        sleep 1
    done
    echo "[start.sh] PostgreSQL is ready."
}

build_app_image() {
    echo "[start.sh] Building application image '${DOCKER_IMAGE}'..."
    docker build -t "${DOCKER_IMAGE}" "${PROJECT_ROOT}"
}

start_app() {
    if docker ps --filter "name=^/${APP_CONTAINER}$" --filter "status=running" -q | grep -q .; then
        echo "[start.sh] Application container '${APP_CONTAINER}' is already running."
        return
    fi

    if docker ps -a --filter "name=^/${APP_CONTAINER}$" -q | grep -q .; then
        echo "[start.sh] Starting existing application container '${APP_CONTAINER}'..."
        docker start "${APP_CONTAINER}" >/dev/null
    else
        echo "[start.sh] Launching application container '${APP_CONTAINER}'..."
        docker run -d \
            --name "${APP_CONTAINER}" \
            --network "${DOCKER_NETWORK}" \
            --env-file "${ENV_FILE}" \
            "${DOCKER_IMAGE}" >/dev/null
    fi
}

main() {
    load_env
    ensure_network
    ensure_volume
    start_postgres
    wait_for_postgres
    build_app_image
    start_app

    echo "[start.sh] Startup complete."
}

main "$@"
