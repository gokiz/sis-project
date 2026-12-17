#!/usr/bin/env bash
set -euo pipefail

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
