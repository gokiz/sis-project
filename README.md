# Student Information System (SIS)

A C++17 command-line Student Information System backed by PostgreSQL (libpqxx). The application and the database run in two Docker containers on a private network, managed by Bash scripts (no Docker Compose).

## Features

- Add, list, update and delete student records
- Parameterized queries inside explicit transactions
- Input validation, error handling and logging
- Unit and integration tests, GitHub Actions CI

## Quick start

```bash
cp .env.example .env      # then set POSTGRES_PASSWORD
./scripts/start.sh
./sis add --id 1001 --name Gokce --surname Ozturk --dept CSE --email gokce@school.edu
./sis list
./sis update --id 1001 --email gokce.ozturk@school.edu
./sis delete --id 1001
./scripts/stop.sh
```

## Architecture

| Part | Name |
| --- | --- |
| Database container (postgres:latest) | sis-postgres |
| Application container | sis-app |
| Private bridge network | sis-net |
| Named volume | sis-pgdata |

## Scripts

| Script | Purpose |
| --- | --- |
| start.sh | Creates network and volume, starts the database, builds and runs the app |
| stop.sh | Removes containers and network, keeps data |
| reset.sh | Removes containers, network and volume |
| status.sh | Shows container, network and volume status |
| push.sh | Builds and pushes the image to Docker Hub |

## Documentation

See [INSTALL.md](INSTALL.md) and [MANUAL.md](MANUAL.md).

## Docker Hub

https://hub.docker.com/r/gokcenyeliz/sis-project-app

## Acknowledgements

Claude (AI) was used for debugging and for writing parts of the code, scripts, tests and documentation.
