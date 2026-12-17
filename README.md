# Student Information System (SIS)

A modular C++17 command-line **Student Information System** backed by **PostgreSQL 15** (`libpqxx`), built with **CMake**, tested via **CTest**, and automated with **GitHub Actions CI**.

## Features

- **PostgreSQL Persistence (`libpqxx`):** Automatic schema initialization (`students` table) and environment-driven database configuration.
- **Safe CRUD Operations:** Parameterized SQL queries (`exec_params`) preventing SQL injection, wrapped in explicit `pqxx::work` and `pqxx::read_transaction` blocks.
- **Input Validation Layer (`StudentValidator`):** Enforces non-empty fields, alphanumeric student IDs (max 20 chars), and regex-verified email addresses.
- **Automated Testing (`CTest`):** Includes standalone unit tests (`test_validation`) and live database integration tests (`test_crud_integration`).
- **Dockerized Database & Shell Automation:** Idempotent startup/teardown scripts (`scripts/start.sh`, `scripts/stop.sh`) and multi-stage `Dockerfile`.
- **Continuous Integration:** GitHub Actions workflow running `shellcheck`, CMake builds, and `ctest` against a PostgreSQL 15 service container.

## Project Structure

```text
sis-project/
├── .github/workflows/ci.yml      # GitHub Actions CI pipeline
├── include/
│   ├── Database.hpp              # PostgreSQL connection & schema wrapper
│   ├── StudentRepository.hpp     # CRUD repository interface & Student model
│   └── StudentValidator.hpp      # Input validation rules
├── src/
│   ├── Database.cpp
│   ├── StudentRepository.cpp
│   ├── StudentValidator.cpp
│   └── main.cpp                  # Interactive CLI entry point
├── tests/
│   ├── test_validation.cpp       # Unit tests for StudentValidator
│   └── test_crud_integration.cpp # Integration tests against PostgreSQL
├── scripts/
│   ├── start.sh                  # Starts PostgreSQL container & network
│   └── stop.sh                   # Stops PostgreSQL container
├── CMakeLists.txt                # CMake build & CTest configuration
├── Dockerfile                    # Container image definition
├── INSTALL.md                    # Setup & build instructions
├── MANUAL.md                     # CLI usage & operations manual
└── README.md                     # Project overview


## Docker Hub
https://hub.docker.com/r/gokcenyeliz/sis-project-app
