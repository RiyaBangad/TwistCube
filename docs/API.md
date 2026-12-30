# API (interactive schema at /docs)
| Endpoint | Body |
|---|---|
| GET /api/health, /api/algorithms | none |
| POST /api/cube/scramble | size, length, seed? |
| POST /api/cube/validate | size, facelets |
| POST /api/cube/move | size, facelets, moves |
| POST /api/solve | size, facelets, algorithm, heuristic?, request_id? |
| POST /api/compare | size, facelets, algorithms, heuristic?, request_id? |
| POST /api/solve/cancel | request_id |

Solve results include init_ms (table setup), search_ms, total_ms, max_depth and peak_stored (entries held by the search, not bytes).

Errors return `detail`: 400 bad input, 408 timeout, 409 duplicate id, 422 schema, 429 busy, 499 cancelled, 503 engine not built.
