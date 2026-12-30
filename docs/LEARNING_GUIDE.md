# Learning guide
Files in src: cube.hpp, tables.hpp, result.hpp, solver2.hpp, solver3.hpp, facelets.hpp. Read in this order, running the tests as you go.

1. **State** (`Cube`, `moves()`): only six quarter turns are written by hand; the other 12 are repeats. Try: why does `R R R` equal `R'`?
2. **Validation** (`fromFacelets`): twists sum to 0 mod 3, flips to 0 mod 2, and on 3x3 corner and edge parity match.
3. **Implicit graph** (`Solver2::next`): neighbours are computed on demand, never stored.
4. **Coordinates** (`twist`, `flip`, `rankPerm`): turn part of a cube into an array index.
5. **Move tables** (`Table`): BFS over representative cubes, so a turn becomes a lookup and no decoder is needed.
6. **Pattern databases** (`Prune`): BFS from the goal records distances. They are rebuilt on each run, not cached.
7. **Searches** (`Solver2::solve`): compare `bfs` and `bibfs`, then `iddfs` and `idastar`, where only the heuristic differs. `trace` rebuilds paths from parents.
8. **Rotation handling**: `solve` turns the whole cube so DBL is home, then converts moves back (`r*m*ri`).
9. **Two-phase** (`Solver3`): `one` is phase 1, `two` is phase 2; `best` bounds the total length.
10. **Backend** (`engine.run`, `reserve`, `cancel`): one process per solve, so cancelling means killing it.
11. **3D sync** (`rotate` and `done` in pages/Studio.tsx): fetch the new state, animate, then commit.
12. **Testing** (tests/tests.cpp): IDA* and A* are checked against BFS, which is optimal by construction.
