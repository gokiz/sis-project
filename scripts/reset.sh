#!/usr/bin/env bash
set -euo pipefail

on_exit() {
    local code=$?
    if [[ "$code" -ne 0 ]]; then
        echo "[ERROR] ${0##*/} failed (exit code $code)" >&2
    fi
}
trap on_exit EXIT
NETWORK_NAME="sis-net"
VOLUME_NAME="sis-pgdata"
DB_CONTAINER="sis-postgres"
APP_CONTAINER="sis-app"

FORCE="false"
if [[ "${1:-}" == "-y" || "${1:-}" == "--yes" ]]; then
	FORCE="true"
fi

if [[ "$FORCE" != "true" ]]; then
	read -r -p "This will permanently delete all containers, volumes ($VOLUME_NAME), and networks ($NETWORK_NAME). Continue? [y/N]: " CONFIRM
    if [[ ! "$CONFIRM" =~ ^[Yy]$ ]]; then
        echo "[ABORT] Reset cancelled by user."
        exit 0
    fi
fi

echo "=== Resetting SIS Docker environment ==="
for CONTAINER in "$APP_CONTAINER" "$DB_CONTAINER"; do
    if docker ps -a --format '{{.Names}}' | grep -wq "$CONTAINER"; then
        docker rm -f "$CONTAINER" >/dev/null
        echo "[OK] Removed container: $CONTAINER"
    else
        echo "[SKIP] Container not found: $CONTAINER"
    fi
done

if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
    docker volume rm "$VOLUME_NAME" >/dev/null
    echo "[OK] Removed volume: $VOLUME_NAME"
else
    echo "[SKIP] Volume not found: $VOLUME_NAME"
fi

if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    docker network rm "$NETWORK_NAME" >/dev/null
    echo "[OK] Removed network: $NETWORK_NAME"
else
    echo "[SKIP] Network not found: $NETWORK_NAME"
fi

echo "=== Environment reset complete ==="
