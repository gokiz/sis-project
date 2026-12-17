# Installation Guide

## Requirements

Ubuntu with Git and Docker. Your user must be able to run Docker without sudo:

```bash
sudo usermod -aG docker $USER   # log out and back in afterwards
```

## Run with Docker

```bash
git clone https://github.com/gokiz/sis-project.git
cd sis-project
cp .env.example .env            # set POSTGRES_PASSWORD
./scripts/start.sh
./sis list
```

## Build and test locally

```bash
sudo apt-get install -y build-essential cmake pkg-config libpqxx-dev libpq-dev
cmake -S . -B build
cmake --build build
./scripts/start.sh
set -a; source .env; set +a
DB_HOST=localhost ctest --test-dir build --output-on-failure
```

## Troubleshooting

- Password authentication failed: the volume keeps the first password. Run `./scripts/reset.sh` (deletes all data) and start again.
- Port already in use: stop the local PostgreSQL with `sudo systemctl stop postgresql`.
