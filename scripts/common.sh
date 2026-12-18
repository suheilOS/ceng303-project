#!/usr/bin/env bash
# Shared error trap and .env loader for orchestration scripts.

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
ENV_FILE="${PROJECT_ROOT}/.env"
CALLER_NAME="script"

on_exit() {
    local rc=$?
    if [[ ${rc} -ne 0 ]]; then
        echo "[${CALLER_NAME}] Error encountered (exit code: ${rc})." >&2
    fi
}

setup_trap() {
    CALLER_NAME="$1"
    trap on_exit EXIT
}

load_env() {
    local caller="$1"
    shift

    if [[ ! -f "${ENV_FILE}" ]]; then
        echo "[${caller}] Missing ${ENV_FILE}. Copy .env.example to .env first." >&2
        exit 1
    fi

    set -a
    # shellcheck disable=SC1090
    source "${ENV_FILE}"
    set +a

    local var
    for var in "$@"; do
        if [[ -z "${!var:-}" ]]; then
            echo "[${caller}] ${var} must be set in .env" >&2
            exit 1
        fi
    done
}
