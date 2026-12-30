// Rotating the stickers in 3D must give the same state as the C++ engine.
import { execFileSync } from "node:child_process";
import { existsSync } from "node:fs";
import { stickers, turnOf, dot } from "../src/cube/geometry.ts";
const exe = process.platform === "win32" ? "twistcube.exe" : "twistcube";
const bin = ["../build/Release/", "../build/"].map(d => d + exe).find(existsSync);
const engine = (n, moves) => JSON.parse(execFileSync(bin, [String(n), "state", "", moves])).facelets;
const cross = (a, b) => [a[1]*b[2]-a[2]*b[1], a[2]*b[0]-a[0]*b[2], a[0]*b[1]-a[1]*b[0]];
function rotate(v, axis, t) {
  const c = cross(axis, v), d = dot(axis, v) * (1 - Math.cos(t));
  return v.map((x, i) => Math.round((x * Math.cos(t) + c[i] * Math.sin(t) + axis[i] * d) * 2) / 2);
}
let failed = 0;
for (const n of [2, 3]) {
  const all = stickers(n), key = s => s.cubie.join() + "|" + s.normal.join();
  const index = new Map(all.map((s, i) => [key(s), i]));
  const before = engine(n, "R U F D' L2 B");
  for (const f of "URFDLB") for (const s of ["", "2", "'"]) {
    const t = turnOf(f + s, n), after = [...before];
    all.forEach((p, i) => {
      if (t.inLayer(p.cubie))
        after[index.get(key({ cubie: rotate(p.cubie, t.axis, t.angle), normal: rotate(p.normal, t.axis, t.angle) }))] = before[i];
    });
    if (after.join("") !== engine(n, "R U F D' L2 B " + f + s)) { failed++; console.log("mismatch", n, f + s); }
  }
}
console.log(failed ? `${failed} failed` : "all 36 turns match the engine");
process.exit(failed ? 1 : 0);
