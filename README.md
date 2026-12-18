# Student Information System (CENG303)

A C++ command-line Student Information System backed by PostgreSQL, running in two Docker containers orchestrated with Bash scripts (no Docker Compose).

## Architecture
- **Database container (`sis-postgres`):** Official `postgres:latest` image with a named volume (`sis-pgdata`) for persistent storage.
- **Application container (`sis-app`):** Custom Ubuntu 24.04 image (`suheilfbu/sis-project-app`) compiling C++17 + `libpqxx` with CMake.
- **Private network (`sis-network`):** Docker bridge network enabling container-to-container DNS resolution (`sis-postgres`).

## Docker Hub
https://hub.docker.com/r/suheilfbu/sis-project-app

## Quick Start
```bash
cp .env.example .env
./scripts/start.sh

./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001

./scripts/stop.sh
```

## Documentation
- [INSTALL.md](INSTALL.md) — Prerequisites, setup, and running tests
- [MANUAL.md](MANUAL.md) — CLI commands, orchestration scripts, and troubleshooting

## CI/CD
GitHub Actions (`.github/workflows/ci.yml`) runs `shellcheck`, builds the C++ project with CMake, and executes all 10 unit/integration tests via `ctest` against a PostgreSQL service container on pushes and PRs to `main` and `develop`.
