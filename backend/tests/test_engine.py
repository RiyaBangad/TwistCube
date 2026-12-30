import pytest
from app import engine

@pytest.mark.parametrize("size,algorithm", [(2, "smart"), (3, "standard")])
def test_scramble_solve_verify(size, algorithm):
    cube = engine.scramble(size, 20, seed=1)["facelets"]
    result = engine.solve(size, cube, algorithm)
    assert result["solved"]
    end = engine.state(size, cube, result["solution"])
    assert all(len(set(end[i:i + size * size])) == 1 for i in range(0, len(end), size * size))

def test_errors():
    for call in (lambda: engine.state(2, "U" * 24), lambda: engine.solve(3, "x", "bfs")):
        with pytest.raises(engine.EngineError):
            call()

def test_cancel_and_limit():
    engine.reserve("a"); engine.reserve("b")
    with pytest.raises(engine.EngineError):
        engine.reserve("c")
    assert engine.cancel("a")
    with pytest.raises(engine.EngineError, match="cancelled"):
        engine.run(["2", "state", ""], "a")
    engine.release("a"); engine.release("b")

def test_smart_reports_real_algorithm():
    cube = engine.scramble(2, 20, seed=7)["facelets"]
    assert engine.solve(2, cube, "smart")["algorithm_used"] in ("bibfs", "idastar")

def test_timeout():
    with pytest.raises(engine.EngineError, match="timed out"):
        engine.run(["3", "improved", "R U F"], timeout=0.05)
