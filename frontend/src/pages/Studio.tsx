import { useEffect, useRef, useState } from "react";
import { ChevronLeft, ChevronRight, Copy, Pause, Play, RotateCcw, Shuffle } from "lucide-react";
import { NAMES } from "../names";
import { api } from "../api";
import Cube3D, { COLORS } from "../cube/Cube3D";
import { FACES, inverse, isSolved, solvedState } from "../cube/geometry";
type Result = { solved: boolean; status: string; solution: string[]; move_count: number; search_ms: number; init_ms: number; total_ms: number; max_depth: number; nodes_generated: number; nodes_expanded: number; algorithm: string; algorithm_used: string };

export default function Studio() {
  const [n, setN] = useState(3), [state, setState] = useState(solvedState(3));
  const [turn, setTurn] = useState<{ move: string; next: string; delta: number } | null>(null);
  const [result, setResult] = useState<Result | null>(null), [start, setStart] = useState("");
  const [step, setStep] = useState(0), [playing, setPlaying] = useState(false), [speed, setSpeed] = useState(3);
  const [algos, setAlgos] = useState<Record<string, string[]>>({}), [algo, setAlgo] = useState("standard");
  const [heuristic, setHeuristic] = useState("combined"), [length, setLength] = useState(20);
  const [paint, setPaint] = useState<string | null>(null), [error, setError] = useState("");
  const [job, setJob] = useState<string | null>(null), [busy, setBusy] = useState(false);
  const lock = useRef(false);
  const moves = result?.solution ?? [];
  const locked = busy || playing;
  const acquire = () => { if (lock.current) return false; lock.current = true; setBusy(true); setError(""); return true; };
  const free = () => { lock.current = false; setBusy(false); };
  const fail = (e: Error) => { setError(e.message); setPlaying(false); free(); };
  const clear = () => { setResult(null); setStep(0); setPlaying(false); };

  useEffect(() => { api<Record<string, string[]>>("/algorithms").then(setAlgos).catch(e => setError(e.message)); }, []);

  // The C++ engine computes every new state; the animation only shows it.
  function rotate(move: string, delta = 0) {
    if ((!delta && playing) || !acquire()) return;
    if (!delta) clear();
    api<{ facelets: string }>("/cube/move", { size: n, facelets: state, moves: [move] })
      .then(r => setTurn({ move, next: r.facelets, delta })).catch(fail);
  }
  function done() {
    if (!turn) return;
    setState(turn.next); setStep(s => s + turn.delta); setTurn(null); free();
  }
  const forward = () => step < moves.length && rotate(moves[step], 1);
  const back = () => step > 0 && rotate(inverse(moves[step - 1]), -1);

  useEffect(() => {
    if (!playing || busy) return;
    if (step < moves.length) forward(); else setPlaying(false);
  }, [playing, busy, step]);
  useEffect(() => {
    const key = (e: KeyboardEvent) => {
      const f = e.key.toUpperCase();
      if (e.ctrlKey || e.metaKey || e.altKey || (e.target as HTMLElement).matches("input,select") || f.length !== 1 || !FACES.includes(f)) return;
      rotate(f + (e.shiftKey ? "'" : ""));
    };
    window.addEventListener("keydown", key);
    return () => window.removeEventListener("keydown", key);
  });

  function resize(size: number) { clear(); setN(size); setState(solvedState(size)); setAlgo(size === 2 ? "smart" : "standard"); setError(""); }
  function scramble() {
    if (!acquire()) return;
    clear();
    api<{ facelets: string }>("/cube/scramble", { size: n, length }).then(r => { setState(r.facelets); free(); }).catch(fail);
  }
  function solve() {
    if (!acquire()) return;
    clear(); setPaint(null);
    const id = crypto.randomUUID(); setJob(id);
    api<Result>("/solve", { size: n, facelets: state, algorithm: algo, heuristic, request_id: id })
      .then(r => { setResult(r); setStart(state); if (!r.solved) setError(r.status); free(); })
      .catch(fail).finally(() => setJob(null));
  }

  return (<>
    <header><h1>Solver Studio</h1>
      <div>{[2, 3].map(s => <button key={s} disabled={locked} aria-pressed={n === s} onClick={() => resize(s)}>{s}×{s}</button>)}</div>
    </header>
    <main>
      <section className="stage">
        <div className="canvas">
          <Cube3D n={n} state={state} turn={turn?.move ?? null} speed={speed} onDone={done}
            onPick={paint && !locked ? i => { if (n === 3 && i % 9 === 4) return; clear(); setState(s => s.slice(0, i) + paint + s.slice(i + 1)); } : undefined} />
        </div>
        <div className="turns">{[...FACES].flatMap(f => ["", "'", "2"].map(s =>
          <button key={f + s} disabled={locked} onClick={() => rotate(f + s)}>{f + s}</button>))}</div>
      </section>
      <aside>
        <div className="row">
          <input type="number" aria-label="Scramble length" min={1} max={100} value={length} onChange={e => setLength(Math.min(100, Math.max(1, +e.target.value)))} />
          <button disabled={locked} onClick={scramble}><Shuffle />Scramble</button>
          <button disabled={locked} onClick={() => { clear(); setState(solvedState(n)); setError(""); }}>Reset</button>
          <button disabled={locked} aria-pressed={!!paint} onClick={() => setPaint(paint ? null : "U")}>Edit stickers</button>
        </div>
        {paint && <div className="row">{[...FACES].map((f, i) =>
          <button key={f} className="swatch" style={{ background: COLORS[i] }} aria-label={`Paint ${f}`} aria-pressed={paint === f} onClick={() => setPaint(f)} />)}</div>}
        <div className="row">
          <select aria-label="Algorithm" value={algo} onChange={e => setAlgo(e.target.value)}>{(algos[n] ?? [algo]).map(a => <option key={a} value={a}>{NAMES[a] ?? a}</option>)}</select>
          {n === 2 && <select aria-label="Heuristic" value={heuristic} onChange={e => setHeuristic(e.target.value)}>{["combined", "perm", "orient"].map(h => <option key={h} value={h}>{NAMES[h]}</option>)}</select>}
          <button className="primary" disabled={locked} onClick={solve}>{job ? "Solving…" : "Solve"}</button>
          {job && <button onClick={() => api("/solve/cancel", { request_id: job }).catch(e => setError(e.message))}>Cancel</button>}
        </div>
        {error && <p role="alert">{error}</p>}
        {result?.solved && <>
          <ol>{moves.map((m, i) => <li key={i} className={turn && i === (turn.delta > 0 ? step : step - 1) ? "now" : i < step ? "past" : ""}>{m}</li>)}</ol>
          <div className="row">
            <button disabled={busy || playing || !step} onClick={() => { setState(start); setStep(0); }} aria-label="Restart" title="Restart"><RotateCcw /></button>
            <button disabled={busy || playing || !step} onClick={back} aria-label="Previous move" title="Previous move"><ChevronLeft /></button>
            <button onClick={() => setPlaying(!playing)} disabled={step === moves.length} className="primary" aria-label={playing ? "Pause" : "Play"}>{playing ? <Pause /> : <Play />}</button>
            <button disabled={busy || playing || step === moves.length} onClick={forward} aria-label="Next move" title="Next move"><ChevronRight /></button>
            <button onClick={() => navigator.clipboard.writeText(moves.join(" "))} aria-label="Copy solution" title="Copy solution"><Copy /></button>
          </div>
          <label>Speed <input type="range" min={1} max={8} value={speed} onChange={e => setSpeed(+e.target.value)} /></label>
          <p>Step {step} of {moves.length}{step === moves.length && isSolved(state, n) && <b> · Solved</b>}</p>
          <dl>{[["Algorithm", result.algorithm === "smart" ? `Smart Solver: ${NAMES[result.algorithm_used]}` : NAMES[result.algorithm_used]], ["Moves", result.move_count], ["Table setup", `${result.init_ms.toFixed(0)} ms`], ["Total time", `${result.total_ms.toFixed(0)} ms`], ["Max depth", result.max_depth], ["Search time", `${result.search_ms.toFixed(2)} ms`], ["Generated", result.nodes_generated.toLocaleString()], ["Expanded", result.nodes_expanded.toLocaleString()]].map(([k, v]) => <div key={k}><dt>{k}</dt><dd>{v}</dd></div>)}</dl>
        </>}
      </aside>
    </main>
  </>);
}
