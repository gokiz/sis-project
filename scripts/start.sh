#!/usr/bin/env bash
set -euo pipefail

# Resolve project root directory and load environment variables
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
cd "$PROJECT_ROOT"

if [[ -f ".env" ]]; then
    set -a
    # shellcheck disable=SC1091
    source ".env"
    set +a
elif [[ -f ".env.example" ]]; then
    echo "[WARN] .env file not found, falling back to .env.example defaults..."
    set -a
    # shellcheck disable=SC1091
    source ".env.example"
    set +a
fi

NETWORK_NAME="sis-net"
VOLUME_NAME="sis-pgdata"
DB_CONTAINER="sis-postgres"
APP_CONTAINER="sis-app"
APP_IMAGE="sis-project-app:latest"

POSTGRES_DB="${POSTGRES_DB:-sis_db}"
POSTGRES_USER="${POSTGRES_USER:-sis_user}"
POSTGRES_PASSWORD="${POSTGRES_PASSWORD:-sis_pass}"
DB_PORT="${DB_PORT:-5432}"

cleanup() {
    local code=$?
    if [[ "$code" -ne 0 ]]; then
        echo "[ERROR] start.sh failed (exit code $code)" >&2
        docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
    fi
}
trap cleanup EXIT

echo "=== [1/5] Checking Docker network ($NETWORK_NAME) ==="
if ! docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    docker network create "$NETWORK_NAME"
    echo "[OK] Created network: $NETWORK_NAME"
else
    echo "[SKIP] Network already exists: $NETWORK_NAME"
fi

echo "=== [2/5] Checking Docker volume ($VOLUME_NAME) ==="
if ! docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
    docker volume create "$VOLUME_NAME"
    echo "[OK] Created volume: $VOLUME_NAME"
else
    echo "[SKIP] Volume already exists: $VOLUME_NAME"
fi

echo "=== [3/5] Checking PostgreSQL container ($DB_CONTAINER) ==="
if docker ps -a --format '{{.Names}}' | grep -wq "$DB_CONTAINER"; then
    if ! docker ps --format '{{.Names}}' | grep -wq "$DB_CONTAINER"; then
        docker start "$DB_CONTAINER" >/dev/null
        echo "[OK] Restarted stopped container: $DB_CONTAINER"
    else
        echo "[SKIP] Container already running: $DB_CONTAINER"
    fi
else
    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$NETWORK_NAME" \
        -e POSTGRES_DB="$POSTGRES_DB" \
        -e POSTGRES_USER="$POSTGRES_USER" \
        -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
        -v "$VOLUME_NAME":/var/lib/postgresql/data \
        -p "${DB_PORT}:5432" \
        postgres:15-alpine >/dev/null
    echo "[OK] Started PostgreSQL container: $DB_CONTAINER"
fi

echo "=== [4/5] Waiting for PostgreSQL readiness (pg_isready) ==="
MAX_RETRIES=30
COUNT=0
until docker exec "$DB_CONTAINER" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; do
    COUNT=$((COUNT + 1))
    if [[ "$COUNT" -ge "$MAX_RETRIES" ]]; then
        echo "[ERROR] PostgreSQL did not become ready within $MAX_RETRIES seconds!" >&2
        exit 1
    fi
    sleep 1
done
echo "[OK] PostgreSQL is ready to accept connections!"

echo "=== [5/5] Building and running the application container ==="
docker build -t "$APP_IMAGE" .
docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
docker run -d \
    --name "$APP_CONTAINER" \
    --network "$NETWORK_NAME" \
    -e DB_HOST="$DB_CONTAINER" \
    -e DB_PORT=5432 \
    -e POSTGRES_DB="$POSTGRES_DB" \
    -e POSTGRES_USER="$POSTGRES_USER" \
    -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
    --entrypoint sleep \
    "$APP_IMAGE" infinity >/dev/null
echo "[OK] Application container is running: $APP_CONTAINER"

echo "=== System started successfully ==="
