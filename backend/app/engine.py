"""Runs the C++ engine as a subprocess, with timeout, cancellation and a concurrency limit."""
import json, os, random, subprocess, threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MAX_JOBS = 2
TIMEOUT = 30.0
ALGORITHMS = {2: ["smart", "bfs", "dfs", "iddfs", "bibfs", "astar", "idastar"],
              3: ["standard", "improved"]}  
_lock = threading.Lock()
jobs = {}  # request id -> {"proc": Popen | None, "cancelled": bool}

class EngineError(Exception):
    def __init__(self, message, code=400):
        super().__init__(message)
        self.code = code

def binary():
    exe = "twistcube.exe" if os.name == "nt" else "twistcube"
    env = os.getenv("TWISTCUBE_BIN")
    for p in [Path(env)] if env else [ROOT / "build" / "Release" / exe, ROOT / "build" / exe]:
        if p.is_file():
            return str(p)
    raise EngineError("engine not built (see README)", 503)

def reserve(job_id):
    with _lock:
        if job_id in jobs:
            raise EngineError("request_id already running", 409)
        if len(jobs) >= MAX_JOBS:
            raise EngineError("server busy, try again", 429)
        jobs[job_id] = {"proc": None, "cancelled": False}

def release(job_id):
    with _lock:
        jobs.pop(job_id, None)

def cancel(job_id):
    with _lock:
        job = jobs.get(job_id)
        if not job:
            return False
        job["cancelled"] = True
        if job["proc"]:
            job["proc"].kill()
        return True

def run(args, job_id=None, timeout=TIMEOUT):
    with _lock:
        job = jobs.get(job_id)
        if job and job["cancelled"]:
            raise EngineError("cancelled", 499)
        proc = subprocess.Popen([binary(), *args], stdout=subprocess.PIPE,
                                stderr=subprocess.PIPE, text=True)
        if job:
            job["proc"] = proc
    try:
        out, err = proc.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        proc.kill()
        proc.communicate()
        raise EngineError("search timed out", 408)
    if job and job["cancelled"]:
        raise EngineError("cancelled", 499)
    if proc.returncode != 0:
        raise EngineError(err.strip() or "engine crashed", 400 if proc.returncode == 2 else 500)
    return json.loads(out)

def state(size, facelets=None, moves=()):
    source = f"f:{facelets}" if facelets else ""
    return run([str(size), "state", source, " ".join(moves)])["facelets"]

def scramble(size, length, seed=None):
    rng, moves, last = random.Random(seed), [], ""
    for _ in range(length):
        face = rng.choice([f for f in "URFDLB" if f != last])
        moves.append(face + rng.choice(["", "2", "'"]))
        last = face
    return {"moves": moves, "facelets": state(size, moves=moves)}

def solve(size, facelets, algorithm, heuristic="combined", job_id=None):
    if algorithm not in ALGORITHMS[size]:
        raise EngineError(f"{algorithm} is not available for {size}x{size}")
    result = run([str(size), algorithm, f"f:{facelets}", heuristic], job_id)
    return {"algorithm": algorithm, **result}
