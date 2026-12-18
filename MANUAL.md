# User Manual

## CLI Commands
Run commands from the repository root using `./sis` (or `docker exec sis-app sis ...`):

- **Add a student:**
  ```bash
  ./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
  ```
- **List all students:**
  ```bash
  ./sis list
  ```
- **Update a student** (any combination of `--name`, `--surname`, `--dept`, `--email`):
  ```bash
  ./sis update --id 1001 --email ali.yilmaz@school.edu --dept EEE
  ```
- **Delete a student:**
  ```bash
  ./sis delete --id 1001
  ```
- **Help:**
  ```bash
  ./sis --help
  ```

## Orchestration Scripts
| Script | Purpose |
| --- | --- |
| `./scripts/start.sh` | Creates network/volume, starts PostgreSQL, waits for `pg_isready`, builds & starts `sis-app` (idempotent) |
| `./scripts/stop.sh` | Stops and removes containers and `sis-network` while preserving `sis-pgdata` (idempotent) |
| `./scripts/status.sh` | Displays status of containers, network, and volume |
| `./scripts/reset.sh` | Stops containers/network and deletes the `sis-pgdata` volume (idempotent) |
| `./scripts/push.sh [tag]` | Builds and pushes `latest` and `[tag]` (default `v1.0`) to Docker Hub |

## Logs & Troubleshooting
- Application logs are written inside `sis-app` at `/app/logs/sis.log`:
  ```bash
  docker exec sis-app cat /app/logs/sis.log
  ```
- **Missing `.env`:** Run `cp .env.example .env`.
- **Database connection errors:** Run `./scripts/status.sh` to verify both `sis-postgres` and `sis-app` are running on `sis-network`.
