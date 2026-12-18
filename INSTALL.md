# Installation Guide

## Prerequisites
- Linux (Ubuntu 24.04 / Debian)
- Docker Engine (`docker` CLI accessible without `sudo`)
- `bash` and `shellcheck` (for script linting)

## Setup
1. Clone the repository:
   ```bash
   git clone https://github.com/suheilOS/ceng303-project.git
   cd ceng303-project
   ```
2. Create your environment file from the template:
   ```bash
   cp .env.example .env
   ```
   Edit `.env` if you want to customize database credentials or container/network/volume names.
3. Start the system:
   ```bash
   ./scripts/start.sh
   ```
   This idempotently creates the `sis-network` bridge network and `sis-pgdata` volume, starts `sis-postgres`, waits for `pg_isready`, builds `suheilfbu/sis-project-app:latest`, and starts `sis-app`.

## Running Tests
Run the 10 unit and integration tests inside the running application container:
```bash
docker exec sis-app ctest --test-dir /app/build --output-on-failure
```

Lint all Bash scripts:
```bash
shellcheck -x sis scripts/*.sh
```
