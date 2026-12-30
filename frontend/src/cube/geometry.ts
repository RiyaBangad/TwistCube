// Same convention as solver: faces URFDLB, stickers row by row seen from outside.
export type V = [number, number, number];
export const FACES = "URFDLB";
const BASIS: [V, V, V][] = [ // normal, right, up
  [[0,1,0],[1,0,0],[0,0,-1]], [[1,0,0],[0,0,-1],[0,1,0]], [[0,0,1],[1,0,0],[0,1,0]],
  [[0,-1,0],[1,0,0],[0,0,1]], [[-1,0,0],[0,0,1],[0,1,0]], [[0,0,-1],[-1,0,0],[0,1,0]]];
export const dot = (a: V, b: V) => a[0]*b[0] + a[1]*b[1] + a[2]*b[2];
export function stickers(n: number) {
  return BASIS.flatMap(([normal, right, up]) => Array.from({ length: n * n }, (_, i) => {
    const a = (i % n) - (n - 1) / 2, b = (n - 1) / 2 - Math.floor(i / n);
    const cubie = normal.map((v, k) => v * (n - 1) / 2 + right[k] * a + up[k] * b) as V;
    return { cubie, normal };
  }));
}
export function turnOf(move: string, n: number) {
  const axis = BASIS[FACES.indexOf(move[0])][0];
  const angle = move[1] === "'" ? Math.PI / 2 : move[1] === "2" ? -Math.PI : -Math.PI / 2;
  return { axis, angle, inLayer: (cubie: V) => dot(cubie, axis) > (n - 1) / 2 - 0.1 };
}
export const solvedState = (n: number) => [...FACES].map(f => f.repeat(n * n)).join("");
export const isSolved = (s: string, n: number) =>
  Array.from({ length: 6 }, (_, f) => s.slice(f*n*n, (f+1)*n*n)).every(x => new Set(x).size === 1);
export const inverse = (m: string) => m.endsWith("'") ? m[0] : m.endsWith("2") ? m : m + "'";
