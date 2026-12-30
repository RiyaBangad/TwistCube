import { useEffect, useState } from "react";
import { Bar, BarChart, ResponsiveContainer, Tooltip, XAxis, YAxis } from "recharts";
import { NAMES } from "../names";
import { api } from "../api";
type Row = { algorithm: string; solved: boolean; status: string; solution?: string[]; move_count?: number; search_ms?: number; init_ms?: number; max_depth?: number; nodes_generated?: number; nodes_expanded?: number; peak_stored?: number; phase1_moves?: number; phase2_moves?: number };
const COLUMNS: [keyof Row, string][] = [["search_ms", "Search ms"], ["init_ms", "Setup ms"], ["max_depth", "Max depth"], ["move_count", "Moves"], ["nodes_generated", "Generated"], ["nodes_expanded", "Expanded"], ["peak_stored", "Peak stored"], ["phase1_moves", "Phase 1"], ["phase2_moves", "Phase 2"]];

export default function Compare() {
  const [n, setN] = useState(2), [length, setLength] = useState(8), [seed, setSeed] = useState(1);
  const [options, setOptions] = useState<Record<string, string[]>>({}), [picked, setPicked] = useState(["bfs", "bibfs", "idastar"]);
  const [rows, setRows] = useState<Row[]>([]), [scramble, setScramble] = useState("");
  const [job, setJob] = useState<string | null>(null), [error, setError] = useState("");
  useEffect(() => { api<Record<string, string[]>>("/algorithms").then(setOptions).catch(e => setError(e.message)); }, []);

  function resize(size: number) { setN(size); setRows([]); setScramble(""); setPicked(size === 2 ? ["bfs", "bibfs", "idastar"] : ["standard", "improved"]); }
  async function run() {
    const id = crypto.randomUUID(); setJob(id); setError(""); setRows([]);
    try {
      const cube = await api<{ facelets: string; moves: string[] }>("/cube/scramble", { size: n, length, seed });
      setScramble(cube.moves.join(" "));
      const r = await api<{ results: Row[] }>("/compare", { size: n, facelets: cube.facelets, algorithms: picked, request_id: id });
      setRows(r.results);
    } catch (e) { setError((e as Error).message); }
    setJob(null);
  }
  const ok = rows.filter(r => r.solved);
  const fastest = Math.min(...ok.map(r => r.search_ms!)), shortest = Math.min(...ok.map(r => r.move_count!));
  const best = (r: Row, k: keyof Row) => r.solved && ((k === "search_ms" && r[k] === fastest) || (k === "move_count" && r[k] === shortest));

  return (
    <main className="compare">
      <h1>Algorithm Comparison</h1>
      <div className="row">
        {[2, 3].map(s => <button key={s} disabled={!!job} aria-pressed={n === s} onClick={() => resize(s)}>{s}×{s}</button>)}
        <label>Scramble length <input type="number" min={1} max={100} value={length} onChange={e => setLength(Math.min(100, Math.max(1, +e.target.value)))} /></label>
        <label>Seed <input type="number" value={seed} onChange={e => setSeed(Math.trunc(+e.target.value))} /></label>
      </div>
      <div className="row">
        {(options[n] ?? []).filter(a => a !== "smart").map(a => <label key={a}><input type="checkbox" disabled={!!job} checked={picked.includes(a)}
          onChange={() => setPicked(p => p.includes(a) ? p.filter(x => x !== a) : [...p, a])} /> {NAMES[a] ?? a}</label>)}
      </div>
      <div className="row">
        <button className="primary" disabled={!!job || !picked.length} onClick={run}>{job ? "Running…" : "Run Comparison"}</button>
        {job && <button onClick={() => api("/solve/cancel", { request_id: job }).catch(e => setError(e.message))}>Cancel</button>}
      </div>
      {error && <p role="alert">{error}</p>}
      {!rows.length && !job && !error && <p>No results yet.</p>}
      {scramble && <p>Scramble: <code>{scramble}</code></p>}
      {rows.length > 0 && <>
        <div className="scroll"><table>
          <thead><tr><th>Algorithm</th><th>Status</th>{COLUMNS.filter(([k]) => n === 3 || !k.startsWith("phase")).map(([k, label]) => <th key={k}>{label}</th>)}<th>Solution</th></tr></thead>
          <tbody>{rows.map(r => <tr key={r.algorithm}><td>{NAMES[r.algorithm]}</td><td>{r.status}</td>
            {COLUMNS.filter(([k]) => n === 3 || !k.startsWith("phase")).map(([k]) => <td key={k} className={best(r, k) ? "best" : ""}>{k.endsWith("_ms") ? (r[k] as number | undefined)?.toFixed(2) ?? "–" : r[k]?.toString() ?? "–"}</td>)}
            <td><code>{r.solved ? r.solution?.join(" ") : "–"}</code></td></tr>)}</tbody>
        </table></div>
        {ok.length > 0 && <div className="charts">{([["search_ms", "Search time (ms)"], ["nodes_generated", "Nodes generated"]] as const).map(([k, label]) =>
          <figure key={k}><figcaption>{label}</figcaption>
            <ResponsiveContainer width="100%" height={240}><BarChart data={ok}>
              <XAxis dataKey="algorithm" tickFormatter={a => NAMES[a]} stroke="#9ea1bd" /><YAxis stroke="#9ea1bd" width={70} />
              <Tooltip cursor={false} contentStyle={{ background: "#1b1e36", border: 0 }} />
              <Bar dataKey={k} name={label} fill="#6d5ef5" isAnimationActive={false} />
            </BarChart></ResponsiveContainer>
          </figure>)}</div>}
      </>}
    </main>);
}
