#!/usr/bin/env bash
set -euo pipefail

DB_CONTAINER="sis-postgres"
APP_CONTAINER="sis-app"

echo "=== Stopping SIS containers ==="

for CONTAINER in "$APP_CONTAINER" "$DB_CONTAINER"; do
    if docker ps --format '{{.Names}}' | grep -wq "$CONTAINER"; then
        docker stop "$CONTAINER" >/dev/null
        echo "[OK] Stopped container: $CONTAINER"
    else
        echo "[SKIP] Container is not running: $CONTAINER"
    fi
done

echo "=== All running SIS containers stopped (data volume preserved) ==="
