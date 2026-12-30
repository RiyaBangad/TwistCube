<div align="center">

# 🧩 TwistCube

### Rubik's Cube Solver using Graph Search

**Search · Optimize · Solve**

An interactive 2×2 and 3×3 cube solver powered by a C++ graph-search engine, with real algorithm benchmarks and a responsive 3D interface.

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Python](https://img.shields.io/badge/Python-Backend-3776AB?style=for-the-badge&logo=python&logoColor=white)
![FastAPI](https://img.shields.io/badge/FastAPI-API-009688?style=for-the-badge&logo=fastapi&logoColor=white)
![React](https://img.shields.io/badge/React-18-20232A?style=for-the-badge&logo=react&logoColor=61DAFB)
![TypeScript](https://img.shields.io/badge/TypeScript-5.7-3178C6?style=for-the-badge&logo=typescript&logoColor=white)
![Three.js](https://img.shields.io/badge/Three.js-3D-181818?style=for-the-badge&logo=threedotjs&logoColor=white)

![Engine tests](https://img.shields.io/badge/Engine%20tests-100%25%20passed-16A34A?style=flat-square)
![Backend tests](https://img.shields.io/badge/Backend%20tests-8%2F8%20passed-16A34A?style=flat-square)
![Frontend build](https://img.shields.io/badge/Frontend%20build-passed-16A34A?style=flat-square)
![3x3 benchmark](https://img.shields.io/badge/3%C3%973%20benchmark-50%2F50%20solved-7C3AED?style=flat-square)

[Features](#-features) · [Algorithms](#-solving-algorithms) · [Benchmarks](#-performance-benchmarks) · [Architecture](#-architecture) · [Run locally](#-getting-started) · [API](#-api-reference) · [Testing](#-testing)

</div>

---

## 🎯 Overview

TwistCube models a Rubik's Cube as an **implicit state-space graph**: each valid cube configuration is a vertex, and a legal face turn is an edge. Rather than memorizing a scramble or reversing its move history, the C++ engine searches from the current configuration toward a solved state.

The application uses two size-specific strategies:

| 🟦 2×2 Pocket Cube | 🟪 3×3 Rubik's Cube |
|---|---|
| Six graph-search algorithms | Kociemba-style Two-Phase Search |
| Optimal solutions from supported searches, when completed | Standard and improved solving modes |
| Corner permutation and orientation heuristics | Corner/edge coordinates and pruning tables |
| Smart algorithm selection | Bounded IDA*-style phase searches |
| Compare node exploration and search time | Compare solution quality and phase statistics |

> [!NOTE]
> TwistCube is an algorithm-focused engineering project. The C++ implementation performs all solving; FastAPI integrates the engine with the browser, and Three.js renders and animates cube states.

---

## ✨ Features

| Feature | What it does |
|---|---|
| 🧊 Interactive 3D cube | Inspect the cube from different angles, zoom and execute face turns. |
| 🔀 Scramble generator | Generate legal, configurable scrambles and reproducible seeded comparisons. |
| 🎨 Sticker editor | Enter a physical cube configuration; 3×3 center stickers stay fixed. |
| ✅ State validation | Detect invalid sticker counts, impossible cubies, orientation constraints and 3×3 parity violations. |
| 🧠 Smart Solver | Select a suitable 2×2 search algorithm using a heuristic estimate and report the algorithm actually used. |
| ▶️ Solution playback | Play, pause, step forward/backward, restart, change animation speed and copy move notation. |
| 📊 Algorithm comparison | Compare measured search statistics and verified solutions from the same initial configuration. |
| ⏱️ Resource limits | Bound expensive searches and return clear timeout or limit statuses. |
| 🔌 REST API | Use the C++ engine independently from the 3D interface through FastAPI. |

### Application screens

| Home | Solver Studio | Algorithm Comparison |
|:---:|:---:|:---:|
| Interactive cube preview and navigation | 2×2/3×3 controls, solver, playback and statistics | Seeded scrambles, charts and side-by-side results |

<!--
Optional: Add actual screenshots after creating docs/images/ and saving the screenshots there.
Then replace the table above with these verified relative links:
| Home | Solver Studio | Algorithm Comparison |
|:---:|:---:|:---:|
| ![Home](docs/images/home.png) | ![Solver Studio](docs/images/solver-studio.png) | ![Comparison](docs/images/comparison.png) |
Add the live deployment link here after deployment is verified.
-->

---

## 🧠 Solving Algorithms

### 2×2 — Graph search

The engine normalizes the cube around a fixed reference corner, so it searches equivalent states using the U, R and F face turns and translates the resulting moves back to the original orientation.

| Algorithm | Data structure / technique | Shortest path guarantee¹ | Key trade-off |
|---|---|:---:|---|
| **BFS** | Queue, visited-state map, parent tracking | ✅ | Exhaustive layer-by-layer search; high storage |
| **Depth-Limited DFS** | Recursion, depth budget, state memoization | ❌ | Finds a valid path without promising the shortest |
| **IDDFS** | Repeated depth-limited search | ✅ | Small search stack; repeated exploration |
| **Bidirectional BFS** | Two frontiers and meeting-state reconstruction | ✅ | Reduces exploration by searching from both ends |
| **A\*** | Priority queue, path cost and admissible heuristic | ✅ | Informed search; stores open and discovered states |
| **IDA\*** | Iterative depth thresholds and heuristic pruning | ✅ | Low search-stack storage; efficient informed search |

¹ Guarantees apply to completed searches under the implemented half-turn metric, assuming admissible heuristics and correct pruning. Resource-limited searches can return no solution.

<details>
<summary><strong>🔍 Expand: How the heuristics work</strong></summary>

A* prioritizes states by `f(n) = g(n) + h(n)`, where `g(n)` is the cost of the current path and `h(n)` is a lower bound on the remaining moves.

Pattern databases store exact distances in projected state spaces:

- **Corner permutation:** ignores orientation and estimates distance using corner positions.
- **Corner orientation:** ignores permutation and estimates distance using corner twists.
- **Combined:** uses the maximum of the two lower bounds, preserving admissibility.

IDA* prunes branches that exceed the current depth budget. The engine uses move tables to look up successor coordinates efficiently rather than recreating a full graph.

</details>

### 3×3 — Two-Phase Search

A full brute-force 3×3 graph search is impractical. TwistCube uses a dedicated coordinate-based two-phase strategy with IDA*-style bounded searches.

| Phase | Goal | Search moves |
|---|---|---|
| **1 · Reduce** | Orient corners and edges and place the four middle-slice edges in the slice | All 18 face-turn moves |
| **2 · Solve** | Finish corner, upper/lower-edge and slice permutations | U, D and their powers; R2, L2, F2, B2 |

- **Standard:** returns the first verified solution found by the two-phase search.
- **Improved:** continues searching for shorter verified solutions within its configured time budget.

The two-phase algorithm prioritizes practical solving performance; its solutions are **not guaranteed globally optimal**.

<details>
<summary><strong>🧮 Expand: Cube state and graph model</strong></summary>

The sticker-facing interface is converted to a compact cubie model:

| Field | Meaning |
|---|---|
| `cp` | Corner permutation |
| `co` | Corner orientation |
| `ep` | Edge permutation (3×3) |
| `eo` | Edge orientation (3×3) |

Neighbors are computed on demand using legal face turns. The graph is not constructed explicitly. Each face turn, including a half turn, has unit cost under the half-turn metric (HTM).

Notation: `U R F D L B`, prime turns such as `R'`, and half turns such as `R2`.

</details>

---

## 📊 Performance Benchmarks

### 2×2 · Same-state algorithm comparison

All six algorithms were run against the identical cube state produced by the scramble `R U F' L2 D B` using the v2.1 C++ engine.

| Algorithm | Solution moves | Nodes generated | Nodes expanded | Peak search storage² |
|---|---:|---:|---:|---:|
| BFS | **6** | 104,325 | 11,592 | 59,391 |
| Depth-Limited DFS | 11 | 2,300,804 | 255,651 | 203,817 |
| IDDFS | **6** | 94,953 | 15,825 | 6 |
| Bidirectional BFS | **6** | 837 | 93 | 563 |
| A* | **6** | 72 | 8 | 96 |
| **IDA*** | **6** | **48** | 10 | **6** |

**Key observation:** IDA* generated approximately **2,173× fewer nodes than BFS on this particular input**, while returning the same six-move solution length. This is a case study, not a universal speed-up guarantee.

² Peak search storage is the implementation's tracked search-entry count, not measured process memory in bytes. Different algorithms use different internal storage structures; initialization tables are excluded from this metric.

### 3×3 · Seeded benchmark

<div align="center">

![Solve rate](https://img.shields.io/badge/Solve%20rate-100%25-16A34A?style=for-the-badge)
![Search](https://img.shields.io/badge/Median%20search-15.6%20ms-2563EB?style=for-the-badge)
![Moves](https://img.shields.io/badge/Mean%20solution-21.8%20moves-7C3AED?style=for-the-badge)

</div>

| Metric | Observed result |
|---|---:|
| Scrambled cube states | 50 |
| Scramble length | 30 face turns each |
| Verified solutions | 50 / 50 |
| Median search-only time | 15.567 ms |
| Average solution length | 21.84 moves |
| Maximum search-only time | 183.096 ms |
| One-time table initialization | 1,403.069 ms |

<details>
<summary><strong>🧪 Expand: Benchmark methodology and limitations</strong></summary>

- Version: TwistCube v2.1; C++17 compiled with GCC `-O2` in a Linux execution environment.
- 3×3 standard mode; a single initialized `Solver3` instance was reused for all 50 trials.
- Scrambles generated using `std::mt19937` with seed 42, 30 legal turns per trial and no consecutive turns of the same face.
- Each returned move sequence was reapplied to the starting cube and verified against the solved state.
- Median time is the median of the engine's reported `search_ms` values. It **excludes** table setup, process startup, HTTP and browser animation overhead.
- This benchmark is not an end-to-end latency measurement, nor a guarantee of performance on other hardware or scrambles. The web application currently initializes tables for each separate solver process.
- The 2×2 comparison uses combined pattern database heuristics for informed search and the same starting state for every algorithm. Counts use the engine's reported definitions.

</details>

---

## 🏗️ Architecture

```mermaid
flowchart LR
    U[User] --> FE[React + Three.js]
    FE -->|HTTP / JSON| API[FastAPI]
    API -->|Subprocess| ENG[C++17 Engine]
    ENG --> C2[2x2 Graph Search]
    ENG --> C3[3x3 Two-Phase Search]
    C2 --> T[Move and Pruning Tables]
    C3 --> T
    ENG -->|Verified solution + metrics| API
    API -->|JSON response| FE
    FE -->|3D playback| U
    classDef ui fill:#2563eb,color:#ffffff,stroke:#60a5fa;
    classDef backend fill:#047857,color:#ffffff,stroke:#34d399;
    classDef engine fill:#6d28d9,color:#ffffff,stroke:#a78bfa;
    classDef tables fill:#c2410c,color:#ffffff,stroke:#fb923c;
    class FE,U ui;
    class API backend;
    class ENG,C2,C3 engine;
    class T tables;
```

| Layer | Technologies | Responsibility |
|---|---|---|
| **Algorithm engine** | C++17, STL, CMake | Cube model, legal moves, search, heuristics, verification |
| **Backend** | Python, FastAPI, Pydantic, Uvicorn | Request validation, process management, timeout and cancellation |
| **Frontend** | React, TypeScript, Vite, Three.js, React Three Fiber | 3D rendering, controls and solution playback |
| **Analytics & styling** | Recharts, Lucide React, CSS | Comparison charts and responsive interface |
| **Deployment** | Docker | Build the engine and frontend; serve the application from FastAPI |

---

## 📂 Project Structure

```text
TwistCube/
├── src/                     # C++ solving engine
│   ├── cube.hpp             # Cubie representation and moves
│   ├── facelets.hpp         # Sticker conversion and validation
│   ├── tables.hpp           # Move tables, coordinates and heuristics
│   ├── solver2.hpp          # 2x2 graph search algorithms
│   ├── solver3.hpp          # 3x3 two-phase solving
│   ├── result.hpp           # Solver results and statistics
│   ├── engine.hpp           # Engine interface
│   └── main.cpp             # Command-line entry point
├── backend/
│   ├── app/                 # REST API and engine bridge
│   ├── tests/               # Backend integration tests
│   └── requirements.txt
├── frontend/
│   ├── src/                 # React application and cube rendering
│   ├── tests/               # Geometry and engine-sync checks
│   └── package.json
├── tests/                   # C++ engine test suite
├── scripts/                 # Setup, run and test helpers
├── docs/                    # Technical documentation
├── CMakeLists.txt
├── Dockerfile
└── README.md
```

---

## 🚀 Getting Started

### Prerequisites

| Tool | Recommended setup |
|---|---|
| C++ compiler | Modern GCC/MinGW-w64, Clang or compatible Visual Studio C++ Build Tools with C++17 support |
| CMake | 3.15 or later (a recent version recommended) |
| Build system | Ninja for the tested MSYS2 workflow; another compatible generator may be used |
| Python | 3.9–3.13 |
| Node.js | 22.6 or later, with npm |
| Docker | Optional, for containerized execution |

> The Windows workflow below was verified using GNU GCC 16.2, Ninja 1.13.2, Python 3.13.5 and Node.js 24.18.0. Open a PowerShell terminal at the project root before starting.

### 1. Build the C++ engine (Windows / MSYS2)

If MinGW-w64 is installed through MSYS2 UCRT64, ensure its `bin` directory is on `PATH`. Adjust the following path to your installation location (it illustrates the default folder):

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
g++ --version
ninja --version
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

If CMake previously selected the wrong generator, use `cmake --fresh -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release` on a recent CMake release.

### 2. Start the FastAPI backend

In the same terminal (to retain the compiler runtime libraries on `PATH`):

```powershell
cd backend
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements.txt
.\.venv\Scripts\python.exe -m pytest -q
.\.venv\Scripts\python.exe -m uvicorn app.main:app --port 8000
```

Keep this terminal running. Verify the backend at [http://127.0.0.1:8000/api/health](http://127.0.0.1:8000/api/health). Open the interactive API documentation at [http://127.0.0.1:8000/docs](http://127.0.0.1:8000/docs).

### 3. Start the React frontend

Open a second terminal at the project root:

```powershell
cd frontend
npm install
npm run build
npm run dev
```

If a committed `package-lock.json` is present, prefer `npm ci` over `npm install` for reproducible installations.

Open **[http://localhost:5173](http://localhost:5173)** and use Solver Studio. Keep both backend and frontend terminals running during development.

<details>
<summary><strong>🐧 Linux / macOS setup</strong></summary>

With CMake, a C++17 compiler, Python and Node.js installed, from the project root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
cd backend
python3 -m venv .venv
.venv/bin/python -m pip install -r requirements.txt
.venv/bin/python -m uvicorn app.main:app --port 8000
```

In a second terminal at the project root:

```bash
cd frontend
npm install
npm run dev
```

</details>

<details>
<summary><strong>🐳 Docker / production deployment</strong></summary>

A multi-stage Dockerfile is included. From the project root:

```bash
docker build -t twistcube .
docker run --rm -p 8000:8000 twistcube
```

Open `http://localhost:8000`. The container builds the frontend and serves it from FastAPI, exposes `/api/health`, and respects the `PORT` environment variable. The Docker image build and live cloud deployment should be tested separately before publishing a live link.

</details>

---

## 🎮 How to Use

1. Open **Solver Studio** and choose **2×2** or **3×3**.
2. Scramble the cube or use **Edit Stickers** to enter a valid configuration.
3. Select a compatible solving algorithm or mode.
4. Click **Solve** and inspect the verified move sequence and search statistics.
5. Play the solution or step through it one move at a time.
6. Open **Comparison** to benchmark algorithms on an identical seeded input.

Keyboard shortcuts: press `U`, `R`, `F`, `D`, `L` or `B` to turn the corresponding face; hold `Shift` for the inverse.

---

## 🔌 API Reference

Base URL: `http://127.0.0.1:8000`

| Method | Endpoint | Purpose |
|:---:|---|---|
| GET | `/api/health` | Check engine availability |
| GET | `/api/algorithms` | List compatible algorithms by cube size |
| POST | `/api/cube/scramble` | Generate a legal scrambled state |
| POST | `/api/cube/validate` | Validate a sticker configuration |
| POST | `/api/cube/move` | Apply legal moves to a state |
| POST | `/api/solve` | Return a verified solution and metrics |
| POST | `/api/compare` | Evaluate multiple algorithms on the same configuration |
| POST | `/api/solve/cancel` | Cancel a running solving request |

<details>
<summary><strong>⚙️ Expand: Configuration and errors</strong></summary>

| Setting | Default / purpose |
|---|---|
| `TWISTCUBE_TIME_MS` | 20,000 ms for 2×2 and 10,000 ms for 3×3; overrides the engine search budget |
| `TWISTCUBE_MAX_NODES` | 20,000,000 generated nodes for 2×2 |
| `TWISTCUBE_BIN` | Optional explicit path to the C++ executable |
| `PORT` | Production server port; defaults to 8000 in Docker |

The backend enforces a separate 30-second subprocess timeout. Default search budgets can be reached by deep BFS or IDDFS runs; this is reported as a limit outcome, not a wrong solution.

Validation and request errors are returned with a structured `detail` message. See [API documentation](docs/API.md) for request fields, metrics and status codes.

</details>

---

## ✅ Testing

| Verification | Recorded result |
|---|---|
| C++ engine suite on Windows | 100% passed (25.53 s) |
| FastAPI backend test suite on Windows | 8 passed (4.15 s) |
| Frontend TypeScript and Vite build | Passed |
| Cube geometry and C++ synchronization checks | All 36 size/move combinations matched in independent testing |
| Standard 3×3 benchmark | 50/50 verified solutions |
| Local application launch | Successful |

From the project root:

```powershell
ctest --test-dir build --output-on-failure
```

From `backend/`:

```powershell
.\.venv\Scripts\python.exe -m pytest -q
```

From `frontend/` (with the C++ compiler runtime directory on `PATH` if using MSYS2):

```powershell
npm test
npm run build
```

> [!IMPORTANT]
> Passing the included tests and benchmark cases demonstrates verified behavior for those inputs. It is not proof that every cube state and browser interaction has been exhaustively tested. Browser automation and deployment validation remain separate checks.

---

## ⚠️ Known Limitations

- Deep BFS and IDDFS searches may hit configured node or time limits.
- Standard and improved 3×3 two-phase solutions are not claimed to be globally optimal.
- Move and pruning tables are rebuilt per solver process; persistent table caching is not yet implemented.
- Peak search storage is a count of tracked entries, not actual memory in bytes.
- The frontend includes geometry/synchronization tests, but automated browser-level interaction tests are not included.
- The production Docker configuration is included; a successful Docker build and live deployment must be verified separately.

## 📚 Further Reading

| Document | What you'll learn |
|---|---|
| [Algorithms](docs/ALGORITHMS.md) | Search strategies, heuristics and complexity |
| [Architecture](docs/ARCHITECTURE.md) | Cube representation and frontend-to-engine flow |
| [API](docs/API.md) | Request and response contracts |
| [Learning Guide](docs/LEARNING_GUIDE.md) | Code walkthrough and concepts in learning order |
| [Changelog](CHANGELOG.md) | Project evolution and stability improvements |

---

<div align="center">

**TwistCube** · Graph Theory · Heuristic Search · Full-Stack Engineering

*Built as a hands-on DSA portfolio project.*

</div>
