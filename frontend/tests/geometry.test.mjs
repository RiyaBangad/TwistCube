import test from "node:test";
import assert from "node:assert/strict";
import { stickers, turnOf, solvedState, isSolved, inverse } from "../src/cube/geometry.ts";
test("sticker and layer counts", () => {
  for (const n of [2, 3]) {
    const all = stickers(n);
    assert.equal(all.length, 6 * n * n);
    for (const f of "URFDLB") assert.equal(all.filter(s => turnOf(f, n).inLayer(s.cubie)).length, n * n + 4 * n);
  }
});
test("solved detection and inverse moves", () => {
  assert.ok(isSolved(solvedState(3), 3));
  assert.ok(!isSolved("R" + solvedState(3).slice(1), 3));
  assert.deepEqual(["R", "R'", "R2"].map(inverse), ["R'", "R", "R2"]);
});
