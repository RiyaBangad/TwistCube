import uuid
from typing import Literal, Optional
from fastapi import FastAPI, Request
from fastapi.middleware.cors import CORSMiddleware
from fastapi.responses import JSONResponse
from pydantic import BaseModel, Field
from fastapi.staticfiles import StaticFiles
from . import engine

app = FastAPI(title="TwistCube API")
app.add_middleware(CORSMiddleware, allow_origins=["http://localhost:5173", "http://127.0.0.1:5173"],
                   allow_methods=["*"], allow_headers=["*"])
Size = Literal[2, 3]
Heuristic = Literal["combined", "perm", "orient"]

class Cube(BaseModel):
    size: Size
    facelets: str = Field(pattern=r"^[A-Za-z0-9]+$", max_length=54)

class Move(Cube):
    moves: list[str] = Field(max_length=200)

class Scramble(BaseModel):
    size: Size
    length: int = Field(20, ge=0, le=100)
    seed: Optional[int] = None

class Job(BaseModel):
    request_id: str = Field(default_factory=lambda: uuid.uuid4().hex, max_length=64)

class Solve(Cube, Job):
    algorithm: str
    heuristic: Heuristic = "combined"

class Compare(Cube, Job):
    algorithms: list[str] = Field(min_length=1, max_length=7)
    heuristic: Heuristic = "combined"

@app.exception_handler(engine.EngineError)
def engine_error(_: Request, e: engine.EngineError):
    return JSONResponse({"detail": str(e)}, status_code=e.code)

# Plain "def" routes run in a worker thread, so the event loop is never blocked.
@app.get("/api/health")
def health():
    engine.binary()
    return {"status": "ok"}

@app.get("/api/algorithms")
def algorithms():
    return engine.ALGORITHMS

@app.post("/api/cube/scramble")
def scramble(q: Scramble):
    return engine.scramble(q.size, q.length, q.seed)

@app.post("/api/cube/validate")
def validate(q: Cube):
    return {"valid": True, "facelets": engine.state(q.size, q.facelets)}

@app.post("/api/cube/move")
def move(q: Move):
    return {"facelets": engine.state(q.size, q.facelets, q.moves)}

@app.post("/api/solve")
def solve(q: Solve):
    engine.reserve(q.request_id)
    try:
        return engine.solve(q.size, q.facelets, q.algorithm, q.heuristic, q.request_id)
    finally:
        engine.release(q.request_id)

@app.post("/api/compare")
def compare(q: Compare):
    engine.reserve(q.request_id)
    try:
        results = []
        for name in q.algorithms:
            try:
                results.append(engine.solve(q.size, q.facelets, name, q.heuristic, q.request_id))
            except engine.EngineError as e:
                if e.code != 408:
                    raise
                results.append({"algorithm": name, "solved": False, "status": str(e)})
        return {"results": results}
    finally:
        engine.release(q.request_id)

@app.post("/api/solve/cancel")
def cancel(q: Job):
    return {"cancelled": engine.cancel(q.request_id)}

# Production: serve the built frontend. Mounted last so /api routes take priority.
if (engine.ROOT / "frontend" / "dist").is_dir():
    app.mount("/", StaticFiles(directory=engine.ROOT / "frontend" / "dist", html=True))
