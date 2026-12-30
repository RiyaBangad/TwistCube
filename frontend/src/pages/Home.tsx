import Cube3D from "../cube/Cube3D";
// A fixed legal state, so the preview works without the backend.
const PREVIEW = "UDUDUDUDURLRLRLRLRFBFBFBFBFDUDUDUDUDLRLRLRLRLBFBFBFBFB";

export default function Home() {
  return (
    <main className="home">
      <div>
        <h1>TwistCube</h1>
        <p>Search. Optimize. Solve.</p>
        <p>Graph search and two-phase solving for 2×2 and 3×3 cubes, powered by a C++ engine.</p>
        <div className="row">
          <a className="button primary" href="#studio">Start Solving</a>
          <a className="button" href="#compare">Compare algorithms</a>
        </div>
      </div>
      <div className="canvas"><Cube3D n={3} state={PREVIEW} turn={null} speed={1} onDone={() => {}} spin /></div>
    </main>);
}
