#!/usr/bin/env bash
# Build and push the C++ application Docker image to Docker Hub.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
source "${SCRIPT_DIR}/common.sh"
setup_trap "push.sh"

main() {
    load_env "push.sh" DOCKER_IMAGE

    local repo="${DOCKER_IMAGE%:*}"
    local version_tag="${1:-v1.0}"

    echo "[push.sh] Building '${DOCKER_IMAGE}'..."
    docker build -t "${DOCKER_IMAGE}" -t "${repo}:${version_tag}" "${PROJECT_ROOT}"

    echo "[push.sh] Pushing '${DOCKER_IMAGE}' and '${repo}:${version_tag}'..."
    docker push "${DOCKER_IMAGE}"
    docker push "${repo}:${version_tag}"

    echo "[push.sh] Push complete."
}

main "$@"
