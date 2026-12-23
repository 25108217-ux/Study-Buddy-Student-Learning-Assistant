# Mudasir — Backend & Integration

## Responsibility
- `server.py`: local HTTP server and JSON API routes (`/api/demo`, `/api/search`, `/api/sort`).
- `cpp/studybuddy.cpp`: C++17 engine for DSA explanations/search/sorting operations.
- `run_studybuddy.py`: one-command startup, optional C++ compilation, fallback mode and browser launch.
- `start.bat`, `start.ps1`, `start.sh`: platform launch helpers.
- `.vscode/tasks.json`, `.vscode/launch.json`: VS Code task/debug configuration.
- Root `README.md` and `.gitignore`: project setup and repository instructions.

## Integration contract
The server serves the `static/` directory. It expects `static/index.html`, `static/style.css`, and `static/app.js` from Tariq and Laiba. It exposes `/api/demo`, `/api/search`, and `/api/sort` for the frontend.

## Run and verify
From the repository root, run `python run_studybuddy.py`. Python 3.9+ is required. A C++17 compiler is optional; without it, the backend uses its Python fallback.

## GitHub upload
Upload this ZIP's contents first, preserving all root paths. Tariq and Laiba then add their respective `static/` files and contribution README files.
