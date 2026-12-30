from fastapi.testclient import TestClient
from app.main import app

client = TestClient(app)

@__import__("pytest").mark.parametrize("size,algorithm", [(2, "idastar"), (3, "standard")])
def test_endpoints(size, algorithm):
    assert client.get("/api/health").status_code == 200
    assert client.get("/api/algorithms").status_code == 200
    cube = client.post("/api/cube/scramble", json={"size": size, "seed": 3}).json()["facelets"]
    body = {"size": size, "facelets": cube}
    assert client.post("/api/cube/validate", json=body).status_code == 200
    assert client.post("/api/cube/move", json={**body, "moves": ["R"]}).status_code == 200
    assert client.post("/api/solve", json={**body, "algorithm": algorithm}).json()["solved"]
    assert client.post("/api/compare", json={**body, "algorithms": [algorithm]}).status_code == 200
    assert client.post("/api/solve/cancel", json={"request_id": "none"}).json() == {"cancelled": False}
    assert client.post("/api/cube/validate", json={**body, "facelets": "U"}).status_code == 400
