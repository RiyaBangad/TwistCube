# Algorithms and heuristics
2x2 is a graph of 3,674,160 states with the DBL corner fixed, 9 edges (U, R, F) per vertex, diameter 11. b = branching factor, d = depth, V = states.

| Name | Optimal | Time | Memory |
|---|---|---|---|
| BFS | yes | O(V) | O(V) |
| DFS (limit 11, best-depth table) | no | O(V*d) | O(V) |
| IDDFS | yes | O(b^d) | O(d) |
| Bidirectional BFS | yes | O(b^(d/2)) | O(b^(d/2)) |
| A* | yes | O(b^d) worst | O(b^d) |
| IDA* | yes | O(b^d) worst | O(d) |

**Heuristics** (`Prune`): exact distance when only corner permutation, or only orientation, is considered. Ignoring part of a state can never make it farther away, so each is admissible, and so is their maximum.

**Two-phase** (`Solver3`): phase 1 runs IDA* until twist = 0, flip = 0 and the middle-slice edges are in the slice. Phase 2 uses U, D, R2, F2, L2, B2 to solve corner, U/D-edge and slice permutations. Not guaranteed optimal.
