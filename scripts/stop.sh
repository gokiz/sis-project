#!/usr/bin/env bash
set -euo pipefail

on_exit() {
    local code=$?
    if [[ "$code" -ne 0 ]]; then
        echo "[ERROR] ${0##*/} failed (exit code $code)" >&2
    fi
}
trap on_exit EXIT

DB_CONTAINER="sis-postgres"
APP_CONTAINER="sis-app"

echo "=== Stopping SIS containers ==="

for CONTAINER in "$APP_CONTAINER" "$DB_CONTAINER"; do
    if docker ps -a --format '{{.Names}}' | grep -wq "$CONTAINER"; then
        docker stop "$CONTAINER" >/dev/null
        docker rm "$CONTAINER" >/dev/null
        echo "[OK] Stopped container: $CONTAINER" 
    else
        echo "[SKIP] Container is not running: $CONTAINER"
    fi
done
if docker network inspect sis-net >/dev/null 2>&1; then
    docker network rm sis-net >/dev/null
    echo "[OK] Removed network: sis-net"
fi

echo "=== All running SIS containers stopped (data volume preserved) ==="
