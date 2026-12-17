#!/usr/bin/env bash
set -euo pipefail

on_exit() {
    local code=$?
    if [[ "$code" -ne 0 ]]; then
        echo "[ERROR] ${0##*/} failed (exit code $code)" >&2
    fi
}
trap on_exit EXIT
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
cd "$PROJECT_ROOT"

if [[ -f ".env" ]]; then
    set -a
    # shellcheck disable=SC1091
    source ".env"
    set +a
fi

DOCKERHUB_USER="${DOCKERHUB_USER:-}"
IMAGE_NAME="sis-project-app"
TAG="${1:-v1.0}"

if [[ -z "$DOCKERHUB_USER" ]]; then
    echo "[ERROR] DOCKERHUB_USER is not set. Export DOCKERHUB_USER or define it in .env." >&2
    exit 1
fi

FULL_IMAGE_TAGGED="${DOCKERHUB_USER}/${IMAGE_NAME}:${TAG}"
FULL_IMAGE_LATEST="${DOCKERHUB_USER}/${IMAGE_NAME}:latest"

echo "=== [1/3] Building Docker image ($FULL_IMAGE_TAGGED) ==="
docker build -t "$FULL_IMAGE_TAGGED" -t "$FULL_IMAGE_LATEST" .

echo "=== [2/3] Pushing tagged image ($FULL_IMAGE_TAGGED) ==="
docker push "$FULL_IMAGE_TAGGED"

echo "=== [3/3] Pushing latest image ($FULL_IMAGE_LATEST) ==="
docker push "$FULL_IMAGE_LATEST"

echo "[OK] Successfully published $FULL_IMAGE_TAGGED and $FULL_IMAGE_LATEST to Docker Hub."
