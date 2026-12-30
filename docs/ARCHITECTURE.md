# Architecture and cube representation
React (frontend/src) -> FastAPI (backend/app/main.py) -> subprocess (app/engine.py) -> C++ (src).

- `Cube` (src/cube.hpp): `cp`/`co` give which corner sits in each position and its twist; `ep`/`eo` do the same for edges. `a*b` means apply b after a.
- Moves are numbers 0-17: face*3 + power, faces URFDLB, clockwise seen from that face.
- Facelets (src/facelets.hpp): `fromFacelets` identifies pieces and validates; `toFacelets` reverses it.
- The engine computes every new state. `turnOf` (frontend/src/cube/geometry.ts) only animates, and tests/sync.mjs checks both agree.
