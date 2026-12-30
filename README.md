# TwistCube
Rubik's Cube solver: C++17 engine, FastAPI backend, React and Three.js interface.

- 2x2: BFS, depth-limited DFS, IDDFS, bidirectional BFS, A*, IDA*, Smart Solver
- 3x3: two-phase solver, standard and improved modes (not guaranteed optimal)
- Pages: Home, Solver Studio (scramble, sticker editor, playback), Algorithm Comparison

## Windows
Needs CMake, Visual Studio C++ Build Tools, Python 3.9-3.13 and Node 22.6+.

    Set-ExecutionPolicy -Scope Process Bypass
    .\scripts\setup.ps1
    .\scripts\start.ps1
    .\scripts\test.ps1

Open http://localhost:5173. On Linux or macOS use the `.sh` scripts.

## Docker
    docker build -t twistcube .
    docker run -p 8000:8000 twistcube
Open http://localhost:8000. Health check: `/api/health`. The port follows `PORT`. Run one server process (cancellation is kept in memory); allow at least 512 MB (estimate).

## Limits
Defaults: 2x2 20 s and 20 million generated nodes, 3x3 10 s; the backend stops any run after 30 s.
Override with `TWISTCUBE_TIME_MS` and `TWISTCUBE_MAX_NODES` (nodes: 2x2 only).
"limit reached" means the search gave up, not that it returned a wrong solution. BFS and IDDFS can reach it on deep scrambles.

## Known limitations
- Tables are rebuilt for every solve; there is no disk cache or depth-limit setting.
- No peak memory measurement, component or browser tests, or `package-lock.json` yet.

More in `docs/`.
