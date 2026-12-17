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
elif [[ -f ".env.example" ]]; then
    set -a
    # shellcheck disable=SC1091
    source ".env.example"
    set +a
fi

NETWORK_NAME="sis-net"
VOLUME_NAME="sis-pgdata"
DB_CONTAINER="sis-postgres"
APP_CONTAINER="sis-app"
POSTGRES_DB="${POSTGRES_DB:-sis_db}"
POSTGRES_USER="${POSTGRES_USER:-sis_user}"


echo "      SIS Infrastructure Status Report      "
echo "------------------------------------------"

echo "--- Containers ---"
for CONTAINER in "$DB_CONTAINER" "$APP_CONTAINER"; do
    if docker ps -a --format '{{.Names}}' | grep -wq "$CONTAINER"; then
        STATUS=$(docker inspect --format '{{.State.Status}}' "$CONTAINER")
        echo "  $CONTAINER : $STATUS"
    else
        echo "  $CONTAINER : not created"
    fi
done

echo "--- Network ---"
if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    echo "  $NETWORK_NAME : active"
else
    echo "  $NETWORK_NAME : not found"
fi

echo "--- Volume ---"
if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
    echo "  $VOLUME_NAME : active"
else
    echo "  $VOLUME_NAME : not found"
fi

echo "--- Database Health ---"
if docker ps --format '{{.Names}}' | grep -wq "$DB_CONTAINER"; then
    if docker exec "$DB_CONTAINER" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        echo "  PostgreSQL ($POSTGRES_DB) : accepting connections"
    else
        echo "  PostgreSQL ($POSTGRES_DB) : starting or unreachable"
    fi
else
    echo "  PostgreSQL ($POSTGRES_DB) : offline"
fi
echo "=========================================="
