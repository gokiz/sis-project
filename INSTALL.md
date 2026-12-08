# Installation Guide — Student Information System (SIS)

This guide describes how to set up, build, and verify the C++ Student Information System (SIS) and its PostgreSQL database on Ubuntu/Debian Linux.

## 1. Prerequisites

Ensure the following tools and libraries are installed on your system:

- **C++17 Compiler:** `g++` (GCC 9+) or `clang++`
- **Build System:** `cmake` (3.16+) and `pkg-config`
- **PostgreSQL Client & C++ Driver:** `libpqxx-dev` and `libpq-dev`
- **Container Engine:** Docker (to run the isolated PostgreSQL 15 database container)
- **Linter (Optional, for CI parity):** `shellcheck`

Install all required build packages on Ubuntu/Debian:

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake pkg-config libpqxx-dev libpq-dev shellcheck
