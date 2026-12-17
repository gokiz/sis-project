# User Manual

Run `./scripts/start.sh` before using the application.

## Commands

| Command | Description |
| --- | --- |
| `./sis add --id N --name A --surname B --dept D --email E` | Add a student |
| `./sis list` | List all students |
| `./sis update --id N [--dept D] [--email E]` | Update department and/or email |
| `./sis delete --id N` | Delete a student |
| `./sis --help` | Show help |
| `./sis` | Open the interactive menu |

Menu options: 1 add, 2 list, 3 search, 4 update, 5 delete, 0 exit.

## Input rules

- Student number: letters and digits, at most 20 characters, unique
- Name, surname and department: cannot be empty
- Email: valid and unique

## Logs

Operations and errors are printed and written to sis.log inside the application container:

```bash
docker exec sis-app cat sis.log
```

## Stopping

`./scripts/stop.sh` keeps the data. `./scripts/reset.sh` deletes it.
